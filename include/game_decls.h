#ifndef AM_GAME_DECLS_H
#define AM_GAME_DECLS_H
#include "am.h"
#include "mfc.h"
#include "game_objects.h"
#include "army.h"

#define Smack_OpenIfFileExists_UnwindHandler 0x49e13bu

typedef void (*am_fn_void)(void);
typedef int (*am_fn_int)(void);
typedef void (AM_FASTCALL *am_fn_ecx)(intptr_t ecx);
typedef void (AM_FASTCALL *am_fn_ecx_edx)(intptr_t ecx, intptr_t edx);
typedef void (ObjUntyped::*am_fn_this)(void);
typedef void (ObjUntyped::*am_fn_this_arg)(intptr_t arg);

#define CFileFind_Destruct   fn
#define CPtrArray_Destruct   fn_48a0ad
#define CFrameWnd_Destruct   fn_498c2b

struct DisplayMode;
#define GameWnd                        CMainFrame
#define GameWnd_GetWindowHandle        CMainFrame_GetWindowHandle
#define GameWnd_OnKeyUp                CMainFrame_OnKeyUp
#define GameWnd_OnLButtonDown          CMainFrame_OnLButtonDown
#define GameWnd_OnLButtonUp            CMainFrame_OnLButtonUp
#define GameWnd_OnRButtonUp            CMainFrame_OnRButtonUp

#define Screen_IgnoreControlAction_address ((void *)am_fn_0x464280)
#define Player_CancelNameEntry_address ((void *)am_fn_0x463aa0)
#define Screen_ReturnToSubstate_address ((void *)am_fn_0x4634b0)

#include <commctrl.h>
#define imp_ImageList_GetImageCount ((int (WINAPI *)(void *))ImageList_GetImageCount)
#define imp_ImageList_Create ((void *(WINAPI *)(int, int, UINT, int, int))ImageList_Create)
#define imp_ImageList_Add ((int (WINAPI *)(void *, HBITMAP, HBITMAP))ImageList_Add)

struct CArchive;
#define fn_4941fd lib_CArchive_ReadCount

#define fn_4941cf lib_CArchive_WriteCount

#define g_mouseDataFormat ((const DIDATAFORMAT *)(&c_dfDIMouse))
#define g_keyboardDataFormat ((const DIDATAFORMAT *)(&c_dfDIKeyboard))

#define g_joystickDataFormat ((const DIDATAFORMAT *)(&c_dfDIJoystick))

#define Indicator_Nop_log ((void (*)(const char *fmt, ...))Indicator_Nop)

#define Bitmap_EncodeRowRuns_Offsets16_original \
    ((uint32_t (AM_FASTCALL *)(const uint8_t *, struct ConvertedBitmap *, int32_t, int32_t, \
                               uint32_t, const uint8_t *))am_fn_0x404880)

#define Bitmap_EncodeRowRuns_Offsets32_original \
    ((uint32_t (AM_FASTCALL *)(const uint8_t *, uint8_t **, int32_t, int32_t, \
                               int32_t, const uint8_t *))am_fn_0x404730)

#endif
