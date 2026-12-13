#ifndef AM_IMPORTS_H
#define AM_IMPORTS_H
#include <windows.h>
#include <ddraw.h>
#include "am.h"
#include "am_smack.h"

struct SmackerHandle;

#define imp_GetFocus ((HWND (WINAPI *)(void))GetFocus)
#define imp_GetTickCount ((DWORD (WINAPI *)(void))GetTickCount)
#define imp_SmackToBuffer _SmackToBuffer
#define imp_SmackDoFrame _SmackDoFrame
#define imp_SmackNextFrame _SmackNextFrame
#define imp_SmackVolumePan _SmackVolumePan
#define imp_SmackWait _SmackWait
#define imp_SmackClose _SmackClose
#define imp_SmackOpen _SmackOpen
#define imp_SmackSoundUseDirectSound _SmackSoundUseDirectSound
#define imp_SmackDDSurfaceType _SmackDDSurfaceType

#endif
