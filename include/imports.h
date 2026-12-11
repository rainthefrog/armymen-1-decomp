#ifndef AM_IMPORTS_H
#define AM_IMPORTS_H
#include <windows.h>
#include <ddraw.h>
#include "am.h"

struct Smack;

#if AM_HYBRID
#define imp_GetFocus       (*(HWND (WINAPI **)(void))0x6aeee8)
#define imp_GetTickCount   (*(DWORD (WINAPI **)(void))0x6aeca4)
#define imp_SmackToBuffer  (*(void (WINAPI **)(void *, uint32_t, uint32_t, uint32_t, uint32_t, void *, uint32_t))0x6aefe0)
#define imp_SmackDoFrame   (*(uint32_t (WINAPI **)(void *))0x6aeff8)
#define imp_SmackNextFrame (*(void (WINAPI **)(void *))0x6aeff4)
#define imp_SmackVolumePan (*(void (WINAPI **)(void *, uint32_t, uint32_t, uint32_t))0x6aefec)
#define imp_SmackWait      (*(uint32_t (WINAPI **)(void *))0x6aeff0)
#define imp_SmackClose (*(MMRESULT (WINAPI **)(void *))0x6aefe8)
#define imp_SmackOpen      (*(struct Smack *(WINAPI **)(const char *, uint32_t, int32_t))0x6af000)
#define imp_SmackSoundUseDirectSound (*(uint32_t (WINAPI **)(uint32_t))0x6aeffc)
#define imp_SmackDDSurfaceType (*(uint32_t (WINAPI **)(IDirectDrawSurface *))0x6aefe4)
#endif

#endif
