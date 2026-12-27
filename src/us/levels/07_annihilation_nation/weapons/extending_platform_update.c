#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003B0C10 */
extern u8 hero_position_us[];
extern u8 *D_001DF41C_sda;
__asm__(".extern D_001DF41C_sda, 4");
extern void mat3_from_euler_vu0_us(void *, void *);
extern void extending_platform_reset(void *);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void class_sound_play(s32, s32, void *, s32);
extern void class_sounds_stop(s32, void *);
extern void moby_set_state(void *, s32, s32);
extern void extending_platform_place_parts(void *);

/*
 * Steps a switch-controlled moby: in state 0 builds its rotation and calls
 * `extending_platform_reset`; states 1-4 open and close by moving a value by 0.01 per frame,
 * following bit 4 of a flag byte, playing a sound and linking to another moby.
 */
void extending_platform_update_us(struct Moby *a0) {
    struct ExtendingPlatformVars *p;

    p = a0->pvar;
    if (a0->state == 0) {
        mat3_from_euler_vu0_us(a0->matrix, &a0->rotation);
        extending_platform_reset(a0);
    }
    switch (a0->state) {
    case 1:
        if (p->cuboid_index != -1) {
            if (point_in_cuboid_us(hero_position_us, p->cuboid_index, 0) != 0) {
                a0->pending_flags |= 4;
            }
        }
        if (a0->pending_flags & 4) {
            moby_set_state(a0, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(a0) != 0) {
            class_sound_play(0, 4, a0, 0x1D79);
            if (p->moby_index != -1) {
                (D_001DF41C_sda + (p->moby_index << 8))[0xBE] |= 4;
            }
        }
        if (!(a0->pending_flags & 4)) {
            class_sounds_stop(0, a0);
            moby_set_state(a0, 4, -1);
        } else {
            p->unk_14 = p->unk_14 + 0.01f;
            if (p->unk_14 >= 1.0f) {
                p->unk_14 = 1.0f;
                class_sounds_stop(0, a0);
                moby_set_state(a0, 3, -1);
            }
            extending_platform_place_parts(a0);
        }
        break;
    case 3:
        if (!(a0->pending_flags & 4)) {
            moby_set_state(a0, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(a0) != 0) {
            class_sound_play(0, 4, a0, 0x1D79);
            if (p->moby_index != -1) {
                (D_001DF41C_sda + (p->moby_index << 8))[0xBE] &= 0xFB;
            }
        }
        if (a0->pending_flags & 4) {
            class_sounds_stop(0, a0);
            moby_set_state(a0, 2, -1);
        } else {
            p->unk_14 = p->unk_14 - 0.01f;
            if (p->unk_14 <= 0.0f) {
                p->unk_14 = 0.0f;
                class_sounds_stop(0, a0);
                moby_set_state(a0, 1, -1);
            }
            extending_platform_place_parts(a0);
        }
        break;
    }
}
/* localdecomp:end func_L07_003B0C10 */
