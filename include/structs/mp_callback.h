#ifndef STRUCTS_MP_CALLBACK_H
#define STRUCTS_MP_CALLBACK_H

#include "common.h"

typedef struct {
    void (*fn)(s32, void *);
    void *arg;
    void *gp;
    u32 unused;
} EventSlot;

#endif
