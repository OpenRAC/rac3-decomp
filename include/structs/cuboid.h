#ifndef STRUCTS_CUBOID_H
#define STRUCTS_CUBOID_H

#include "common.h"
#include "vu0.h"

/* A box that the level designers placed: triggers, spawn points, camera zones. A level keeps them in one
   array of 0x80-byte records, and code names one by its index. */
typedef struct {
    /* 0x00 */ vu0_v4 axes[3];         /* the box's axes, scaled to its size */
    /* 0x30 */ vu0_v4 position;        /* centre */
    /* 0x40 */ vu0_v4 inverse_axes[3]; /* turn a world vector into box space */
    /* 0x70 */ vu0_v4 angles;          /* the same turn as three angles */
} Cuboid;

#endif
