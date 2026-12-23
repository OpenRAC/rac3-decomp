#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "vu0.h"

/* NTSC-U counterpart of `ship_ramp_open` (src/levels/shared/L01_003C64E0.c). Byte-exact only with
   -mvu0-use-vf0-vf2 and @ps2as added to that file's flags; needs the divs_nops row '`ship_ramp_open` 2 2'. */

/* localdecomp:start func_L01_003C7000 */
extern s32 level_chunk_current[];
typedef struct { u8 p0[0x18]; u8 *p18; } ShipRampCollResult;
extern ShipRampCollResult coll_result;
extern f32 ship_ramp_base_length;
extern f32 ship_ramp_half_width;
extern f32 ship_ramp_open_angle;
extern f32 ship_ramp_probe_from_angle;
extern f32 ship_ramp_angle_max_speed;
extern f32 ship_ramp_angle_accel;
extern f32 ship_ramp_angle_decel;
extern f32 ship_ramp_open_start_speed;
extern f32 ship_ramp_extend_from_angle;
extern f32 ship_ramp_extension_length;
extern f32 ship_ramp_extension_max_speed;
extern f32 ship_ramp_extension_accel;
extern f32 ship_ramp_extension_decel;
__asm__(".extern D_L01_001DEC14, 4");
__asm__(".extern D_L01_001DEC18, 4");
__asm__(".extern D_L01_001DEC1C, 4");
__asm__(".extern D_L01_001DEC20, 4");
__asm__(".extern D_L01_001DEC24, 4");
__asm__(".extern D_L01_001DEC28, 4");
__asm__(".extern D_L01_001DEC2C, 4");
__asm__(".extern D_L01_001DEC30, 4");
__asm__(".extern D_L01_001DEC38, 4");
__asm__(".extern D_L01_001DEC3C, 4");
__asm__(".extern D_L01_001DEC40, 4");
__asm__(".extern D_L01_001DEC44, 4");
__asm__(".extern D_L01_001DEC48, 4");
extern void vec_set_length(void *, void *, f32);
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern f32 fast_asin(f32);
extern f32 angle_wrap_front(f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_approach(void *, f32, void *, s32, f32, f32, f32);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void copy_memory_aligned(void *, void *, s32);
extern void vec_scale(void *, void *, f32);
extern void moby_update_bounds(void *);

/* Lowers the ship's boarding ramp by one frame (probably a ramp): finds the fold angle at which
   each side of it would reach the ground, eases the ramp towards the smaller of the two, then
   slides out its second section. Returns 1 once the ramp has reached the wanted angle. Vars
   +0xE0 is compared with the current level chunk to choose between two pairs of ramp mobys. */
s32 ship_ramp_open(u8 *ship, u8 *vars) {
    u8 *ramp;
    u8 *ramp_extension;
    f32 wanted_angle;
    f32 ramp_length;
    s32 restore_collision;
    vu0_v4 hinge_point;
    vu0_v4 tip_point;
    vu0_v4 side_offset;

    if (level_chunk_current[0] == *(s32 *)(vars + 0xE0)) {
        ramp = *(u8 **)(vars + 0xD8);
        ramp_extension = *(u8 **)(vars + 0xDC);
    } else {
        ramp = *(u8 **)(vars + 0x4C);
        ramp_extension = *(u8 **)(vars + 0x50);
    }
    if (*(f32 *)(vars + 0x674) < ship_ramp_probe_from_angle * 0.017453292f) {
        wanted_angle = ship_ramp_open_angle * 0.017453292f;
    } else {
        u8 *p54;
        f32 t;

        /* The moby at vars +0x54 has its collision off while the ground is probed. */
        restore_collision = 0;
        p54 = *(u8 **)(vars + 0x54);
        if (p54 != 0) {
            if (*(s32 *)(p54 + 0x98) != 0) {
                *(s32 *)(p54 + 0x98) = 0;
                restore_collision = 1;
            }
        }
        ramp_length = *(f32 *)(vars + 0x6A8) + ship_ramp_base_length;
        vec_set_length(&side_offset, ramp + 0xC0, ship_ramp_half_width);
        vec_set_length(&tip_point, ramp + 0xE0, ramp_length);
        vec_add_ba(&tip_point, &tip_point, ramp + 0x10);
        vec_add_ba(&tip_point, &tip_point, &side_offset);
        vec_add_ab(&hinge_point, ramp + 0x10, &side_offset);
        t = hinge_point.z - raycast_down_height_front(&tip_point, 0, ramp_extension, 10.0f);
        if (coll_result.p18 == ramp || ramp_length < t) {
            wanted_angle = ship_ramp_open_angle * 0.017453292f;
        } else {
            wanted_angle = angle_wrap_front(fast_asin(t / ramp_length) + 1.5707964f);
            if (level_chunk_current[0] != *(s32 *)(vars + 0xE0)) {
                wanted_angle = angle_sub(wanted_angle, *(f32 *)(ship + 0xF4));
                if (wanted_angle < 0.0f) {
                    wanted_angle += 6.2831855f;
                }
            }
            if (ship_ramp_open_angle * 0.017453292f < wanted_angle) {
                wanted_angle = ship_ramp_open_angle * 0.017453292f;
            }
        }
        vec_set_length(&tip_point, ramp + 0xE0, ramp_length);
        vec_add_ba(&tip_point, &tip_point, ramp + 0x10);
        vec_sub_ba(&tip_point, &tip_point, &side_offset);
        vec_sub_ab(&hinge_point, ramp + 0x10, &side_offset);
        t = hinge_point.z - raycast_down_height_front(&tip_point, 0, ramp_extension, 10.0f);
        {
            f32 g;

            if (coll_result.p18 == ramp || ramp_length < t) {
                g = ship_ramp_open_angle * 0.017453292f;
            } else {
                g = angle_wrap_front(fast_asin(t / ramp_length) + 1.5707964f);
                if (level_chunk_current[0] != *(s32 *)(vars + 0xE0)) {
                    g = angle_sub(g, *(f32 *)(ship + 0xF4));
                    if (g < 0.0f) {
                        g += 6.2831855f;
                    }
                }
                if (ship_ramp_open_angle * 0.017453292f < g) {
                    g = ship_ramp_open_angle * 0.017453292f;
                }
            }
            if (g < wanted_angle) {
                wanted_angle = g;
            }
        }
        if (restore_collision != 0) {
            *(s32 *)(*(u8 **)(vars + 0x54) + 0x98) = *(s32 *)(*(u8 **)(*(u8 **)(vars + 0x54) + 0x24) + 0x10);
        }
    }
    if (wanted_angle < *(f32 *)(vars + 0x674)) {
        *(f32 *)(vars + 0x674) = wanted_angle;
        *(s32 *)(vars + 0x98) = 0;
    } else {
        f32 acc = ship_ramp_open_start_speed * 0.017453292f * 0.0200000014f;

        if (*(f32 *)(vars + 0x98) < acc) {
            *(f32 *)(vars + 0x98) = acc;
        }
        angle_approach(vars + 0x674, wanted_angle, vars + 0x98, 0, ship_ramp_angle_accel * 0.017453292f * 0.000400000019f,
                          ship_ramp_angle_decel * 0.017453292f * 0.000400000019f, ship_ramp_angle_max_speed * 0.017453292f * 0.0200000014f);
    }
    *(f32 *)(vars + 0x694) = *(f32 *)(vars + 0x674);
    if (*(s32 *)(vars + 0xB0) != 3) {
        if (ship_ramp_extend_from_angle * 0.017453292f < *(f32 *)(vars + 0x674)) {
            approach_eased((f32 *)(vars + 0x6A8), vars + 0x9C, ship_ramp_extension_length,
                          ship_ramp_extension_accel * 0.017453292f * 0.000400000019f,
                          ship_ramp_extension_decel * 0.017453292f * 0.000400000019f,
                          ship_ramp_extension_max_speed * 0.017453292f * 0.0200000014f);
        }
    }
    if (level_chunk_current[0] == *(s32 *)(vars + 0xE0)) {
        *(f32 *)(ramp + 0xF0) = angle_wrap_front(*(f32 *)(vars + 0x674));
        mat3_from_euler_vu0(ramp + 0xC0, ramp + 0xF0);
        *(vu0_q *)(ramp_extension + 0xF0) = *(vu0_q *)(ramp + 0xF0);
        copy_memory_aligned(ramp_extension + 0xC0, ramp + 0xC0, 0x30);
        vec_scale(ramp_extension + 0x10, ramp + 0xE0, *(f32 *)(vars + 0x6A8));
        vec_add_ab(ramp_extension + 0x10, ramp_extension + 0x10, ramp + 0x10);
        if (level_chunk_current[0] == *(s32 *)(vars + 0xE0)) {
            moby_update_bounds(ramp);
            moby_update_bounds(ramp_extension);
        }
    }
    return *(f32 *)(vars + 0x674) == wanted_angle;
}
/* localdecomp:end func_L01_003C7000 */
