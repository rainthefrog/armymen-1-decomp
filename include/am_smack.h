#ifndef AM_SMACK_H
#define AM_SMACK_H
#ifdef __cplusplus
extern "C" {
#endif
struct Smack;
__declspec(dllimport) void __stdcall _SmackToBuffer(void *, uint32_t, uint32_t, uint32_t, uint32_t, void *, uint32_t);
__declspec(dllimport) uint32_t __stdcall _SmackDoFrame(void *);
__declspec(dllimport) void __stdcall _SmackNextFrame(void *);
__declspec(dllimport) void __stdcall _SmackVolumePan(void *, uint32_t, uint32_t, uint32_t);
__declspec(dllimport) uint32_t __stdcall _SmackWait(void *);
__declspec(dllimport) MMRESULT __stdcall _SmackClose(void *);
__declspec(dllimport) struct SmackerHandle * __stdcall _SmackOpen(const char *, uint32_t, int32_t);
__declspec(dllimport) uint32_t __stdcall _SmackSoundUseDirectSound(uint32_t);
__declspec(dllimport) uint32_t __stdcall _SmackDDSurfaceType(IDirectDrawSurface *);
#ifdef __cplusplus
}
#endif
#endif
