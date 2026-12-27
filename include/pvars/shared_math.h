#ifndef PVARS_SHARED_MATH_H
#define PVARS_SHARED_MATH_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the shared math code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by vec_split_along. */
struct VecSplitAlongVars {
    /* 0x00 */ vu0_v4 unk_00;
};

#endif
