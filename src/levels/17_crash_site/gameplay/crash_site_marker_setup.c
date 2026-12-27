#include "common.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L17_0031D3F8 */
typedef struct {
    /* 0x00 */ s32 unk_00;
} S_D3F8_D;
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0xF];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31[0x37];
    /* 0x68 */ S_D3F8_D *pvars;
} S_D3F8_O;
extern void moby_set_state(S_D3F8_O *, s32, s32);
/* Setup for a moby in state 0: sets byte +0x30 to 0xFF (probably so that it is updated at any
   distance), clears the first word of its pvars and enters state 1. */
void crash_site_marker_setup(struct Moby *a0) {
    struct Moby *moby = a0;
    S_D3F8_D *pvars = moby->pvar;
    if (moby->state == 0) {
        moby->update_dist = 0xFF;
        pvars->unk_00 = 0;
        moby_set_state(a0, 1, -1);
    }
}
/* localdecomp:end func_L17_0031D3F8 */
