#ifndef AM_VC5_DINPUT_H
#define AM_VC5_DINPUT_H
#include <windows.h>

#define DI_OK 0

typedef struct DIDEVICEOBJECTDATA {
    DWORD dwOfs;
    DWORD dwData;
    DWORD dwTimeStamp;
    DWORD dwSequence;
} DIDEVICEOBJECTDATA;

typedef struct IDirectInputDeviceA IDirectInputDeviceA;
typedef struct IDirectInputA IDirectInputA;

typedef struct IDirectInputDeviceAVtbl {
    HRESULT (__stdcall *QueryInterface)(IDirectInputDeviceA *, REFIID, void **);
    ULONG (__stdcall *AddRef)(IDirectInputDeviceA *);
    ULONG (__stdcall *Release)(IDirectInputDeviceA *);
    HRESULT (__stdcall *GetCapabilities)(IDirectInputDeviceA *, void *);
    HRESULT (__stdcall *EnumObjects)(IDirectInputDeviceA *, void *, void *, DWORD);
    HRESULT (__stdcall *GetProperty)(IDirectInputDeviceA *, const void *, void *);
    HRESULT (__stdcall *SetProperty)(IDirectInputDeviceA *, const void *, const void *);
    HRESULT (__stdcall *Acquire)(IDirectInputDeviceA *);
    HRESULT (__stdcall *Unacquire)(IDirectInputDeviceA *);
    HRESULT (__stdcall *GetDeviceState)(IDirectInputDeviceA *, DWORD, void *);
    HRESULT (__stdcall *GetDeviceData)(IDirectInputDeviceA *, DWORD, DIDEVICEOBJECTDATA *, DWORD *, DWORD);
    HRESULT (__stdcall *SetDataFormat)(IDirectInputDeviceA *, const void *);
    HRESULT (__stdcall *SetEventNotification)(IDirectInputDeviceA *, HANDLE);
    HRESULT (__stdcall *SetCooperativeLevel)(IDirectInputDeviceA *, HWND, DWORD);
    HRESULT (__stdcall *GetObjectInfo)(IDirectInputDeviceA *, void *, DWORD, DWORD);
    HRESULT (__stdcall *GetDeviceInfo)(IDirectInputDeviceA *, void *);
    HRESULT (__stdcall *RunControlPanel)(IDirectInputDeviceA *, HWND, DWORD);
    HRESULT (__stdcall *Initialize)(IDirectInputDeviceA *, HINSTANCE, DWORD, REFGUID);
} IDirectInputDeviceAVtbl;
struct IDirectInputDeviceA { const IDirectInputDeviceAVtbl *lpVtbl; };

typedef struct IDirectInputAVtbl {
    HRESULT (__stdcall *QueryInterface)(IDirectInputA *, REFIID, void **);
    ULONG (__stdcall *AddRef)(IDirectInputA *);
    ULONG (__stdcall *Release)(IDirectInputA *);
    HRESULT (__stdcall *CreateDevice)(IDirectInputA *, REFGUID, IDirectInputDeviceA **, void *);
    HRESULT (__stdcall *EnumDevices)(IDirectInputA *, DWORD, void *, void *, DWORD);
    HRESULT (__stdcall *GetDeviceStatus)(IDirectInputA *, REFGUID);
    HRESULT (__stdcall *RunControlPanel)(IDirectInputA *, HWND, DWORD);
    HRESULT (__stdcall *Initialize)(IDirectInputA *, HINSTANCE, DWORD);
} IDirectInputAVtbl;
struct IDirectInputA { const IDirectInputAVtbl *lpVtbl; };

#ifdef __cplusplus
extern "C"
#endif
__declspec(dllimport) HRESULT __stdcall DirectInputCreateA(HINSTANCE, DWORD, IDirectInputA **, void *);

#endif
