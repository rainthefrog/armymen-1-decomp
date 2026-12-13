#ifndef EVENT_CONTROL_H
#define EVENT_CONTROL_H

#include <stdint.h>

struct ControlEventName {
    char name[0x20];
    int32_t event_id;
};

#endif
