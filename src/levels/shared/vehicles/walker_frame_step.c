#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/variants/levels/shared/vehicles/walker_frame_step.h"
#include "structs/moby.h"
#include "structs/shared_enemies_records.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/shared_vehicles_records.h"
#include "structs/vehicles_types.h"
#include "structs/globals_gameplay.h"
#include "structs/enemy.h"


/* localdecomp:start func_L01_0045D248 */
extern struct WalkerRecord *moby_get_walker(struct Moby *);
extern s32 frame_counter;
extern void matrix_transpose_rotation(void *, void *);
extern void walker_frame_surface_normal(struct Moby *, u8 *, s32);
extern void matrix_tilt_away_from(void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void check_moby_ground_mover(struct Moby *, struct WalkerRecord *);
extern void walker_save_position(struct Moby *, struct WalkerRecord *);
extern void walker_frame_probe_ground(struct Moby *, struct WalkerRecord *);
extern void walker_frame_steer(struct Moby *, struct WalkerRecord *, struct HeroPosition *, s32, void *, void *, void *);
extern void walker_frame_apply_velocity(struct Moby *, struct WalkerRecord *, void *, void *);
extern void walker_frame_check_ground(struct Moby *, struct WalkerRecord *, struct HeroPosition *, void *);
extern void vec_set_length(f32, void *, void *);
extern f32 vec3_dot(void *, void *);
extern u8 coll_result[];
extern s32 coll_line(void *, void *, s32, struct Moby *, s32);


/* One frame of a walker that moves in its own frame and tilts to the surface under it: realigns
   the moby, then steers, moves, collides and checks the ground. Returns the status flags, or 8
   without a walker. */
s32 walker_frame_step(struct Moby *moby, struct HeroPosition *goal, s32 direction) {
    struct WalkerRecord *walker;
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
    if (frame_counter != walker->last_frame) {
        matrix_transpose_rotation(matrix, moby->matrix);
        matrix_ptr = matrix;
        walker_frame_surface_normal(moby, (u8 *)surface_down, 0);
        matrix_tilt_away_from(moby->matrix, surface_down, tilt);
        vec_rotate_by_matrix(&walker->velocity, &walker->velocity, tilt);
        walker->last_status = walker->status;
        walker->status = 0;
        check_moby_ground_mover(moby, walker);
        walker_save_position(moby, walker);
        if (frame_counter - walker->last_frame >= 2 || walker->last_frame == 0) {
            walker_frame_probe_ground(moby, walker);
            *(s32 *)&walker->turn_speed = 0;
            walker->unk_EA = 0xFF;
            /* Sets every state bit except bit 1, unlike the other walkers, which clear that bit. */
            walker->state |= -3;
            qzero(&walker->velocity);
        }
        walker->last_frame = frame_counter;
        walker_frame_steer(moby, walker, goal, direction, v3, move_target, matrix_ptr);
        walker_frame_apply_velocity(moby, walker, move_target, matrix_ptr);
        walker_frame_check_ground(moby, walker, goal, matrix_ptr);
        if (walker->flags & 0x400) {
            return walker->status;
        }
        vec_set_length(0.1f, top, &moby->matrix[2]);
        vec_set_length(-3.0f, bottom, &moby->matrix[2]);
        vec_add_ba(top, top, &moby->position);
        vec_add_ba(bottom, bottom, &moby->position);
        if (vec3_dot(coll_result + 0x40, &moby->matrix[2]) > 0.7f) {
            if (coll_line(top, bottom, 2, moby, 0) != 0) {
                *(vu0_q *)&moby->position = *(vu0_q *)&((struct CollResult *)coll_result)->pos;
            }
        }
    }
    return walker->status;
}
/* localdecomp:end func_L01_0045D248 */

LINKER_REMNANT("asm/levels", func_L01_0045D4A8);

/* localdecomp:start func_L01_0045D4B8 */
#include "vu0.h"

extern void vec_scale(void *, void *, float);
extern u8 coll_result_0045D4B8[];

/* Writes the normal of the surface under the moby, along its up axis, or the reverse of that
   axis when nothing is there; when keep_sign is 0 the result is negated. */
void walker_frame_surface_normal(struct Moby *moby, u8 *out, s32 keep_sign) {
    f32 top[4];
    f32 bottom[4];

    vec_set_length(0.4f, top, &moby->matrix[2]);
    vec_set_length(-3.0f, bottom, &moby->matrix[2]);
    vec_add_ba(top, top, &moby->position);
    vec_add_ba(bottom, bottom, &moby->position);
    if (coll_line(top, bottom, 2, moby, 0) != 0) {
        vec_set_length(1.0f, out, coll_result_0045D4B8 + 0x40);
    } else {
        vec_set_length(-1.0f, out, &moby->matrix[2]);
    }
    if (keep_sign == 0) {
        vec_scale(out, out, -1.0f);
    }
}
/* localdecomp:end func_L01_0045D4B8 */

/* localdecomp:start func_L01_0045D5C0 */
extern void vec_set_length_0045D5C0(void *, void *, f32);
extern u8 coll_result_0045D5C0[];

/* Probes the ground along the moby's own up direction and records its signed height relative to
   the moby (-1000 when nothing is found), its moby and normal. */
void walker_frame_probe_ground(struct Moby *moby, struct WalkerRecord *walker) {
    f32 up[4] __attribute__((aligned(16)));
    f32 top[4] __attribute__((aligned(16)));
    f32 bottom[4] __attribute__((aligned(16)));
    f32 to_hit[4] __attribute__((aligned(16)));
    f32 unit_up[4] __attribute__((aligned(16)));
    struct CollResult *hit;

    walker_frame_surface_normal(moby, (u8 *)up, 1);
    vec_set_length(walker->step_up + 0.1f, top, up);
    vec_set_length(-walker->step_down - 0.1f, bottom, up);
    vec_add_ba(top, top, &moby->position);
    vec_add_ba(bottom, bottom, &moby->position);
    if (coll_line(top, bottom, 0, moby, 0) != 0) {
        vec_set_length(1.0f, unit_up, up);
        vec_sub_ba(to_hit, coll_result_0045D5C0 + 0x20, &moby->position);
        walker->ground_z = vec3_dot(unit_up, to_hit);
        hit = coll_result_0045D5C0;
        walker->ground_moby = (s32)hit->moby;
        walker->ground_surface = hit->surface;
        walker->ground_material = -1;
        vec_set_length_0045D5C0(&walker->ground_normal, &hit->normal, 1.0f);
    } else {
        walker->ground_z = -1000.0f;
        walker->ground_material = -1;
        walker->ground_moby = 0;
        walker->ground_surface = 0;
        qzero(&walker->ground_normal);
    }
}
/* localdecomp:end func_L01_0045D5C0 */

/* localdecomp:start func_L01_0045D728 */
extern f32 vec_length_xy(u8 *);
extern void matrix_invert_rotation(void *, void *);
extern f32 fast_atan2(f32, f32);

/* Returns the angle between a direction and the moby's up axis, from the direction brought into
   the moby's frame. */
f32 moby_slope_of_normal(struct Moby *moby, void *normal) {
    f32 local[4];
    f32 inverse[12];
    matrix_invert_rotation(inverse, moby->matrix);
    vec_rotate_by_matrix(local, normal, inverse);
    return fast_atan2(local[2], ((f32 (*)(void *))vec_length_xy)(local));
}
/* localdecomp:end func_L01_0045D728 */

/* localdecomp:start func_L01_0045D788 */

extern f32 walker_frame_turn_0045D788(char *, char *, vu0_v4 *, int);
extern f32 moby_relative_yaw_abs(struct Moby *, void *, void *);
extern f32 vec_distance(void *, void *);
extern void moby_axis_vector(struct Moby *, void *, f32);
extern void moby_vec_set_vertical_0045D788(struct Moby *, void *, void *, f32, void *);
extern void vec_clamp_length(void *, f32);
extern f32 moby_vec_horizontal_length_0045D788(struct Moby *, void *, void *);
extern void moby_offset_along_gravity(struct Moby *, void *, void *, f32);
extern f32 vec_moby_space_z(struct Moby *, u8 *, void *);
extern void approach_eased_speed(f32 *, f32, f32, f32, f32);

/* Steering for a walker in its own frame: turns towards direction, sets the wanted velocity
   (stopping short of goal), accelerates or brakes towards it and applies gravity or the landing.
   e and f are unused. */
void walker_frame_steer(struct Moby *moby, struct WalkerRecord *walker, struct HeroPosition *goal, s32 direction, void *e, void *f, void *frame) {
    vu0_v4 wanted_velocity;
    vu0_v4 velocity_change;
    f32 up_speed;
    f32 facing_error;
    f32 speed;

    if (!(walker->flags & 0x10)) {
        walker_frame_turn_0045D788((char *)moby, (char *)walker, (vu0_v4 *)direction, (int)frame);
    }
    facing_error = 0.0f;
    if (!(walker->flags & 0x10)) {
        facing_error = moby_relative_yaw_abs(moby, (void *)direction, frame);
    }
    if (walker->turn_limit < facing_error) {
        qzero(&wanted_velocity);
        walker->state |= 2;
    } else {
        walker->state &= ~2;
        walker->goal_distance = vec_distance(&moby->position, goal);
        if (walker->goal_distance <= walker->stop_distance) {
            qzero(&wanted_velocity);
        } else {
            speed = sqrt_asm((walker->goal_distance - walker->stop_distance) * 2.0f * walker->brake);
            if (walker->max_speed < speed) {
                speed = walker->max_speed;
            }
            moby_axis_vector(moby, &wanted_velocity, speed);
        }
        if (walker->flags & 0x10) {
            vec_set_length(sqrt_asm((walker->goal_distance - walker->stop_distance) * 2.0f * walker->brake), &wanted_velocity, (void *)direction);
        }
    }
    vec_sub_ab(&velocity_change, &wanted_velocity, &walker->velocity);
    moby_vec_set_vertical_0045D788(moby, &velocity_change, &velocity_change, 0.0f, frame);
    if (0.0f < vec3_dot(&wanted_velocity, &walker->velocity)) {
        vec_clamp_length(&velocity_change, walker->accel);
    } else {
        vec_clamp_length(&velocity_change, walker->brake);
    }
    vec_add_ab(&walker->velocity, &walker->velocity, &velocity_change);
    walker->speed = moby_vec_horizontal_length_0045D788(moby, &walker->velocity, frame);
    if (!(walker->flags & 4)) {
        if (walker->ground_z < 0.0f) {
            moby_offset_along_gravity(moby, &walker->velocity, &walker->velocity, walker->gravity);
            if (walker->ground_frames == 0) {
                walker->status |= 0x20;
            }
        } else {
            up_speed = vec_moby_space_z(moby, &walker->velocity, frame);
            if (walker->ground_z < up_speed) {
                up_speed = walker->ground_z;
            } else if (up_speed < 0.0f) {
                up_speed = 0.0f;
            }
            approach_eased_speed(&up_speed, walker->ground_z, 0.016f, 0.016f, 1.0f);
            moby_vec_set_vertical_0045D788(moby, &walker->velocity, &walker->velocity, up_speed, frame);
        }
    }
}
/* localdecomp:end func_L01_0045D788 */

/* localdecomp:start func_L01_0045DA60 */
#include "vu0.h"
extern vu0_q walker_saved_position[] __attribute__((section(".sdata")));
extern s32 walker_frame_collide_sphere(struct Moby *, struct WalkerRecord *);
extern f32 moby_vec_horizontal_length(void *, void *, s32);
extern void moby_vec_set_horizontal_length(void *, void *, void *, s32, f32);
extern void moby_add_local_offset(void *, void *, f32, f32, f32);
extern void moby_vec_set_vertical(void *, void *, void *, f32, s32);

/* Adds the velocity, collides in up to 8 passes, limits the velocity to its speed, lifts the
   moby onto the ground and counts blocked frames, all in the moby's frame. */
void walker_frame_apply_velocity(struct Moby *moby, struct WalkerRecord *walker, void *move_target, void *frame) {
    f32 start_position[4];
    s32 frame_address = (s32)frame;
    s32 hit = 0;
    s32 hit_any = 0;
    s32 pass;
    f32 moved;

    vec_add_ab(&moby->position, &moby->position, &walker->velocity);
    *(vu0_q *)start_position = *(vu0_q *)&moby->position;
    walker->contact_moby = 0;
    qzero(&walker->contact);
    for (pass = 0; pass < 8; pass++) {
        hit |= walker_frame_collide_sphere(moby, walker);
        hit_any |= hit;
        if (hit == 0) {
            break;
        }
    }
    if (hit_any != 0) {
        vec_sub_ab(&walker->velocity, &moby->position, walker_saved_position);
        moved = moby_vec_horizontal_length(moby, &walker->velocity, frame_address);
        if (walker->speed < moved) {
            moby_vec_set_horizontal_length(moby, &walker->velocity, &walker->velocity, frame_address, walker->speed);
        } else {
            walker->speed = moved;
        }
        if (0.0f < walker->ground_z) {
            moby_add_local_offset(moby, &moby->position, 0.0f, 0.0f, walker->ground_z);
            moby_vec_set_vertical(moby, &walker->velocity, &walker->velocity, 0.0f, frame_address);
        }
        if (walker->speed < walker->max_speed * 0.5f) {
            walker->blocked_frames = walker->blocked_frames + 1;
        } else {
            walker->blocked_frames = 0;
        }
    } else {
        walker->blocked_frames = 0;
    }
    vec_sub_ab(&walker->push, &moby->position, start_position);
}
/* localdecomp:end func_L01_0045DA60 */

/* localdecomp:start func_L01_0045DBF0 */
extern f32 moby_slope_of_normal(struct Moby *, void *);
extern struct HitReaction *moby_reaction_vars(struct Moby *);
extern void walker_restore_position(struct Moby *, struct WalkerRecord *);
extern u8 coll_hit_point_l01[];
extern s32 level_current;

/* Ground checks for a walker in its own frame: flags drops, too steep or flagged ground (undoing
   the step), updates the grounded and airborne counts and sets the arrived flag near goal. */
void walker_frame_check_ground(struct Moby *moby, struct WalkerRecord *walker, struct HeroPosition *goal, void *frame) {
    f32 up[4];
    f32 top[4];
    f32 bottom[4];
    f32 to_hit[4];
    f32 unit_up[4];
    s32 blocked;
    s32 same_ground;
    struct HitReaction *zone;
    u8 *position;
    f32 value;

    blocked = 0;
    walker_frame_probe_ground(moby, walker);
    if (walker->step_up < fabs_asm(walker->ground_z)) {
        if (level_current != 0x16 && level_current != 0xD && moby->oclass != 0x16E5) {
            blocked = 1;
            walker->status |= 2;
        }
    }
    if ((((u8)walker->flags ^ 1) & 1) && walker->air_frames < 5) {
        if (walker->ground_z < -walker->step_down) {
            blocked = 1;
            walker->status |= 1;
        }
    }
    if (walker->ground_frames != 0) {
        value = moby_slope_of_normal(moby, &walker->ground_normal);
        if (walker->max_slope < value) {
            blocked = 1;
            walker->status |= 4;
        }
    }
    if (walker->ground_material != -1 && walker->ground_frames != 0) {
        zone = moby_reaction_vars(moby);
        if (zone != 0 && zone->checks_ground != 0 && zone->lethal_materials != 0 &&
            ((zone->lethal_materials >> walker->ground_material) & 1)) {
            blocked = 1;
            walker->status |= 0x200;
        }
    }
    if (blocked) {
        walker_restore_position(moby, walker);
        walker_frame_probe_ground(moby, walker);
    }
    same_ground = 1;
    walker_frame_surface_normal(moby, (u8 *)up, 1);
    vec_set_length(0.05f, top, up);
    vec_set_length(-walker->step_down - 0.1f, bottom, up);
    vec_add_ba(top, top, &moby->position);
    vec_add_ba(bottom, bottom, &moby->position);
    if (coll_line(top, bottom, 0, moby, 0) != 0) {
        vec_set_length(1.0f, unit_up, up);
        vec_sub_ba(to_hit, coll_hit_point_l01, &moby->position);
        if (vec3_dot(unit_up, to_hit) != walker->ground_z) {
            same_ground = 0;
        }
    } else {
        same_ground = 0;
    }
    if (same_ground == 0) {
        value = vec_moby_space_z(moby, &walker->velocity, frame);
        position = &moby->position;
        if (value <= walker->ground_z) {
            moby_add_local_offset(moby, position, 0.0f, 0.0f, -walker->ground_z);
        }
        walker->air_frames = 0;
        walker->ground_frames = walker->ground_frames + 1;
    } else {
        position = &moby->position;
        if (walker->ground_z < -walker->step_down) {
            walker->ground_frames = 0;
            walker->air_frames = walker->air_frames + 1;
        }
    }
    value = vec_distance(position, goal);
    walker->goal_distance = value;
    if (value <= walker->stop_distance) {
        walker->status |= 0x80;
    }
}
/* localdecomp:end func_L01_0045DBF0 */

/* localdecomp:start func_L01_0045DF48 */
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);

/* One collision pass in the moby's frame: tests the walker's body sphere, and on a touch records
   the contact and pushes the moby out. Returns whether it did. */
s32 walker_frame_collide_sphere(struct Moby *moby, struct WalkerRecord *walker) {
    f32 center[4];
    f32 offset[4];
    f32 local_offset[4];
    struct CollResult *hit;

    *(vu0_q *)local_offset = 0;
    local_offset[2] = walker->clearance + walker->radius;
    *(vu0_q *)offset = *(vu0_q *)local_offset;
    vec_rotate_by_matrix(offset, offset, moby->matrix);
    vec_add_ba(center, &moby->position, offset);
    if (coll_sphere_push(center, walker->flags & 2, moby, walker->radius) != 0) {
        hit = coll_result;
        walker->contact_moby = (s32)hit->moby;
        walker->contact = hit->pos;
        *(vu0_q *)center = *(vu0_q *)&hit->corrected;
        vec_sub_ab(&moby->position, center, offset);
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
float walker_frame_turn(struct Moby *moby,struct WalkerRecord *walker,vu0_v4 *direction,int frame) {
 vu0_v4 vector; float rotation[12] __attribute__((aligned(16)));int turned;float turn;
 vector=*direction;
 turn=moby_relative_yaw(moby,&vector,frame);
 turned=0;
 angle_approach(&turned,(s8 *)walker+0xb4,0,turn,0.005026548635214567f,0.005026548635214567f,0.3574434518814087f);
 qzero(&vector);
 vector.z=walker->turn_speed;
 mat3_from_euler_vu0(rotation,&vector);
 matrix_multiply(moby->matrix,moby->matrix,rotation);
 return fabs_asm(turn)-fabs_asm(walker->turn_speed);
}
/* localdecomp:end func_L01_0045E010 */

/* localdecomp:start func_L01_0045E0D8 */
#include "vu0.h"

extern void vec3_cross(void *, void *, void *);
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
