#ifndef EVENT_CONTROL_H
#define EVENT_CONTROL_H

#include <stdint.h>

struct EventControlEntry {
    char name[0x20];
    int32_t event_number;
};

#endif
