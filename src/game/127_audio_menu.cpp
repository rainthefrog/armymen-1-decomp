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
AM_THISCALL uint32_t Audio_EnableCategory8Setting_464c80(void *self)
{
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
AM_THISCALL uint32_t Audio_DisableCategory8Setting(void *this)
{
    AM_TRACE(0x464cd0);

    struct Fn464cd0This *self = (struct Fn464cd0This *)this;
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
AM_THISCALL uint32_t Obj6a5050_SetPanelChildState_464d30(struct Obj6a5050 *self)
{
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
AM_THISCALL uint32_t AudioMenu_DisableCategory4(void *this)
{
    AM_TRACE(0x464d80);

    struct Fn464d80This *self = (struct Fn464d80This *)this;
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
AM_THISCALL uint32_t AudioMenu_DecreaseCategory1Setting(struct Obj6a5050 *self)
{
    AM_TRACE(0x464de0);

    struct Obj45cc50 *panel = g_lobby->children[2];
    struct Obj6a5050 *audio = (struct Obj6a5050 *)panel->children[1];
    uint32_t step = Audio_GetCategoryVolume(1);
    uint16_t *volume = (uint16_t *)(uintptr_t)(uint32_t)
        Obj6a5050_GetAddrOfField0x40_45e9f0((int32_t)(uintptr_t)audio);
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
    Obj_SetField3cOfChildrenAndField9c_45df70(panel);
    Obj6a5050_SetState(self, 0);
    self->needs_redraw = 1;
    return 1;
}

/* 0x464e60 */
AM_THISCALL uint32_t AudioMenu_IncreaseCategory1Setting(struct Obj6a5050 *this)
{
    AM_TRACE(0x464e60);

    struct Obj6a5944 *ctx = g_lobby;
    struct Obj45cc50 *ebx = ctx->children[2];
    struct Obj6a5050 *obj = (struct Obj6a5050 *)(ebx->children[1]);

    uint32_t esi = Audio_GetCategoryVolume(1);
    uint16_t *pos = (uint16_t *)(uintptr_t)Obj6a5050_GetAddrOfField0x40_45e9f0((int32_t)(uintptr_t)obj);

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
    Obj_SetField3cOfChildrenAndField9c_45df70((int32_t)(uintptr_t)ebx);
    Obj6a5050_SetState(this, 0);
    this->needs_redraw = 1;
    return 1;
}

/* 0x464ef0 */
AM_THISCALL uint32_t AudioMenu_DecreaseCategory8Setting(struct Obj6a5050 *self)
{
    AM_TRACE(0x464ef0);
    struct Obj45cc50 *panel = g_lobby->children[5];
    struct Obj6a5050 *audio = (struct Obj6a5050 *)panel->children[1];
    int16_t step = (int16_t)(uint16_t)Audio_GetCategoryVolume(8);

    int16_t *volume = (int16_t *)(uintptr_t)(uint32_t)Obj6a5050_GetAddrOfField0x40_45e9f0((int32_t)(uintptr_t)audio);
    if ((int32_t)step - 10 > 0) {
        *volume -= 10;
        step -= 10;
    } else {
        *volume -= step;
        step = 0;
    }
    Audio_SetCategoryVolume(8, (uint32_t)(int32_t)step);
    Obj6a5050_SetFieldsFromRecord_45e9d0((int32_t)(uintptr_t)audio, volume);
    Obj_SetField3cOfChildrenAndField9c_45df70(panel);
    Obj6a5050_SetState(self, 0);
    self->needs_redraw = 1;
    return 1;
}

/* 0x464f70 */
AM_THISCALL uint32_t AudioMenu_IncreaseCategory8Setting(struct Obj6a5050 *self)
{
    AM_TRACE(0x464f70);
    struct Obj45cc50 *panel = g_lobby->children[5];
    struct Obj6a5050 *audio = (struct Obj6a5050 *)panel->children[1];
    int16_t step = (int16_t)(uint16_t)Audio_GetCategoryVolume(8);
    int16_t *volume = (int16_t *)(uintptr_t)(uint32_t)Obj6a5050_GetAddrOfField0x40_45e9f0((int32_t)(uintptr_t)audio);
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
    Obj_SetField3cOfChildrenAndField9c_45df70(panel);
    Obj6a5050_SetState(self, 0);
    self->needs_redraw = 1;
    return 1;
}

/* 0x465000 */
AM_THISCALL uint32_t AudioMenu_DecreaseCategory4Setting(struct Obj6a5050 *this)
{
    AM_TRACE(0x465000);
    struct Obj45cc50 *panel = g_lobby->children[8];
    struct Obj6a5050 *audio = (struct Obj6a5050 *)panel->children[1];
    int16_t step = (int16_t)(uint16_t)Audio_GetCategoryVolume(4);

    int16_t *volume = (int16_t *)(uintptr_t)(uint32_t)Obj6a5050_GetAddrOfField0x40_45e9f0((int32_t)(uintptr_t)audio);
    if ((int32_t)step - 10 > 0) {
        *volume -= 10;
        step -= 10;
    } else {
        *volume -= step;
        step = 0;
    }
    Audio_SetCategoryVolume(4, (uint32_t)(int32_t)step);
    Obj6a5050_SetFieldsFromRecord_45e9d0((int32_t)(uintptr_t)audio, volume);
    Obj_SetField3cOfChildrenAndField9c_45df70(panel);
    Obj6a5050_SetState(this, 0);
    this->needs_redraw = 1;
    return 1;
}

/* 0x465080 */
AM_THISCALL uint32_t AudioMenu_IncreaseCategory4Setting(struct Obj6a5050 *this)
{
    AM_TRACE(0x465080);

    struct Obj45cc50 *group = g_lobby->children[8];
    struct Obj6a5050 *obj = (struct Obj6a5050 *)(group->children[1]);

    uint32_t esi = Audio_GetCategoryVolume(4);
    uint16_t *pos = (uint16_t *)Obj6a5050_GetAddrOfField0x40_45e9f0((int32_t)obj);

    if ((int32_t)(int16_t)esi + 10 <= 100) {
        *pos = (uint16_t)(*pos + 10);
        esi += 10;
    } else {
        *pos = (uint16_t)(*pos + (uint16_t)(0x64 - esi));
        esi = 0x64;
    }

    Audio_SetCategoryVolume(4, (uint32_t)(int32_t)(int16_t)esi);
    Obj6a5050_SetFieldsFromRecord_45e9d0((int32_t)obj, pos);
    Obj_SetField3cOfChildrenAndField9c_45df70((int32_t)group);

    Obj6a5050_SetState(this, 0);

    this->needs_redraw = 1;
    return 1;
}

/* 0x465110 */
AM_THISCALL uint32_t Table4e3ac8_ToggleEntryPlayback_465110(struct Obj6a5050 *this)
{
    AM_TRACE(0x465110);

    if (g_audioEntryId != 0xffffffffU) {
        if (g_audioEntryPlaying == 0) {
            Audio_StopEntryByKey_40f7f0((int32_t)g_audioEntryId);
            Table4e3ac8_RestartEntryPlayback((int32_t)g_audioEntryId);
            g_audioEntryPlaying = 1;
            if (g_audioStreamId != 0xffffffffU) {
                Timer_KillEntryTimerById_411530((int32_t)g_audioStreamId);
                g_audioStreamPlaying = 0;
            }
            if (g_voiceBufferId != 0xffffffffU) {
                Timer_KillEvent_469320((int32_t)g_voiceBufferId);
                g_voicePlaying = 0;
            }
        } else {
            Audio_StopEntryByKey_40f7f0((int32_t)g_audioEntryId);
            g_audioEntryPlaying = 0;
        }
        Obj6a5050_SetState(this, 0);
        this->needs_redraw = 1;
    }
    return 1;
}

/* 0x4651a0 */
AM_THISCALL uint32_t Audio_ToggleStreamPlayback_4651a0(int32_t arg_1)
{
    AM_TRACE(0x4651a0);
    struct Obj6a5050 *self = (struct Obj6a5050 *)(intptr_t)arg_1;

    if (g_audioStreamId != 0xffffffffU) {
        if (g_audioStreamPlaying == 0) {
            Timer_KillEntryTimerById_411530(g_audioStreamId);
            Audio_ResetStreamAndFillBuffer(g_audioStreamId);
            Audio_StartStreamingBuffer(g_audioStreamId);
            g_audioStreamPlaying = 1;
            if (g_audioEntryId != 0xffffffffU) {
                Audio_StopEntryByKey_40f7f0(g_audioEntryId);
                g_audioEntryPlaying = 0;
            }
            if (g_voiceBufferId != 0xffffffffU) {
                Timer_KillEvent_469320(g_voiceBufferId);
                g_voicePlaying = 0;
            }
        } else {
            Timer_KillEntryTimerById_411530(g_audioStreamId);
            g_audioStreamPlaying = 0;
        }
        Obj6a5050_SetState(self, 0);
        self->needs_redraw = 1;
    }
    return 1;
}

/* 0x465240 */
AM_THISCALL uint32_t EventTimer_ToggleRunning(int32_t arg_1)
{
    AM_TRACE(0x465240);
    struct Obj6a5050 *self = (struct Obj6a5050 *)(intptr_t)arg_1;

    if (g_voiceBufferId != 0xffffffffU) {
        if (g_voicePlaying == 0) {
            Timer_KillEvent_469320((int32_t)g_voiceBufferId);
            Voice_FillBufferFromStream((int32_t)g_voiceBufferId);
            Timer_StartEventTimeSetEvent((int32_t)g_voiceBufferId);
            g_voicePlaying = 1;
            if (g_audioEntryId != 0xffffffffU) {
                Audio_StopEntryByKey_40f7f0((int32_t)g_audioEntryId);
                g_audioEntryPlaying = 0;
            }
            if (g_audioStreamId != 0xffffffffU) {
                Timer_KillEntryTimerById_411530((int32_t)g_audioStreamId);
                g_audioStreamPlaying = 0;
            }
        } else {
            Timer_KillEvent_469320((int32_t)g_voiceBufferId);
            g_voicePlaying = 0;
        }
        Obj6a5050_SetState(self, 0);
        self->needs_redraw = 1;
    }

    return 1;
}
