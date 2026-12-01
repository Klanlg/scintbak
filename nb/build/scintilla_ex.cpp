//#include "dllex.h"
#include "ExternalLexer.h"


void* DynamicLibrary::GetSymbol(const char *name) const {
return GetProcAddress((HMODULE)lib,name);
}

DynamicLibrary* DynamicLibrary::Load(const char *modulePath) {
DynamicLibrary* db=new DynamicLibrary();
db->lib=LoadLibraryA(modulePath);
return db;
}
