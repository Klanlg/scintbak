// Scintilla source code edit control
/** @file ExternalLexer.h
 ** Support external lexers in shared libraries.
 **/
// Copyright 2001 Simon Steele <ss@pnotepad.org>, portions copyright Neil Hodgson.
// The License.txt file describes the conditions under which this software may be distributed.
#pragma once

#include <memory>
#include <string_view>

namespace Scintilla {
	class ILexer5;
}

namespace Scintilla::Internal {

class ExternalLexerManager final {
public:
	ExternalLexerManager();
	~ExternalLexerManager();

	ExternalLexerManager(const ExternalLexerManager &) = delete;
	ExternalLexerManager(ExternalLexerManager &&) = delete;
	ExternalLexerManager &operator=(const ExternalLexerManager &) = delete;
	ExternalLexerManager &operator=(ExternalLexerManager &&) = delete;

	static ExternalLexerManager &Instance();

	bool Load(const char *modulePath);
	int LanguageForName(std::string_view languageName) const noexcept;
	Scintilla::ILexer5 *Create(int language) const;

private:
	class Impl;
	std::unique_ptr<Impl> impl;
};

}
#include <windows.h>
class DynamicLibrary {
public:
    void* lib;
	void *GetSymbol(const char *name) const;

	static DynamicLibrary *Load(const char *modulePath);
};
