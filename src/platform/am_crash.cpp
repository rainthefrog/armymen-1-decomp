#include <windows.h>

static LONG WINAPI am_crash_filter(EXCEPTION_POINTERS *ep)
{
    char line[96];
    DWORD n;
    char path[MAX_PATH];
    DWORD len = GetModuleFileNameA(0, path, MAX_PATH - 16);
    while (len > 0 && path[len - 1] != '\\')
        len--;
    lstrcpyA(path + len, "am_crash.txt");
    HANDLE h = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (h == INVALID_HANDLE_VALUE)
        return EXCEPTION_CONTINUE_SEARCH;
    const CONTEXT *c = ep->ContextRecord;
    const EXCEPTION_RECORD *r = ep->ExceptionRecord;
    n = wsprintfA(line, "code %08lx at %08lx info %08lx %08lx\n", r->ExceptionCode, (DWORD)r->ExceptionAddress,
                  r->NumberParameters > 0 ? r->ExceptionInformation[0] : 0,
                  r->NumberParameters > 1 ? r->ExceptionInformation[1] : 0);
    WriteFile(h, line, n, &n, 0);
    n = wsprintfA(line, "eip %08lx esp %08lx ebp %08lx eax %08lx ebx %08lx ecx %08lx\n", c->Eip, c->Esp, c->Ebp, c->Eax, c->Ebx, c->Ecx);
    WriteFile(h, line, n, &n, 0);
    n = wsprintfA(line, "edx %08lx esi %08lx edi %08lx\nstack\n", c->Edx, c->Esi, c->Edi);
    WriteFile(h, line, n, &n, 0);
    const DWORD *sp = (const DWORD *)c->Esp;
    for (int i = 0; i < 512; i++) {
        if (IsBadReadPtr(sp + i, 4))
            break;
        n = wsprintfA(line, "%08lx %08lx\n", (DWORD)(sp + i), sp[i]);
        WriteFile(h, line, n, &n, 0);
    }
    CloseHandle(h);
    return EXCEPTION_CONTINUE_SEARCH;
}

static struct am_crash_install {
    am_crash_install() { SetUnhandledExceptionFilter(am_crash_filter); }
} am_crash_installed;
