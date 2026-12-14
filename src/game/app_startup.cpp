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
uint32_t App_InitStatic(void)
{
    App_ConstructStatic();
    return App_RegisterExitDestructor();
}

/* 0x401010 */
uint32_t App_ConstructStatic(void)
{
    return ((struct App *)(g_appAddress))->App_Construct();
}

/* 0x401020 */
uint32_t App_RegisterExitDestructor(void)
{
    crt_atexit((void (__cdecl *)(void))(App_DestroyStatic));
    return 0;
}

/* 0x401030 */
uint32_t App_DestroyStatic(void)
{
    return ((struct App *)(g_appAddress))->App_Destroy();
}

/* 0x401120 */
uint32_t App::App_InitInstance(void)
{
    struct App * app = this;
    char executable_path[0x104];
    DWORD version_handle;
    DWORD version_size;
    void *version_buffer;
    VS_FIXEDFILEINFO *fixed_version_info;
    UINT fixed_version_size;
    char *option;
    struct CMainFrame *frame;
    CString frame_title;
    uint32_t window_created;
    MEMORYSTATUS memory_status;

    lib_CWinApp_Enable3dControlsStatic();
    g_appMutex = (uint32_t)(uintptr_t)imp_OpenMutexA(MUTEX_ALL_ACCESS, FALSE, g_appMutexName);
    if (g_appMutex != 0)
        return 0;
    if (((struct ObjUntyped *)((char *)g_cursorBitmapFilename))->File_Exists() == 0)
        return 0;
    g_appMutex = (uint32_t)(uintptr_t)imp_CreateMutexA(NULL, FALSE, g_appMutexName);

    imp_GetModuleFileNameA((HMODULE)app->module_handle, executable_path, sizeof(executable_path));
    version_handle = 0;
    version_size = lib_GetFileVersionInfoSizeA(executable_path, &version_handle);
    if (version_size != 0) {
        version_buffer = (void *)(uintptr_t)lib_malloc(version_size);
        lib_GetFileVersionInfoA(executable_path, version_handle, version_size, version_buffer);
        if (lib_VerQueryValueA(version_buffer, (LPCSTR)g_versionQueryRoot, (LPVOID *)&fixed_version_info, &fixed_version_size)) {
            app->file_version_ms = fixed_version_info->dwFileVersionMS;
            app->file_version_ls = fixed_version_info->dwFileVersionLS;
            app->product_version_ms = fixed_version_info->dwProductVersionMS;
            app->product_version_ls = fixed_version_info->dwProductVersionLS;
        }
        lib_free(version_buffer);
    }

    if (*app->command_line != '\0') {
        option = (char *)(uintptr_t)lib_strtok(app->command_line, g_commandDelimiter);
        while (option != NULL) {
            if (strcmp(option, (const char *)g_dashThreeOption) == 0) {
                g_useImageCache = 0;
            } else if (crt_strncmp(option, g_mapOption, 5) == 0) {
                ((struct ObjUntyped *)(&g_game->map_filename))->CString_AssignSz(option + 5);
            } else if (crt_strncmp(option, g_ruleOption, 6) == 0) {
                ((struct ObjUntyped *)(&g_game->rule_filename))->CString_AssignSz(option + 6);
                ((struct ObjUntyped *)(&g_game->rule_filename))->CString_AppendSz(g_ruleExtension);
            } else if (crt_strncmp(option, (const char *)g_windowedOption, 2) == 0) {
                g_startFullscreen = 0;
                g_keepWindowed = 1;
            } else if (crt_strncmp(option, g_xyzOption, 4) == 0) {
                g_cheatGate = 0;
            } else if (crt_strncmp(option, g_skipMoviesOption, 9) == 0) {
                g_skipMovie = 1;
            } else if (crt_strncmp(option, (const char *)g_fullscreenOption, 2) == 0) {
                g_startFullscreen = 1;
                g_keepWindowed = 0;
            } else if (crt_strncmp(option, g_slowCpuOption, 2) == 0) {
                g_game->use_small_movie = 1;
            } else if (crt_strncmp(option, g_lowMemoryOption, 2) == 0) {
                g_game->low_memory = 1;
            }
            option = (char *)(uintptr_t)lib_strtok(NULL, g_commandDelimiter);
        }
    }

    frame = (struct CMainFrame *)(uintptr_t)lib_operator_new(0x118);
    if (frame != NULL)
        frame = (struct CMainFrame *)(uintptr_t)((struct CMainFrame *)(frame))->CMainFrame_Construct();
    app->main_frame = frame;
    g_mainFrame = frame;

    ((struct ObjUntyped *)(&frame_title))->lib_CString_CString_LPCSTR((char *)app->app_title);
    window_created = ((struct CMainFrame *)(g_mainFrame))->CMainFrame_CreateWindow(&frame_title);
    ((struct ObjUntyped *)(&frame_title))->CString_Destruct();
    if (window_created == 0)
        return 0;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_mainFrame))->CMainFrame_ApplyLayout();
    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_mainFrame))->lib_CWnd_ShowWindow(app->show_command);
    imp_UpdateWindow(g_mainFrame->hwnd);
    if (g_startFullscreen != 0)
        ((struct CMainFrame *)(g_mainFrame))->CMainFrame_EnterFullscreen();

    memory_status.dwLength = sizeof(memory_status);
    imp_GlobalMemoryStatus(&memory_status);
    if (memory_status.dwTotalPhys < 32000000)
        g_game->low_memory = 1;
    Cpu_DetectSpeed();
    return 1;
}

/* 0x4014e0 */
uint32_t App::App_RunMessageLoop(void)
{
    struct App * app = this;
    MSG message;
    for (;;) {
        if (imp_PeekMessageA(&message, NULL, 0, 0, PM_NOREMOVE)) {
            if ((app->*app->vtable->pump_message)() == 0)
                break;
        } else {
            Game_UpdateFrame();
        }
    }
    imp_PostQuitMessage((int)message.wParam);
    return ((struct ObjUntyped *)((int32_t)(uintptr_t)app))->lib_CWinApp_Run();
}

typedef OPENFILENAMEA OPENFILENAME_NT4A;

/* 0x401530 */
uint32_t Map_SelectFile(void)
{

    struct {
        OPENFILENAME_NT4A ofn;
        char file_buf[0x100];
    } dlg;

    Display_EnterGdi();
    ((struct ObjUntyped *)(0))->DriveManager_ChdirDotThenPath();

    dlg.file_buf[0] = '\0';
    dlg.ofn.lStructSize = sizeof(dlg.ofn);
    dlg.ofn.hwndOwner = (HWND)((struct ObjUntyped *)((int32_t)(uintptr_t)g_mainFrame))->CMainFrame_GetWindowHandle();
    dlg.ofn.hInstance = NULL;
    dlg.ofn.lpstrFilter = g_mapFileFilter;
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
    dlg.ofn.lpstrDefExt = (LPCSTR)g_mapFileDefaultExtension;
    dlg.ofn.lCustData = 0;
    dlg.ofn.lpfnHook = NULL;
    dlg.ofn.lpTemplateName = NULL;

    if (imp_GetOpenFileNameA((OPENFILENAMEA *)&dlg.ofn)) {
        ((struct ObjUntyped *)(&g_game->map_filename))->CString_AssignSz(dlg.ofn.lpstrFile);
    } else {
        imp_CommDlgExtendedError();
    }

    return ((struct CMainFrame *)(g_mainFrame))->Display_LeaveGdi();
}

/* 0x401610 */
uint32_t Cpu_DetectSpeed(void)
{
    HMODULE cpu_library = imp_LoadLibraryA(g_cpuLibraryName);
    if (cpu_library == NULL)
        return (uint32_t)Dialog_ShowError(g_missingLibraryMessage, g_cpuLibraryName);

    FARPROC cpu_export = imp_GetProcAddress(cpu_library, g_cpuIdExport);
    g_queryCpuId = (uint32_t)(uintptr_t)cpu_export;
    uint32_t cpu_id = ((uint32_t (AM_STDCALL *)(void))(uintptr_t)g_queryCpuId)();

    cpu_export = imp_GetProcAddress(cpu_library, g_cpuSpeedExport);
    g_queryCpuSpeed = (uint32_t)(uintptr_t)cpu_export;
    int32_t cpu_speed = ((int32_t (*)(void))(uintptr_t)g_queryCpuSpeed)();

    if ((uint16_t)cpu_id < 5 || (cpu_speed < 0x82 && cpu_speed != 0))
        g_game->use_small_movie = 1;

    return (uint32_t)imp_FreeLibrary(cpu_library);
}

/* 0x4016f0 */
uint32_t ObjUntyped::Dialog_DestroyBaseWindow(void)
{
    void * dialog = (void *)this;
    return ((struct ObjUntyped *)(dialog))->lib_CDialog_Destruct();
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
