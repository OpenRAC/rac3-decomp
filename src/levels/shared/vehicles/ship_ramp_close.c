#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/ship_ramp_close.h"
#include "pvars/shared_collision.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "structs/shared_vehicles_records.h"
#include "structs/vector.h"
#include "pvars/florana.h"
#include "structs/globals_gameplay.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L01_003C7560 */
extern s32 frame_counter_003C7560;
extern s32 ship_ramp_close_delay_frames;
extern f32 ship_ramp_angle_accel;
extern f32 ship_ramp_angle_decel;
extern f32 ship_ramp_angle_max_speed;
extern f32 ship_ramp_extension_accel;
extern f32 ship_ramp_extension_decel;
extern f32 ship_ramp_extension_max_speed;
__asm__(".extern D_L01_001DFB40_003C7560, 16");
__asm__(".extern D_L01_001DEC34, 4");
__asm__(".extern D_L01_001DEC28_003C7560, 4");
__asm__(".extern D_L01_001DEC2C_003C7560, 4");
__asm__(".extern D_L01_001DEC24_003C7560, 4");
__asm__(".extern D_L01_001DEC44_003C7560, 4");
__asm__(".extern D_L01_001DEC48_003C7560, 4");
__asm__(".extern D_L01_001DEC40_003C7560, 4");
extern s32 ship_ramp_open(void *, void *);
extern f32 angle_approach(void *, f32, void *, s32, f32, f32, f32);
extern f32 approach_eased(f32 *, void *, f32, f32, f32, f32);

/* Raises the ship's ramp by one frame: keeps opening it for a short delay after the close was
   asked (vars +0xA4), then eases its angle and extension back to 0. Returns 1 when both are
   fully closed. */
s32 ship_ramp_close(void *ship, struct TransportVars *vars) {
    if (frame_counter_003C7560 - ship_ramp_close_delay_frames < vars->frame) {
        ship_ramp_open(ship, vars);
    } else {
        angle_approach(&vars->wanted_angle, 0.0f, &vars->goal_98, 0,
                          ship_ramp_angle_accel * 0.017453292f * 0.000400000019f,
                          ship_ramp_angle_decel * 0.017453292f * 0.000400000019f,
                          ship_ramp_angle_max_speed * 0.017453292f * 0.0200000014f);
        vars->unk_694 = vars->wanted_angle;
    }
    approach_eased(&vars->unk_6A8, vars->unk_9C, 0.0f,
                  ship_ramp_extension_accel * 0.017453292f * 0.000400000019f,
                  ship_ramp_extension_decel * 0.017453292f * 0.000400000019f,
                  ship_ramp_extension_max_speed * 0.017453292f * 0.0200000014f);
    if (vars->wanted_angle == 0.0f && vars->unk_6A8 == 0.0f) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003C7560 */

/* localdecomp:start func_L01_003C76A0 */
typedef struct {
    /* 0x000 */ char unk_00[0xC8];
    /* 0x0C8 */ f32 speed;
    /* 0x0CC */ char p1[0x5F0];
    /* 0x6BC */ s32 destination;
    /* 0x6C0 */ char p2[0x10];
    /* 0x6D0 */ s32 landing_cuboid[8];
    /* 0x6F0 */ s32 b[8];
    /* 0x710 */ s32 trigger_cuboid[4];
    /* 0x720 */ s32 arrival_path[8];
} ShipRampCloseShipDestinationVars;
extern void transport_ramp_reset_shut(void *, ShipRampCloseShipDestinationVars *);
extern s32 transport_hero_aboard(void *);
extern void ship_flight_start_003C76A0(void *, ShipRampCloseShipDestinationVars *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void transport_hide(void *, ShipRampCloseShipDestinationVars *);
extern void transport_teleport_to_cuboid(void *, ShipRampCloseShipDestinationVars *, s32);
extern void transport_ramp_open(void *, ShipRampCloseShipDestinationVars *);
extern void transport_show(void *, ShipRampCloseShipDestinationVars *);
extern f32 D_L01_001DEC80_003C76A0;
__asm__(".extern D_L01_001DEC80_003C76A0, 4");

/* Sets the ship up for the destination in vars +0x6BC. With fly_in set, an arrival path, and the
   hero not aboard, it starts the flight along that path at the lowest speed; otherwise it puts
   the ship straight on the destination cuboid and opens the ramp. */
void ship_set_destination(void *ship, ShipRampCloseShipDestinationVars *vars, s32 fly_in) {
    transport_ramp_reset_shut(ship, vars);
    if (fly_in && vars->arrival_path[vars->destination] != -1 && !transport_hero_aboard(ship)) {
        ship_flight_start_003C76A0(ship, vars, vars->arrival_path[vars->destination], vars->landing_cuboid[vars->destination], 1);
        vars->speed = D_L01_001DEC80_003C76A0 * 0.0200000014f;
        if (vars->trigger_cuboid[vars->destination] != -1) {
            moby_set_state(ship, 1, -1);
        } else {
            moby_set_state(ship, 2, -1);
        }
        transport_hide(ship, vars);
    } else {
        vars->speed = 0;
        transport_teleport_to_cuboid(ship, vars, vars->landing_cuboid[vars->destination]);
        if (vars->b[vars->destination]) {
            moby_set_state(ship, 5, -1);
        } else {
            moby_set_state(ship, 4, -1);
        }
        transport_ramp_open(ship, vars);
        transport_show(ship, vars);
    }
}
/* localdecomp:end func_L01_003C76A0 */

/* localdecomp:start func_L01_003C7810 */
#include "vu0.h"

extern struct MapPathTable *map_path_table_003C7810[];
extern u8 *level_cuboids_l01_003C7810;
extern f32 D_L01_001DEC70_003C7810;
__asm__(".extern D_L01_001DEC70_003C7810, 4");
extern f32 vec_distance(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern void transport_teleport(void *, void *, void *, void *);

/* Starts a flight along a path. With from_start set the ship is put on the first point facing
   the second; otherwise a lead-in runs from where it is to the first point. A lead-out ends on
   the given cuboid, or, with -1, just continues the last segment. A path point's w holds the
   length of the segment that starts there. */
void ship_flight_start(void *ship, struct TransportVars *vars_ptr, s32 path_index, s32 cuboid_index, s32 from_start) {
    struct Moby *ship_bytes = ship;
    struct TransportRecord *vars = vars_ptr;
    struct MapPathTable *path;
    vu0_v4 first_leg;
    vu0_v4 last_leg;
    vu0_q qa, qb;
    struct FloranaEnemyProjectileVars *cuboid;

    vars->path_index = path_index;
    path = map_path_table_003C7810[path_index];
    if (from_start) {
        vu0_v4 *pos = &ship_bytes->position;
        vu0_v4 *rot = &ship_bytes->rotation;
        *pos = path->pts[0];
        vec_sub_ba(&first_leg, &path->x, &path->pts[0]);
        qzero(rot);
        ship_bytes->rotation.z = fast_atan2(first_leg.x, first_leg.y);
        transport_teleport(ship_bytes, vars, pos, rot);
        vars->unk_C4 = 0.0f;
        vars->unk_140 = path->pts[0];
        vars->unk_140.w = -1.0f;
    } else {
        vu0_v4 *pos = &ship_bytes->position;
        vu0_v4 *first = &path->pts[0];
        if (vec_distance(pos, first) < D_L01_001DEC70_003C7810) {
            vars->unk_C4 = 0.0f;
            vars->unk_140 = path->pts[0];
            vars->unk_140.w = -1.0f;
        } else {
            vars->unk_C4 = -1.0f;
            vars->unk_140 = *pos;
            vars->unk_140.w = vec_distance(pos, first);
        }
    }
    if (cuboid_index != -1) {
        cuboid = level_cuboids_l01_003C7810 + cuboid_index * 128;
        vars->position = cuboid->position;
        path->pts[path->count - 1].w = vec_distance(&cuboid->position, &path->pts[path->count - 1]);
        vec_set_length(&vars->unk_160, cuboid, 10.0f);
        vec_add_ba(&vars->unk_160, &vars->unk_160, &cuboid->position);
        vars->position.w = vec_distance(&vars->unk_160, &cuboid->position);
        vars->unk_160.w = 5.0f;
    } else {
        vec_sub_ba(&last_leg, &path->pts[path->count - 1], &path->pts[path->count - 2]);
        vec_set_length(&last_leg, &last_leg, 0.1f);
        path->pts[path->count - 1].w = 0.1f;
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(last_leg));
        vec_add_ba(&vars->position, &path->pts[path->count - 1], &last_leg);
        vars->position.w = 0.1f;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(vars->position));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(vars->unk_160) : "j"(qa));
        vars->unk_160.w = 0.1f;
    }
    qzero(&vars->unk_130);
}
/* localdecomp:end func_L01_003C7810 */

/* localdecomp:start func_L01_003C7A68 */
extern void level_spline_length_get(int, int, float, float, float);
/* Passes the vars' path index, lead-in length and path position to `level_spline_length_get`, which
   returns the distance left to the end of the path, capped at max_distance (-1 without a path). */
void ship_path_distance_left(void *ship, struct TransportVars *vars, float max_distance) {
    level_spline_length_get(vars->spline_index, 1, vars->unk_140.w, vars->spline_position, max_distance);
}
/* localdecomp:end func_L01_003C7A68 */

/* localdecomp:start func_L01_003C7A98 */
/* Moves a path position on by a distance and returns the new one. The whole part of t is the
   segment and the fraction the way along it; below 0 it is on the lead-in, whose length is at
   vars +0x14C. segment is set to the segment reached (-1 on the lead-in). */
f32 ship_path_advance(struct TransportVars *vars, struct MapPathTable *path, s32 *segment, f32 t, f32 dist) {
    f32 move_left = 1.0f;
    f32 step;
    f32 k;
    while (move_left > 0.0f) {
        if (t < 0.0f) {
            *segment = -1;
            step = dist / vars->unk_140.w * move_left;
            if (t + step >= 0.0f) {
                *segment = 0;
                k = (0.0f - t) / step;
                move_left -= k * move_left;
                t = 0.0f;
            } else {
                t += step;
                move_left = 0.0f;
            }
        } else {
            s32 i = (s32)t;
            f32 frac;
            *segment = i;
            step = dist / path->pts[i].w * move_left;
            frac = t + step - (f32)i;
            if (frac >= 1.0f && i < path->count - 1) {
                k = (step - (frac - 1.0f)) / step;
                t += step * k;
                move_left -= k * move_left;
                *segment = (s32)t;
            } else {
                t += step;
                move_left = 0.0f;
            }
        }
    }
    return t;
}
/* localdecomp:end func_L01_003C7A98 */

/* localdecomp:start func_L01_003C7BC0 */
typedef struct {
    s32 count;
    vu0_q e[1];
} L_003C7BC0;
extern void vec3_lerp(u8 *, vu0_q *, vu0_q *);

/* Returns the quadword p points at. */
static inline vu0_q quad_003C7BC0(vu0_q *point) {
    return *point;
}

/*
 * Picks the two points around a segment, using the lead-in point (vars +0x140) before the path and
 * the lead-out points past its end, and passes them to `vec3_lerp` to write the position between
 * them into out. The fraction is not a declared argument here; it is left in its float register.
 */
void ship_path_point(u8 *vars, L_003C7BC0 *path, s32 segment, u8 *out) {
    vu0_q from;
    vu0_q to;
    s32 n = path->count;
    if (segment >= n) {
        from = quad_003C7BC0((vu0_q *)(vars + 0x150));
        to = quad_003C7BC0((vu0_q *)(vars + 0x160));
    } else if (segment == n - 2) {
        from = quad_003C7BC0(&path->e[segment]);
        to = quad_003C7BC0(&path->e[segment + 1]);
    } else if (segment == n - 1) {
        from = quad_003C7BC0(&path->e[segment]);
        to = quad_003C7BC0((vu0_q *)(vars + 0x150));
    } else {
        if (segment < 0) {
            from = quad_003C7BC0((vu0_q *)(vars + 0x140));
        } else {
            from = quad_003C7BC0(&path->e[segment]);
        }
        to = quad_003C7BC0(&path->e[segment + 1]);
    }
    vec3_lerp(out, &from, &to);
}
/* localdecomp:end func_L01_003C7BC0 */

/* localdecomp:start func_L01_003C7C80 */
extern f32 vec_length(void *);
extern f32 vec3_dot(void *, void *);
extern f32 ship_lean_max_motion;
extern f32 ship_lean_roll_scale;
extern f32 ship_lean_pitch_scale;
__asm__(".extern D_L01_001DECC8, 4");
__asm__(".extern D_L01_001DECCC, 4");
__asm__(".extern D_L01_001DECD0, 4");

/* Works out the lean of the ship from its movement this frame (position minus prev_pos, its
   length capped): the part along the matrix's second row gives roll and the part along its
   forward row gives pitch. */
void ship_lean_from_motion(u8 *ship, void *unused, vu0_v4 prev_pos, f32 *roll, f32 *pitch) {
    vu0_v4 motion;
    vec_sub_ab(&motion, ship + 0x10, &prev_pos);
    if (vec_length(&motion) > ship_lean_max_motion) {
        vec_set_length(&motion, &motion, ship_lean_max_motion);
    }
    *roll = vec3_dot(&motion, ship + 0xD0) * ship_lean_roll_scale;
    *pitch = vec3_dot(&motion, ship + 0xC0) * ship_lean_pitch_scale;
}
/* localdecomp:end func_L01_003C7C80 */

/* localdecomp:start func_L01_003C7D38 */
extern f32 ship_flight_top_speed_003C7D38;
extern f32 D_L01_001DEC7C_003C7D38;
extern f32 D_L01_001DEC80_003C7D38;
extern f32 D_L01_001DEC84_003C7D38;
extern f32 D_L01_001DEC88_003C7D38;
extern f32 D_L01_001DEC90_003C7D38;
extern f32 D_L01_001DEC94_003C7D38;
extern f32 D_L01_001DEC98_003C7D38;
extern f32 D_L01_001DEC9C_003C7D38;
extern f32 D_L01_001DECA0_003C7D38;
extern f32 D_L01_001DECA4_003C7D38;
extern f32 D_L01_001DECA8_003C7D38;
extern f32 D_L01_001DECAC_003C7D38;
extern f32 D_L01_001DECB0_003C7D38;
extern f32 D_L01_001DECB4_003C7D38;
extern f32 D_L01_001DECB8_003C7D38;
extern f32 D_L01_001DECBC_003C7D38;
extern f32 D_L01_001DECC0_003C7D38;
extern s32 D_L01_001DECD4_003C7D38;
__asm__(".extern D_L01_001DEC74_003C7D38, 4");
__asm__(".extern D_L01_001DEC7C_003C7D38, 4");
__asm__(".extern D_L01_001DEC80_003C7D38, 4");
__asm__(".extern D_L01_001DEC84_003C7D38, 4");
__asm__(".extern D_L01_001DEC88_003C7D38, 4");
__asm__(".extern D_L01_001DEC90_003C7D38, 4");
__asm__(".extern D_L01_001DEC94_003C7D38, 4");
__asm__(".extern D_L01_001DEC98_003C7D38, 4");
__asm__(".extern D_L01_001DEC9C_003C7D38, 4");
__asm__(".extern D_L01_001DECA0_003C7D38, 4");
__asm__(".extern D_L01_001DECA4_003C7D38, 4");
__asm__(".extern D_L01_001DECA8_003C7D38, 4");
__asm__(".extern D_L01_001DECAC_003C7D38, 4");
__asm__(".extern D_L01_001DECB0_003C7D38, 4");
__asm__(".extern D_L01_001DECB4_003C7D38, 4");
__asm__(".extern D_L01_001DECB8_003C7D38, 4");
__asm__(".extern D_L01_001DECBC_003C7D38, 4");
__asm__(".extern D_L01_001DECC0_003C7D38, 4");
__asm__(".extern D_L01_001DECD4_003C7D38, 4");
extern f32 ship_path_distance_left_003C7D38(void *, struct TransportVars *, float);
extern f32 ship_path_advance_003C7D38(struct TransportVars *, struct MapPathTable *, s32 *, f32, f32);
extern void ship_path_point_003C7D38(struct TransportVars *, struct MapPathTable *, s32, u8 *, f32);
extern void ship_lean_from_motion_003C7D38(struct Moby *, void *, vu0_v4, f32 *, f32 *);
extern struct MapPathTable *map_path_table_003C7D38[];
extern u8 *level_cuboids_l01_003C7D38;
extern f32 vec_length_xy(void *);
extern f32 angle_add(f32, f32);
extern f32 angle_between(f32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x6D0];
    /* 0x6D0 */ s32 unk_6D0;
} ShipRampCloseData;


/* Flies the ship one frame along its path. It is faster when the path runs the way the ship
   faces, slows to stop at the end, and eases roll, pitch and yaw, taking them from the
   destination cuboid near the end (state 3) and on the lead-in. Returns 0 while flying, 2 at the
   end once the rotation matches the cuboid's, and 1 at the end while still turning. */
s32 ship_flight_step(struct Moby *ship, struct TransportVars *vars) {
    vu0_v4 heading;
    vu0_v4 prev_pos;
    vu0_v4 wanted_rot;
    vu0_v4 look_point;
    vu0_v4 to_look_point;
    f32 unused;
    s32 segment;
    struct MapPathTable *path;
    struct ShipFlightStepCuboid *cuboid;
    f32 k, t, t2, t3, v, frac, lim1, lim2, lim3, lim4, lim5, a, h;
    s32 result, clamped, off;
    ShipRampCloseData *e;

    e = (u8 *)vars + vars->unk_6BC * 4;
    off = e->unk_6D0 * 128;
    prev_pos = ship->position;
    path = map_path_table_003C7D38[vars->spline_index];
    cuboid = level_cuboids_l01_003C7D38 + off;
    h = ship_path_distance_left_003C7D38(ship, vars, ship_flight_top_speed_003C7D38);
    t = vars->spline_position;
    if (t < 0.0f) {
        vec_sub_ab(&heading, &path->pts[0], &vars->unk_140);
    } else {
        segment = (s32)t;
        if (segment == path->count - 1) {
            vec_sub_ab(&heading, &vars->unk_150, &path->pts[segment]);
        } else {
            vec_sub_ab(&heading, &path->pts[segment + 1], &path->pts[segment]);
        }
    }
    vec_set_length(&heading, &heading, 1.0f);
    a = vec3_dot(&heading, ship->matrix);
    if (a <= 0.0f) {
        t3 = D_L01_001DEC88_003C7D38;
        a = D_L01_001DEC80_003C7D38;
    } else {
        a = a * D_L01_001DEC7C_003C7D38;
        if (1.0f < a) {
            a = 1.0f;
        }
        k = D_L01_001DEC80_003C7D38 + (ship_flight_top_speed_003C7D38 - D_L01_001DEC80_003C7D38) * a;
        t3 = D_L01_001DEC88_003C7D38 + (D_L01_001DEC84_003C7D38 - D_L01_001DEC88_003C7D38) * a;
        a = k;
    }
    unused = 0.0f;
    result = 0;
    approach_eased(&unused, &vars->dist, h, t3 * 0.000400000019f, t3 * 0.000400000019f, a * 0.0200000014f);
    t2 = ship_path_advance_003C7D38(vars, path, &segment, vars->spline_position, vars->dist);
    vars->spline_position = t2;
    clamped = 0;
    if (!(segment < path->count - 1)) {
        segment = path->count - 1;
        clamped = 1;
    }
    frac = t2 - (f32)segment;
    if (clamped) {
        if (1.0f <= frac) {
            frac = 1.0f;
            result = 2;
            vars->spline_position = t2 - vars->dist / path->pts[segment].w;
        }
    }
    ship_path_point_003C7D38(vars, path, segment, &ship->position, frac);
    if (ship->state == 3 && !(segment < path->count - D_L01_001DECD4_003C7D38)) {
        ship_lean_from_motion_003C7D38(ship, vars, prev_pos, &wanted_rot.x, &wanted_rot.y);
        wanted_rot.x = -wanted_rot.x;
        wanted_rot.y = -wanted_rot.y;
        wanted_rot.x = angle_add(wanted_rot.x, cuboid->unk_70.x);
        lim1 = D_L01_001DECA0_003C7D38 * 0.017453292f;
        if (lim1 < wanted_rot.y) {
            wanted_rot.y = lim1;
        } else if (wanted_rot.y < -lim1) {
            wanted_rot.y = -lim1;
        }
        wanted_rot.y = angle_add(wanted_rot.y, cuboid->unk_70.y);
        wanted_rot.z = cuboid->unk_70.z;
    } else if ((vars->unk_140.w > 0.0f && segment == -1) || (vars->unk_140.w < 0.0f && segment == 0)) {
        ship_lean_from_motion_003C7D38(ship, vars, prev_pos, &wanted_rot.x, &wanted_rot.y);
        wanted_rot.x = angle_add(wanted_rot.x, cuboid->unk_70.x);
        lim2 = D_L01_001DECA0_003C7D38 * 0.017453292f;
        if (lim2 < wanted_rot.y) {
            wanted_rot.y = lim2;
        } else if (wanted_rot.y < -lim2) {
            wanted_rot.y = -lim2;
        }
        wanted_rot.y = angle_add(wanted_rot.y, cuboid->unk_70.y);
        wanted_rot.z = ship->rotation.z;
    } else {
        /* In open flight the nose follows a point further along the path, further the faster the
           ship goes. */
        v = vars->dist * D_L01_001DEC90_003C7D38;
        if (D_L01_001DEC94_003C7D38 < v) {
            v = D_L01_001DEC94_003C7D38;
        } else if (v < D_L01_001DEC98_003C7D38) {
            v = D_L01_001DEC98_003C7D38;
        }
        t3 = ship_path_advance_003C7D38(vars, path, &segment, vars->spline_position, v);
        segment = (s32)t3;
        ship_path_point_003C7D38(vars, path, segment, (u8 *)&look_point, t3 - (f32)segment);
        vec_sub_ab(&to_look_point, &look_point, &ship->position);
        wanted_rot.x = 0.0f;
        v = vec_length_xy(&to_look_point);
        wanted_rot.y = -fast_atan2(v, to_look_point.z);
        lim3 = D_L01_001DECA0_003C7D38 * 0.017453292f;
        if (lim3 < wanted_rot.y) {
            wanted_rot.y = lim3;
        } else if (wanted_rot.y < -lim3) {
            wanted_rot.y = -lim3;
        }
        wanted_rot.z = fast_atan2(to_look_point.x, to_look_point.y);
    }
    lim4 = 0.017453292f;
    angle_approach(&ship->rotation.y, wanted_rot.y, vars->unk_134, 0, D_L01_001DECA4_003C7D38 * lim4 * 0.000400000019f,
                      D_L01_001DECA4_003C7D38 * lim4 * 0.000400000019f, D_L01_001DECA8_003C7D38 * lim4 * 0.0200000014f);
    angle_approach(&ship->rotation.z, wanted_rot.z, &vars->goal_138, 0, D_L01_001DECAC_003C7D38 * lim4 * 0.000400000019f,
                      D_L01_001DECAC_003C7D38 * lim4 * 0.000400000019f, D_L01_001DECB0_003C7D38 * lim4 * 0.0200000014f);
    wanted_rot.x = angle_add(wanted_rot.x, vars->goal_138 * vars->dist * D_L01_001DECC0_003C7D38);
    lim5 = D_L01_001DECB4_003C7D38 * lim4;
    if (lim5 < wanted_rot.x) {
        wanted_rot.x = lim5;
    } else if (wanted_rot.x < -lim5) {
        wanted_rot.x = -lim5;
    }
    angle_approach(&ship->rotation, wanted_rot.x, vars->unk_130, 0, D_L01_001DECBC_003C7D38 * 0.017453292f * 0.000400000019f,
                      D_L01_001DECBC_003C7D38 * 0.017453292f * 0.000400000019f, D_L01_001DECB8_003C7D38 * 0.017453292f * 0.0200000014f);
    wanted_rot = cuboid->unk_70;
    if (result == 2) {
        if (D_L01_001DEC9C_003C7D38 < fabs_asm(angle_between(ship->rotation.x, wanted_rot.x))) {
            result = 1;
        } else if (D_L01_001DEC9C_003C7D38 < fabs_asm(angle_between(ship->rotation.y, wanted_rot.y))) {
            result = 1;
        } else if (D_L01_001DEC9C_003C7D38 < fabs_asm(angle_between(ship->rotation.z, wanted_rot.z))) {
            result = 1;
        }
    }
    return result;
}
/* localdecomp:end func_L01_003C7D38 */

/* localdecomp:start func_L01_003C8400 */
typedef struct {
    /* 0x00 */ f32 v[3];
} ShipExhaustPos;
typedef struct {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ u8 unk_08;
} ShipGlowParticle;
typedef struct {
    /* 0x00 */ u8 pad[0x58];
    /* 0x58 */ ShipGlowParticle *tab[6];
} ShipExhaustVars;
__asm__(".extern D_L01_001DEE78, 4");
__asm__(".extern D_L01_001DEE7C, 4");
__asm__(".extern D_L01_001DEE90, 4");
__asm__(".extern D_L01_001DEE5C, 4");
__asm__(".extern D_L01_001DEE60, 4");
__asm__(".extern D_L01_001DEEB0, 4");
__asm__(".extern D_L01_001DEE80, 4");
__asm__(".extern D_L01_001DEEF0, 4");
__asm__(".extern D_L01_001DEE70, 4");
__asm__(".extern D_L01_001DEE74, 4");
__asm__(".extern D_L01_001DEE64, 4");
__asm__(".extern D_L01_001DEE68, 4");
__asm__(".extern D_L01_001DEF10, 4");
extern s32 ship_exhaust_period_frames;
extern s32 ship_exhaust_quad_count;
extern s32 ship_exhaust_drift_positive_y;
extern s32 ship_exhaust_colour_start;
extern s32 ship_exhaust_colour_end;
extern s32 ship_exhaust_quad_corners_l01;
extern f32 ship_exhaust_growth;
extern s32 ship_exhaust_quad_uvs_l01;
extern f32 ship_exhaust_haze_strength;
extern f32 ship_exhaust_haze_max_shift;
extern s32 ship_exhaust_haze_colour_start;
extern s32 ship_exhaust_haze_colour_end;
extern s32 ship_exhaust_haze_corner_uvs;
extern s32 D_L01_001DEEA0_003C8400;
extern vu0_v4 ship_thruster_positions[];
extern s32 D_L01_001E2240_003C8400;
extern Vec2f D_L01_001E2280_003C8400;
extern s32 D_L01_001E2270_003C8400;
extern vu0_v4 camera_forward[];
extern vu0_v4 camera_position[];
extern s32 frame_counter_003C8400;
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_strip_vu1_setup(void);
extern s32 rand_below();
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_scale(f32 *, void *, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void copy_memory_aligned();
extern long fx_tex0(s32);
extern void fx_strip();
extern void world_to_screen_uv();
/* Draws the exhaust of the ship's six thrusters: for each, a series of fading quads drifting
   away from the nozzle, followed by the same quads textured with a shifted copy of the screen,
   probably a heat haze. Also gives the six glow particles a random byte at +8. */
void ship_exhaust_draw(u8 *ship, ShipExhaustVars *vars) {
    vu0_v4 m0, m10, m20, m30;
    vu0_v4 m40[4];
    s32 anim_frame;
    vu0_v4 *e;
    Vec2f *dst;
    f32 lim;
    s32 n;
    f32 u;
    s32 i;
    s32 j;
    s32 k;
    ShipGlowParticle **tab;
    f32 s;
    s32 col;
    f32 t;
    packet_set_gs_register(8, 5);
    packet_set_gs_register(0x14, 0xFF9000000260UL);
    packet_set_gs_register(0x47, 0x513F1);
    fx_strip_vu1_setup();
    n = ship_exhaust_period_frames / ship_exhaust_quad_count;
    anim_frame = (frame_counter_003C8400 + n) % ship_exhaust_period_frames;
    anim_frame = frame_counter_003C8400 + anim_frame / n * n;
    for (i = 0; i < 6; i++) {
        if (vars->tab[i] != 0) {
            vars->tab[i]->unk_08 = rand_below(0xFF);
        }
        vec_rotate_by_matrix(&m0, &ship_thruster_positions[i], ship + 0xC0);
        vec_add_ab(&m0, &m0, ship + 0x10);
        for (j = 0; j < ship_exhaust_quad_count; j++) {
            e = &ship_thruster_positions[i];
            t = (f32)((anim_frame + ship_exhaust_period_frames / ship_exhaust_quad_count * j) % ship_exhaust_period_frames) / (f32)ship_exhaust_period_frames;
            if (0.0f < e->y) vec_rotate_by_matrix(&m10, &ship_exhaust_drift_positive_y, ship + 0xC0);
            else vec_rotate_by_matrix(&m10, &D_L01_001DEEA0_003C8400, ship + 0xC0);
            vec_scale((f32 *)&m10, &m10, t);
            vec_add_ab(&m30, &m0, &m10);
            u = 1.0f;
            col = colour_lerp(ship_exhaust_colour_start, ship_exhaust_colour_end, t);
            for (k = 0; k < 4; k++) {
                vu0_v4 *pm = &((vu0_v4 *)&ship_exhaust_quad_corners_l01)[k];
                s32 *pf = &(&D_L01_001E2270_003C8400)[k];
                *pf = col;
                m20 = *pm;
                s = ship_exhaust_growth * t + u;
                m20.y *= s;
                m20.z *= s;
                vec_rotate_by_matrix(&m40[k], &m20, camera_forward);
                vec_add_ab(&m40[k], &m40[k], &m30);
                copy_memory_aligned(&((ShipExhaustPos *)&D_L01_001E2240_003C8400)[k], &m40[k], 0xC);
                dst = &(&D_L01_001E2280_003C8400)[k];
                {
                    f32 *a = (f32 *)&((Vec2f *)&ship_exhaust_quad_uvs_l01)[k], *b = (f32 *)dst;
                    s32 c;
                    for (c = 1; c != -1; c--) *b++ = *a++;
                }
            }
            packet_set_gs_register(6, fx_tex0(0x3B));
            packet_set_gs_register(0x42, 0x800000006AUL);
            fx_strip(4, &D_L01_001E2240_003C8400, &D_L01_001E2270_003C8400, &D_L01_001E2280_003C8400, 1);
            u = ship_exhaust_haze_strength * (1.0f / (vec_distance(&m30, camera_position) + 1.0f));
            lim = ship_exhaust_haze_max_shift;
            if (lim < u) u = lim;
            else if (u < -lim) u = -lim;
            col = colour_lerp(ship_exhaust_haze_colour_start, ship_exhaust_haze_colour_end, t);
            for (k = 0; k < 4; k++) {
                (&D_L01_001E2270_003C8400)[k] = col;
                world_to_screen_uv(&m40[k], &(&D_L01_001E2280_003C8400)[k], &((f32 *)&D_L01_001E2280_003C8400 + 1)[k * 2]);
                (&D_L01_001E2280_003C8400)[k].x += ((Vec2f *)&ship_exhaust_haze_corner_uvs)[k].x * u;
                ((f32 *)&D_L01_001E2280_003C8400 + 1)[k * 2] += ((Vec2f *)((f32 *)&ship_exhaust_haze_corner_uvs + 1))[k].x * u;
            }
            packet_set_gs_register(6, fx_tex0(-1));
            packet_set_gs_register(0x42, 0x8000000054UL);
            fx_strip(4, &D_L01_001E2240_003C8400, &D_L01_001E2270_003C8400, &D_L01_001E2280_003C8400, 1);
        }
    }
}
/* localdecomp:end func_L01_003C8400 */

/* localdecomp:start func_L01_003C88E0 */
extern f32 ship_flight_top_speed;
__asm__(".extern D_L01_001DEC74, 4");
extern f32 ship_flame_view_radius;
__asm__(".extern D_L01_001DEDB0, 4");
extern f32 ship_flame_view_range;
__asm__(".extern D_L01_001DEDB4, 4");
extern f32 ship_flame_thrust_low;
__asm__(".extern D_L01_001DEF68, 4");
extern f32 ship_flame_thrust_high;
__asm__(".extern D_L01_001DEF6C, 4");
extern f32 ship_flame_front_length_start;
__asm__(".extern D_L01_001DEF40, 4");
extern f32 ship_flame_front_length_end;
__asm__(".extern D_L01_001DEF44, 4");
extern f32 ship_flame_front_width_start;
__asm__(".extern D_L01_001DEF48, 4");
extern f32 ship_flame_front_width_end;
__asm__(".extern D_L01_001DEF4C, 4");
extern f32 ship_flame_rear_length_start;
__asm__(".extern D_L01_001DEF58, 4");
extern f32 ship_flame_rear_length_end;
__asm__(".extern D_L01_001DEF5C, 4");
extern f32 ship_flame_rear_width_start;
__asm__(".extern D_L01_001DEF60, 4");
extern f32 ship_flame_rear_width_end;
__asm__(".extern D_L01_001DEF64, 4");
extern s32 ship_flame_spin_period_frames;
__asm__(".extern D_L01_001DEF34, 4");
extern s32 ship_flame_ring_period_frames;
__asm__(".extern D_L01_001DEF38, 4");
extern s32 ship_flame_ring_count;
__asm__(".extern D_L01_001DEF3C, 4");
extern s32 ship_flame_colour_start;
__asm__(".extern D_L01_001DEF50, 4");
extern s32 ship_flame_colour_end;
__asm__(".extern D_L01_001DEF54, 4");
extern s32 ship_flame_texture_l01;
__asm__(".extern D_L01_001DEF30, 4");
extern s32 ship_flame_view_centre;
__asm__(".extern D_L01_001DEDA0, 4");
extern s32 ship_flame_positions;
__asm__(".extern D_L01_001DED60, 4");
extern s32 D_L01_001DBCA0_003C88E0;
__asm__(".extern D_L01_001DBCA0_003C88E0, 4");
extern s32 frame_counter_003C88E0;
extern s32 D_L01_001DBCA0_3C88E0;
__asm__(".extern D_L01_001DBCA0_3C88E0, 16");
extern s32 rand_below_003C88E0(s32);
extern s32 sphere_frustum_classify(f32, void *);
extern void fx_ring_fan(void *, s32, s32, s32, s32, f32);
/* Draws four engine flames as animated ring fans when their point is in view. Their length grows
   with the ship's speed against its top speed; the first pair and the second pair use their own
   sizes. */
void ship_engine_flames_draw(struct Moby *ship, struct TransportVars *vars) {
    vu0_v4 q;
    vu0_v4 m0[3];
    vu0_v4 m30;
    vu0_v4 m40[3];
    vu0_v4 m70;
    f32 thrust, phase, t, s, w;
    s32 i, j, n, colour, alpha, lo;
    u8 ob;
    for (i = 0; i < 4; i++) {
        if (((ShipFlameVars *)vars)->a[i] != 0) ((ShipFlameVars *)vars)->a[i][8] = rand_below_003C88E0(0xFF);
        if (((ShipFlameVars *)vars)->b[i] != 0) ((ShipFlameVars *)vars)->b[i][8] = rand_below_003C88E0(0xFF);
    }
    thrust = vars->dist / (ship_flight_top_speed * 0.020000001f);
    vec_rotate_by_matrix(&q, &ship_flame_view_centre, &ship->matrix[0]);
    vec_add_ab(&q, &q, &ship->position);
    q.w = ship_flame_view_radius;
    if (sphere_frustum_classify(ship_flame_view_range, &q) != -1) {
        thrust = (thrust - ship_flame_thrust_low) / (ship_flame_thrust_high - ship_flame_thrust_low);
        D_L01_001DBCA0_003C88E0 = D_L01_001DBCA0_3C88E0 | 1;
        if (1.0f < thrust) thrust = 1.0f;
        else if (thrust < 0.1f) thrust = 0.1f;
        phase = (f32)(frame_counter_003C88E0 % ship_flame_spin_period_frames) / (f32)ship_flame_spin_period_frames;
        packet_set_gs_register(8, 0);
        packet_set_gs_register(0x47, 0x513F1);
        for (i = 0; i < 4; i++) {
            if (((ShipFlameVars *)vars)->a[i] != 0) ((ShipFlameVars *)vars)->a[i][8] = rand_below_003C88E0(0xFF);
            if (((ShipFlameVars *)vars)->b[i] != 0) ((ShipFlameVars *)vars)->b[i][8] = rand_below_003C88E0(0xFF);
            m0[0] = ship->matrix[1];
            m0[1] = ship->matrix[2];
            m0[2] = ship->matrix[0];
            vec_rotate_by_matrix(&m30, &((vu0_v4 *)&ship_flame_positions)[i], &ship->matrix[0]);
            vec_add_ab(&m30, &m30, &ship->position);
            for (j = 0; j < ship_flame_ring_count; j++) {
                n = ship_flame_ring_period_frames;
                t = (f32)((frame_counter_003C88E0 + n / ship_flame_ring_count * j) % n) / (f32)n;
                ob = i & 1;
                if (ob) {
                    t += 0.5f;
                    if (1.0f < t) t -= 1.0f;
                }
                t = t * t;
                if (i < 2) {
                    w = (ship_flame_front_length_end - ship_flame_front_length_start) * t * thrust + ship_flame_front_length_start;
                    s = (ship_flame_front_width_end - ship_flame_front_width_start) * t + ship_flame_front_width_start;
                } else {
                    w = (ship_flame_rear_length_end - ship_flame_rear_length_start) * t * thrust + ship_flame_rear_length_start;
                    s = (ship_flame_rear_width_end - ship_flame_rear_width_start) * t + ship_flame_rear_width_start;
                }
                colour = colour_lerp(ship_flame_colour_start, ship_flame_colour_end, t);
                lo = colour & 0xFFFFFF;
                alpha = (s32)((f32)((u32)(colour & 0xFF000000) >> 24) * thrust);
                colour = lo | (alpha << 24);
                vec_scale(&m40[0], &m0[0], s);
                vec_scale(&m40[1], &m0[1], s);
                vec_scale(&m40[2], &m0[2], w);
                vec_sub_ab(&m70, &m30, &m40[2]);
                fx_ring_fan(m40, ship_flame_texture_l01, colour, 4, 1, phase + t + (f32)(i & 1) * 0.5f);
            }
        }
    }
}
/* localdecomp:end func_L01_003C88E0 */

/* localdecomp:start func_L01_003C8D60 */
extern void ship_exhaust_draw(u8 *, ShipExhaustVars *);
extern void ship_engine_flames_draw(struct Moby *, struct TransportVars *);

/* Draw callback of the ship: draws its exhaust and engine flames, then puts two GS registers
   back. */
void ship_effects_draw(struct Moby *ship) {
    u8 *vars = ship->pvar;

    ship_exhaust_draw(ship, vars);
    ship_engine_flames_draw(ship, vars);
    packet_set_gs_register(8, 0);
    packet_set_gs_register(71, 0x5360B);
}
/* localdecomp:end func_L01_003C8D60 */
