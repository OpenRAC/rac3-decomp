#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "pvars/shared_collision.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/vehicles_types.h"

/*
 * NTSC-U version of `ship_ramp_open` in src/levels/shared/save/transport_passenger_slot.c:
 * Byte-exact only with -mvu0-use-vf0-vf2 and @ps2as added to that file's flags; needs the
 * divs_nops row '`ship_ramp_open` 2 2'.
 */

/* localdecomp:start func_L01_003C7000 */
extern s32 level_chunk_current[];
extern struct CollResult coll_result;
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
s32 ship_ramp_open(struct Moby *ship, struct TransportVars *vars) {
    struct ShipRampOpenRecord *ramp;
    struct Moby *ramp_extension;
    f32 wanted_angle;
    f32 ramp_length;
    s32 restore_collision;
    vu0_v4 hinge_point;
    vu0_v4 tip_point;
    vu0_v4 side_offset;

    if (level_chunk_current[0] == vars->unk_E0) {
        ramp = vars->ramp_D8;
        ramp_extension = vars->ramp_extension_DC;
    } else {
        ramp = vars->ramp_4C;
        ramp_extension = vars->ramp_extension_50;
    }
    if (vars->wanted_angle < ship_ramp_probe_from_angle * 0.017453292f) {
        wanted_angle = ship_ramp_open_angle * 0.017453292f;
    } else {
        ShipRampOpenP54 *p54;
        f32 t;

        /* The moby at vars +0x54 has its collision off while the ground is probed. */
        restore_collision = 0;
        p54 = vars->barrier;
        if (p54 != 0) {
            if (p54->unk_98 != 0) {
                p54->unk_98 = 0;
                restore_collision = 1;
            }
        }
        ramp_length = vars->unk_6A8 + ship_ramp_base_length;
        vec_set_length(&side_offset, &ramp->unk_C0, ship_ramp_half_width);
        vec_set_length(&tip_point, &ramp->unk_E0, ramp_length);
        vec_add_ba(&tip_point, &tip_point, &ramp->unk_10);
        vec_add_ba(&tip_point, &tip_point, &side_offset);
        vec_add_ab(&hinge_point, &ramp->unk_10, &side_offset);
        t = hinge_point.z - raycast_down_height_front(&tip_point, 0, ramp_extension, 10.0f);
        if (coll_result.moby == ramp || ramp_length < t) {
            wanted_angle = ship_ramp_open_angle * 0.017453292f;
        } else {
            wanted_angle = angle_wrap_front(fast_asin(t / ramp_length) + 1.5707964f);
            if (level_chunk_current[0] != vars->unk_E0) {
                wanted_angle = angle_sub(wanted_angle, ship->rotation.y);
                if (wanted_angle < 0.0f) {
                    wanted_angle += 6.2831855f;
                }
            }
            if (ship_ramp_open_angle * 0.017453292f < wanted_angle) {
                wanted_angle = ship_ramp_open_angle * 0.017453292f;
            }
        }
        vec_set_length(&tip_point, &ramp->unk_E0, ramp_length);
        vec_add_ba(&tip_point, &tip_point, &ramp->unk_10);
        vec_sub_ba(&tip_point, &tip_point, &side_offset);
        vec_sub_ab(&hinge_point, &ramp->unk_10, &side_offset);
        t = hinge_point.z - raycast_down_height_front(&tip_point, 0, ramp_extension, 10.0f);
        {
            f32 g;

            if (coll_result.moby == ramp || ramp_length < t) {
                g = ship_ramp_open_angle * 0.017453292f;
            } else {
                g = angle_wrap_front(fast_asin(t / ramp_length) + 1.5707964f);
                if (level_chunk_current[0] != vars->unk_E0) {
                    g = angle_sub(g, ship->rotation.y);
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
            ((struct ShipRampOpenBarrier *)vars->barrier)->unk_98 = ((ShipRampOpenBarrierUnk24 *)((struct ShipRampOpenBarrier *)vars->barrier)->unk_24)->unk_10;
        }
    }
    if (wanted_angle < vars->wanted_angle) {
        vars->wanted_angle = wanted_angle;
        *(s32 *)&vars->goal_98 = 0;
    } else {
        f32 acc = ship_ramp_open_start_speed * 0.017453292f * 0.0200000014f;

        if (vars->goal_98 < acc) {
            vars->goal_98 = acc;
        }
        angle_approach(&vars->wanted_angle, wanted_angle, &vars->goal_98, 0, ship_ramp_angle_accel * 0.017453292f * 0.000400000019f,
                          ship_ramp_angle_decel * 0.017453292f * 0.000400000019f, ship_ramp_angle_max_speed * 0.017453292f * 0.0200000014f);
    }
    vars->unk_694 = vars->wanted_angle;
    if (vars->ramp_state != 3) {
        if (ship_ramp_extend_from_angle * 0.017453292f < vars->wanted_angle) {
            approach_eased(&vars->unk_6A8, vars->unk_9C, ship_ramp_extension_length,
                          ship_ramp_extension_accel * 0.017453292f * 0.000400000019f,
                          ship_ramp_extension_decel * 0.017453292f * 0.000400000019f,
                          ship_ramp_extension_max_speed * 0.017453292f * 0.0200000014f);
        }
    }
    if (level_chunk_current[0] == vars->unk_E0) {
        ramp->rotation.x = angle_wrap_front(vars->wanted_angle);
        mat3_from_euler_vu0(&ramp->unk_C0, &ramp->rotation);
        ramp_extension->rotation = ramp->rotation;
        copy_memory_aligned(&ramp_extension->matrix[0], &ramp->unk_C0, 0x30);
        vec_scale(&ramp_extension->position, &ramp->unk_E0, vars->unk_6A8);
        vec_add_ab(&ramp_extension->position, &ramp_extension->position, &ramp->unk_10);
        if (level_chunk_current[0] == vars->unk_E0) {
            moby_update_bounds(ramp);
            moby_update_bounds(ramp_extension);
        }
    }
    return vars->wanted_angle == wanted_angle;
}
/* localdecomp:end func_L01_003C7000 */
