#include "common.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"
#include "structs/koros_records.h"

/*
 * NTSC-U version of `koros_blast_controller_update` in src/levels/14_koros/L14_00353F00.c.
 * Constants changed from PAL to NTSC-U: 501 -> 601.
 */
/* localdecomp:start func_L14_00352EE8 */
extern u8 D_L14_002B4E60_00352EE8[];
extern u8 D_L14_001E2140_00352EE8[];
extern s32 *class_vtable_get(s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);

/* Moby state machine: on state 0 calls a callback from a loaded resource then enters state 1, which
 * stops its sounds and sets flags; state 3 waits about 600 ticks first. When the hero is within 24
 * units it runs a hit helper and sets byte 0x6F to 0x16. */
void koros_blast_controller_update_us(struct ClassL14_00352ee8Record *a0) {
    s32 *r;
    s32 h;
    switch (a0->state) {
    case 0:
        r = class_vtable_get(0x194C, 0, 4);
        if (r != 0) {
            ((void (*)(void *, void *))r[0])(a0, D_L14_002B4E60_00352EE8);
        }
        goto trans;
    case 3:
        h = a0->state_time + 1;
        a0->state_time = h;
        if ((u16)h < 0x259) {
            break;
        }
    trans:
        moby_set_state(a0, 1, -1);
    case 1:
        a0->collision = 0;
        a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(a0, 1);
        a0->mode_flags |= 2;
        break;
    case 2:
        break;
    }
    if (a0->in_view != 0) {
        if (vec_distance_squared(D_L14_001E2140_00352EE8, &a0->position) < 576.0f) {
            moby_ground_probe(a0);
            a0->shadow_range = 0x16;
        }
    }
}
/* localdecomp:end func_L14_00352EE8 */
