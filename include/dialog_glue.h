#pragma once
#include <stdint.h>

extern "C" uint32_t Screen_RequestRedraw(void);

extern "C" {
uint32_t Dialog205_RunModal(const char *text, int32_t mode);
uint32_t DialogRes206_RunModal(const char *text, int32_t mode);
}

#define DLG_REDRAW_FLAGS 0x505

#define DLG_SELF_PASTE(a, b) a##b
#define DLG_SELF DLG_SELF_PASTE(th, is)

extern "C" uint32_t Audio_Close(void);
