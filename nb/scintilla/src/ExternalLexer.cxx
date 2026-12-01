// Scintilla source code edit control
/** @file ExternalLexer.cxx
 ** Support external lexers in shared libraries.
 **/
// Copyright 2001 Simon Steele <ss@pnotepad.org>, portions copyright Neil Hodgson.
// The License.txt file describes the conditions under which this software may be distributed.

#include <memory>
#include <limits>
#include <string>
#include <string_view>
#include <vector>



#include "ILexer.h"
#include "Platform.h"
#include "SciLexer.h"
#include "ExternalLexer.h"

#if PLAT_WIN
#define EXT_LEXER_DECL __stdcall
#else
#define EXT_LEXER_DECL
#endif



namespace Scintilla::Internal {

namespace {

using LexerFactoryFunction = Scintilla::ILexer5 *(*)();
using GetLexerCountFunction = int (EXT_LEXER_DECL *)();
using GetLexerNameFunction = void (EXT_LEXER_DECL *)(unsigned int, char *, int);
using GetLexerFactoryFunction = LexerFactoryFunction (EXT_LEXER_DECL *)(unsigned int);

struct ExternalLexer {
	std::string name;
	int language;
	LexerFactoryFunction factory;
};

struct ExternalLexerLibrary {
	std::string path;
	DynamicLibrary library;
	std::vector<ExternalLexer> lexers;
};

template <typename Function>
Function LoadFunction(DynamicLibrary &library, const char *name) {
	return reinterpret_cast<Function>(library.GetSymbol(name));
}

}

class ExternalLexerManager::Impl final {
public:
	bool Load(const char *modulePath) {
		if (!modulePath || !*modulePath) {
			return false;
		}

		for (const std::unique_ptr<ExternalLexerLibrary> &loaded : libraries) {
			if (loaded->path == modulePath) {
				return true;
			}
		}

		auto candidate = std::make_unique<ExternalLexerLibrary>();
		candidate->path = modulePath;
		if (!candidate->library.Load(modulePath)) {
			return false;
		}

		const GetLexerCountFunction getLexerCount =
			LoadFunction<GetLexerCountFunction>(candidate->library, "GetLexerCount");
		const GetLexerNameFunction getLexerName =
			LoadFunction<GetLexerNameFunction>(candidate->library, "GetLexerName");
		const GetLexerFactoryFunction getLexerFactory =
			LoadFunction<GetLexerFactoryFunction>(candidate->library, "GetLexerFactory");
		if (!getLexerCount || !getLexerName || !getLexerFactory) {
			return false;
		}

		const int lexerCount = getLexerCount();
		if (lexerCount < 0 ||
			lexerCount > std::numeric_limits<int>::max() - nextLanguage) {
			return false;
		}

		for (int index = 0; index < lexerCount; ++index) {
			char name[100] = {};
			getLexerName(static_cast<unsigned int>(index), name, sizeof(name));
			name[sizeof(name) - 1] = '\0';
			if (!name[0]) {
				return false;
			}

			const LexerFactoryFunction factory =
				getLexerFactory(static_cast<unsigned int>(index));
			if (!factory) {
				return false;
			}

			candidate->lexers.push_back({
				name,
				nextLanguage++,
				factory,
			});
		}

		libraries.push_back(std::move(candidate));
		return true;
	}

	int LanguageForName(std::string_view languageName) const noexcept {
		for (const std::unique_ptr<ExternalLexerLibrary> &library : libraries) {
			for (const ExternalLexer &lexer : library->lexers) {
				if (std::string_view(lexer.name) == languageName) {
					return lexer.language;
				}
			}
		}
		return -1;
	}

	Scintilla::ILexer5 *Create(int language) const {
		for (const std::unique_ptr<ExternalLexerLibrary> &library : libraries) {
			for (const ExternalLexer &lexer : library->lexers) {
				if (lexer.language == language) {
					return lexer.factory();
				}
			}
		}
		return nullptr;
	}

private:
	int nextLanguage = SCLEX_AUTOMATIC + 1;
	std::vector<std::unique_ptr<ExternalLexerLibrary>> libraries;
};

ExternalLexerManager::ExternalLexerManager() : impl(std::make_unique<Impl>()) {
}

ExternalLexerManager::~ExternalLexerManager() = default;

ExternalLexerManager &ExternalLexerManager::Instance() {
	static ExternalLexerManager manager;
	return manager;
}

bool ExternalLexerManager::Load(const char *modulePath) {
	return impl->Load(modulePath);
}

int ExternalLexerManager::LanguageForName(std::string_view languageName) const noexcept {
	return impl->LanguageForName(languageName);
}

Scintilla::ILexer5 *ExternalLexerManager::Create(int language) const {
	return impl->Create(language);
}

}
