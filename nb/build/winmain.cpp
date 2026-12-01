#include <windows.h>
extern "C" int WINAPI NB4(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nShowCmd);

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nShowCmd) {
	return NB4(hInstance, hPrevInstance, lpCmdLine, nShowCmd);
}
