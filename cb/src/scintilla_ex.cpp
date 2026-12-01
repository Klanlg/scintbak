//#include "dllex.h"
#include "ExternalLexer.h"
#include <windows.h>

DynamicLibrary* aji;

void* f_GetSymbol(const char *name) {return aji->GetSymbol(name);}

void* f_Load(const char *modulePath) {return DynamicLibrary::Load(modulePath);}
BOOL WINAPI mmm(){return TRUE;}
//#pragma comment(linker, "/export:?GetSymbol^DynamicLibrary^^QEBAPEAXPEBD^Z=f_GetSymbol")
//#pragma comment(linker, "/export:?Load^DynamicLibrary^^SAPEAV1^PEBD^Z=f_Load")
