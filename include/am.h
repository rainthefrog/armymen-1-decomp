#ifndef AM_H
#define AM_H

#include <stddef.h>
#include <stdint.h>

#define AM_CAT2(a, b) a##b
#define AM_CAT(a, b) AM_CAT2(a, b)
#define AM_STATIC_ASSERT(cond, msg) typedef char AM_CAT(am_static_assert_, __LINE__)[(cond) ? 1 : -1]
#define AM_EXTERN_C_BEGIN
#define AM_EXTERN_C_END

#define AM_THISCALL
#define AM_FASTCALL __fastcall
#define AM_STDCALL  __stdcall
#define AM_METHODS(x) AM_METHODS_##x
#define for if (0) ; else for
#define AM_THIS_PASTE(a, b) a##b
#define AM_THIS AM_THIS_PASTE(th, is)

#define AM_FIELD_AT(type, field, off) AM_STATIC_ASSERT(offsetof(type, field) == (off), #type "." #field)

#define AM_AT(type, addr) (*(type *)(uintptr_t)(addr))

#define CINTERFACE
#include <windows.h>
#include <math.h>
#include <malloc.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <dinput.h>
#include "vc5_decls.h"
#include "am_data.h"
#include "am_fn.h"
#include "fsdword.h"

#endif
