#include <windows.h>
#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "globals_auto.h"
#include "imports_auto.h"

/* 0x464bd0 */
uint32_t ObjUntyped::Obj_SetG2cAndRestoreFlag1EntriesVolume(void)
{
    void * control = (void *)this;
    struct Widget *group;
    struct Control *object;
    struct Control *self = (struct Control *)control;

    g_game->sfx_enabled = 1;
    Audio_UnmuteSfx();
    group = g_screen->groups[1];
    object = (struct Control *)group->children[1];
    group->needs_redraw = 1;
    Control_SetState(object, 0);
    object->needs_redraw = 1;
    self->flags |= 0x800;
    self->needs_redraw = 1;
    return 1;
}

/* 0x464c20 */
uint32_t Control::Audio_DisableSfx(void)
{
    struct Control * control = this;
    g_game->sfx_enabled = 0;
    Audio_MuteSfx();

    struct Widget *group = g_screen->groups[1];
    struct Control *obj = (struct Control *)group->children[0];
    group->needs_redraw = 1;
    Control_SetState(obj, 0);
    obj->needs_redraw = 1;

    control->flags |= 0x800;
    control->needs_redraw = 1;
    return 1;
}

/* 0x464c80 */
uint32_t ObjUntyped::AudioMenu_MusicOn(void)
{
    void * self = (void *)this;

    struct Control *caller = (struct Control *)self;
    struct Widget *group;
    struct Control *object;
    uint32_t flags;

    g_game->music_enabled = 1;
    Audio_UnmuteMusic();

    group = g_screen->groups[4];
    object = (struct Control *)group->children[1];
    group->needs_redraw = 1;
    Control_SetState(object, 0);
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
uint32_t ObjUntyped::AudioMenu_MusicOff(void)
{
    void * self_ = (void *)this;

    struct Fn464cd0This *self = (struct Fn464cd0This *)self_;
    struct Widget *group;
    struct Control *object;

    g_game->music_enabled = 0;
    Audio_MuteMusic();

    group = g_screen->groups[4];
    object = (struct Control *)group->children[0];
    group->needs_redraw = 1;
    Control_SetState(object, 0);
    object->needs_redraw = 1;

    self->flags |= 0x800;
    self->needs_redraw = 1;

    return 1;
}

/* 0x464d30 */
uint32_t Control::AudioMenu_VoiceOn(void)
{
    struct Control * self = this;

    g_game->voice_enabled = 1;
    Audio_UnmuteVoice();

    struct Widget *panel = g_screen->groups[7];
    struct Control *child = (struct Control *)panel->children[1];
    panel->needs_redraw = 1;

    Control_SetState(child, 0);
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
uint32_t ObjUntyped::AudioMenu_VoiceOff(void)
{
    void * self_ = (void *)this;

    struct Fn464d80This *self = (struct Fn464d80This *)self_;
    struct Widget *group;
    struct Control *object;

    g_game->voice_enabled = 0;
    Audio_MuteVoice();

    group = g_screen->groups[7];
    object = (struct Control *)group->children[0];
    group->needs_redraw = 1;
    Control_SetState(object, 0);
    object->needs_redraw = 1;

    self->flags |= 0x800;
    self->needs_redraw = 1;

    return 1;
}

/* 0x464de0 */
uint32_t Control::AudioMenu_SfxVolumeDown(void)
{
    struct Control * self = this;

    struct Widget *panel = g_screen->groups[2];
    struct Control *audio = (struct Control *)panel->children[1];
    uint32_t step = ((struct ObjUntyped *)(AUDIO_CATEGORY_SFX))->Audio_GetCategoryVolume();
    uint16_t *volume = (uint16_t *)(uintptr_t)(uint32_t)
        ((struct ObjUntyped *)((int32_t)(uintptr_t)audio))->Control_GetOffset();
    int32_t signed_step = (int16_t)step;

    if (signed_step - 10 > 0) {
        *volume = (uint16_t)(*volume - 10u);
        step -= 10;
    } else {
        *volume = (uint16_t)(*volume - (uint16_t)step);
        step = 0;
    }

    Audio_SetCategoryVolume(AUDIO_CATEGORY_SFX, (uint32_t)(int32_t)(int16_t)step);
    Control_SetOffset((int32_t)(uintptr_t)audio, volume);
    ((struct Widget *)(panel))->RequestRedraw();
    Control_SetState(self, 0);
    self->needs_redraw = 1;
    return 1;
}

/* 0x464e60 */
uint32_t Control::AudioMenu_SfxVolumeUp(void)
{
    struct Control * self_ = this;

    struct Screen *ctx = g_screen;
    struct Widget *ebx = ctx->groups[2];
    struct Control *obj = (struct Control *)(ebx->children[1]);

    uint32_t esi = ((struct ObjUntyped *)(AUDIO_CATEGORY_SFX))->Audio_GetCategoryVolume();
    uint16_t *pos = (uint16_t *)(uintptr_t)((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Control_GetOffset();

    int32_t ecx = (int32_t)(int16_t)esi + 10;
    if (ecx <= 100) {
        *pos = (uint16_t)(*pos + 10u);
        esi += 10u;
    } else {
        *pos = (uint16_t)(*pos + (uint16_t)(100u - esi));
        esi = 100u;
    }

    Audio_SetCategoryVolume(AUDIO_CATEGORY_SFX, (uint32_t)(int32_t)(int16_t)esi);
    Control_SetOffset((int32_t)(uintptr_t)obj, pos);
    ((struct Widget *)((int32_t)(uintptr_t)ebx))->RequestRedraw();
    Control_SetState(self_, 0);
    self_->needs_redraw = 1;
    return 1;
}

/* 0x464ef0 */
uint32_t Control::AudioMenu_MusicVolumeDown(void)
{
    struct Control * self = this;
    struct Widget *panel = g_screen->groups[5];
    struct Control *audio = (struct Control *)panel->children[1];
    int16_t step = (int16_t)(uint16_t)((struct ObjUntyped *)(AUDIO_CATEGORY_MUSIC))->Audio_GetCategoryVolume();

    int16_t *volume = (int16_t *)(uintptr_t)(uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)audio))->Control_GetOffset();
    if ((int32_t)step - 10 > 0) {
        *volume -= 10;
        step -= 10;
    } else {
        *volume -= step;
        step = 0;
    }
    Audio_SetCategoryVolume(AUDIO_CATEGORY_MUSIC, (uint32_t)(int32_t)step);
    Control_SetOffset((int32_t)(uintptr_t)audio, volume);
    ((struct Widget *)(panel))->RequestRedraw();
    Control_SetState(self, 0);
    self->needs_redraw = 1;
    return 1;
}

/* 0x464f70 */
uint32_t Control::AudioMenu_MusicVolumeUp(void)
{
    struct Control * self = this;
    struct Widget *panel = g_screen->groups[5];
    struct Control *audio = (struct Control *)panel->children[1];
    int16_t step = (int16_t)(uint16_t)((struct ObjUntyped *)(AUDIO_CATEGORY_MUSIC))->Audio_GetCategoryVolume();
    int16_t *volume = (int16_t *)(uintptr_t)(uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)audio))->Control_GetOffset();
    int32_t next = (int32_t)step + 10;

    if (next <= 100) {
        *volume += 10;
        step += 10;
    } else {
        *volume += (int16_t)(100 - step);
        step = 100;
    }
    Audio_SetCategoryVolume(AUDIO_CATEGORY_MUSIC, (uint32_t)(int32_t)step);
    Control_SetOffset((int32_t)(uintptr_t)audio, volume);
    ((struct Widget *)(panel))->RequestRedraw();
    Control_SetState(self, 0);
    self->needs_redraw = 1;
    return 1;
}

/* 0x465000 */
uint32_t Control::AudioMenu_VoiceVolumeDown(void)
{
    struct Control * self_ = this;
    struct Widget *panel = g_screen->groups[8];
    struct Control *audio = (struct Control *)panel->children[1];
    int16_t step = (int16_t)(uint16_t)((struct ObjUntyped *)(AUDIO_CATEGORY_VOICE))->Audio_GetCategoryVolume();

    int16_t *volume = (int16_t *)(uintptr_t)(uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)audio))->Control_GetOffset();
    if ((int32_t)step - 10 > 0) {
        *volume -= 10;
        step -= 10;
    } else {
        *volume -= step;
        step = 0;
    }
    Audio_SetCategoryVolume(AUDIO_CATEGORY_VOICE, (uint32_t)(int32_t)step);
    Control_SetOffset((int32_t)(uintptr_t)audio, volume);
    ((struct Widget *)(panel))->RequestRedraw();
    Control_SetState(self_, 0);
    self_->needs_redraw = 1;
    return 1;
}

/* 0x465080 */
uint32_t Control::AudioMenu_VoiceVolumeUp(void)
{
    struct Control * self_ = this;

    struct Widget *group = g_screen->groups[8];
    struct Control *obj = (struct Control *)(group->children[1]);

    uint32_t esi = ((struct ObjUntyped *)(AUDIO_CATEGORY_VOICE))->Audio_GetCategoryVolume();
    uint16_t *pos = (uint16_t *)((struct ObjUntyped *)((int32_t)obj))->Control_GetOffset();

    if ((int32_t)(int16_t)esi + 10 <= 100) {
        *pos = (uint16_t)(*pos + 10);
        esi += 10;
    } else {
        *pos = (uint16_t)(*pos + (uint16_t)(0x64 - esi));
        esi = 0x64;
    }

    Audio_SetCategoryVolume(AUDIO_CATEGORY_VOICE, (uint32_t)(int32_t)(int16_t)esi);
    Control_SetOffset((int32_t)obj, pos);
    ((struct Widget *)((int32_t)group))->RequestRedraw();

    Control_SetState(self_, 0);

    self_->needs_redraw = 1;
    return 1;
}

/* 0x465110 */
uint32_t Control::AudioMenu_ToggleSfxTest(void)
{
    struct Control * self_ = this;

    if (g_sfxTestHandle != 0xffffffffU) {
        if (g_sfxTestPlaying == 0) {
            ((struct ObjUntyped *)((int32_t)g_sfxTestHandle))->Sfx_Stop();
            ((struct ObjUntyped *)((int32_t)g_sfxTestHandle))->Sfx_Play();
            g_sfxTestPlaying = 1;
            if (g_musicTestHandle != 0xffffffffU) {
                ((struct ObjUntyped *)((int32_t)g_musicTestHandle))->Music_Stop();
                g_musicTestPlaying = 0;
            }
            if (g_voiceTestHandle != 0xffffffffU) {
                ((struct ObjUntyped *)((int32_t)g_voiceTestHandle))->Voice_Stop();
                g_voiceTestPlaying = 0;
            }
        } else {
            ((struct ObjUntyped *)((int32_t)g_sfxTestHandle))->Sfx_Stop();
            g_sfxTestPlaying = 0;
        }
        Control_SetState(self_, 0);
        self_->needs_redraw = 1;
    }
    return 1;
}

/* 0x4651a0 */
uint32_t ObjUntyped::AudioMenu_ToggleMusicTest(void)
{
    int32_t control_address = (int32_t)this;
    struct Control *self = (struct Control *)(intptr_t)control_address;

    if (g_musicTestHandle != 0xffffffffU) {
        if (g_musicTestPlaying == 0) {
            ((struct ObjUntyped *)(g_musicTestHandle))->Music_Stop();
            ((struct ObjUntyped *)(g_musicTestHandle))->Music_Prime();
            ((struct ObjUntyped *)(g_musicTestHandle))->Music_Start();
            g_musicTestPlaying = 1;
            if (g_sfxTestHandle != 0xffffffffU) {
                ((struct ObjUntyped *)(g_sfxTestHandle))->Sfx_Stop();
                g_sfxTestPlaying = 0;
            }
            if (g_voiceTestHandle != 0xffffffffU) {
                ((struct ObjUntyped *)(g_voiceTestHandle))->Voice_Stop();
                g_voiceTestPlaying = 0;
            }
        } else {
            ((struct ObjUntyped *)(g_musicTestHandle))->Music_Stop();
            g_musicTestPlaying = 0;
        }
        Control_SetState(self, 0);
        self->needs_redraw = 1;
    }
    return 1;
}

/* 0x465240 */
uint32_t ObjUntyped::AudioMenu_ToggleVoiceTest(void)
{
    int32_t control_address = (int32_t)this;
    struct Control *self = (struct Control *)(intptr_t)control_address;

    if (g_voiceTestHandle != 0xffffffffU) {
        if (g_voiceTestPlaying == 0) {
            ((struct ObjUntyped *)((int32_t)g_voiceTestHandle))->Voice_Stop();
            ((struct ObjUntyped *)((int32_t)g_voiceTestHandle))->Voice_Prime();
            ((struct ObjUntyped *)((int32_t)g_voiceTestHandle))->Voice_Start();
            g_voiceTestPlaying = 1;
            if (g_sfxTestHandle != 0xffffffffU) {
                ((struct ObjUntyped *)((int32_t)g_sfxTestHandle))->Sfx_Stop();
                g_sfxTestPlaying = 0;
            }
            if (g_musicTestHandle != 0xffffffffU) {
                ((struct ObjUntyped *)((int32_t)g_musicTestHandle))->Music_Stop();
                g_musicTestPlaying = 0;
            }
        } else {
            ((struct ObjUntyped *)((int32_t)g_voiceTestHandle))->Voice_Stop();
            g_voiceTestPlaying = 0;
        }
        Control_SetState(self, 0);
        self->needs_redraw = 1;
    }

    return 1;
}
