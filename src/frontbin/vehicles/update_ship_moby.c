#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/vehicles/update_ship_moby.h"
#include "structs/hero.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"
#include "structs/movie_types.h"
#include "structs/moby.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void create_ship_parts(PacketBuffersSetSizeView *obj);

/* localdecomp:start func_003A58C0 */
#include "vu0.h"
extern struct Hero hero;
extern struct ScreenShipParts *screen_ship_parts[20];
extern ShipMatrix ship_start_matrix;
extern ShipSwayHeight ship_sway_state;
extern vu0_q front_line_hit_point[];
extern s32 game_mode;
extern s32 front_special_gravity;
extern s32 level_current;
extern vu0_v4 ship_sway_stiffness __attribute__((section(".sdata")));
extern vu0_v4 ship_sway_limits __attribute__((section(".sdata")));
extern vu0_v4 ship_sway_kick_scale __attribute__((section(".sdata")));
extern vu0_v4 ship_sway_wobble_amplitude __attribute__((section(".sdata")));
extern vu0_v4 ship_sway_wobble_rate __attribute__((section(".sdata")));
extern vu0_v4 ship_sway_push_gain __attribute__((section(".sdata")));
extern f32 ship_sway_damping[3] __attribute__((section(".sdata")));
extern f32 ship_pivot_height;
extern f32 ship_rest_height;
extern f32 ship_height_velocity[3] __attribute__((section(".sdata")));
extern vu0_v4 ship_part_mount_offset __attribute__((section(".sdata")));
__asm__(".extern D_001D6F00, 4");
__asm__(".extern D_001D6F10, 4");
__asm__(".extern D_001D6F20, 4");
__asm__(".extern D_001D6F30, 4");
__asm__(".extern D_001D6F40, 4");
__asm__(".extern D_001D6F50, 4");
__asm__(".extern D_001D6F60, 4");
__asm__(".extern D_001D6F6C, 4");
__asm__(".extern D_001D6F70, 4");
__asm__(".extern D_001D6F74, 4");
__asm__(".extern D_001D6F80, 4");
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(f32 *, void *, f32);
extern f32 vec_distance(void *, void *);
extern void mat4_from_mat3(void *, void *);
extern void vec4_scale(void *, void *, f32);
extern s32 sphere_frustum_classify(void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern void copy_matrix_rows3(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void moby_gravity_direction(void *);
extern void matrix_align_up_from_down(s32, s32, s32);
extern void matrix_to_angles(f32 *, f32 *);
extern void moby_joint_matrix(u8 *, s32, u8 *);
extern s32 raycast_to_gravity_center_front(void *, void *, s32, s32, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern f32 approach_eased(f32 *, f32 *, f32, f32, f32, f32);
extern void front_moby_wobble_init(void *, void *, s32, s32, void *, void *, void *, void *, void *, void *, void *);
extern void moby_sway_update();
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern int moby_moving_collision(unsigned char *);
extern void moby_record_motion(u8 *, void *, void *, void *);
/* Per-frame update of the player's ship moby and its part mobys (created on first use): orients
   and places the ship, eases a value in its animation data toward a rest height (higher while
   the hero is close by and a line probe from him hits something), then moves every part to
   follow joint 1 of the ship. A nonzero skip_aim stops level 11 from turning the ship toward its
   fixed point. */
void update_ship_moby(struct Moby *ship, s32 skip_aim) {
    /* the stack slots the C++ original's block-scoped locals shared */
    union {
        ShipMatrix m;                               /* the camera matrix of the last part */
        struct { vu0_v4 v, d, o, e; } s;       /* work vectors of the first two parts */
    } u;
    vu0_v4 joint_pos;
    union {
        struct { vu0_v4 at, dir; } aim;        /* turn towards the fixed point */
        struct { vu0_v4 pos, rot, tmp; } ch;   /* one child: old position and angles */
    } w;
    vu0_v4 *look_target;
    s32 has_ground;
    s32 hit;
    s32 i;
    s32 j;
    s32 k;
    f32 sign;
    f32 ground_z;

    if (screen_ship_parts[0] == 0) {
        /* No parts exist yet, so this is the first frame: create them and pick the starting
           pose. */
        create_ship_parts((PacketBuffersSetSizeView *)ship);
        if (game_mode == 0) {
            has_ground = 1;
            if (front_special_gravity != 0) {
                if (level_current == 11) {
                    u.s.v.x = 526.922f;
                    u.s.v.y = 200.0f;
                    u.s.v.z = 819.262f;
                    for (i = 0; i < 25; i++) {
                        sign = 1.0f;
                        if (0.0f < hero.gravity_point.w) sign = -1.0f;
                        vec_sub_ab(&u.s.d, &u.s.v, &ship->position);
                        vec_set_length(&u.s.d, &u.s.d, sign);
                        vec_scale((f32 *)&u.s.d, &u.s.d, -1.0f);
                        matrix_align_up_from_down((s32)ship->matrix, (s32)&u.s.d, 0);
                    }
                    matrix_to_angles((f32 *)ship->matrix, (f32 *)&ship->rotation);
                    if (vec_distance(&hero.gravity_point, &ship->position) < 100.0f) {
                        sign = 1.0f;
                        if (0.0f < hero.gravity_point.w) sign = -1.0f;
                        vec_sub_ba(&u.s.e, &u.s.v, &ship->position);
                        vec_set_length(&u.s.e, &u.s.e, sign);
                        u.s.d = u.s.v;
                        vec_scale((f32 *)&u.s.o, &u.s.e, 1.0f);
                        vec_add_ab(&u.s.o, &u.s.o, &ship->position);
                        if (coll_line(&u.s.o, &u.s.d, 2, (s32)ship, 0) != 0) {
                            *(vu0_q *)&ship->position = front_line_hit_point[0];
                        } else {
                            ship->position = u.s.d;
                        }
                    }
                } else {
                    for (j = 0; j < 8; j++) {
                        ((void (*)(void *, void *, s32))moby_gravity_direction)(ship, &u.s.v, 0);
                        matrix_align_up_from_down((s32)ship->matrix, (s32)&u.s.v, 0);
                    }
                    matrix_to_angles((f32 *)ship->matrix, (f32 *)&ship->rotation);
                    if (vec_distance(&hero.gravity_point, &ship->position) < 100.0f) {
                        raycast_to_gravity_center_front(&ship->position, &ship->position, 0, 0, 0.5f);
                    }
                }
            } else {
                ground_z = raycast_down_height_front(&ship->position, 0, 0, 0.5f);
                if (ground_z != 0.0f) {
                    ship->position.z = ground_z;
                } else {
                    has_ground = 0;
                }
            }
            mat4_from_mat3(&ship_start_matrix, ship->matrix);
            ship_start_matrix.r[3] = ship->position;
            if (has_ground) {
                vec_set_length(&u.s.v, &ship->matrix[2], ship_pivot_height);
                vec_add_ab(&ship->position, &ship->position, &u.s.v);
            }
            ship_rest_height = ship->position.z;
        }
        front_moby_wobble_init(ship, &ship_sway_state, 0, 0, &ship_sway_wobble_amplitude, &ship_sway_wobble_rate, &ship_sway_stiffness, ship_sway_damping,
                      &ship_sway_push_gain, &ship_sway_limits, &ship_sway_kick_scale);
    }
    look_target = 0;
    if (game_mode == 0) {
        vec4_scale(&u.s.v, ship, 0.0009765625f);
        u.s.v.w += 1.0f;
        if (sphere_frustum_classify(&u.s.v, 50.0f) == -1) return;
        if (game_mode == 0) {
            hit = 0;
            if (vec_distance_xy(&ship->position, &hero.pos) < 6.0f) {
                if (ship->class_byte != 0) {
                    vu0_v4 *pv = &u.s.v;      /* the probe point, tried twice */
                    *(vu0_q *)&u.s.v = *(vu0_q *)&hero.pickup_point;
                    u.s.v.z += 2.0f;
                    if (coll_line(&hero.pickup_point, pv, 0, (s32)hero.body_moby, 0) != 0) {
                        hit = 1;
                    } else {
                        vec_sub_ab(&u.s.d, &ship->position, &hero.pos);
                        u.s.d.z = 0.0f;
                        vec_set_length(&u.s.d, &u.s.d, 0.4f);
                        vec_add_ab(&u.s.v, &u.s.v, &u.s.d);
                        hit = coll_line(&hero.pickup_point, pv, 0, (s32)hero.body_moby, 0) != 0;
                    }
                } else {
                    *(vu0_q *)&u.s.v = *(vu0_q *)&hero.pickup_point;
                    u.s.v.z += 2.0f;
                    hit = coll_line(&hero.pickup_point, &u.s.v, 0, (s32)hero.body_moby, 0) != 0;
                }
            }
            ship->class_byte = hit;
            if (ship->class_byte != 0 && front_special_gravity == 0) {
                approach_eased(&ship_sway_state.pos_x, ship_height_velocity, ship_rest_height + 0.75f, 0.00080000004f, 0.00080000004f, 0.020000001f);
            } else {
                approach_eased(&ship_sway_state.pos_x, ship_height_velocity, ship_rest_height, 0.00080000004f, 0.00080000004f, 0.020000001f);
            }
        }
    }
    moby_joint_matrix((u8 *)ship, 1, (u8 *)&u.m);
    joint_pos = u.m.r[3];
    if (skip_aim == 0 && level_current == 11) {
        w.aim.at.x = 526.922f;
        w.aim.at.y = 200.0f;
        w.aim.at.z = 819.262f;
        sign = 1.0f;
        if (0.0f < hero.gravity_point.w) sign = -1.0f;
        vec_sub_ab(&w.aim.dir, &w.aim.at, &ship->position);
        vec_set_length(&w.aim.dir, &w.aim.dir, sign);
        vec_scale((f32 *)&w.aim.dir, &w.aim.dir, -1.0f);
        matrix_align_up_from_down((s32)ship->matrix, (s32)&w.aim.dir, 0);
        matrix_to_angles((f32 *)ship->matrix, (f32 *)&ship->rotation);
    }
    for (k = 0; screen_ship_parts[k] != 0; k++) {
        u8 *part_pvars;

        if (ship->mode_flags & 1) {
            screen_ship_parts[k]->collision = 0;
            screen_ship_parts[k]->mode_flags |= 0x41;
        } else {
            screen_ship_parts[k]->mode_flags &= ~0x41;
            screen_ship_parts[k]->collision = screen_ship_parts[k]->pclass->unk_10;
        }
        w.ch.pos = screen_ship_parts[k]->pos;
        w.ch.rot = screen_ship_parts[k]->x;
        screen_ship_parts[k]->pos = ship->position;
        copy_matrix_rows3(screen_ship_parts[k]->matrix, &u.m);
        if (game_mode == 2 || game_mode == 6) {
            vec_rotate_by_matrix(&w.ch.tmp, &ship_part_mount_offset, screen_ship_parts[k]->matrix);
            vec_add_ab(&screen_ship_parts[k]->pos, &joint_pos, &w.ch.tmp);
        }
        matrix_to_angles((f32 *)screen_ship_parts[k]->matrix, (f32 *)&screen_ship_parts[k]->x);
        refresh_moby_spatial_bounds_from_basis(screen_ship_parts[k]);
        part_pvars = screen_ship_parts[k]->part_pvars;
        vec_sub_ba(&w.ch.tmp, &screen_ship_parts[k]->pos, &w.ch.pos);
        if (moby_moving_collision((unsigned char *)screen_ship_parts[k]) != 0) {
            moby_record_motion(part_pvars + 0x30, &w.ch.tmp, &w.ch.rot, &screen_ship_parts[k]->x);
        }
        if (hero.ground_frames >= 2 && (struct ScreenShipParts *)hero.ground_moby == screen_ship_parts[k]) {
            look_target = &hero.pos;
        }
        if (game_mode != 0) {
            screen_ship_parts[k]->collision = 0;
            ship->collision = 0;
        } else if (ship->collision != 0) {
            screen_ship_parts[k]->collision = screen_ship_parts[k]->pclass->unk_10;
        }
    }
    if (level_current == 12 || level_current == 18) {
        ship->rotation.x = 0.0f;
        ship->rotation.y = 0.0f;
    } else if (game_mode == 0) {
        moby_sway_update(ship, &ship_sway_state, look_target);
    }
}
/* localdecomp:end func_003A58C0 */

LINKER_REMNANT("asm/remnants", func_003A6140);
