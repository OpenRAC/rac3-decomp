#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L07_003D5008 */
extern u8 *moby_spawn(s32, s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern void moby_update_bounds(void *);
extern void petal_lift_reset(u8 *);

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3D5008;

/* On the first frame (state 0) spawns the five segment mobys (class 0x1C24) in a ring of radius
   6 around the moby, then resets the mechanism. */
void petal_lift_init(u8 *moby) {
    u8 *pvars;
    u8 *segment;
    u8 *segment_pvars;
    s32 i;
    f32 angle;
    V4_3D5008 offset;

    if (moby[0x20] != 0) {
        return;
    }
    pvars = *(u8 **)(moby + 0x68);
    angle = 0.0f;
    for (i = 0; i < 5; i++) {
        segment = moby_spawn(0x1C24, 0x80);
        if (segment != 0) {
            segment[0x31] = 1;
            *(u16 *)(segment + 0x32) = *(u16 *)(moby + 0x32);
            segment[0x30] = moby[0x30];
            *(unsigned long *)(segment + 0x38) = *(unsigned long *)(moby + 0x38);
            offset.x = fast_cos(angle) * 6.0f;
            offset.y = fast_sin(angle) * 6.0f;
            offset.z = 0.0f;
            vec_add_ab(segment + 0x10, moby + 0x10, &offset);
            *(u16 *)(segment + 0x34) |= 0x20;
            *(f32 *)(segment + 0xF8) = angle;
            *(s16 *)(segment + 0x7C) = 3;
            segment_pvars = *(u8 **)(segment + 0x68);
            *(u8 **)(segment_pvars + 8) = segment_pvars + 0x30;
            moby_update_bounds(segment);
        }
        ((u8 **)(pvars + 0x10))[i] = segment;
        angle = angle_add(angle, 1.2566371f);
    }
    *(u16 *)(moby + 0x34) |= 0x41;
    *(void **)(pvars + 4) = petal_lift_reset;
    petal_lift_reset(moby);
}
/* localdecomp:end func_L07_003D5008 */

/* localdecomp:start func_L07_003D5170 */
extern void petal_lift_pose(u8 *);
extern void moby_set_triggered(u8 *, s32);
extern void moby_set_state(u8 *, s32, s32);
extern u8 *annihilation_moby_base[];

/* Resets the mechanism: progress 0, segments posed, the linked moby switched off, requested
   stage 1 and state 1. */
void petal_lift_reset(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 link_index;
    u8 *moby_table;
    *(s32 *)(pvars + 0x28) = 0;
    petal_lift_pose(moby);
    link_index = *(s32 *)(pvars + 0x24);
    moby_table = annihilation_moby_base[0];
    moby_set_triggered(moby_table + (link_index << 8), 0);
    *(u8 *)(pvars + 8) = 1;
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L07_003D5170 */

/* localdecomp:start func_L07_003D51D8 */
extern u8 *annihilation_moby_base[];
extern f32 cosine_ease(f32, f32, f32);
extern f32 angle_add(f32, f32);

/* Poses the mechanism from pvars progress. The first unit of progress swings the five segments
   (hiding them past 0.76) and the second raises the linked moby from 3.5 below to 3 above this
   one. */
void petal_lift_pose(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 progress = *(f32 *)(pvars + 0x28);
    f32 swing;
    f32 raise;
    f32 angle;
    f32 swing_angle;
    s32 i;

    if (progress < 1.0f) {
        swing = progress;
        raise = 0.0f;
    } else {
        swing = 1.0f;
        raise = progress - swing;
    }
    swing_angle = cosine_ease(0.0f, -1.4835298f, swing);
    angle = 0.0f;
    for (i = 0; i < 5; i++) {
        u8 *segment = ((u8 **)(pvars + 0x10))[i];

        *(f32 *)(segment + 0xF8) = angle_add(angle, swing_angle);
        if (swing < 0.76f) {
            *(u8 *)(segment + 0x31) = 1;
            *(u16 *)(segment + 0x34) &= ~1;
            if (swing < 0.39f) {
                *(u16 *)(segment + 0x7C) = 3;
            } else if (swing < 0.55f) {
                *(u16 *)(segment + 0x7C) = 1;
            } else {
                *(u16 *)(segment + 0x7C) = 0;
            }
        } else {
            *(u8 *)(segment + 0x31) = 0;
            *(u16 *)(segment + 0x34) |= 1;
        }
        angle = angle_add(angle, 1.2566371f);
    }
    *(f32 *)(annihilation_moby_base[0] + (*(s32 *)(pvars + 0x24) << 8) + 0x18) =
        *(f32 *)(moby + 0x18) + cosine_ease(-3.5f, 3.0f, raise);
}
/* localdecomp:end func_L07_003D51D8 */
