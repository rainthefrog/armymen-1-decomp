#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x401000 */
uint32_t App_Initialize_401000(void)
{
    App_CallConstructor_401010();
    return RegisterAtExit_401020();
}

/* 0x401010 */
uint32_t App_CallConstructor_401010(void)
{
    return ((struct App *)(a_4d8028))->App_Constructor();
}

/* 0x401020 */
uint32_t RegisterAtExit_401020(void)
{
    crt_atexit((void (__cdecl *)(void))(App_DestructorCall_401030));
    return 0;
}

/* 0x401030 */
uint32_t App_DestructorCall_401030(void)
{
    return ((struct App *)(a_4d8028))->App_Destructor();
}

/* 0x401120 */
uint32_t App::App_InitInstance(void)
{
    struct App * self = this;
    char module_path[0x104];
    DWORD ver_handle;
    DWORD ver_size;
    void *ver_data;
    VS_FIXEDFILEINFO *ffi;
    UINT ffi_len;
    char *token;
    struct CMainFrame *frame;
    CString title;
    uint32_t ok;
    MEMORYSTATUS mem;

    lib_CWinApp_Enable3dControlsStatic();
    g_appMutex = (uint32_t)(uintptr_t)imp_OpenMutexA(0x1f0001, FALSE, s_4ab1e0);
    if (g_appMutex != 0)
        return 0;
    if (((struct ObjUntyped *)((char *)s_4ab1d4))->File_Exists() == 0)
        return 0;
    g_appMutex = (uint32_t)(uintptr_t)imp_CreateMutexA(NULL, FALSE, s_4ab1e0);

    imp_GetModuleFileNameA((HMODULE)self->module_handle, module_path, sizeof(module_path));
    ver_handle = 0;
    ver_size = lib_GetFileVersionInfoSizeA(module_path, &ver_handle);
    if (ver_size != 0) {
        ver_data = (void *)(uintptr_t)lib_malloc(ver_size);
        lib_GetFileVersionInfoA(module_path, ver_handle, ver_size, ver_data);
        if (lib_VerQueryValueA(ver_data, (LPCSTR)a_4ab1d0, (LPVOID *)&ffi, &ffi_len)) {
            self->file_version_ms = ffi->dwFileVersionMS;
            self->file_version_ls = ffi->dwFileVersionLS;
            self->product_version_ms = ffi->dwProductVersionMS;
            self->product_version_ls = ffi->dwProductVersionLS;
        }
        lib_free(ver_data);
    }

    if (*self->cmd_line != '\0') {
        token = (char *)(uintptr_t)lib_strtok(self->cmd_line, a_4ab1cc);
        while (token != NULL) {
            if (strcmp(token, (const char *)a_4ab1c8) == 0) {
                g_4bcd04 = 0;
            } else if (crt_strncmp(token, s_4ab1c0, 5) == 0) {
                ((struct ObjUntyped *)(&g_game->map_name))->CString_AssignSz(token + 5);
            } else if (crt_strncmp(token, s_4ab1b8, 6) == 0) {
                ((struct ObjUntyped *)(&g_game->string_5c))->CString_AssignSz(token + 6);
                ((struct ObjUntyped *)(&g_game->string_5c))->CString_AppendSz(s_4ab1b0);
            } else if (crt_strncmp(token, (const char *)a_4ab1ac, 2) == 0) {
                g_4ab180 = 0;
                g_4d8100 = 1;
            } else if (crt_strncmp(token, s_4ab1a4, 4) == 0) {
                g_cheatEnabled = 0;
            } else if (crt_strncmp(token, s_4ab198, 9) == 0) {
                g_696ef8 = 1;
            } else if (crt_strncmp(token, (const char *)a_4ab194, 2) == 0) {
                g_4ab180 = 1;
                g_4d8100 = 0;
            } else if (crt_strncmp(token, s_4ab18c, 2) == 0) {
                g_game->slow_cpu_mode = 1;
            } else if (crt_strncmp(token, s_4ab184, 2) == 0) {
                g_game->low_option_given = 1;
            }
            token = (char *)(uintptr_t)lib_strtok(NULL, a_4ab1cc);
        }
    }

    frame = (struct CMainFrame *)(uintptr_t)lib_operator_new(0x118);
    if (frame != NULL)
        frame = (struct CMainFrame *)(uintptr_t)((struct CMainFrame *)(frame))->CMainFrame_CMainFrame();
    self->main_wnd = frame;
    g_main_wnd = frame;

    ((struct ObjUntyped *)(&title))->lib_CString_CString_LPCSTR((char *)self->window_title);
    ok = ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4079b0(&title);
    ((struct ObjUntyped *)(&title))->CString_Destruct();
    if (ok == 0)
        return 0;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_main_wnd))->CMainFrame_407cb0();
    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_main_wnd))->lib_CWnd_ShowWindow(self->show_cmd);
    imp_UpdateWindow(g_main_wnd->hwnd);
    if (g_4ab180 != 0)
        ((struct CMainFrame *)(g_main_wnd))->CMainFrame_EnterFullScreen();

    mem.dwLength = sizeof(mem);
    imp_GlobalMemoryStatus(&mem);
    if (mem.dwTotalPhys < 32000000)
        g_game->low_option_given = 1;
    CpuInfo_Detect();
    return 1;
}

/* 0x4014e0 */
uint32_t App::App_MessageLoop(void)
{
    struct App * app = this;
    MSG msg;
    for (;;) {
        if (imp_PeekMessageA(&msg, NULL, 0, 0, PM_NOREMOVE)) {
            if ((app->*app->vtable->pump_message)() == 0)
                break;
        } else {
            Game_FrameTick();
        }
    }
    imp_PostQuitMessage((int)msg.wParam);
    return ((struct ObjUntyped *)((int32_t)(uintptr_t)app))->lib_CWinApp_Run();
}

typedef OPENFILENAMEA OPENFILENAME_NT4A;

/* 0x401530 */
uint32_t Map_OpenFileDialog(void)
{

    struct {
        OPENFILENAME_NT4A ofn;
        char file_buf[0x100];
    } dlg;

    DDraw_FlipToGDISurface();
    ((struct ObjUntyped *)(0))->DriveManager_ChdirDotThenPath();

    dlg.file_buf[0] = '\0';
    dlg.ofn.lStructSize = sizeof(dlg.ofn);
    dlg.ofn.hwndOwner = (HWND)((struct ObjUntyped *)((int32_t)(uintptr_t)g_main_wnd))->CMainFrame_GetWindowHandle();
    dlg.ofn.hInstance = NULL;
    dlg.ofn.lpstrFilter = s_4ab1f4;
    dlg.ofn.lpstrCustomFilter = NULL;
    dlg.ofn.nMaxCustFilter = 0;
    dlg.ofn.nFilterIndex = 0;
    dlg.ofn.lpstrFile = dlg.file_buf;
    dlg.ofn.nMaxFile = sizeof(dlg.file_buf);
    dlg.ofn.lpstrFileTitle = NULL;
    dlg.ofn.nMaxFileTitle = 0;
    dlg.ofn.lpstrInitialDir = NULL;
    dlg.ofn.lpstrTitle = NULL;
    dlg.ofn.Flags = OFN_LONGNAMES;
    dlg.ofn.nFileOffset = 0;
    dlg.ofn.nFileExtension = 0;
    dlg.ofn.lpstrDefExt = (LPCSTR)a_4ab1f0;
    dlg.ofn.lCustData = 0;
    dlg.ofn.lpfnHook = NULL;
    dlg.ofn.lpTemplateName = NULL;

    if (imp_GetOpenFileNameA((OPENFILENAMEA *)&dlg.ofn)) {
        ((struct ObjUntyped *)(&g_game->map_name))->CString_AssignSz(dlg.ofn.lpstrFile);
    } else {
        imp_CommDlgExtendedError();
    }

    return ((struct CMainFrame *)(g_main_wnd))->MainFrame_ClearGameFlagsAndRestoreSurfaces();
}

/* 0x401610 */
uint32_t CpuInfo_Detect(void)
{
    HMODULE module = imp_LoadLibraryA(s_4ab230);
    if (module == NULL)
        return (uint32_t)ShowError(s_4ab224, s_4ab230);

    FARPROC proc = imp_GetProcAddress(module, s_4ab218);
    g_4d8020 = (uint32_t)(uintptr_t)proc;
    uint32_t cpu_info = ((uint32_t (AM_STDCALL *)(void))(uintptr_t)g_4d8020)();

    proc = imp_GetProcAddress(module, s_4ab208);
    g_4d80f8 = (uint32_t)(uintptr_t)proc;
    int32_t cpu_speed = ((AM_THISCALL int32_t (*)(void))(uintptr_t)g_4d80f8)();

    if ((uint16_t)cpu_info < 5 || (cpu_speed < 0x82 && cpu_speed != 0))
        g_game->slow_cpu_mode = 1;

    return (uint32_t)imp_FreeLibrary(module);
}

/* 0x4016f0 */
uint32_t ObjUntyped::Vtable4a1698_Destructor_4016f0(void)
{
    void * arg_1 = (void *)this;
    return ((struct ObjUntyped *)(arg_1))->fn_48cf14();
}

/* Crash log helper (not part of the original): writes am_crash.txt next to the exe on an unhandled exception. */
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
