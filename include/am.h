#ifndef AM_H
#define AM_H

#include <stddef.h>
#include <stdint.h>

#define AM_CAT2(a, b) a##b
#define AM_CAT(a, b) AM_CAT2(a, b)
#define AM_STATIC_ASSERT(cond, msg) typedef char AM_CAT(am_static_assert_, __LINE__)[(cond) ? 1 : -1]
#define AM_EXTERN_C_BEGIN
#define AM_EXTERN_C_END

#if defined(_MSC_VER)
#define AM_THISCALL
#define AM_FASTCALL __fastcall
#define AM_STDCALL  __stdcall
#define AM_METHODS(x) AM_METHODS_##x
#define for if (0) ; else for
#else
#define AM_THISCALL __attribute__((thiscall))
#define AM_FASTCALL __attribute__((fastcall))
#define AM_STDCALL  __attribute__((stdcall))
#define AM_METHODS(x)

#endif
#define AM_THIS_PASTE(a, b) a##b
#define AM_THIS AM_THIS_PASTE(th, is)

#define AM_FIELD_AT(type, field, off) AM_STATIC_ASSERT(offsetof(type, field) == (off), #type "." #field)

#if AM_VC5_COMPARE
#define AM_AT(type, addr) (*(type *)(uintptr_t)(addr))
#define AM_TRACE(addr) ((void)0)
#elif AM_HYBRID
#define AM_AT(type, addr) (*(type *)(uintptr_t)(addr))
#ifdef __cplusplus
extern "C"
#endif
void am_trace(uint32_t orig_addr);
#define AM_TRACE(addr) am_trace(addr)
#else
#define AM_TRACE(addr) ((void)0)
#endif

#if defined(_MSC_VER)
#define CINTERFACE
#include <windows.h>
#include <math.h>
#include <malloc.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <dinput.h>
#include "vc5_decls.h"
#endif

#endif
