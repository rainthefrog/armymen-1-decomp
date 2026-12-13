#include <windows.h>
#include <math.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"
#include "dialog_glue_dlg.h"

/* 0x44f250 */
uint32_t DialogGlue_44f250(void *self, int32_t a2, int32_t a3, uint32_t a4)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->ProviderDialog_FilterScreenSaver(a2, a3, a4);
}

/* 0x44f300 */
uint32_t DialogGlue_44f300(void *self)
{
    return (uint32_t)((struct ConnectionDlg *)((struct ConnectionDlg *)self))->ProviderDialog_InitProviderList();
}

/* 0x44f580 */
uint32_t DialogGlue_44f580(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->ProviderDialog_CancelConnection();
}

/* 0x44f480 */
uint32_t DialogGlue_44f480(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->ProviderDialog_CloseAfterListCleanup();
}

/* 0x44f4a0 */
uint32_t DialogGlue_44f4a0(void *self)
{
    return (uint32_t)((struct ConnectionDlg *)((struct ConnectionDlg *)self))->ProviderDialog_ApplyProviderSelection();
}

/* 0x44f5c0 */
uint32_t DialogGlue_44f5c0(void *self)
{
    return (uint32_t)((struct ConnectionDlg *)((struct ConnectionDlg *)self))->ProviderDialog_UpdateSelectedIndex();
}

/* 0x44f5e0 */
uint32_t DialogGlue_44f5e0(void *self, uint32_t a2, uint32_t a3)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->ProviderDialog_RedrawMainWindowOnMove(a2, a3);
}

/* 0x44f610 */
uint32_t DialogGlue_44f610(void *self, int32_t a2, int32_t a3, uint32_t a4)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->BaseInitDialog_FilterScreenSaver(a2, a3, a4);
}

/* 0x44f6c0 */
uint32_t DialogGlue_44f6c0(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->BaseInitDialog_Init();
}

/* 0x44f6d0 */
uint32_t DialogGlue_44f6d0(void *self, int32_t a2, int32_t a3, uint32_t a4)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->NetworkRoleDialog_FilterScreenSaver(a2, a3, a4);
}

/* 0x44f770 */
uint32_t DialogGlue_44f770(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->NetworkRoleDialog_InitRoleChoice();
}

/* 0x44f930 */
uint32_t DialogGlue_44f930(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->NetworkRoleDialog_Cancel();
}

/* 0x44f950 */
uint32_t DialogGlue_44f950(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->NetworkRoleDialog_SelectHost();
}

/* 0x44f990 */
uint32_t DialogGlue_44f990(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->NetworkRoleDialog_SelectJoin();
}

/* 0x44f820 */
uint32_t DialogGlue_44f820(void *self)
{
    return (uint32_t)((struct NetworkRoleDialog *)((struct NetworkRoleDialog *)self))->NetworkRoleDialog_ApplyRoleChoice();
}

/* 0x44f810 */
uint32_t DialogGlue_44f810(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->NetworkRoleDialog_Close();
}

/* 0x44fae0 */
uint32_t DialogGlue_44fae0(void *self, uint32_t a2, uint32_t a3)
{
    return (uint32_t)((struct DialogWindow *)((struct DialogWindow *)self))->NetworkRoleDialog_RedrawOnMove(a2, a3);
}

/* 0x44fb10 */
uint32_t DialogGlue_44fb10(void *self, int32_t a2, int32_t a3, uint32_t a4)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->HostDialog_FilterScreenSaver(a2, a3, a4);
}

/* 0x44fbb0 */
uint32_t DialogGlue_44fbb0(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->HostDialog_LoadNames();
}

/* 0x44fcb0 */
uint32_t DialogGlue_44fcb0(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->HostDialog_Close();
}

/* 0x44fcc0 */
uint32_t DialogGlue_44fcc0(void *self)
{
    return (uint32_t)((struct ObjUntyped *)(self))->HostDialog_CreateSession();
}

/* 0x44fe20 */
uint32_t DialogGlue_44fe20(void *self)
{
    return (uint32_t)((struct ObjUntyped *)(self))->HostDialog_Cancel();
}

/* 0x44fe60 */
uint32_t DialogGlue_44fe60(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->HostDialog_ReadPlayerName();
}

/* 0x44fe80 */
uint32_t DialogGlue_44fe80(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->HostDialog_ReadSessionName();
}

/* 0x44fea0 */
uint32_t DialogGlue_44fea0(void *self, uint32_t a2, uint32_t a3)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->HostDialog_RedrawOnMove(a2, a3);
}

/* 0x44fed0 */
uint32_t DialogGlue_44fed0(void *self, int32_t a2, int32_t a3, uint32_t a4)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->JoinDialog_FilterScreenSaver(a2, a3, a4);
}

/* 0x44ff70 */
uint32_t DialogGlue_44ff70(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->JoinDialog_InitSessionTree();
}

/* 0x4505d0 */
uint32_t DialogGlue_4505d0(void *self)
{
    return (uint32_t)((struct JoinDialog *)((struct JoinDialog *)self))->JoinDialog_Cancel();
}

/* 0x4503b0 */
uint32_t DialogGlue_4503b0(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->JoinDialog_ResetConnectionAndClose();
}

/* 0x450410 */
uint32_t DialogGlue_450410(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->JoinDialog_JoinSession();
}

/* 0x450220 */
uint32_t DialogGlue_450220(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->JoinDialog_UpdateNameAndSelection();
}

/* 0x4501b0 */
uint32_t DialogGlue_4501b0(void *self, void * a2, void * a3)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->JoinDialog_HandleTreeNotification(a2, a3);
}

/* 0x450260 */
uint32_t DialogGlue_450260(void *self, int32_t a2)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->JoinDialog_RefreshSessionTree(a2);
}

/* 0x4506e0 */
uint32_t DialogGlue_4506e0(void *self)
{
    return (uint32_t)((struct ListBoxDialog *)((struct ListBoxDialog *)self))->AudioPreviewDialog_InitSoundList();
}

/* 0x450880 */
uint32_t DialogGlue_450880(void *self)
{
    return (uint32_t)((struct AudioListDialog *)((struct AudioListDialog *)self))->AudioPreviewDialog_ShowSfx();
}

/* 0x450900 */
uint32_t DialogGlue_450900(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->AudioPreviewDialog_ShowMusic();
}

/* 0x450a00 */
uint32_t DialogGlue_450a00(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->AudioPreviewDialog_PlaySelectedSound();
}

/* 0x450aa0 */
uint32_t DialogGlue_450aa0(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->AudioPreviewDialog_StopSelectedSound();
}

/* 0x450be0 */
uint32_t DialogGlue_450be0(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->AudioPreviewDialog_UpdateSelectedIndex();
}

/* 0x450b00 */
uint32_t DialogGlue_450b00(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->AudioPreviewDialog_RestoreAudioAndAccept();
}

/* 0x450980 */
uint32_t DialogGlue_450980(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->AudioPreviewDialog_ShowVoice();
}
