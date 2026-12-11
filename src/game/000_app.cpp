#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/000_app.h"

/* 0x401000 */
uint32_t App_Initialize_401000(void)
{
    AM_TRACE(0x401000);
    App_CallConstructor_401010();
    return RegisterAtExit_401020();
}

/* 0x401010 */
uint32_t App_CallConstructor_401010(void)
{
    AM_TRACE(0x401010);
    return App_Constructor(a_4d8028);
}

/* 0x401020 */
uint32_t RegisterAtExit_401020(void)
{
    AM_TRACE(0x401020);
    crt_atexit((void (__cdecl *)(void))(App_DestructorCall_401030));
    return 0;
}

/* 0x401030 */
uint32_t App_DestructorCall_401030(void)
{
    AM_TRACE(0x401030);
    return App_Destructor(a_4d8028);
}

/* 0x401120 */
AM_THISCALL uint32_t App_InitInstance(struct App *self)
{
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

    AM_TRACE(0x401120);
    lib_CWinApp_Enable3dControlsStatic();
    g_appMutex = (uint32_t)(uintptr_t)imp_OpenMutexA(0x1f0001, FALSE, s_4ab1e0);
    if (g_appMutex != 0)
        return 0;
    if (File_Exists((char *)s_4ab1d4) == 0)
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
                CString_AssignSz(&g_game->map_name, token + 5);
            } else if (crt_strncmp(token, s_4ab1b8, 6) == 0) {
                CString_AssignSz(&g_game->string_5c, token + 6);
                CString_AppendSz(&g_game->string_5c, s_4ab1b0);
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
        frame = (struct CMainFrame *)(uintptr_t)CMainFrame_CMainFrame(frame);
    self->main_wnd = frame;
    g_main_wnd = frame;

    lib_CString_CString_LPCSTR(&title, (char *)self->window_title);
    ok = CMainFrame_4079b0(g_main_wnd, &title);
    CString_Destruct(&title);
    if (ok == 0)
        return 0;

    CMainFrame_407cb0((int32_t)(uintptr_t)g_main_wnd);
    lib_CWnd_ShowWindow((int32_t)(uintptr_t)g_main_wnd, self->show_cmd);
    imp_UpdateWindow(g_main_wnd->hwnd);
    if (g_4ab180 != 0)
        CMainFrame_EnterFullScreen(g_main_wnd);

    mem.dwLength = sizeof(mem);
    imp_GlobalMemoryStatus(&mem);
    if (mem.dwTotalPhys < 32000000)
        g_game->low_option_given = 1;
    CpuInfo_Detect();
    return 1;
}

/* 0x4014e0 */
AM_THISCALL uint32_t App_MessageLoop(struct App *app)
{
    AM_TRACE(0x4014e0);
    MSG msg;
    for (;;) {
        if (imp_PeekMessageA(&msg, NULL, 0, 0, PM_NOREMOVE)) {
#ifdef _MSC_VER
            if ((app->*app->vtable->pump_message)() == 0)
#else
            if (app->vtable->pump_message(app) == 0)
#endif
                break;
        } else {
            Game_FrameTick();
        }
    }
    imp_PostQuitMessage((int)msg.wParam);
    return lib_CWinApp_Run((int32_t)(uintptr_t)app);
}

#ifdef _MSC_VER
typedef OPENFILENAMEA OPENFILENAME_NT4A;
#endif

/* 0x401530 */
uint32_t Map_OpenFileDialog(void)
{
    AM_TRACE(0x401530);

    struct {
        OPENFILENAME_NT4A ofn;
        char file_buf[0x100];
    } dlg;

    DDraw_FlipToGDISurface();
    DriveManager_ChdirDotThenPath(0);

    dlg.file_buf[0] = '\0';
    dlg.ofn.lStructSize = sizeof(dlg.ofn);
    dlg.ofn.hwndOwner = (HWND)CMainFrame_GetWindowHandle((int32_t)(uintptr_t)g_main_wnd);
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
        CString_AssignSz(&g_game->map_name, dlg.ofn.lpstrFile);
    } else {
        imp_CommDlgExtendedError();
    }

    return MainFrame_ClearGameFlagsAndRestoreSurfaces(g_main_wnd);
}

/* 0x401610 */
uint32_t CpuInfo_Detect(void)
{
    AM_TRACE(0x401610);
    HMODULE module = imp_LoadLibraryA(s_4ab230);
    if (module == NULL)
        return (uint32_t)ShowError(s_4ab224, s_4ab230);

    FARPROC proc = imp_GetProcAddress(module, s_4ab218);
    g_4d8020 = (uint32_t)(uintptr_t)proc;
    uint32_t cpu_info = ((uint32_t (AM_STDCALL *)(void))(uintptr_t)g_4d8020)();

    proc = imp_GetProcAddress(module, s_4ab208);
    g_4d80f8 = (uint32_t)(uintptr_t)proc;
    int32_t cpu_speed = ((int32_t (AM_THISCALL *)(void))(uintptr_t)g_4d80f8)();

    if ((uint16_t)cpu_info < 5 || (cpu_speed < 0x82 && cpu_speed != 0))
        g_game->slow_cpu_mode = 1;

    return (uint32_t)imp_FreeLibrary(module);
}

/* 0x4016f0 */
AM_THISCALL uint32_t Vtable4a1698_Destructor_4016f0(void * arg_1)
{
    AM_TRACE(0x4016f0);
    return fn_48cf14(arg_1);
}
