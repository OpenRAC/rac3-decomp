#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/variants/levels/shared/vehicles/walker_frame_step.h"
#include "vu0.h"

typedef struct { u8 pad[0x10]; f32 x; f32 y; } WalkerMoby;
typedef struct {
    u8 pad[0xDC];
    f32 fDC;
    s16 hE0;
    s16 hE2;
    s16 hE4;
} MobyWalker;

/* localdecomp:start func_L01_0045D248 */
extern MobyWalker *moby_get_walker(WalkerMoby *);
extern s32 frame_counter;
extern void matrix_transpose_rotation(void *, void *);
extern void walker_frame_surface_normal(u8 *, u8 *, s32);
extern void matrix_tilt_away_from(void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void func_L01_0045B908(u8 *, u8 *);
extern void walker_save_position(u8 *, u8 *);
extern void walker_frame_probe_ground(u8 *, u8 *);
extern void walker_frame_steer(u8 *, u8 *, u8 *, s32, void *, void *, void *);
extern void walker_frame_apply_velocity(u8 *, u8 *, void *, void *);
extern void walker_frame_check_ground(u8 *, u8 *, u8 *, void *);
extern void vec_set_length(f32, void *, void *);
extern f32 vec3_dot(void *, void *);
extern u8 coll_result[];
extern s32 coll_line(void *, void *, s32, u8 *, s32);


/* One frame of a walker that moves in its own frame and tilts to the surface under it: realigns
   the moby, then steers, moves, collides and checks the ground. Returns the status flags, or 8
   without a walker. */
s32 walker_frame_step(u8 *moby, u8 *goal, s32 direction) {
    u8 *walker;
    f32 matrix[16];
    f32 surface_down[4];
    f32 tilt[12];
    f32 *matrix_ptr;
    f32 v3[4];
    f32 move_target[4];
    f32 top[4];
    f32 bottom[4];

    walker = ((u8 * (*)(u8 *))moby_get_walker)(moby);
    if (walker == 0) {
        return 8;
    }
    if (frame_counter != *(s32 *)(walker + 0xBC)) {
        matrix_transpose_rotation(matrix, moby + 0xC0);
        matrix_ptr = matrix;
        walker_frame_surface_normal(moby, (u8 *)surface_down, 0);
        matrix_tilt_away_from(moby + 0xC0, surface_down, tilt);
        vec_rotate_by_matrix(walker + 0xA0, walker + 0xA0, tilt);
        *(s32 *)(walker + 0x98) = *(s32 *)(walker + 0x94);
        *(s32 *)(walker + 0x94) = 0;
        func_L01_0045B908(moby, walker);
        walker_save_position(moby, walker);
        if (frame_counter - *(s32 *)(walker + 0xBC) >= 2 || *(s32 *)(walker + 0xBC) == 0) {
            walker_frame_probe_ground(moby, walker);
            *(s32 *)(walker + 0xB4) = 0;
            *(u8 *)(walker + 0xEA) = 0xFF;
            /* Sets every state bit except bit 1, unlike the other walkers, which clear that bit. */
            *(s32 *)(walker + 0x9C) |= -3;
            qzero(walker + 0xA0);
        }
        *(s32 *)(walker + 0xBC) = frame_counter;
        walker_frame_steer(moby, walker, goal, direction, v3, move_target, matrix_ptr);
        walker_frame_apply_velocity(moby, walker, move_target, matrix_ptr);
        walker_frame_check_ground(moby, walker, goal, matrix_ptr);
        if (*(s32 *)(walker + 0x38) & 0x400) {
            return *(s32 *)(walker + 0x94);
        }
        vec_set_length(0.1f, top, moby + 0xE0);
        vec_set_length(-3.0f, bottom, moby + 0xE0);
        vec_add_ba(top, top, moby + 0x10);
        vec_add_ba(bottom, bottom, moby + 0x10);
        if (vec3_dot(coll_result + 0x40, moby + 0xE0) > 0.7f) {
            if (coll_line(top, bottom, 2, moby, 0) != 0) {
                *(vu0_q *)(moby + 0x10) = *(vu0_q *)(coll_result + 0x20);
            }
        }
    }
    return *(s32 *)(walker + 0x94);
}
/* localdecomp:end func_L01_0045D248 */

LINKER_REMNANT("asm/levels", func_L01_0045D4A8);

/* localdecomp:start func_L01_0045D4B8 */
#include "vu0.h"

extern void vec_set_length(f32, void *, void *);
extern s32 coll_line(void *, void *, s32, u8 *, s32);
extern void vec_scale(void *, void *, float);
extern u8 coll_result_0045D4B8[];

/* Writes the normal of the surface under the moby, along its up axis, or the reverse of that
   axis when nothing is there; when keep_sign is 0 the result is negated. */
void walker_frame_surface_normal(u8 *moby, u8 *out, s32 keep_sign) {
    f32 top[4];
    f32 bottom[4];

    vec_set_length(0.4f, top, moby + 0xE0);
    vec_set_length(-3.0f, bottom, moby + 0xE0);
    vec_add_ba(top, top, moby + 0x10);
    vec_add_ba(bottom, bottom, moby + 0x10);
    if (coll_line(top, bottom, 2, moby, 0) != 0) {
        vec_set_length(1.0f, out, coll_result_0045D4B8 + 0x40);
    } else {
        vec_set_length(-1.0f, out, moby + 0xE0);
    }
    if (keep_sign == 0) {
        vec_scale((f32 *)out, (f32 *)out, -1.0f);
    }
}
/* localdecomp:end func_L01_0045D4B8 */

/* localdecomp:start func_L01_0045D5C0 */
extern void vec_set_length(f32, void *, void *);
extern void vec_set_length_0045D5C0(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern s32 coll_line(void *, void *, s32, u8 *, s32);
extern void walker_frame_surface_normal(u8 *, u8 *, s32);
extern u8 coll_result_0045D5C0[];

/* Probes the ground along the moby's own up direction and records its signed height relative to
   the moby (-1000 when nothing is found), its moby and normal. */
void walker_frame_probe_ground(u8 *moby, u8 *walker) {
    f32 up[4] __attribute__((aligned(16)));
    f32 top[4] __attribute__((aligned(16)));
    f32 bottom[4] __attribute__((aligned(16)));
    f32 to_hit[4] __attribute__((aligned(16)));
    f32 unit_up[4] __attribute__((aligned(16)));
    u8 *hit;

    walker_frame_surface_normal(moby, (u8 *)up, 1);
    vec_set_length(*(f32 *)(walker + 8) + 0.1f, top, up);
    vec_set_length(-*(f32 *)(walker + 0xC) - 0.1f, bottom, up);
    vec_add_ba(top, top, moby + 0x10);
    vec_add_ba(bottom, bottom, moby + 0x10);
    if (coll_line(top, bottom, 0, moby, 0) != 0) {
        vec_set_length(1.0f, unit_up, up);
        vec_sub_ba(to_hit, coll_result_0045D5C0 + 0x20, moby + 0x10);
        *(f32 *)(walker + 0x90) = vec3_dot(unit_up, to_hit);
        hit = coll_result_0045D5C0;
        *(s32 *)(walker + 0x88) = *(s32 *)(hit + 0x18);
        *(s32 *)(walker + 0x8C) = *(s32 *)(hit + 0x1C);
        *(s32 *)(walker + 0xD8) = -1;
        vec_set_length_0045D5C0(walker + 0x50, hit + 0x40, 1.0f);
    } else {
        *(f32 *)(walker + 0x90) = -1000.0f;
        *(s32 *)(walker + 0xD8) = -1;
        *(s32 *)(walker + 0x88) = 0;
        *(s32 *)(walker + 0x8C) = 0;
        qzero(walker + 0x50);
    }
}
/* localdecomp:end func_L01_0045D5C0 */

/* localdecomp:start func_L01_0045D728 */
extern f32 vec_length_xy(u8 *);
extern void matrix_invert_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 fast_atan2(f32, f32);

/* Returns the angle between a direction and the moby's up axis, from the direction brought into
   the moby's frame. */
f32 moby_slope_of_normal(u8 *moby, void *normal) {
    f32 local[4];
    f32 inverse[12];
    matrix_invert_rotation(inverse, moby + 192);
    vec_rotate_by_matrix(local, normal, inverse);
    return fast_atan2(local[2], ((f32 (*)(void *))vec_length_xy)(local));
}
/* localdecomp:end func_L01_0045D728 */

/* localdecomp:start func_L01_0045D788 */

extern f32 walker_frame_turn_0045D788(char *, char *, vu0_v4 *, int);
extern f32 moby_relative_yaw_abs(u8 *, void *, void *);
extern f32 vec_distance(void *, void *);
extern void moby_axis_vector(u8 *, void *, f32);
extern void vec_set_length(f32, void *, void *);
extern void moby_vec_set_vertical_0045D788(u8 *, void *, void *, f32, void *);
extern f32 vec3_dot(void *, void *);
extern void vec_clamp_length(void *, f32);
extern f32 moby_vec_horizontal_length_0045D788(u8 *, void *, void *);
extern void moby_offset_along_gravity(u8 *, void *, void *, f32);
extern f32 vec_moby_space_z(u8 *, u8 *, void *);
extern void approach_eased_speed(f32 *, f32, f32, f32, f32);

/* Steering for a walker in its own frame: turns towards direction, sets the wanted velocity
   (stopping short of goal), accelerates or brakes towards it and applies gravity or the landing.
   e and f are unused. */
void walker_frame_steer(u8 *moby, u8 *walker, u8 *goal, s32 direction, void *e, void *f, void *frame) {
    vu0_v4 wanted_velocity;
    vu0_v4 velocity_change;
    f32 up_speed;
    f32 facing_error;
    f32 speed;

    if (!(*(s32 *)(walker + 0x38) & 0x10)) {
        walker_frame_turn_0045D788((char *)moby, (char *)walker, (vu0_v4 *)direction, (int)frame);
    }
    facing_error = 0.0f;
    if (!(*(s32 *)(walker + 0x38) & 0x10)) {
        facing_error = moby_relative_yaw_abs(moby, (void *)direction, frame);
    }
    if (*(f32 *)(walker + 0x30) < facing_error) {
        qzero(&wanted_velocity);
        *(s32 *)(walker + 0x9C) |= 2;
    } else {
        *(s32 *)(walker + 0x9C) &= ~2;
        *(f32 *)(walker + 0xCC) = vec_distance(moby + 0x10, goal);
        if (*(f32 *)(walker + 0xCC) <= *(f32 *)(walker + 0x34)) {
            qzero(&wanted_velocity);
        } else {
            speed = sqrt_asm((*(f32 *)(walker + 0xCC) - *(f32 *)(walker + 0x34)) * 2.0f * *(f32 *)(walker + 0x24));
            if (*(f32 *)(walker + 0x28) < speed) {
                speed = *(f32 *)(walker + 0x28);
            }
            moby_axis_vector(moby, &wanted_velocity, speed);
        }
        if (*(s32 *)(walker + 0x38) & 0x10) {
            vec_set_length(sqrt_asm((*(f32 *)(walker + 0xCC) - *(f32 *)(walker + 0x34)) * 2.0f * *(f32 *)(walker + 0x24)), &wanted_velocity, (void *)direction);
        }
    }
    vec_sub_ab(&velocity_change, &wanted_velocity, walker + 0xA0);
    moby_vec_set_vertical_0045D788(moby, &velocity_change, &velocity_change, 0.0f, frame);
    if (0.0f < vec3_dot(&wanted_velocity, walker + 0xA0)) {
        vec_clamp_length(&velocity_change, *(f32 *)(walker + 0x20));
    } else {
        vec_clamp_length(&velocity_change, *(f32 *)(walker + 0x24));
    }
    vec_add_ab(walker + 0xA0, walker + 0xA0, &velocity_change);
    *(f32 *)(walker + 0xB0) = moby_vec_horizontal_length_0045D788(moby, walker + 0xA0, frame);
    if (!(*(s32 *)(walker + 0x38) & 4)) {
        if (*(f32 *)(walker + 0x90) < 0.0f) {
            moby_offset_along_gravity(moby, walker + 0xA0, walker + 0xA0, *(f32 *)(walker + 0x2C));
            if (*(s16 *)(walker + 0xC0) == 0) {
                *(s32 *)(walker + 0x94) |= 0x20;
            }
        } else {
            up_speed = vec_moby_space_z(moby, walker + 0xA0, frame);
            if (*(f32 *)(walker + 0x90) < up_speed) {
                up_speed = *(f32 *)(walker + 0x90);
            } else if (up_speed < 0.0f) {
                up_speed = 0.0f;
            }
            approach_eased_speed(&up_speed, *(f32 *)(walker + 0x90), 0.016f, 0.016f, 1.0f);
            moby_vec_set_vertical_0045D788(moby, walker + 0xA0, walker + 0xA0, up_speed, frame);
        }
    }
}
/* localdecomp:end func_L01_0045D788 */

/* localdecomp:start func_L01_0045DA60 */
#include "vu0.h"
extern vu0_q walker_saved_position[] __attribute__((section(".sdata")));
extern s32 walker_frame_collide_sphere(u8 *, u8 *);
extern f32 moby_vec_horizontal_length(void *, void *, s32);
extern void moby_vec_set_horizontal_length(void *, void *, void *, s32, f32);
extern void moby_add_local_offset(void *, void *, f32, f32, f32);
extern void moby_vec_set_vertical(void *, void *, void *, f32, s32);

/* Adds the velocity, collides in up to 8 passes, limits the velocity to its speed, lifts the
   moby onto the ground and counts blocked frames, all in the moby's frame. */
void walker_frame_apply_velocity(u8 *moby, u8 *walker, void *move_target, void *frame) {
    f32 start_position[4];
    s32 frame_address = (s32)frame;
    s32 hit = 0;
    s32 hit_any = 0;
    s32 pass;
    f32 moved;

    vec_add_ab(moby + 0x10, moby + 0x10, walker + 0xA0);
    *(vu0_q *)start_position = *(vu0_q *)(moby + 0x10);
    *(s32 *)(walker + 0x84) = 0;
    qzero(walker + 0x60);
    for (pass = 0; pass < 8; pass++) {
        hit |= walker_frame_collide_sphere(moby, walker);
        hit_any |= hit;
        if (hit == 0) {
            break;
        }
    }
    if (hit_any != 0) {
        vec_sub_ab(walker + 0xA0, moby + 0x10, walker_saved_position);
        moved = moby_vec_horizontal_length(moby, walker + 0xA0, frame_address);
        if (*(f32 *)(walker + 0xB0) < moved) {
            moby_vec_set_horizontal_length(moby, walker + 0xA0, walker + 0xA0, frame_address, *(f32 *)(walker + 0xB0));
        } else {
            *(f32 *)(walker + 0xB0) = moved;
        }
        if (0.0f < *(f32 *)(walker + 0x90)) {
            moby_add_local_offset(moby, moby + 0x10, 0.0f, 0.0f, *(f32 *)(walker + 0x90));
            moby_vec_set_vertical(moby, walker + 0xA0, walker + 0xA0, 0.0f, frame_address);
        }
        if (*(f32 *)(walker + 0xB0) < *(f32 *)(walker + 0x28) * 0.5f) {
            *(s32 *)(walker + 0x80) = *(s32 *)(walker + 0x80) + 1;
        } else {
            *(s32 *)(walker + 0x80) = 0;
        }
    } else {
        *(s32 *)(walker + 0x80) = 0;
    }
    vec_sub_ab(walker + 0x70, moby + 0x10, start_position);
}
/* localdecomp:end func_L01_0045DA60 */

/* localdecomp:start func_L01_0045DBF0 */
extern void walker_frame_probe_ground(u8 *, u8 *);
extern f32 moby_slope_of_normal(u8 *, void *);
extern u8 *moby_reaction_vars(u8 *);
extern void walker_restore_position(u8 *, u8 *);
extern void walker_frame_surface_normal(u8 *, u8 *, s32);
extern f32 vec_moby_space_z(u8 *, u8 *, void *);
extern void moby_add_local_offset(void *, void *, f32, f32, f32);
extern f32 vec_distance(void *, void *);
extern u8 coll_hit_point_l01[];
extern s32 level_current;

/* Ground checks for a walker in its own frame: flags drops, too steep or flagged ground (undoing
   the step), updates the grounded and airborne counts and sets the arrived flag near goal. */
void walker_frame_check_ground(u8 *moby, u8 *walker, u8 *goal, void *frame) {
    f32 up[4];
    f32 top[4];
    f32 bottom[4];
    f32 to_hit[4];
    f32 unit_up[4];
    s32 blocked;
    s32 same_ground;
    u8 *zone;
    u8 *position;
    f32 value;

    blocked = 0;
    walker_frame_probe_ground(moby, walker);
    if (*(f32 *)(walker + 8) < fabs_asm(*(f32 *)(walker + 0x90))) {
        if (level_current != 0x16 && level_current != 0xD && *(s16 *)(moby + 0xAA) != 0x16E5) {
            blocked = 1;
            *(s32 *)(walker + 0x94) |= 2;
        }
    }
    if (((*(u8 *)(walker + 0x38) ^ 1) & 1) && *(s16 *)(walker + 0xC2) < 5) {
        if (*(f32 *)(walker + 0x90) < -*(f32 *)(walker + 0xC)) {
            blocked = 1;
            *(s32 *)(walker + 0x94) |= 1;
        }
    }
    if (*(s16 *)(walker + 0xC0) != 0) {
        value = moby_slope_of_normal(moby, walker + 0x50);
        if (*(f32 *)(walker + 0x10) < value) {
            blocked = 1;
            *(s32 *)(walker + 0x94) |= 4;
        }
    }
    if (*(s32 *)(walker + 0xD8) != -1 && *(s16 *)(walker + 0xC0) != 0) {
        zone = moby_reaction_vars(moby);
        if (zone != 0 && *(u8 *)(zone + 0x49) != 0 && *(u16 *)(zone + 0x4A) != 0 &&
            ((*(u16 *)(zone + 0x4A) >> *(s32 *)(walker + 0xD8)) & 1)) {
            blocked = 1;
            *(s32 *)(walker + 0x94) |= 0x200;
        }
    }
    if (blocked) {
        walker_restore_position(moby, walker);
        walker_frame_probe_ground(moby, walker);
    }
    same_ground = 1;
    walker_frame_surface_normal(moby, (u8 *)up, 1);
    vec_set_length(0.05f, top, up);
    vec_set_length(-*(f32 *)(walker + 0xC) - 0.1f, bottom, up);
    vec_add_ba(top, top, moby + 0x10);
    vec_add_ba(bottom, bottom, moby + 0x10);
    if (coll_line(top, bottom, 0, moby, 0) != 0) {
        vec_set_length(1.0f, unit_up, up);
        vec_sub_ba(to_hit, coll_hit_point_l01, moby + 0x10);
        if (vec3_dot(unit_up, to_hit) != *(f32 *)(walker + 0x90)) {
            same_ground = 0;
        }
    } else {
        same_ground = 0;
    }
    if (same_ground == 0) {
        value = vec_moby_space_z(moby, walker + 0xA0, frame);
        position = moby + 0x10;
        if (value <= *(f32 *)(walker + 0x90)) {
            moby_add_local_offset(moby, position, 0.0f, 0.0f, -*(f32 *)(walker + 0x90));
        }
        *(s16 *)(walker + 0xC2) = 0;
        *(s16 *)(walker + 0xC0) = *(s16 *)(walker + 0xC0) + 1;
    } else {
        position = moby + 0x10;
        if (*(f32 *)(walker + 0x90) < -*(f32 *)(walker + 0xC)) {
            *(s16 *)(walker + 0xC0) = 0;
            *(s16 *)(walker + 0xC2) = *(s16 *)(walker + 0xC2) + 1;
        }
    }
    value = vec_distance(position, goal);
    *(f32 *)(walker + 0xCC) = value;
    if (value <= *(f32 *)(walker + 0x34)) {
        *(s32 *)(walker + 0x94) |= 0x80;
    }
}
/* localdecomp:end func_L01_0045DBF0 */

/* localdecomp:start func_L01_0045DF48 */
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern u8 coll_result[];

/* One collision pass in the moby's frame: tests the walker's body sphere, and on a touch records
   the contact and pushes the moby out. Returns whether it did. */
s32 walker_frame_collide_sphere(u8 *moby, u8 *walker) {
    f32 center[4];
    f32 offset[4];
    f32 local_offset[4];
    u8 *hit;

    *(vu0_q *)local_offset = 0;
    local_offset[2] = *(f32 *)(walker + 4) + *(f32 *)walker;
    *(vu0_q *)offset = *(vu0_q *)local_offset;
    vec_rotate_by_matrix(offset, offset, moby + 0xC0);
    vec_add_ba(center, moby + 0x10, offset);
    if (coll_sphere_push(center, *(s32 *)(walker + 0x38) & 2, moby, *(f32 *)walker) != 0) {
        hit = coll_result;
        *(s32 *)(walker + 0x84) = *(s32 *)(hit + 0x18);
        *(vu0_q *)(walker + 0x60) = *(vu0_q *)(hit + 0x20);
        *(vu0_q *)center = *(vu0_q *)(hit + 0x30);
        vec_sub_ab(moby + 0x10, center, offset);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0045DF48 */

/* localdecomp:start func_L01_0045E010 */
#include "vu0.h"

extern float moby_relative_yaw(void*,void*,int);
extern float angle_approach(void*,void*,int,float,float,float,float);
extern void mat3_from_euler_vu0(void*,void*);
extern void matrix_multiply(void*,void*,void*);
/* Turns the moby about its up axis towards a direction with fixed turn limits, and returns how
   much of the turn is left over. */
float walker_frame_turn(char *moby,char *walker,vu0_v4 *direction,int frame) {
 vu0_v4 vector; float rotation[12] __attribute__((aligned(16)));int turned;float turn;
 vector=*direction;
 turn=moby_relative_yaw(moby,&vector,frame);
 turned=0;
 angle_approach(&turned,walker+0xb4,0,turn,0.005026548635214567f,0.005026548635214567f,0.3574434518814087f);
 qzero(&vector);
 vector.z=*(float*)(walker+0xb4);
 mat3_from_euler_vu0(rotation,&vector);
 matrix_multiply(moby+0xc0,moby+0xc0,rotation);
 return fabs_asm(turn)-fabs_asm(*(float*)(walker+0xb4));
}
/* localdecomp:end func_L01_0045E010 */

/* localdecomp:start func_L01_0045E0D8 */
#include "vu0.h"

extern void vec_set_length(f32, void *, void *);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, float);
extern f32 vec_length(void *);
extern void front_mat3_from_quat(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void copy_memory_aligned(void *, void *, s32);

/* Tilts a matrix a small step so that its third row moves towards the given direction, using a
   quaternion built from their cross product; also copies the rotation to out if that is given. */
void matrix_tilt_towards(void *matrix, void *direction, void *out) {
    f32 rotation[12];
    f32 quaternion[4];
    f32 unit[4];
    f32 one = 1.0f;
    f32 length;

    vec_set_length(one, unit, direction);
    vec3_cross(quaternion, unit, (u8 *)matrix + 0x20);
    vec_scale(quaternion, quaternion, 0.05f);
    length = vec_length(quaternion);
    quaternion[3] = -sqrt_asm(one - length * length);
    front_mat3_from_quat(quaternion, rotation);
    matrix_multiply(matrix, rotation, matrix);
    if (out != 0) {
        copy_memory_aligned(out, rotation, 0x30);
    }
}
/* localdecomp:end func_L01_0045E0D8 */

/* localdecomp:start func_L01_0045E1B8 */
extern void vec_scale(void *, void *, float);
extern void matrix_tilt_towards(void *, void *, void *);
void matrix_tilt_towards(void *a0, void *a1, void *a2);

/* from rac2-decomp's func_002B03B8, renamed */
/* Calls matrix_tilt_towards with the direction negated. */
void matrix_tilt_away_from(void *matrix, void *direction, void *out) {
    float negated[4];
    vec_scale(negated, direction, -1.0f);
    matrix_tilt_towards(matrix, negated, out);
}
/* localdecomp:end func_L01_0045E1B8 */
