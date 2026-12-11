#ifndef AM_ORIG_H
#define AM_ORIG_H
#include "am.h"
#include "mfc.h"
#include "game_objects.h"
#include "army.h"

#if AM_HYBRID
#define Smack_OpenIfFileExists_UnwindHandler 0x49e13bu

typedef void (*am_fn_void)(void);
typedef int (*am_fn_int)(void);
typedef void (AM_FASTCALL *am_fn_ecx)(intptr_t ecx);
typedef void (AM_FASTCALL *am_fn_ecx_edx)(intptr_t ecx, intptr_t edx);
typedef void (ObjUntyped::*am_fn_this)(void);
typedef void (ObjUntyped::*am_fn_this_arg)(intptr_t arg);

#define CFileFind_Destruct   fn_46dd00
#define CPtrArray_Destruct   fn_48a0ad
#define CDialog_OnCancel     fn_48d6d3_this
#define CFrameWnd_Destruct   fn_498c2b

struct Display;
#define GameWnd                        CMainFrame
#define GameWnd_fn_4088e0              CMainFrame_fn_4088e0
#define GameWnd_GetWindowHandle        CMainFrame_GetWindowHandle
#define GameWnd_OnKeyUp                CMainFrame_OnKeyUp
#define GameWnd_OnLButtonDown          CMainFrame_OnLButtonDown
#define GameWnd_OnLButtonUp            CMainFrame_OnLButtonUp
#define GameWnd_OnRButtonUp            CMainFrame_OnRButtonUp
#define GameWnd_OnMouseMove            CMainFrame_OnMouseMove
#define GameWnd_OnTimer                CMainFrame_OnTimer

#define a_code_464280 ((void *)0x464280)
#define a_code_463aa0 ((void *)0x463aa0)
#define a_code_4634b0 ((void *)0x4634b0)
#endif

#define imp_ImageList_GetImageCount (*(int (WINAPI **)(void *))0x6ae8d0)
#define imp_ImageList_Create (*(void *(WINAPI **)(int, int, UINT, int, int))0x6ae8d8)
#define imp_ImageList_Add (*(int (WINAPI **)(void *, HBITMAP, HBITMAP))0x6ae8f4)

#define fn_45a640 Script_ParsePadsAndEvents

struct CArchive;
#define fn_4941fd lib_CArchive_ReadCount

#define fn_4941cf lib_CArchive_WriteCount

#define a_46da50 ((const DIDATAFORMAT *)0x46da50)
#define a_46d9c0 ((const DIDATAFORMAT *)0x46d9c0)

#define a_46c9a0 ((const DIDATAFORMAT *)0x46c9a0)

#define fn_423710_log ((void (*)(const char *fmt, ...))Nop_423710)

#define Bitmap_EncodeRowRuns_Offsets16_original \
    ((uint32_t (AM_FASTCALL *)(const uint8_t *, struct DibImage *, int32_t, int32_t, \
                               uint32_t, const uint8_t *))0x404880)

#define Bitmap_EncodeRowRuns_Offsets32_original \
    ((uint32_t (AM_FASTCALL *)(const uint8_t *, uint8_t **, int32_t, int32_t, \
                               int32_t, const uint8_t *))0x404730)

#endif
