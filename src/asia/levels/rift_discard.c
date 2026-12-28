#include "common.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s32 unk_34;
} RiftPvar;

typedef struct {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ RiftPvar *pvar;
} RiftMoby;

extern void moby_set_state(RiftMoby *moby, s32 state, s32 arg2);

/* Ends the Rift Inducer's rift MOBY (state 3). */
void rift_discard(RiftMoby *moby) {
    if (moby->pvar != 0) {
        moby->pvar->unk_34 = 0;
    }
    moby_set_state(moby, 3, -1);
}
