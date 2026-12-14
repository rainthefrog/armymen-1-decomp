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

#define SMACK_OPEN_FLAGS_CLEAR 0xfe040
#define SMACK_OPEN_FLAGS_SET   0x1fe440

/* 0x46bbd0 */
uint32_t MoviePlayer::Movie_CreatePlayer(char *video_path, uint32_t width, uint32_t height, uint32_t flag)
{
    struct MoviePlayer * player = this;
    struct SmackerHandle *smack;

    player->open_option = flag;
    player->requested_width = width;
    player->vtable = g_moviePlayerVtable;
    player->timer_running = 0;
    player->playing = 0;
    player->use_requested_size = 0;
    player->frame_pending = 0;
    player->rectangle_left = 0;
    player->rectangle_top = 0;
    player->rectangle_right = 0;
    player->rectangle_bottom = 0;
    player->requested_height = height;
    player->timer_id = 0;
    player->smacker_handle = NULL;
    player->zero_initialized = 0;
    strcpy(player->path, video_path);

    if (player->requested_width != -1)
        player->use_requested_size = 1;

    if (g_movieDirectSoundReady == 0) {
        g_movieDirectSound = Audio_GetDirectSound();
        if (g_movieDirectSound != 0) {
            imp_SmackSoundUseDirectSound(g_movieDirectSound);
            g_movieDirectSoundReady = 1;
        }
    }

    player->rectangle_left = 0;
    player->rectangle_top = 0;
    smack = imp_SmackOpen(video_path,
                          player->open_option != 0 ? SMACK_OPEN_FLAGS_SET : SMACK_OPEN_FLAGS_CLEAR,
                          -1);
    player->smacker_handle = smack;
    if (smack != NULL) {
        if (player->use_requested_size != 0) {
            player->rectangle_right = player->requested_width - 1;
            player->rectangle_bottom = player->requested_height - 1;
        } else {
            player->rectangle_right = smack->width;
            player->rectangle_bottom = smack->height;
        }
    }

    player->frame_surface = (IDirectDrawSurface *)(uintptr_t)Orig_DDraw_CreateColorKeyedSurface640x480();
    player->surface_type = imp_SmackDDSurfaceType(player->frame_surface);
    Movie_LoadSystemPalette();
    return (uint32_t)(uintptr_t)player;
}

/* 0x46bd30 */
uint32_t MoviePlayer::Movie_ReleasePlayback(void)
{
    struct MoviePlayer * player = this;
    uint32_t smack_handle;
    IDirectDrawSurface *surface;

    smack_handle = (uint32_t)(uintptr_t)player->smacker_handle;
    player->vtable = g_moviePlayerVtable;
    if (smack_handle != 0 && player->timer_running != 0) {
        if (player->timer_id != 0)
            imp_timeKillEvent(player->timer_id);

        surface = player->frame_surface;
        player->timer_id = 0;
        player->timer_running = 0;
        IDirectDrawSurface_Release(surface);
        player->frame_surface = NULL;
        return imp_SmackClose((void *)(uintptr_t)smack_handle);
    }

    return 0;
}

/* 0x46bd80 */
uint32_t Movie_LoadSystemPalette(void)
{
    struct GameWnd *wnd = g_mainFrame;
    HWND window_handle = (HWND)(uintptr_t)wnd->hwnd;
    HDC device_context = imp_GetDC(window_handle);
    imp_GetSystemPaletteEntries(device_context, 0, 0x100, (struct tagPALETTEENTRY *)(g_moviePaletteEntries));
    {
        uint8_t *palette_flag = (uint8_t *)g_paletteFlagsBegin;
        while ((uintptr_t)palette_flag < (uintptr_t)g_moviePaletteFlagsBegin) {
            *palette_flag = 0;
            palette_flag += 4;
        }
    }
    {
        uint8_t *palette_flag = (uint8_t *)g_moviePaletteFlagsBegin;
        while ((uintptr_t)palette_flag < (uintptr_t)g_moviePaletteFlagsEnd) {
            *palette_flag = 4;
            palette_flag += 4;
        }
    }
    {
        uint8_t *palette_flag = (uint8_t *)g_moviePaletteFlagsEnd;
        while ((uintptr_t)palette_flag < (uintptr_t)g_paletteFlagsEnd) {
            *palette_flag = 0;
            palette_flag += 4;
        }
    }
    return (uint32_t)imp_ReleaseDC(window_handle, device_context);
}

/* 0x46bdf0 */
uint32_t MoviePlayer::Movie_StartPlayback(uint32_t unused)
{
    struct MoviePlayer * player = this;
    uint32_t timer_id;
    struct MoviePlayer *old_obj;

    if (g_movieDirectSoundReady == 0)
        return 0;

    if (player->smacker_handle != 0 && player->playing == 0) {
        player->playing = 1;
        (g_activeMoviePlayer->*g_activeMoviePlayer->vtable->slot_0x00)();
        timer_id = imp_timeSetEvent(0x32, 0xa,
                                    (LPTIMECALLBACK)(void *)Movie_MarkFramePending,
                                    0, 1);
        player->timer_id = timer_id;
        if (timer_id != 0) {
            player->timer_running = 1;
            ((struct ObjUntyped *)(0))->Cursor_SetSystemVisibility();
            ((struct ObjUntyped *)(0))->Cursor_SetSoftwareMode();
            return 1;
        }

        old_obj = g_activeMoviePlayer;
        if (old_obj != NULL) {
            ((struct MoviePlayer *)(old_obj))->Movie_ReleasePlayback();
            lib_operator_delete((uint32_t)(uintptr_t)old_obj);
        }
        g_activeMoviePlayer = NULL;
        imp_PostMessageA(g_mainFrame->hwnd, 0x402, 0, 0);
    }

    return 0;
}

/* 0x46beb0 */
void MoviePlayer::Movie_SetVolume(uint32_t volume)
{
    struct MoviePlayer * player = this;

    if (g_movieDirectSoundReady != 0) {
        imp_SmackVolumePan(player->smacker_handle, 0x2000, volume, 0x7ff6);
        imp_SmackVolumePan(player->smacker_handle, 0x4000, volume, 0x7ff6);
        imp_SmackVolumePan(player->smacker_handle, 0x8000, volume, 0x7ff6);
        imp_SmackVolumePan(player->smacker_handle, 0x10000, volume, 0x7ff6);
        imp_SmackVolumePan(player->smacker_handle, 0x20000, volume, 0x7ff6);
        imp_SmackVolumePan(player->smacker_handle, 0x40000, volume, 0x7ff6);
        imp_SmackVolumePan(player->smacker_handle, 0x80000, volume, 0x7ff6);
    }
}

/* 0x46bf50 */
uint32_t MoviePlayer::Movie_UploadPalette(struct MoviePaletteProvider *palette_provider)
{
    struct MoviePlayer * player = this;

    const uint8_t *palette_rgb = player->smacker_handle->frame_bytes;
    uint8_t *palette_entry = (uint8_t *)g_paletteRgbBegin;
    uint8_t *palette_end = (uint8_t *)g_paletteRgbEnd;

    do {
        palette_entry[-1] = palette_rgb[0];
        palette_entry[0] = palette_rgb[1];
        palette_entry[1] = palette_rgb[2];
        palette_rgb += 3;
        palette_entry += 4;
    } while (palette_entry < palette_end);

    struct MoviePalette *resource = NULL;
    palette_provider->vtable->slot_0x50(palette_provider, &resource);
    if (resource != NULL) {
        resource->vtable->slot_0x18(resource, 0, 0, 0x100, g_moviePaletteEntries);
        resource->vtable->slot_0x08(resource);
    }

    return 0;
}

/* 0x46bfc0 */
uint32_t MoviePlayer::Movie_StepWhenReady(void)
{
    struct MoviePlayer * player = this;

    if (player->playing != 0) {
        if (imp_SmackWait(player->smacker_handle) == 0) {
            ((struct MoviePlayer *)(player))->Movie_DrawFrame((uint32_t)(uintptr_t)g_primarySurface);
        }
    }
    return 1;
}

/* 0x46bff0 */
void MoviePlayer::Movie_DrawFrame(uint32_t target_surface)
{
    struct MoviePlayer * player = this;
    DDSURFACEDESC surface_descriptor;
    HWND window_handle;
    IDirectDrawSurface *blit_target = (IDirectDrawSurface *)(uintptr_t)target_surface;

    window_handle = (HWND)(uintptr_t)((struct ObjUntyped *)((int32_t)(uintptr_t)g_mainFrame))->CMainFrame_GetWindowHandle();
    if (imp_GetFocus() != window_handle)
        return;

    if (player->smacker_handle->palette_changed != 0 && player->surface_type == 0) {
        memset(&surface_descriptor, 0, sizeof(surface_descriptor));
        ((struct MoviePlayer *)(player))->Movie_UploadPalette((struct MoviePaletteProvider *)(blit_target));
        if (IDirectDrawSurface_Lock(player->frame_surface, NULL, &surface_descriptor, DDLOCK_WAIT, NULL)
                == DDERR_SURFACELOST) {
            if (IDirectDrawSurface_Restore(player->frame_surface) != 0)
                return;
            IDirectDrawSurface_SetPalette(player->frame_surface, g_displayPalette);
            ((struct MoviePlayer *)(player))->Movie_UploadPalette((struct MoviePaletteProvider *)(blit_target));
        }
    }

    memset(&surface_descriptor, 0, sizeof(surface_descriptor));
    surface_descriptor.dwSize = sizeof(surface_descriptor);
    if (IDirectDrawSurface_Lock(player->frame_surface, NULL, &surface_descriptor, DDLOCK_WAIT, NULL)
            == DDERR_SURFACELOST) {
        if (IDirectDrawSurface_Restore(player->frame_surface) != 0)
            return;
    }

    imp_SmackToBuffer(player->smacker_handle, 0, 0, surface_descriptor.lPitch, player->smacker_handle->height,
                      surface_descriptor.lpSurface, player->surface_type);
    imp_SmackDoFrame(player->smacker_handle);
    IDirectDrawSurface_Unlock(player->frame_surface, NULL);
    ((struct MoviePlayer *)(player))->Movie_BlitCenteredFrame(blit_target);

    if (player->smacker_handle->frame_index == player->smacker_handle->last_frame - 1) {
        player->playing = 0;
        Movie_PostPlaybackEnd();
    } else {
        imp_SmackNextFrame(player->smacker_handle);
    }
}

/* 0x46c130 */
void MoviePlayer::Movie_BlitCenteredFrame(struct IDirectDrawSurface *target_surface)
{
    struct MoviePlayer * player = this;
    struct SmackerHandle *smack;
    uint32_t centered_left;
    uint32_t centered_top;
    RECT target_rectangle;
    RECT source_rectangle;

    smack = player->smacker_handle;
    if (target_surface == g_primarySurface) {
        centered_left = (((uint32_t)g_primaryRect->right - (uint32_t)g_primaryRect->left -
                 smack->width) >> 1) + (uint32_t)g_primaryRect->left;
        centered_top = (((uint32_t)g_primaryRect->bottom - (uint32_t)g_primaryRect->top -
                smack->height) >> 1) + (uint32_t)g_primaryRect->top;
    } else {
        centered_left = ((uint32_t)g_primaryRect->right - (uint32_t)g_primaryRect->left -
                smack->width) >> 1;
        centered_top = ((uint32_t)g_primaryRect->bottom - (uint32_t)g_primaryRect->top -
               smack->height) >> 1;
    }

    target_rectangle.left = (LONG)centered_left;
    target_rectangle.top = (LONG)centered_top;
    target_rectangle.right = (LONG)(centered_left + smack->width);
    target_rectangle.bottom = (LONG)(centered_top + smack->height);

    source_rectangle.left = 0;
    source_rectangle.top = 0;
    source_rectangle.right = (LONG)smack->width;
    source_rectangle.bottom = (LONG)smack->height;

    IDirectDrawSurface_Blt(target_surface, &target_rectangle, player->frame_surface, &source_rectangle,
                           DDBLT_WAIT | DDBLT_ASYNC, NULL);
}

/* 0x46c200 */
uint32_t AM_STDCALL Movie_MarkFramePending(uint32_t unused_arg1, uint32_t unused_arg2, uint32_t unused_arg3, uint32_t unused_arg4, uint32_t unused_arg5)
{
    uint32_t *active_player = (uint32_t *)g_activeMoviePlayerAlias;
    if (active_player) {
        active_player[0x14 / 4] = 1;
    }
    return 0x14;
}

/* 0x46c220 */
uint32_t Movie_PostPlaybackEnd(void)
{
    return (uint32_t)imp_PostMessageA(g_mainFrame->hwnd, WM_USER, 0, 0);
}

/* 0x46c240 */
uint32_t ObjUntyped::Movie_SetActivePlayer(void)
{
    uint32_t player = (uint32_t)this;
    g_activeMoviePlayerAlias = player;
    return 0;
}

/* 0x46c250 */
uint32_t Movie_UpdateActivePlayer(void)
{
    uint32_t step_result = 0;

    if (g_activeMoviePlayer != NULL) {
        step_result = (g_activeMoviePlayer->*g_activeMoviePlayer->vtable->slot_0x00)();
        g_activeMoviePlayer->frame_pending = 0;
    }
    return step_result;
}

/* 0x46c270 */
uint32_t Movie_StopActivePlayback(void)
{
    uint32_t *active_player = (uint32_t *)g_activeMoviePlayerAlias;
    if (active_player != 0) {
        active_player[3] = 0;
        Movie_PostPlaybackEnd();
        g_activeMoviePlayerAlias = 0;
    }
    return 0;
}

/* 0x46c290 */
uint32_t Movie_ClearActivePlayer(void)
{
    if (g_activeMoviePlayerAlias != 0) {
        g_activeMoviePlayerAlias = 0;
    }
    return 0;
}

/* 0x46c2b0 */
uint32_t Movie_CreateFrameSurface(void)
{
    return (uint32_t)Surface_CreatePrimaryFormatKeyed(640, 480, 0x40, 0);
}
