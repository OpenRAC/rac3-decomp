#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_collision.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"

/*
 * NTSC-U version of `ship_ramp_open`. Constants changed from PAL to NTSC-U: 0.02 -> 0.0166667;
 * 0.0004 -> 0.000277778.
 */
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L01_003C5780 */
extern s32 level_chunk_current_us[];
extern struct CollResult coll_result_us;
extern f32 D_L01_001DEC54_003C5780;
extern f32 D_L01_001DEC58_003C5780;
extern f32 D_L01_001DEC5C_003C5780;
extern f32 D_L01_001DEC60_003C5780;
extern f32 D_L01_001DEC64_003C5780;
extern f32 D_L01_001DEC68_003C5780;
extern f32 D_L01_001DEC6C_003C5780;
extern f32 ship_ramp_open_start_speed_us;
extern f32 ship_ramp_extend_from_angle_us;
extern f32 ship_ramp_extension_length_us;
extern f32 ship_ramp_extension_max_speed_us;
extern f32 ship_ramp_extension_accel_us;
extern f32 ship_ramp_extension_decel_us;
__asm__(".extern D_L01_001DEC54_003C5780, 4");
__asm__(".extern D_L01_001DEC58_003C5780, 4");
__asm__(".extern D_L01_001DEC5C_003C5780, 4");
__asm__(".extern D_L01_001DEC60_003C5780, 4");
__asm__(".extern D_L01_001DEC64_003C5780, 4");
__asm__(".extern D_L01_001DEC68_003C5780, 4");
__asm__(".extern D_L01_001DEC6C_003C5780, 4");
__asm__(".extern D_L01_001DEC70, 4");
__asm__(".extern D_L01_001DEC78, 4");
__asm__(".extern D_L01_001DEC7C, 4");
__asm__(".extern D_L01_001DEC80, 4");
__asm__(".extern D_L01_001DEC84, 4");
__asm__(".extern D_L01_001DEC88, 4");
extern void vec_set_length_us(void *, void *, f32);
extern f32 raycast_down_height_us(void *, s32, void *, f32);
extern f32 fast_asin_us(f32);
extern f32 angle_wrap_us(f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_approach(void *, f32, void *, s32, f32, f32, f32);
extern void approach_eased_us(f32 *, void *, f32, f32, f32, f32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void copy_memory_aligned_us(void *, void *, s32);
extern void vec_scale_us(void *, void *, f32);
extern void moby_update_bounds_us(void *);


/* Lowers the ship's boarding ramp by one frame (probably a ramp): finds the fold angle at which
   each side of it would reach the ground, eases the ramp towards the smaller of the two, then
   slides out its second section. Returns 1 once the ramp has reached the wanted angle. Vars +0xE0
   is compared with the current level chunk to choose between two pairs of ramp mobys. */
s32 ship_ramp_open_us(struct Moby *a0, struct TransportVars *s2) {
    struct ShipRampOpenRecord *s3;
    struct Moby *s4;
    f32 f20;
    f32 f21;
    s32 flag;
    vu0_v4 v0;
    vu0_v4 v1;
    vu0_v4 v2;

    if (level_chunk_current_us[0] == s2->unk_E0) {
        s3 = s2->ramp_D8;
        s4 = s2->ramp_extension_DC;
    } else {
        s3 = s2->ramp_4C;
        s4 = s2->ramp_extension_50;
    }
    if (s2->wanted_angle < D_L01_001DEC60_003C5780 * DEG_TO_RAD(1.0f)) {
        f20 = D_L01_001DEC5C_003C5780 * DEG_TO_RAD(1.0f);
    } else {
        ShipRampOpenP54 *p54;
        f32 t;

        flag = 0;
        p54 = s2->barrier;
        if (p54 != 0) {
            if (p54->unk_98 != 0) {
                p54->unk_98 = 0;
                flag = 1;
            }
        }
        f21 = s2->unk_6A8 + D_L01_001DEC54_003C5780;
        vec_set_length_us(&v2, &s3->unk_C0, D_L01_001DEC58_003C5780);
        vec_set_length_us(&v1, &s3->unk_E0, f21);
        vec_add_ba(&v1, &v1, &s3->unk_10);
        vec_add_ba(&v1, &v1, &v2);
        vec_add_ab(&v0, &s3->unk_10, &v2);
        t = v0.z - raycast_down_height_us(&v1, 0, s4, 10.0f);
        if (coll_result_us.moby == s3 || f21 < t) {
            f20 = D_L01_001DEC5C_003C5780 * DEG_TO_RAD(1.0f);
        } else {
            f20 = angle_wrap_us(fast_asin_us(t / f21) + 1.5707964f);
            if (level_chunk_current_us[0] != s2->unk_E0) {
                f20 = angle_sub_us(f20, a0->rotation.y);
                if (f20 < 0.0f) {
                    f20 += DEG_TO_RAD(360.0f);
                }
            }
            if (D_L01_001DEC5C_003C5780 * DEG_TO_RAD(1.0f) < f20) {
                f20 = D_L01_001DEC5C_003C5780 * DEG_TO_RAD(1.0f);
            }
        }
        vec_set_length_us(&v1, &s3->unk_E0, f21);
        vec_add_ba(&v1, &v1, &s3->unk_10);
        vec_sub_ba(&v1, &v1, &v2);
        vec_sub_ab(&v0, &s3->unk_10, &v2);
        t = v0.z - raycast_down_height_us(&v1, 0, s4, 10.0f);
        {
            f32 g;

            if (coll_result_us.moby == s3 || f21 < t) {
                g = D_L01_001DEC5C_003C5780 * DEG_TO_RAD(1.0f);
            } else {
                g = angle_wrap_us(fast_asin_us(t / f21) + 1.5707964f);
                if (level_chunk_current_us[0] != s2->unk_E0) {
                    g = angle_sub_us(g, a0->rotation.y);
                    if (g < 0.0f) {
                        g += DEG_TO_RAD(360.0f);
                    }
                }
                if (D_L01_001DEC5C_003C5780 * DEG_TO_RAD(1.0f) < g) {
                    g = D_L01_001DEC5C_003C5780 * DEG_TO_RAD(1.0f);
                }
            }
            if (g < f20) {
                f20 = g;
            }
        }
        if (flag != 0) {
            ((struct ShipRampOpenBarrier *)s2->barrier)->unk_98 = ((ShipRampOpenBarrierUnk24 *)((struct ShipRampOpenBarrier *)s2->barrier)->unk_24)->unk_10;
        }
    }
    if (f20 < s2->wanted_angle) {
        s2->wanted_angle = f20;
        *(s32 *)&s2->goal_98 = 0;
    } else {
        f32 acc = ship_ramp_open_start_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;

        if (s2->goal_98 < acc) {
            s2->goal_98 = acc;
        }
        angle_approach(&s2->wanted_angle, f20, &s2->goal_98, 0, D_L01_001DEC68_003C5780 * DEG_TO_RAD(1.0f) * 0.000277777785f,
                          D_L01_001DEC6C_003C5780 * DEG_TO_RAD(1.0f) * 0.000277777785f, D_L01_001DEC64_003C5780 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    }
    s2->unk_694 = s2->wanted_angle;
    if (s2->ramp_state != 3) {
        if (ship_ramp_extend_from_angle_us * DEG_TO_RAD(1.0f) < s2->wanted_angle) {
            approach_eased_us(&s2->unk_6A8, s2->unk_9C, ship_ramp_extension_length_us,
                          ship_ramp_extension_accel_us * DEG_TO_RAD(1.0f) * 0.000277777785f,
                          ship_ramp_extension_decel_us * DEG_TO_RAD(1.0f) * 0.000277777785f,
                          ship_ramp_extension_max_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        }
    }
    if (level_chunk_current_us[0] == s2->unk_E0) {
        s3->rotation.x = angle_wrap_us(s2->wanted_angle);
        mat3_from_euler_vu0_us(&s3->unk_C0, &s3->rotation);
        s4->rotation = s3->rotation;
        copy_memory_aligned_us(&s4->matrix[0], &s3->unk_C0, 0x30);
        vec_scale_us(&s4->position, &s3->unk_E0, s2->unk_6A8);
        vec_add_ab(&s4->position, &s4->position, &s3->unk_10);
        if (level_chunk_current_us[0] == s2->unk_E0) {
            moby_update_bounds_us(s3);
            moby_update_bounds_us(s4);
        }
    }
    return s2->wanted_angle == f20;
}
/* localdecomp:end func_L01_003C5780 */
