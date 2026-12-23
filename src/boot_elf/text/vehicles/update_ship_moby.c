#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/vehicles/update_ship_moby.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
typedef int u128_t __attribute__((mode(TI)));
/* --- end of declarations from other files --- */

/* declarations of 3A57E8.c's earlier functions */
typedef struct ShipPartVars { u8 pad[8]; void *f8; } ShipPartVars;
typedef struct { u8 pad[0x30]; u8 f30; u8 pad31; s16 f32; u16 f34; u8 pad36[0x63 - 0x36]; u8 f63; u8 pad64[4]; ShipPartVars *f68; } ShipPartMoby;
extern void create_ship_parts(ShipPartMoby *obj);

/* localdecomp:start func_003A5CC0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003A5CC0;
typedef struct { V4_003A5CC0 r[4]; } ShipMatrix;
typedef struct { u8 pad[0x10]; s32 f10; } ShipPartMobyClass;
typedef struct {
    V4_003A5CC0 f00;
    V4_003A5CC0 pos;
    u8 pad20[4];
    ShipPartMobyClass *f24;
    u8 pad28[0x34 - 0x28];
    u16 f34;
    u8 pad36[0x68 - 0x36];
    u8 *f68;
    u8 pad6C[0x98 - 0x6C];
    s32 f98;
    u8 pad9C[0xBC - 0x9C];
    u8 fBC;
    u8 padBD[0xC0 - 0xBD];
    V4_003A5CC0 m[4];
} ShipUpdateMoby;
typedef struct {
    u8 pad[0x80];
    V4_003A5CC0 f80;
    u8 pad90[0xB0 - 0x90];
    V4_003A5CC0 fB0;
    u8 padC0[0xE0 - 0xC0];
    V4_003A5CC0 fE0;
    u8 padF0[0x35C - 0xF0];
    ShipUpdateMoby *f35C;
    s32 f360;
    u8 pad364[0x25C0 - 0x364];
    s32 f25C0;
} ShipUpdateHeroView;
typedef struct { u8 pad[8]; f32 f8; } ShipWobbleHeightView;
extern ShipUpdateHeroView hero;
extern ShipUpdateMoby *ship_part_mobys[20];
extern ShipMatrix ship_sequence_matrix;
extern ShipWobbleHeightView ship_wobble_state;
extern u128_t collision_hit_position[];
extern s32 game_mode;
extern s32 gravity_is_local;
extern s32 level_current;
extern V4_003A5CC0 ship_wobble_stiffness __attribute__((section(".sdata")));
extern V4_003A5CC0 ship_wobble_max_tilt __attribute__((section(".sdata")));
extern V4_003A5CC0 ship_wobble_impact_gain __attribute__((section(".sdata")));
extern V4_003A5CC0 ship_wobble_bob_amplitude __attribute__((section(".sdata")));
extern V4_003A5CC0 ship_wobble_bob_rate __attribute__((section(".sdata")));
extern V4_003A5CC0 ship_wobble_load_gain __attribute__((section(".sdata")));
extern f32 ship_wobble_damping[3] __attribute__((section(".sdata")));
extern f32 ship_start_up_offset;
extern f32 ship_rest_height;
extern f32 ship_height_velocity[3] __attribute__((section(".sdata")));
extern V4_003A5CC0 ship_part_joint_offset __attribute__((section(".sdata")));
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
/* Per-frame update of the player's ship moby and the part mobys attached to it (created on first
   use): orients and places the ship, eases a value in its animation data toward a rest height
   (higher while the hero is close by and a line probe from him hits something), then moves every
   part to follow joint 1 of the ship. A nonzero skip_aim stops level 11 from turning the ship
   toward its fixed point. */
void update_ship_moby(ShipUpdateMoby *ship, s32 skip_aim) {
    /* the stack slots the C++ original's block-scoped locals shared */
    union {
        ShipMatrix m;                               /* the camera matrix of the last part */
        struct { V4_003A5CC0 v, d, o, e; } s;       /* work vectors of the first two parts */
    } u;
    V4_003A5CC0 joint_pos;
    union {
        struct { V4_003A5CC0 at, dir; } aim;        /* turn towards the fixed point */
        struct { V4_003A5CC0 pos, rot, tmp; } ch;   /* one child: old position and angles */
    } w;
    V4_003A5CC0 *look_target;
    s32 has_ground;
    s32 hit;
    s32 i;
    s32 j;
    s32 k;
    f32 sign;
    f32 ground_z;

    if (ship_part_mobys[0] == 0) {
        /* No parts exist yet, so this is the first frame: create them and pick the starting
           pose. */
        create_ship_parts((ShipPartMoby *)ship);
        if (game_mode == 0) {
            has_ground = 1;
            if (gravity_is_local != 0) {
                if (level_current == 11) {
                    u.s.v.x = 526.922f;
                    u.s.v.y = 200.0f;
                    u.s.v.z = 819.262f;
                    for (i = 0; i < 25; i++) {
                        sign = 1.0f;
                        if (0.0f < hero.fB0.w) sign = -1.0f;
                        vec_sub_ab(&u.s.d, &u.s.v, &ship->pos);
                        vec_set_length(&u.s.d, &u.s.d, sign);
                        vec_scale((f32 *)&u.s.d, &u.s.d, -1.0f);
                        matrix_align_up_from_down((s32)ship->m, (s32)&u.s.d, 0);
                    }
                    matrix_to_angles((f32 *)ship->m, (f32 *)&ship->m[3]);
                    if (vec_distance(&hero.fB0, &ship->pos) < 100.0f) {
                        sign = 1.0f;
                        if (0.0f < hero.fB0.w) sign = -1.0f;
                        vec_sub_ba(&u.s.e, &u.s.v, &ship->pos);
                        vec_set_length(&u.s.e, &u.s.e, sign);
                        u.s.d = u.s.v;
                        vec_scale((f32 *)&u.s.o, &u.s.e, 1.0f);
                        vec_add_ab(&u.s.o, &u.s.o, &ship->pos);
                        if (coll_line(&u.s.o, &u.s.d, 2, (s32)ship, 0) != 0) {
                            *(u128_t *)&ship->pos = collision_hit_position[0];
                        } else {
                            ship->pos = u.s.d;
                        }
                    }
                } else {
                    for (j = 0; j < 8; j++) {
                        ((void (*)(void *, void *, s32))moby_gravity_direction)(ship, &u.s.v, 0);
                        matrix_align_up_from_down((s32)ship->m, (s32)&u.s.v, 0);
                    }
                    matrix_to_angles((f32 *)ship->m, (f32 *)&ship->m[3]);
                    if (vec_distance(&hero.fB0, &ship->pos) < 100.0f) {
                        raycast_to_gravity_center_front(&ship->pos, &ship->pos, 0, 0, 0.5f);
                    }
                }
            } else {
                ground_z = raycast_down_height_front(&ship->pos, 0, 0, 0.5f);
                if (ground_z != 0.0f) {
                    ship->pos.z = ground_z;
                } else {
                    has_ground = 0;
                }
            }
            mat4_from_mat3(&ship_sequence_matrix, ship->m);
            ship_sequence_matrix.r[3] = ship->pos;
            if (has_ground) {
                vec_set_length(&u.s.v, &ship->m[2], ship_start_up_offset);
                vec_add_ab(&ship->pos, &ship->pos, &u.s.v);
            }
            ship_rest_height = ship->pos.z;
        }
        front_moby_wobble_init(ship, &ship_wobble_state, 0, 0, &ship_wobble_bob_amplitude, &ship_wobble_bob_rate, &ship_wobble_stiffness, ship_wobble_damping,
                      &ship_wobble_load_gain, &ship_wobble_max_tilt, &ship_wobble_impact_gain);
    }
    look_target = 0;
    if (game_mode == 0) {
        vec4_scale(&u.s.v, ship, 0.0009765625f);
        u.s.v.w += 1.0f;
        if (sphere_frustum_classify(&u.s.v, 50.0f) == -1) return;
        if (game_mode == 0) {
            hit = 0;
            if (vec_distance_xy(&ship->pos, &hero.f80) < 6.0f) {
                if (ship->fBC != 0) {
                    V4_003A5CC0 *pv = &u.s.v;      /* the probe point, tried twice */
                    *(u128_t *)&u.s.v = *(u128_t *)&hero.fE0;
                    u.s.v.z += 2.0f;
                    if (coll_line(&hero.fE0, pv, 0, hero.f25C0, 0) != 0) {
                        hit = 1;
                    } else {
                        vec_sub_ab(&u.s.d, &ship->pos, &hero.f80);
                        u.s.d.z = 0.0f;
                        vec_set_length(&u.s.d, &u.s.d, 0.4f);
                        vec_add_ab(&u.s.v, &u.s.v, &u.s.d);
                        hit = coll_line(&hero.fE0, pv, 0, hero.f25C0, 0) != 0;
                    }
                } else {
                    *(u128_t *)&u.s.v = *(u128_t *)&hero.fE0;
                    u.s.v.z += 2.0f;
                    hit = coll_line(&hero.fE0, &u.s.v, 0, hero.f25C0, 0) != 0;
                }
            }
            ship->fBC = hit;
            if (ship->fBC != 0 && gravity_is_local == 0) {
                approach_eased(&ship_wobble_state.f8, ship_height_velocity, ship_rest_height + 0.75f, 0.00080000004f, 0.00080000004f, 0.020000001f);
            } else {
                approach_eased(&ship_wobble_state.f8, ship_height_velocity, ship_rest_height, 0.00080000004f, 0.00080000004f, 0.020000001f);
            }
        }
    }
    /* Matrix of joint 1: the parts take its rotation, and in game states 2 and 6 its position
       plus an offset. */
    moby_joint_matrix((u8 *)ship, 1, (u8 *)&u.m);
    joint_pos = u.m.r[3];
    if (skip_aim == 0 && level_current == 11) {
        w.aim.at.x = 526.922f;
        w.aim.at.y = 200.0f;
        w.aim.at.z = 819.262f;
        sign = 1.0f;
        if (0.0f < hero.fB0.w) sign = -1.0f;
        vec_sub_ab(&w.aim.dir, &w.aim.at, &ship->pos);
        vec_set_length(&w.aim.dir, &w.aim.dir, sign);
        vec_scale((f32 *)&w.aim.dir, &w.aim.dir, -1.0f);
        matrix_align_up_from_down((s32)ship->m, (s32)&w.aim.dir, 0);
        matrix_to_angles((f32 *)ship->m, (f32 *)&ship->m[3]);
    }
    for (k = 0; ship_part_mobys[k] != 0; k++) {
        u8 *part_pvars;

        if (ship->f34 & 1) {
            ship_part_mobys[k]->f98 = 0;
            ship_part_mobys[k]->f34 |= 0x41;
        } else {
            ship_part_mobys[k]->f34 &= ~0x41;
            ship_part_mobys[k]->f98 = ship_part_mobys[k]->f24->f10;
        }
        w.ch.pos = ship_part_mobys[k]->pos;
        w.ch.rot = ship_part_mobys[k]->m[3];
        ship_part_mobys[k]->pos = ship->pos;
        copy_matrix_rows3(ship_part_mobys[k]->m, &u.m);
        if (game_mode == 2 || game_mode == 6) {
            vec_rotate_by_matrix(&w.ch.tmp, &ship_part_joint_offset, ship_part_mobys[k]->m);
            vec_add_ab(&ship_part_mobys[k]->pos, &joint_pos, &w.ch.tmp);
        }
        matrix_to_angles((f32 *)ship_part_mobys[k]->m, (f32 *)&ship_part_mobys[k]->m[3]);
        refresh_moby_spatial_bounds_from_basis(ship_part_mobys[k]);
        part_pvars = ship_part_mobys[k]->f68;
        vec_sub_ba(&w.ch.tmp, &ship_part_mobys[k]->pos, &w.ch.pos);
        if (moby_moving_collision((unsigned char *)ship_part_mobys[k]) != 0) {
            moby_record_motion(part_pvars + 0x30, &w.ch.tmp, &w.ch.rot, &ship_part_mobys[k]->m[3]);
        }
        if (hero.f360 >= 2 && hero.f35C == ship_part_mobys[k]) {
            look_target = &hero.f80;
        }
        if (game_mode != 0) {
            ship_part_mobys[k]->f98 = 0;
            ship->f98 = 0;
        } else if (ship->f98 != 0) {
            ship_part_mobys[k]->f98 = ship_part_mobys[k]->f24->f10;
        }
    }
    if (level_current == 12 || level_current == 18) {
        ship->m[3].x = 0.0f;
        ship->m[3].y = 0.0f;
    } else if (game_mode == 0) {
        moby_sway_update(ship, &ship_wobble_state, look_target);
    }
}
/* localdecomp:end func_003A5CC0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A6540);
