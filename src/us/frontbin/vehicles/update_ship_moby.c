#include "common.h"
#include "names/us/frontbin.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vehicles_types.h"

/*
 * NTSC-U version of `update_ship_moby`: the 60 Hz rates of the D_U_00229980 easing call (1/1800,
 * 1/60).
 */
/* localdecomp:start func_U_003A04A0 */
extern void create_ship_parts(struct Moby *obj);
#include "vu0.h"
typedef struct {
    /* 0x00 */ vu0_v4 r[4];
} M_003A04A0;
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 collision;
} K_003A04A0;
extern struct Hero hero_us;
extern struct Moby *D_U_00229930[20];
extern M_003A04A0 D_0016C650;
extern ShipSwayHeight D_U_00229980;
extern vu0_q D_U_002276E0[];
extern s32 game_mode_us;
extern s32 D_U_001D5BEC;
extern s32 level_current;
extern vu0_v4 D_U_001D6F00 __attribute__((section(".sdata")));
extern vu0_v4 D_U_001D6F10 __attribute__((section(".sdata")));
extern vu0_v4 D_U_001D6F20 __attribute__((section(".sdata")));
extern vu0_v4 D_U_001D6F30 __attribute__((section(".sdata")));
extern vu0_v4 D_U_001D6F40 __attribute__((section(".sdata")));
extern vu0_v4 D_U_001D6F50 __attribute__((section(".sdata")));
extern f32 D_U_001D6F60[3] __attribute__((section(".sdata")));
extern f32 D_U_001D6F6C;
extern f32 D_U_001D6F70;
extern f32 D_U_001D6F74[3] __attribute__((section(".sdata")));
extern vu0_v4 D_U_001D6F80 __attribute__((section(".sdata")));
__asm__(".extern D_U_001D6F00, 4");
__asm__(".extern D_U_001D6F10, 4");
__asm__(".extern D_U_001D6F20, 4");
__asm__(".extern D_U_001D6F30, 4");
__asm__(".extern D_U_001D6F40, 4");
__asm__(".extern D_U_001D6F50, 4");
__asm__(".extern D_U_001D6F60, 4");
__asm__(".extern D_U_001D6F6C, 4");
__asm__(".extern D_U_001D6F70, 4");
__asm__(".extern D_U_001D6F74, 4");
__asm__(".extern D_U_001D6F80, 4");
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
void update_ship_moby(struct Moby *obj, s32 a1) {
    /* the stack slots the C++ original's block-scoped locals shared */
    union {
        M_003A04A0 m;                               /* the camera matrix of the last part */
        struct { vu0_v4 v, d, o, e; } s;       /* work vectors of the first two parts */
    } u;
    vu0_v4 base;
    union {
        struct { vu0_v4 at, dir; } aim;        /* turn towards the fixed point */
        struct { vu0_v4 pos, rot, tmp; } ch;   /* one child: old position and angles */
    } w;
    vu0_v4 *target;
    s32 flag;
    s32 r;
    s32 i;
    s32 j;
    s32 k;
    f32 s;
    f32 h;

    if (D_U_00229930[0] == 0) {
        create_ship_parts(obj);
        if (game_mode_us == 0) {
            flag = 1;
            if (D_U_001D5BEC != 0) {
                if (level_current == 11) {
                    u.s.v.x = 526.922f;
                    u.s.v.y = 200.0f;
                    u.s.v.z = 819.262f;
                    for (i = 0; i < 25; i++) {
                        s = 1.0f;
                        if (0.0f < hero_us.gravity_point.w) s = -1.0f;
                        vec_sub_ab(&u.s.d, &u.s.v, &obj->position);
                        vec_set_length(&u.s.d, &u.s.d, s);
                        vec_scale((f32 *)&u.s.d, &u.s.d, -1.0f);
                        matrix_align_up_from_down((s32)obj->matrix, (s32)&u.s.d, 0);
                    }
                    matrix_to_angles((f32 *)obj->matrix, (f32 *)&obj->rotation);
                    if (vec_distance(&hero_us.gravity_point, &obj->position) < 100.0f) {
                        s = 1.0f;
                        if (0.0f < hero_us.gravity_point.w) s = -1.0f;
                        vec_sub_ba(&u.s.e, &u.s.v, &obj->position);
                        vec_set_length(&u.s.e, &u.s.e, s);
                        u.s.d = u.s.v;
                        vec_scale((f32 *)&u.s.o, &u.s.e, 1.0f);
                        vec_add_ab(&u.s.o, &u.s.o, &obj->position);
                        if (coll_line(&u.s.o, &u.s.d, 2, (s32)obj, 0) != 0) {
                            *(vu0_q *)&obj->position = D_U_002276E0[0];
                        } else {
                            obj->position = u.s.d;
                        }
                    }
                } else {
                    for (j = 0; j < 8; j++) {
                        ((void (*)(void *, void *, s32))moby_gravity_direction)(obj, &u.s.v, 0);
                        matrix_align_up_from_down((s32)obj->matrix, (s32)&u.s.v, 0);
                    }
                    matrix_to_angles((f32 *)obj->matrix, (f32 *)&obj->rotation);
                    if (vec_distance(&hero_us.gravity_point, &obj->position) < 100.0f) {
                        raycast_to_gravity_center_front(&obj->position, &obj->position, 0, 0, 0.5f);
                    }
                }
            } else {
                h = raycast_down_height_front(&obj->position, 0, 0, 0.5f);
                if (h != 0.0f) {
                    obj->position.z = h;
                } else {
                    flag = 0;
                }
            }
            mat4_from_mat3(&D_0016C650, obj->matrix);
            D_0016C650.r[3] = obj->position;
            if (flag) {
                vec_set_length(&u.s.v, &obj->matrix[2], D_U_001D6F6C);
                vec_add_ab(&obj->position, &obj->position, &u.s.v);
            }
            D_U_001D6F70 = obj->position.z;
        }
        front_moby_wobble_init(obj, &D_U_00229980, 0, 0, &D_U_001D6F30, &D_U_001D6F40, &D_U_001D6F00, D_U_001D6F60,
                      &D_U_001D6F50, &D_U_001D6F10, &D_U_001D6F20);
    }
    target = 0;
    if (game_mode_us == 0) {
        vec4_scale(&u.s.v, obj, 0.0009765625f);
        u.s.v.w += 1.0f;
        if (sphere_frustum_classify(&u.s.v, 50.0f) == -1) return;
        if (game_mode_us == 0) {
            r = 0;
            if (vec_distance_xy(&obj->position, &hero_us.pos) < 6.0f) {
                if (obj->class_byte != 0) {
                    vu0_v4 *pv = &u.s.v;      /* the probe point, tried twice */
                    *(vu0_q *)&u.s.v = *(vu0_q *)&hero_us.pickup_point;
                    u.s.v.z += 2.0f;
                    if (coll_line(&hero_us.pickup_point, pv, 0, (s32)hero_us.body_moby, 0) != 0) {
                        r = 1;
                    } else {
                        vec_sub_ab(&u.s.d, &obj->position, &hero_us.pos);
                        u.s.d.z = 0.0f;
                        vec_set_length(&u.s.d, &u.s.d, 0.4f);
                        vec_add_ab(&u.s.v, &u.s.v, &u.s.d);
                        r = coll_line(&hero_us.pickup_point, pv, 0, (s32)hero_us.body_moby, 0) != 0;
                    }
                } else {
                    *(vu0_q *)&u.s.v = *(vu0_q *)&hero_us.pickup_point;
                    u.s.v.z += 2.0f;
                    r = coll_line(&hero_us.pickup_point, &u.s.v, 0, (s32)hero_us.body_moby, 0) != 0;
                }
            }
            obj->class_byte = r;
            if (obj->class_byte != 0 && D_U_001D5BEC == 0) {
                approach_eased(&D_U_00229980.pos_x, D_U_001D6F74, D_U_001D6F70 + 0.75f, 0.000555555569f, 0.000555555569f, 0.0166666675f);
            } else {
                approach_eased(&D_U_00229980.pos_x, D_U_001D6F74, D_U_001D6F70, 0.000555555569f, 0.000555555569f, 0.0166666675f);
            }
        }
    }
    moby_joint_matrix((u8 *)obj, 1, (u8 *)&u.m);
    base = u.m.r[3];
    if (a1 == 0 && level_current == 11) {
        w.aim.at.x = 526.922f;
        w.aim.at.y = 200.0f;
        w.aim.at.z = 819.262f;
        s = 1.0f;
        if (0.0f < hero_us.gravity_point.w) s = -1.0f;
        vec_sub_ab(&w.aim.dir, &w.aim.at, &obj->position);
        vec_set_length(&w.aim.dir, &w.aim.dir, s);
        vec_scale((f32 *)&w.aim.dir, &w.aim.dir, -1.0f);
        matrix_align_up_from_down((s32)obj->matrix, (s32)&w.aim.dir, 0);
        matrix_to_angles((f32 *)obj->matrix, (f32 *)&obj->rotation);
    }
    for (k = 0; D_U_00229930[k] != 0; k++) {
        u8 *f68;

        if (obj->mode_flags & 1) {
            D_U_00229930[k]->collision = 0;
            D_U_00229930[k]->mode_flags |= 0x41;
        } else {
            D_U_00229930[k]->mode_flags &= ~0x41;
            D_U_00229930[k]->collision = ((K_003A04A0 *)D_U_00229930[k]->pclass)->collision;
        }
        w.ch.pos = D_U_00229930[k]->position;
        w.ch.rot = D_U_00229930[k]->rotation;
        D_U_00229930[k]->position = obj->position;
        copy_matrix_rows3(D_U_00229930[k]->matrix, &u.m);
        if (game_mode_us == 2 || game_mode_us == 6) {
            vec_rotate_by_matrix(&w.ch.tmp, &D_U_001D6F80, D_U_00229930[k]->matrix);
            vec_add_ab(&D_U_00229930[k]->position, &base, &w.ch.tmp);
        }
        matrix_to_angles((f32 *)D_U_00229930[k]->matrix, (f32 *)&D_U_00229930[k]->rotation);
        refresh_moby_spatial_bounds_from_basis(D_U_00229930[k]);
        f68 = (u8 *)D_U_00229930[k]->pvar;
        vec_sub_ba(&w.ch.tmp, &D_U_00229930[k]->position, &w.ch.pos);
        if (moby_moving_collision((unsigned char *)D_U_00229930[k]) != 0) {
            moby_record_motion(f68 + 0x30, &w.ch.tmp, &w.ch.rot, &D_U_00229930[k]->rotation);
        }
        if (hero_us.ground_frames >= 2 && (struct Moby *)hero_us.ground_moby == D_U_00229930[k]) {
            target = &hero_us.pos;
        }
        if (game_mode_us != 0) {
            D_U_00229930[k]->collision = 0;
            obj->collision = 0;
        } else if (obj->collision != 0) {
            D_U_00229930[k]->collision = ((K_003A04A0 *)D_U_00229930[k]->pclass)->collision;
        }
    }
    if (level_current == 12 || level_current == 18) {
        obj->rotation.x = 0.0f;
        obj->rotation.y = 0.0f;
    } else if (game_mode_us == 0) {
        moby_sway_update(obj, &D_U_00229980, target);
    }
}
/* localdecomp:end func_U_003A04A0 */
