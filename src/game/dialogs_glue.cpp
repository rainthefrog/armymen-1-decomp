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
uint32_t DialogGlue_ProviderDialog_FilterScreenSaver(void *self, int32_t a2, int32_t a3, uint32_t a4)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->ProviderDialog_FilterScreenSaver(a2, a3, a4);
}

/* 0x44f300 */
uint32_t DialogGlue_ProviderDialog_InitProviderList(void *self)
{
    return (uint32_t)((struct ProviderDialog *)((struct ProviderDialog *)self))->InitProviderList();
}

/* 0x44f580 */
uint32_t DialogGlue_ProviderDialog_OnCancelClicked(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->ProviderDialog_CancelConnection();
}

/* 0x44f480 */
uint32_t DialogGlue_ProviderDialog_OnBackClicked(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->ProviderDialog_CloseAfterListCleanup();
}

/* 0x44f4a0 */
uint32_t DialogGlue_ProviderDialog_OnNextClicked(void *self)
{
    return (uint32_t)((struct ProviderDialog *)((struct ProviderDialog *)self))->ApplyProviderSelection();
}

/* 0x44f5c0 */
uint32_t DialogGlue_ProviderDialog_OnProviderListSelChange(void *self)
{
    return (uint32_t)((struct ProviderDialog *)((struct ProviderDialog *)self))->UpdateSelectedIndex();
}

/* 0x44f5e0 */
uint32_t DialogGlue_ProviderDialog_RedrawMainWindowOnMove(void *self, uint32_t a2, uint32_t a3)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->ProviderDialog_RedrawMainWindowOnMove(a2, a3);
}

/* 0x44f610 */
uint32_t DialogGlue_BaseInitDialog_FilterScreenSaver(void *self, int32_t a2, int32_t a3, uint32_t a4)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->BaseInitDialog_FilterScreenSaver(a2, a3, a4);
}

/* 0x44f6c0 */
uint32_t DialogGlue_BaseInitDialog_Init(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->BaseInitDialog_Init();
}

/* 0x44f6d0 */
uint32_t DialogGlue_NetworkRoleDialog_FilterScreenSaver(void *self, int32_t a2, int32_t a3, uint32_t a4)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->NetworkRoleDialog_FilterScreenSaver(a2, a3, a4);
}

/* 0x44f770 */
uint32_t DialogGlue_NetworkRoleDialog_InitRoleChoice(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->NetworkRoleDialog_InitRoleChoice();
}

/* 0x44f930 */
uint32_t DialogGlue_NetworkRoleDialog_OnCancelClicked(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->NetworkRoleDialog_Cancel();
}

/* 0x44f950 */
uint32_t DialogGlue_NetworkRoleDialog_OnStartWarClicked(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->NetworkRoleDialog_SelectHost();
}

/* 0x44f990 */
uint32_t DialogGlue_NetworkRoleDialog_OnJoinFrayClicked(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->NetworkRoleDialog_SelectJoin();
}

/* 0x44f820 */
uint32_t DialogGlue_NetworkRoleDialog_OnNextClicked(void *self)
{
    return (uint32_t)((struct NetworkRoleDialog *)((struct NetworkRoleDialog *)self))->ApplyRoleChoice();
}

/* 0x44f810 */
uint32_t DialogGlue_NetworkRoleDialog_OnBackClicked(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->NetworkRoleDialog_Close();
}

/* 0x44fae0 */
uint32_t DialogGlue_NetworkRoleDialog_RedrawOnMove(void *self, uint32_t a2, uint32_t a3)
{
    return (uint32_t)((struct DialogWindow *)((struct DialogWindow *)self))->NetworkRoleDialog_RedrawOnMove(a2, a3);
}

/* 0x44fb10 */
uint32_t DialogGlue_HostDialog_FilterScreenSaver(void *self, int32_t a2, int32_t a3, uint32_t a4)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->HostDialog_FilterScreenSaver(a2, a3, a4);
}

/* 0x44fbb0 */
uint32_t DialogGlue_HostDialog_LoadNames(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->HostDialog_LoadNames();
}

/* 0x44fcb0 */
uint32_t DialogGlue_HostDialog_OnBackClicked(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->HostDialog_Close();
}

/* 0x44fcc0 */
uint32_t DialogGlue_HostDialog_OnNextClicked(void *self)
{
    return (uint32_t)((struct ObjUntyped *)(self))->HostDialog_CreateSession();
}

/* 0x44fe20 */
uint32_t DialogGlue_HostDialog_OnCancelClicked(void *self)
{
    return (uint32_t)((struct ObjUntyped *)(self))->HostDialog_Cancel();
}

/* 0x44fe60 */
uint32_t DialogGlue_HostDialog_OnSargeNameChange(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->HostDialog_ReadPlayerName();
}

/* 0x44fe80 */
uint32_t DialogGlue_HostDialog_OnBattleNameChange(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->HostDialog_ReadSessionName();
}

/* 0x44fea0 */
uint32_t DialogGlue_HostDialog_RedrawOnMove(void *self, uint32_t a2, uint32_t a3)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->HostDialog_RedrawOnMove(a2, a3);
}

/* 0x44fed0 */
uint32_t DialogGlue_JoinDialog_FilterScreenSaver(void *self, int32_t a2, int32_t a3, uint32_t a4)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->JoinDialog_FilterScreenSaver(a2, a3, a4);
}

/* 0x44ff70 */
uint32_t DialogGlue_JoinDialog_InitSessionTree(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->JoinDialog_InitSessionTree();
}

/* 0x4505d0 */
uint32_t DialogGlue_JoinDialog_OnCancelClicked(void *self)
{
    return (uint32_t)((struct JoinDialog *)((struct JoinDialog *)self))->Cancel();
}

/* 0x4503b0 */
uint32_t DialogGlue_JoinDialog_OnBackClicked(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->JoinDialog_ResetConnectionAndClose();
}

/* 0x450410 */
uint32_t DialogGlue_JoinDialog_OnNextClicked(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->JoinDialog_JoinSession();
}

/* 0x450220 */
uint32_t DialogGlue_JoinDialog_OnSargeNameUpdate(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->JoinDialog_UpdateNameAndSelection();
}

/* 0x4501b0 */
uint32_t DialogGlue_JoinDialog_OnSessionTreeSelChanging(void *self, void * a2, void * a3)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->JoinDialog_HandleTreeNotification(a2, a3);
}

/* 0x450260 */
uint32_t DialogGlue_JoinDialog_RefreshSessionTree(void *self, int32_t a2)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->JoinDialog_RefreshSessionTree(a2);
}

/* 0x4506e0 */
uint32_t DialogGlue_AudioPreviewDialog_InitSoundList(void *self)
{
    return (uint32_t)((struct AudioPreviewDialog *)((struct AudioPreviewDialog *)self))->InitSoundList();
}

/* 0x450880 */
uint32_t DialogGlue_AudioPreviewDialog_OnSfxSoundsClicked(void *self)
{
    return (uint32_t)((struct AudioListDialog *)((struct AudioListDialog *)self))->AudioPreviewDialog_ShowSfx();
}

/* 0x450900 */
uint32_t DialogGlue_AudioPreviewDialog_OnMusicClicked(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->AudioPreviewDialog_ShowMusic();
}

/* 0x450a00 */
uint32_t DialogGlue_AudioPreviewDialog_OnPlayClicked(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->AudioPreviewDialog_PlaySelectedSound();
}

/* 0x450aa0 */
uint32_t DialogGlue_AudioPreviewDialog_OnStopClicked(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->AudioPreviewDialog_StopSelectedSound();
}

/* 0x450be0 */
uint32_t DialogGlue_AudioPreviewDialog_OnSoundListSelChange(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->AudioPreviewDialog_UpdateSelectedIndex();
}

/* 0x450b00 */
uint32_t DialogGlue_AudioPreviewDialog_OnExitClicked(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->AudioPreviewDialog_RestoreAudioAndAccept();
}

/* 0x450980 */
uint32_t DialogGlue_AudioPreviewDialog_OnVoiceClicked(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->AudioPreviewDialog_ShowVoice();
}
