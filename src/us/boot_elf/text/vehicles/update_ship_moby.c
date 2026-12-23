#include "common.h"
#include "names/us/boot_elf.h"

/* NTSC-U counterpart of func_003A5CC0 (src/boot_elf/text/3A5CC0.c): the 60 Hz rates of the `approach_eased` easing call (1/1800, 1/60) */
typedef int u128_t __attribute__((mode(TI)));

/* declarations of 3A57E8.c's earlier functions */
typedef struct ShipPartVars { u8 pad[8]; void *f8; } ShipPartVars;
typedef struct { u8 pad[0x30]; u8 f30; u8 pad31; s16 f32; u16 f34; u8 pad36[0x63 - 0x36]; u8 f63; u8 pad64[4]; ShipPartVars *f68; } ShipPartMoby;
extern void create_ship_parts(ShipPartMoby *obj);

/* localdecomp:start func_U_003A5B80 */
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
extern ShipUpdateHeroView hero_us;
extern ShipUpdateMoby *D_U_0022D930[20];
extern ShipMatrix D_0016C650;
extern ShipWobbleHeightView D_U_0022D980;
extern u128_t D_U_002276E0[];
extern s32 game_mode_us;
extern s32 D_U_001D5BEC;
extern s32 level_current;
extern V4_003A5CC0 D_U_001D6F00 __attribute__((section(".sdata")));
extern V4_003A5CC0 D_U_001D6F10 __attribute__((section(".sdata")));
extern V4_003A5CC0 D_U_001D6F20 __attribute__((section(".sdata")));
extern V4_003A5CC0 D_U_001D6F30 __attribute__((section(".sdata")));
extern V4_003A5CC0 D_U_001D6F40 __attribute__((section(".sdata")));
extern V4_003A5CC0 D_U_001D6F50 __attribute__((section(".sdata")));
extern f32 D_U_001D6F60[3] __attribute__((section(".sdata")));
extern f32 D_U_001D6F6C;
extern f32 D_U_001D6F70;
extern f32 D_U_001D6F74[3] __attribute__((section(".sdata")));
extern V4_003A5CC0 D_U_001D6F80 __attribute__((section(".sdata")));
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
void update_ship_moby(ShipUpdateMoby *obj, s32 a1) {
    /* the stack slots the C++ original's block-scoped locals shared */
    union {
        ShipMatrix m;                               /* the camera matrix of the last part */
        struct { V4_003A5CC0 v, d, o, e; } s;       /* work vectors of the first two parts */
    } u;
    V4_003A5CC0 base;
    union {
        struct { V4_003A5CC0 at, dir; } aim;        /* turn towards the fixed point */
        struct { V4_003A5CC0 pos, rot, tmp; } ch;   /* one child: old position and angles */
    } w;
    V4_003A5CC0 *target;
    s32 flag;
    s32 r;
    s32 i;
    s32 j;
    s32 k;
    f32 s;
    f32 h;

    if (D_U_0022D930[0] == 0) {
        create_ship_parts((ShipPartMoby *)obj);
        if (game_mode_us == 0) {
            flag = 1;
            if (D_U_001D5BEC != 0) {
                if (level_current == 11) {
                    u.s.v.x = 526.922f;
                    u.s.v.y = 200.0f;
                    u.s.v.z = 819.262f;
                    for (i = 0; i < 25; i++) {
                        s = 1.0f;
                        if (0.0f < hero_us.fB0.w) s = -1.0f;
                        vec_sub_ab(&u.s.d, &u.s.v, &obj->pos);
                        vec_set_length(&u.s.d, &u.s.d, s);
                        vec_scale((f32 *)&u.s.d, &u.s.d, -1.0f);
                        matrix_align_up_from_down((s32)obj->m, (s32)&u.s.d, 0);
                    }
                    matrix_to_angles((f32 *)obj->m, (f32 *)&obj->m[3]);
                    if (vec_distance(&hero_us.fB0, &obj->pos) < 100.0f) {
                        s = 1.0f;
                        if (0.0f < hero_us.fB0.w) s = -1.0f;
                        vec_sub_ba(&u.s.e, &u.s.v, &obj->pos);
                        vec_set_length(&u.s.e, &u.s.e, s);
                        u.s.d = u.s.v;
                        vec_scale((f32 *)&u.s.o, &u.s.e, 1.0f);
                        vec_add_ab(&u.s.o, &u.s.o, &obj->pos);
                        if (coll_line(&u.s.o, &u.s.d, 2, (s32)obj, 0) != 0) {
                            *(u128_t *)&obj->pos = D_U_002276E0[0];
                        } else {
                            obj->pos = u.s.d;
                        }
                    }
                } else {
                    for (j = 0; j < 8; j++) {
                        ((void (*)(void *, void *, s32))moby_gravity_direction)(obj, &u.s.v, 0);
                        matrix_align_up_from_down((s32)obj->m, (s32)&u.s.v, 0);
                    }
                    matrix_to_angles((f32 *)obj->m, (f32 *)&obj->m[3]);
                    if (vec_distance(&hero_us.fB0, &obj->pos) < 100.0f) {
                        raycast_to_gravity_center_front(&obj->pos, &obj->pos, 0, 0, 0.5f);
                    }
                }
            } else {
                h = raycast_down_height_front(&obj->pos, 0, 0, 0.5f);
                if (h != 0.0f) {
                    obj->pos.z = h;
                } else {
                    flag = 0;
                }
            }
            mat4_from_mat3(&D_0016C650, obj->m);
            D_0016C650.r[3] = obj->pos;
            if (flag) {
                vec_set_length(&u.s.v, &obj->m[2], D_U_001D6F6C);
                vec_add_ab(&obj->pos, &obj->pos, &u.s.v);
            }
            D_U_001D6F70 = obj->pos.z;
        }
        front_moby_wobble_init(obj, &D_U_0022D980, 0, 0, &D_U_001D6F30, &D_U_001D6F40, &D_U_001D6F00, D_U_001D6F60,
                      &D_U_001D6F50, &D_U_001D6F10, &D_U_001D6F20);
    }
    target = 0;
    if (game_mode_us == 0) {
        vec4_scale(&u.s.v, obj, 0.0009765625f);
        u.s.v.w += 1.0f;
        if (sphere_frustum_classify(&u.s.v, 50.0f) == -1) return;
        if (game_mode_us == 0) {
            r = 0;
            if (vec_distance_xy(&obj->pos, &hero_us.f80) < 6.0f) {
                if (obj->fBC != 0) {
                    V4_003A5CC0 *pv = &u.s.v;      /* the probe point, tried twice */
                    *(u128_t *)&u.s.v = *(u128_t *)&hero_us.fE0;
                    u.s.v.z += 2.0f;
                    if (coll_line(&hero_us.fE0, pv, 0, hero_us.f25C0, 0) != 0) {
                        r = 1;
                    } else {
                        vec_sub_ab(&u.s.d, &obj->pos, &hero_us.f80);
                        u.s.d.z = 0.0f;
                        vec_set_length(&u.s.d, &u.s.d, 0.4f);
                        vec_add_ab(&u.s.v, &u.s.v, &u.s.d);
                        r = coll_line(&hero_us.fE0, pv, 0, hero_us.f25C0, 0) != 0;
                    }
                } else {
                    *(u128_t *)&u.s.v = *(u128_t *)&hero_us.fE0;
                    u.s.v.z += 2.0f;
                    r = coll_line(&hero_us.fE0, &u.s.v, 0, hero_us.f25C0, 0) != 0;
                }
            }
            obj->fBC = r;
            if (obj->fBC != 0 && D_U_001D5BEC == 0) {
                approach_eased(&D_U_0022D980.f8, D_U_001D6F74, D_U_001D6F70 + 0.75f, 0.000555555569f, 0.000555555569f, 0.0166666675f);
            } else {
                approach_eased(&D_U_0022D980.f8, D_U_001D6F74, D_U_001D6F70, 0.000555555569f, 0.000555555569f, 0.0166666675f);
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
        if (0.0f < hero_us.fB0.w) s = -1.0f;
        vec_sub_ab(&w.aim.dir, &w.aim.at, &obj->pos);
        vec_set_length(&w.aim.dir, &w.aim.dir, s);
        vec_scale((f32 *)&w.aim.dir, &w.aim.dir, -1.0f);
        matrix_align_up_from_down((s32)obj->m, (s32)&w.aim.dir, 0);
        matrix_to_angles((f32 *)obj->m, (f32 *)&obj->m[3]);
    }
    for (k = 0; D_U_0022D930[k] != 0; k++) {
        u8 *f68;

        if (obj->f34 & 1) {
            D_U_0022D930[k]->f98 = 0;
            D_U_0022D930[k]->f34 |= 0x41;
        } else {
            D_U_0022D930[k]->f34 &= ~0x41;
            D_U_0022D930[k]->f98 = D_U_0022D930[k]->f24->f10;
        }
        w.ch.pos = D_U_0022D930[k]->pos;
        w.ch.rot = D_U_0022D930[k]->m[3];
        D_U_0022D930[k]->pos = obj->pos;
        copy_matrix_rows3(D_U_0022D930[k]->m, &u.m);
        if (game_mode_us == 2 || game_mode_us == 6) {
            vec_rotate_by_matrix(&w.ch.tmp, &D_U_001D6F80, D_U_0022D930[k]->m);
            vec_add_ab(&D_U_0022D930[k]->pos, &base, &w.ch.tmp);
        }
        matrix_to_angles((f32 *)D_U_0022D930[k]->m, (f32 *)&D_U_0022D930[k]->m[3]);
        refresh_moby_spatial_bounds_from_basis(D_U_0022D930[k]);
        f68 = D_U_0022D930[k]->f68;
        vec_sub_ba(&w.ch.tmp, &D_U_0022D930[k]->pos, &w.ch.pos);
        if (moby_moving_collision((unsigned char *)D_U_0022D930[k]) != 0) {
            moby_record_motion(f68 + 0x30, &w.ch.tmp, &w.ch.rot, &D_U_0022D930[k]->m[3]);
        }
        if (hero_us.f360 >= 2 && hero_us.f35C == D_U_0022D930[k]) {
            target = &hero_us.f80;
        }
        if (game_mode_us != 0) {
            D_U_0022D930[k]->f98 = 0;
            obj->f98 = 0;
        } else if (obj->f98 != 0) {
            D_U_0022D930[k]->f98 = D_U_0022D930[k]->f24->f10;
        }
    }
    if (level_current == 12 || level_current == 18) {
        obj->m[3].x = 0.0f;
        obj->m[3].y = 0.0f;
    } else if (game_mode_us == 0) {
        moby_sway_update(obj, &D_U_0022D980, target);
    }
}
/* localdecomp:end func_U_003A5B80 */
