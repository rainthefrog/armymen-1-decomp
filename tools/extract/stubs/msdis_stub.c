/* Build-environment shim: VC5's LINK.EXE imports MSDIS100.DLL, which needs a runtime library that Wine does not ship.
 * The x86 link never calls these entry points, so an empty DLL with the same exports is enough. */
#include <windows.h>
void __stdcall stub_ctor(void) { }
unsigned __stdcall stub_cch(void) { return 0; }
BOOL WINAPI DllMain(HINSTANCE h, DWORD r, LPVOID p) { return TRUE; }
