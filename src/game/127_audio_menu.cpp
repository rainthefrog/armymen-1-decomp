#include <windows.h>
#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"

#include "hybrid/127_audio_menu.h"

/* 0x464c80 */
uint32_t ObjUntyped::Audio_EnableCategory8Setting_464c80(void)
{
    void * self = (void *)this;
    AM_TRACE(0x464c80);

    struct Obj6a5050 *caller = (struct Obj6a5050 *)self;
    struct Obj45cc50 *group;
    struct Obj6a5050 *object;
    uint32_t flags;

    g_game->music_enabled = 1;
    Table4d8108_RestoreFlag8EntriesVolume();

    group = g_lobby->children[4];
    object = (struct Obj6a5050 *)group->children[1];
    group->needs_redraw = 1;
    Obj6a5050_SetState(object, 0);
    object->needs_redraw = 1;

    flags = *(volatile uint32_t *)&caller->flags | 0x800;
    caller->needs_redraw = 1;
    caller->flags = flags;

    return 1;
}

struct Fn464cd0This {
    uint32_t flags;
    uint8_t unknown_0x004[0x38];
    uint32_t needs_redraw;
};

/* 0x464cd0 */
uint32_t ObjUntyped::Audio_DisableCategory8Setting(void)
{
    void * self_ = (void *)this;
    AM_TRACE(0x464cd0);

    struct Fn464cd0This *self = (struct Fn464cd0This *)self_;
    struct Obj45cc50 *group;
    struct Obj6a5050 *object;

    g_game->music_enabled = 0;
    Table4d8108_MuteFlag8Entries();

    group = g_lobby->children[4];
    object = (struct Obj6a5050 *)group->children[0];
    group->needs_redraw = 1;
    Obj6a5050_SetState(object, 0);
    object->needs_redraw = 1;

    self->flags |= 0x800;
    self->needs_redraw = 1;

    return 1;
}

/* 0x464d30 */
uint32_t Obj6a5050::Obj6a5050_SetPanelChildState_464d30(void)
{
    struct Obj6a5050 * self = this;
    AM_TRACE(0x464d30);

    g_game->voice_enabled = 1;
    Audio_ReapplyVolumeToFlaggedEntries();

    struct Obj45cc50 *panel = g_lobby->children[7];
    struct Obj6a5050 *child = (struct Obj6a5050 *)panel->children[1];
    panel->needs_redraw = 1;

    Obj6a5050_SetState(child, 0);
    child->needs_redraw = 1;

    self->flags |= 0x800u;
    self->needs_redraw = 1;

    return 1;
}

struct Fn464d80This {
    uint32_t flags;
    uint8_t unknown_0x004[0x38];
    uint32_t needs_redraw;
};

/* 0x464d80 */
uint32_t ObjUntyped::AudioMenu_DisableCategory4(void)
{
    void * self_ = (void *)this;
    AM_TRACE(0x464d80);

    struct Fn464d80This *self = (struct Fn464d80This *)self_;
    struct Obj45cc50 *group;
    struct Obj6a5050 *object;

    g_game->voice_enabled = 0;
    Table4d8108_MuteFlag4Entries();

    group = g_lobby->children[7];
    object = (struct Obj6a5050 *)group->children[0];
    group->needs_redraw = 1;
    Obj6a5050_SetState(object, 0);
    object->needs_redraw = 1;

    self->flags |= 0x800;
    self->needs_redraw = 1;

    return 1;
}

/* 0x464de0 */
uint32_t Obj6a5050::AudioMenu_DecreaseCategory1Setting(void)
{
    struct Obj6a5050 * self = this;
    AM_TRACE(0x464de0);

    struct Obj45cc50 *panel = g_lobby->children[2];
    struct Obj6a5050 *audio = (struct Obj6a5050 *)panel->children[1];
    uint32_t step = ((struct ObjUntyped *)(1))->Audio_GetCategoryVolume();
    uint16_t *volume = (uint16_t *)(uintptr_t)(uint32_t)
        ((struct ObjUntyped *)((int32_t)(uintptr_t)audio))->Obj6a5050_GetAddrOfField0x40_45e9f0();
    int32_t signed_step = (int16_t)step;

    if (signed_step - 10 > 0) {
        *volume = (uint16_t)(*volume - 10u);
        step -= 10;
    } else {
        *volume = (uint16_t)(*volume - (uint16_t)step);
        step = 0;
    }

    Audio_SetCategoryVolume(1, (uint32_t)(int32_t)(int16_t)step);
    Obj6a5050_SetFieldsFromRecord_45e9d0((int32_t)(uintptr_t)audio, volume);
    ((struct Obj45cc50 *)(panel))->Obj_SetField3cOfChildrenAndField9c_45df70();
    Obj6a5050_SetState(self, 0);
    self->needs_redraw = 1;
    return 1;
}

/* 0x464e60 */
uint32_t Obj6a5050::AudioMenu_IncreaseCategory1Setting(void)
{
    struct Obj6a5050 * self_ = this;
    AM_TRACE(0x464e60);

    struct Obj6a5944 *ctx = g_lobby;
    struct Obj45cc50 *ebx = ctx->children[2];
    struct Obj6a5050 *obj = (struct Obj6a5050 *)(ebx->children[1]);

    uint32_t esi = ((struct ObjUntyped *)(1))->Audio_GetCategoryVolume();
    uint16_t *pos = (uint16_t *)(uintptr_t)((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Obj6a5050_GetAddrOfField0x40_45e9f0();

    int32_t ecx = (int32_t)(int16_t)esi + 10;
    if (ecx <= 100) {
        *pos = (uint16_t)(*pos + 10u);
        esi += 10u;
    } else {
        *pos = (uint16_t)(*pos + (uint16_t)(100u - esi));
        esi = 100u;
    }

    Audio_SetCategoryVolume(1, (uint32_t)(int32_t)(int16_t)esi);
    Obj6a5050_SetFieldsFromRecord_45e9d0((int32_t)(uintptr_t)obj, pos);
    ((struct Obj45cc50 *)((int32_t)(uintptr_t)ebx))->Obj_SetField3cOfChildrenAndField9c_45df70();
    Obj6a5050_SetState(self_, 0);
    self_->needs_redraw = 1;
    return 1;
}

/* 0x464ef0 */
uint32_t Obj6a5050::AudioMenu_DecreaseCategory8Setting(void)
{
    struct Obj6a5050 * self = this;
    AM_TRACE(0x464ef0);
    struct Obj45cc50 *panel = g_lobby->children[5];
    struct Obj6a5050 *audio = (struct Obj6a5050 *)panel->children[1];
    int16_t step = (int16_t)(uint16_t)((struct ObjUntyped *)(8))->Audio_GetCategoryVolume();

    int16_t *volume = (int16_t *)(uintptr_t)(uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)audio))->Obj6a5050_GetAddrOfField0x40_45e9f0();
    if ((int32_t)step - 10 > 0) {
        *volume -= 10;
        step -= 10;
    } else {
        *volume -= step;
        step = 0;
    }
    Audio_SetCategoryVolume(8, (uint32_t)(int32_t)step);
    Obj6a5050_SetFieldsFromRecord_45e9d0((int32_t)(uintptr_t)audio, volume);
    ((struct Obj45cc50 *)(panel))->Obj_SetField3cOfChildrenAndField9c_45df70();
    Obj6a5050_SetState(self, 0);
    self->needs_redraw = 1;
    return 1;
}

/* 0x464f70 */
uint32_t Obj6a5050::AudioMenu_IncreaseCategory8Setting(void)
{
    struct Obj6a5050 * self = this;
    AM_TRACE(0x464f70);
    struct Obj45cc50 *panel = g_lobby->children[5];
    struct Obj6a5050 *audio = (struct Obj6a5050 *)panel->children[1];
    int16_t step = (int16_t)(uint16_t)((struct ObjUntyped *)(8))->Audio_GetCategoryVolume();
    int16_t *volume = (int16_t *)(uintptr_t)(uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)audio))->Obj6a5050_GetAddrOfField0x40_45e9f0();
    int32_t next = (int32_t)step + 10;

    if (next <= 100) {
        *volume += 10;
        step += 10;
    } else {
        *volume += (int16_t)(100 - step);
        step = 100;
    }
    Audio_SetCategoryVolume(8, (uint32_t)(int32_t)step);
    Obj6a5050_SetFieldsFromRecord_45e9d0((int32_t)(uintptr_t)audio, volume);
    ((struct Obj45cc50 *)(panel))->Obj_SetField3cOfChildrenAndField9c_45df70();
    Obj6a5050_SetState(self, 0);
    self->needs_redraw = 1;
    return 1;
}

/* 0x465000 */
uint32_t Obj6a5050::AudioMenu_DecreaseCategory4Setting(void)
{
    struct Obj6a5050 * self_ = this;
    AM_TRACE(0x465000);
    struct Obj45cc50 *panel = g_lobby->children[8];
    struct Obj6a5050 *audio = (struct Obj6a5050 *)panel->children[1];
    int16_t step = (int16_t)(uint16_t)((struct ObjUntyped *)(4))->Audio_GetCategoryVolume();

    int16_t *volume = (int16_t *)(uintptr_t)(uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)audio))->Obj6a5050_GetAddrOfField0x40_45e9f0();
    if ((int32_t)step - 10 > 0) {
        *volume -= 10;
        step -= 10;
    } else {
        *volume -= step;
        step = 0;
    }
    Audio_SetCategoryVolume(4, (uint32_t)(int32_t)step);
    Obj6a5050_SetFieldsFromRecord_45e9d0((int32_t)(uintptr_t)audio, volume);
    ((struct Obj45cc50 *)(panel))->Obj_SetField3cOfChildrenAndField9c_45df70();
    Obj6a5050_SetState(self_, 0);
    self_->needs_redraw = 1;
    return 1;
}

/* 0x465080 */
uint32_t Obj6a5050::AudioMenu_IncreaseCategory4Setting(void)
{
    struct Obj6a5050 * self_ = this;
    AM_TRACE(0x465080);

    struct Obj45cc50 *group = g_lobby->children[8];
    struct Obj6a5050 *obj = (struct Obj6a5050 *)(group->children[1]);

    uint32_t esi = ((struct ObjUntyped *)(4))->Audio_GetCategoryVolume();
    uint16_t *pos = (uint16_t *)((struct ObjUntyped *)((int32_t)obj))->Obj6a5050_GetAddrOfField0x40_45e9f0();

    if ((int32_t)(int16_t)esi + 10 <= 100) {
        *pos = (uint16_t)(*pos + 10);
        esi += 10;
    } else {
        *pos = (uint16_t)(*pos + (uint16_t)(0x64 - esi));
        esi = 0x64;
    }

    Audio_SetCategoryVolume(4, (uint32_t)(int32_t)(int16_t)esi);
    Obj6a5050_SetFieldsFromRecord_45e9d0((int32_t)obj, pos);
    ((struct Obj45cc50 *)((int32_t)group))->Obj_SetField3cOfChildrenAndField9c_45df70();

    Obj6a5050_SetState(self_, 0);

    self_->needs_redraw = 1;
    return 1;
}

/* 0x465110 */
uint32_t Obj6a5050::Table4e3ac8_ToggleEntryPlayback_465110(void)
{
    struct Obj6a5050 * self_ = this;
    AM_TRACE(0x465110);

    if (g_audioEntryId != 0xffffffffU) {
        if (g_audioEntryPlaying == 0) {
            ((struct ObjUntyped *)((int32_t)g_audioEntryId))->Audio_StopEntryByKey_40f7f0();
            ((struct ObjUntyped *)((int32_t)g_audioEntryId))->Table4e3ac8_RestartEntryPlayback();
            g_audioEntryPlaying = 1;
            if (g_audioStreamId != 0xffffffffU) {
                ((struct ObjUntyped *)((int32_t)g_audioStreamId))->Timer_KillEntryTimerById_411530();
                g_audioStreamPlaying = 0;
            }
            if (g_voiceBufferId != 0xffffffffU) {
                ((struct ObjUntyped *)((int32_t)g_voiceBufferId))->Timer_KillEvent_469320();
                g_voicePlaying = 0;
            }
        } else {
            ((struct ObjUntyped *)((int32_t)g_audioEntryId))->Audio_StopEntryByKey_40f7f0();
            g_audioEntryPlaying = 0;
        }
        Obj6a5050_SetState(self_, 0);
        self_->needs_redraw = 1;
    }
    return 1;
}

/* 0x4651a0 */
uint32_t ObjUntyped::Audio_ToggleStreamPlayback_4651a0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4651a0);
    struct Obj6a5050 *self = (struct Obj6a5050 *)(intptr_t)arg_1;

    if (g_audioStreamId != 0xffffffffU) {
        if (g_audioStreamPlaying == 0) {
            ((struct ObjUntyped *)(g_audioStreamId))->Timer_KillEntryTimerById_411530();
            ((struct ObjUntyped *)(g_audioStreamId))->Audio_ResetStreamAndFillBuffer();
            ((struct ObjUntyped *)(g_audioStreamId))->Audio_StartStreamingBuffer();
            g_audioStreamPlaying = 1;
            if (g_audioEntryId != 0xffffffffU) {
                ((struct ObjUntyped *)(g_audioEntryId))->Audio_StopEntryByKey_40f7f0();
                g_audioEntryPlaying = 0;
            }
            if (g_voiceBufferId != 0xffffffffU) {
                ((struct ObjUntyped *)(g_voiceBufferId))->Timer_KillEvent_469320();
                g_voicePlaying = 0;
            }
        } else {
            ((struct ObjUntyped *)(g_audioStreamId))->Timer_KillEntryTimerById_411530();
            g_audioStreamPlaying = 0;
        }
        Obj6a5050_SetState(self, 0);
        self->needs_redraw = 1;
    }
    return 1;
}

/* 0x465240 */
uint32_t ObjUntyped::EventTimer_ToggleRunning(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x465240);
    struct Obj6a5050 *self = (struct Obj6a5050 *)(intptr_t)arg_1;

    if (g_voiceBufferId != 0xffffffffU) {
        if (g_voicePlaying == 0) {
            ((struct ObjUntyped *)((int32_t)g_voiceBufferId))->Timer_KillEvent_469320();
            ((struct ObjUntyped *)((int32_t)g_voiceBufferId))->Voice_FillBufferFromStream();
            ((struct ObjUntyped *)((int32_t)g_voiceBufferId))->Timer_StartEventTimeSetEvent();
            g_voicePlaying = 1;
            if (g_audioEntryId != 0xffffffffU) {
                ((struct ObjUntyped *)((int32_t)g_audioEntryId))->Audio_StopEntryByKey_40f7f0();
                g_audioEntryPlaying = 0;
            }
            if (g_audioStreamId != 0xffffffffU) {
                ((struct ObjUntyped *)((int32_t)g_audioStreamId))->Timer_KillEntryTimerById_411530();
                g_audioStreamPlaying = 0;
            }
        } else {
            ((struct ObjUntyped *)((int32_t)g_voiceBufferId))->Timer_KillEvent_469320();
            g_voicePlaying = 0;
        }
        Obj6a5050_SetState(self, 0);
        self->needs_redraw = 1;
    }

    return 1;
}
