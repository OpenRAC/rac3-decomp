#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e1090.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "names/variants/levels/shared/gameplay/miniturret_barrel_point.h"
#include "vu0.h"


/* localdecomp:start func_L01_0032C6B8 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x48];
    s32 w48;
} S_32C6B8m;
typedef struct {
    u8 pad0[0x68];
    S_32C6B8m *p68;
} S_32C6B8;
extern u8 *joint_layer_get(s32 a0);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void matrix_rotation_to_quaternion(void *, void *);
extern void moby_point_position(void *, s32, void *);

/* Rotates the Miniturret's barrel joint so that it points along the given direction. */
void miniturret_barrel_point(S_32C6B8 *moby, vu0_q *direction) {
    struct { vu0_q a, b, c, d, e, f, g; } L;
    u8 *joint_layer;

    joint_layer = joint_layer_get(moby->p68->w48);
    L.a = L.d = *direction;
    L.e = 0;
    ((f32 *)&L.e)[2] = 1.0f;
    vec3_cross(&L.b, &L.a, &L.e);
    vec_set_length(&L.b, &L.b, 1.0f);
    vec3_cross(&L.c, &L.b, &L.a);
    matrix_rotation_to_quaternion(joint_layer + 0x10, &L.a);
    moby_point_position(moby, 0, &L.f);
    vec_rotate_by_matrix(&L.d, direction, (u8 *)moby + 0xC0);
    vec_add_ab(&L.g, &L.d, &L.f);
}
/* localdecomp:end func_L01_0032C6B8 */

/* localdecomp:start func_L01_0032C7A0 */
#include "vu0.h"

typedef int s128_0032C7A0 __attribute__((mode(TI)));

extern s32 hero_moby[];
extern u8 item_weapon_rows[];
typedef struct { u8 pad0[0x54]; u16 x54; u8 pad56[0xF0 - 0x56]; } MiniturretAmmoRow;
extern MiniturretAmmoRow weapon_table_l01_0032C7A0[];
extern s32 miniturret_idle_time;
__asm__(".extern D_L01_001DCE48_0032C7A0, 4");
extern u8 *moby_spawn(s32, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void gravity_up_0032C7A0(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern f32 fast_cos(f32);
extern void front_mat3_from_quat(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern s32 joint_layer_alloc_0032C7A0(s32, s32);
extern void moby_remove(void *);
extern s32 projectile_curve_acquire_0032C7A0(u8 *, s32, f32, f32, f32);
extern void moby_update_bounds(void *);

/* Spawns a thrown Miniturret at a position with a starting velocity, oriented like the hero, and
   loads it with the ammo of the weapon's current level. Returns the moby, or 0 if no moby or
   joint layer was free. */
u8 *miniturret_turret_spawn(s128_0032C7A0 *pos, s128_0032C7A0 *velocity) {
    f32 world_up[4];
    f32 barrel_axis[4];
    f32 tilt_quat[4];
    f32 tilt_axis[4];
    f32 tilt_matrix[12];
    f32 half_angle;
    u16 ammo;
    s32 idle_frames;
    u8 *vars;
    u8 *position;
    u8 *moby = moby_spawn(0x1366, 0x80);
    if (moby != 0) {
        *(f32 *)(moby + 0x2C) *= 0.75f;
        moby[0x30] = *(s16 *)(moby + 0x32) = 0xFF;
        *(u16 *)(moby + 0x34) |= 0x100;
        moby[0x20] = 0;
        position = moby + 0x10;
        vars = *(u8 **)(moby + 0x68);
        *(s128_0032C7A0 *)(moby + 0x10) = *pos;
        *(s128_0032C7A0 *)vars = *velocity;
        mat3_from_euler_vu0(moby + 0xC0, hero_moby[0] + 0xF0);
        gravity_up_0032C7A0(position, world_up);
        vec_set_length(barrel_axis, moby + 0xE0, 1.0f);
        vec3_cross(tilt_axis, barrel_axis, world_up);
        half_angle = vec3_dot(barrel_axis, world_up) * 0.5f;
        vec_scale(tilt_quat, tilt_axis, fast_sin(half_angle));
        tilt_quat[3] = fast_cos(half_angle);
        front_mat3_from_quat(tilt_quat, tilt_matrix);
        matrix_multiply(moby + 0xC0, tilt_matrix, moby + 0xC0);
        idle_frames = (miniturret_idle_time * 5 + 2) / 6;
        *(s32 *)(vars + 0x68) = 0;
        ammo = (weapon_table_l01_0032C7A0 + item_weapon_rows[0x15])->x54;
        qzero(vars + 0x10);
        *(s16 *)(vars + 0x66) = 0;
        *(f32 *)(vars + 0x10) = 1.0f;
        *(s32 *)(vars + 0x50) = 0;
        *(s128_0032C7A0 *)(vars + 0x30) = *(s128_0032C7A0 *)(vars + 0x10);
        *(s32 *)(vars + 0x44) = 0;
        *(u16 *)(vars + 0x64) = ammo;
        *(s16 *)(vars + 0x4C) = 1;
        *(s128_0032C7A0 *)(vars + 0x20) = *(s128_0032C7A0 *)(vars + 0x10);
        *(f32 *)(vars + 0x58) = 0.031415928f;
        *(s32 *)(vars + 0x40) = idle_frames;
        *(s32 *)(vars + 0x48) = joint_layer_alloc_0032C7A0((s32)moby, 0);
        if (*(s32 *)(vars + 0x48) == -1) {
            moby_remove(moby);
            return 0;
        }
        *(s8 *)(vars + 0x4F) = projectile_curve_acquire_0032C7A0(moby, 0, 1.0f, 1.0f, 1.0f);
        *(s8 *)(vars + 0x4E) = -1;
        *(s32 *)(vars + 0x70) = 0;
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L01_0032C7A0 */

/* localdecomp:start func_L01_0032C9F0 */
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    s128 q0;
    s128 q10;
    f32 f20;
    s32 w24;
    u8 pad28[0x30 - 0x28];
} MiniturretShot;
typedef struct {
    s32 a[0x40];
    s32 b[0x40];
    s32 c[8];
    s32 w220;
    s32 w224;
    s32 w228;
} MiniturretList;
extern MiniturretShot miniturret_shots[];
extern MiniturretList miniturret_list[];

/* Clears the 100 Miniturret shot slots and the list of deployed Miniturrets, which keeps at most
   5 of them active. */
void miniturret_list_init(void) {
    s32 i;
    MiniturretList *list;

    for (i = 99; i >= 0; i--) {
        miniturret_shots[i].w24 = 0;
    }
    list = miniturret_list;
    list->w228 = 5;
    list->w224 = 0;
    list->w220 = 0;
    for (i = 0; i < 64; i++) {
        list->a[i] = 0;
        list->b[i] = 0;
    }
    for (i = 7; i >= 0; i--) {
        miniturret_list->c[i] = 0;
    }
}
/* localdecomp:end func_L01_0032C9F0 */

/* localdecomp:start func_L01_0032CA80 */
extern void nearest_mobys_pick(void *a0);

/* Activates the deployed Miniturrets nearest the hero. */
void miniturret_list_pick_nearest(void) {
    nearest_mobys_pick(miniturret_list);
}
/* localdecomp:end func_L01_0032CA80 */

/* localdecomp:start func_L01_0032CAA0 */
typedef struct {
    u8 pad0[0x66];
    u16 h66;
} S_32CAA0m;
typedef struct {
    u8 pad0[0x68];
    S_32CAA0m *p68;
} S_32CAA0;
extern void moby_point_position(void *, s32, void *);

/* Puts a shot in the first free slot, starting at the turret's joint point 1 with the given
   per-frame velocity and a lifetime of 100, and counts it as in flight. */
void miniturret_shot_spawn(S_32CAA0 *turret, s128 *velocity) {
    s128 muzzle;
    S_32CAA0m *vars;
    MiniturretShot *shot;
    s32 i;

    vars = turret->p68;
    moby_point_position(turret, 1, &muzzle);
    for (i = 0; i < 100; i++) {
        if (miniturret_shots[i].w24 == 0) {
            shot = &miniturret_shots[i];
            vars->h66++;
            shot->w24 = (s32)turret;
            shot->f20 = 100.0f;
            shot->q10 = *velocity;
            shot->q0 = muzzle;
            break;
        }
    }
}
/* localdecomp:end func_L01_0032CAA0 */

/* localdecomp:start func_L01_0032CB38 */
typedef struct {
    vu0_q pos;
    vu0_q step;
    f32 timer;
    s32 owner;
    u8 pad28[8];
} Entry_32CB38;
typedef struct {
    u8 pad0[1];
    u8 tier;
    u8 pad2[0x6A];
    f32 damage;
    u8 pad70[0x80];
} MiniturretDamageRow;
typedef struct {
    u8 pad0[0x18];
    u8 *hit;
    u8 pad1C[4];
    u8 point[16];
} Hit_32CB38;
typedef struct {
    vu0_q direction;
    u8 pad10[8];
    u8 type;
    u8 mode;
    u16 source;
    u8 pad1C[0x14];
} MiniturretShotDamage;

extern Entry_32CB38 miniturret_shots_0032CB38[];
extern MiniturretDamageRow weapon_table_l01_0032CB38[];
extern Hit_32CB38 coll_result_0032CB38;
extern u8 coll_hit_point_l01[];
extern u8 item_weapon_rows[];
extern struct { u8 pad[0x25C0]; u8 *moby; } hero;
extern s32 timer_tick_seconds(void *);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern void func_L01_0034C9F0(void *, s32, void *);
extern void miniturret_hit_sparkles(u8 *, s32);

/* Moves every shot of this Miniturret and tests it against the world. A shot that times out or
   leaves the level is freed; one that hits an enemy damages it; each hit leaves sparkles. */
void miniturret_shot_hit(u8 *moby) {
    struct { vu0_q previous, direction; MiniturretShotDamage damage; } frame;
    s32 i;
    u8 *vars = *(u8 **)(moby + 0x68);

    for (i = 0; i < 100; i++) {
        Entry_32CB38 *shot;
        f32 *pos;
        u8 *hit;
        MiniturretDamageRow *weapon;
        f32 damage_amount;

        if (miniturret_shots_0032CB38[i].owner != (s32)moby)
            continue;
        shot = &miniturret_shots_0032CB38[i];
        pos = (f32 *)&shot->pos;
        if (timer_tick_seconds(&shot->timer) ||
            pos[0] < 2.0f || pos[0] > 1021.0f ||
            pos[1] < 2.0f || pos[1] > 1021.0f ||
            pos[2] < 2.0f || pos[2] > 1021.0f) {
            shot->owner = 0;
            (*(u16 *)(vars + 0x66))--;
            continue;
        }
        frame.previous = shot->pos;
        vec_add_ab(&shot->pos, &shot->pos, &shot->step);
        if (hero_ground_carry_check())
            vec_copy_unless_flag(shot, shot);
        if (!coll_line(&frame.previous, shot, 0, moby, 0))
            continue;
        hit = coll_result_0032CB38.hit;
        if (hit != 0) {
        if ((*(u16 *)(hit + 0x34) & 0x1000) ||
            (*(u8 **)(hit + 0x24))[0x46] == 5) {
            if (hit != hero.moby && *(s16 *)(hit + 0xAA) != 0x1366) {
                vec_set_length(&frame.direction, &shot->step, 1.0f);
                weapon = &weapon_table_l01_0032CB38[item_weapon_rows[0x15]];
                damage_amount = weapon->damage;
                if (weapon->tier >= 2)
                    damage_info_fill(&frame.damage, moby, 0x10010000, damage_amount, &frame.direction);
                else
                    damage_info_fill(&frame.damage, moby, 0x10000, damage_amount, &frame.direction);
                frame.damage.type = 1;
                frame.damage.mode = 3;
                frame.damage.source = *(u16 *)(moby + 0xAA);
                damage_queue(hit, &frame.damage);
                func_L01_0034C9F0(hit, 0x15, *(void **)(moby + 0xB8));
                shot->owner = 0;
                (*(u16 *)(vars + 0x66))--;
                miniturret_hit_sparkles(coll_hit_point_l01, 6);
                continue;
            }
        }
        shot->owner = 0;
        (*(u16 *)(vars + 0x66))--;
        miniturret_hit_sparkles(coll_hit_point_l01, 3);
        } else {
            shot->owner = 0;
            (*(u16 *)(vars + 0x66))--;
            miniturret_hit_sparkles(coll_result_0032CB38.point, 3);
        }
    }
}
/* localdecomp:end func_L01_0032CB38 */

/* localdecomp:start func_L01_0032CE18 */
extern void vec_set_length(void *, void *, f32);
extern void miniturret_shot_draw(void *, void *, void *);

/* Draws a tracer for every shot this Miniturret has in flight, from the shot back over 2.1 units
   of its path. */
void miniturret_shots_draw(void *turret) {
    u8 tail[16];
    MiniturretShot *shot;
    s32 i;

    for (i = 0; i < 100; i++) {
        shot = &miniturret_shots[i];
        if (shot->w24 == (s32)turret) {
            vec_set_length(tail, &shot->q10, 2.1f);
            vec_sub_ba(tail, shot, tail);
            miniturret_shot_draw(turret, shot, tail);
        }
    }
}
/* localdecomp:end func_L01_0032CE18 */

/* localdecomp:start func_L01_0032CEB8 */
/* Sets up a sprite quad for drawing: a 4 by 4 square in the YZ plane, standard texture
   coordinates and the default register words. */
void miniturret_quad_init(char *quad)
{
    *(long *)(quad + 112) = 0L;
    *(int *)(quad + 80) = 0;
    *(int *)(quad + 84) = 0;
    *(float *)(quad + 88) = 1.0f;
    *(int *)(quad + 92) = 0;
    *(int *)(quad + 96) = 0;
    *(float *)(quad + 100) = 1.0f;
    *(float *)(quad + 104) = 1.0f;
    *(float *)(quad + 108) = 1.0f;
    *(float *)(quad + 8) = -2.0f;
    *(float *)(quad + 24) = 2.0f;
    *(float *)(quad + 40) = -2.0f;
    *(float *)(quad + 56) = 2.0f;
    *(float *)(quad + 4) = -2.0f;
    *(float *)(quad + 36) = 2.0f;
    *(int *)(quad + 0) = 0;
    *(int *)(quad + 16) = 0;
    *(int *)(quad + 32) = 0;
    *(int *)(quad + 48) = 0;
    *(float *)(quad + 12) = 1.0f;
    *(float *)(quad + 28) = 1.0f;
    *(float *)(quad + 44) = 1.0f;
    *(long *)(quad + 128) = 0x0000FF9000000260L;
    *(float *)(quad + 20) = -2.0f;
    *(float *)(quad + 52) = 2.0f;
    *(float *)(quad + 60) = 1.0f;
}
/* localdecomp:end func_L01_0032CEB8 */

/* localdecomp:start func_L01_0032CF48 */
typedef struct { u8 p0[0x68]; u8 *w68; } MiniturretMoby;
extern s32 timer_tick(u8 *);
extern void miniturret_muzzle_draw(MiniturretMoby *);
extern void miniturret_shots_draw(void *);

/* Draw callback of the Miniturret: draws the muzzle flash while its timer runs, then the shots
   in flight. */
void miniturret_turret_draw(MiniturretMoby *moby) {
    if (timer_tick(moby->w68 + 68) == 0) {
        miniturret_muzzle_draw(moby);
    }
    miniturret_shots_draw(moby);
}
/* localdecomp:end func_L01_0032CF48 */

/* localdecomp:start func_L01_0032CF90 */
typedef struct {
    vu0_v4 m[4];
    u32 col[4];
    u8 pad50[0x20];
    long l70;
    long l78;
    long l80;
    long l88;
} A_0032CF90;
typedef struct {
    vu0_v4 m[4];
    vu0_v4 rot;
    vu0_v4 dir;
} MiniturretBillboard;

extern u8 item_weapon_rows[];
extern u8 weapon_table_l01_0032CF90[];
extern u8 game_camera_0032CF90[];
extern long fx_tex0(s32);
extern s32 rand_int(s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 rand_angle(void);
extern void matrix_from_angles(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void fx_quad_draw(void *, void *, s32);

/* Draws the muzzle glow as three camera-facing sprites, each half the size of the one before;
   the colors depend on the weapon's level. */
void miniturret_muzzle_glow(void *m, vu0_v4 *pos) {
    A_0032CF90 quad;
    MiniturretBillboard transform;
    f32 size;
    u8 *camera;
    u8 *row_late;
    u8 *row;
    long texture;
    s32 alpha;

    func_L01_0032CEB8_0032CF90((char *)&quad);
    texture = fx_tex0(0x2C);
    quad.l70 = 0;
    quad.l78 = texture;
    quad.l80 = 0x0000FF9000000260L;
    quad.l88 = 0x0000008000000048L;
    alpha = rand_int(0x30, 0x40);
    row = weapon_table_l01_0032CF90 + item_weapon_rows[0x15] * 0xF0;
    if (row[1] >= 2) {
        quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = (alpha << 24) + 0x4F1808;
    } else {
        quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = (alpha << 24) + 0x8183F;
    }
    camera = game_camera_0032CF90;
    transform.rot.w = 0.0f;
    transform.rot.z = fast_atan2(((vu0_v4 *)(camera + 0x140))->x - pos->x, ((vu0_v4 *)(camera + 0x140))->y - pos->y);
    transform.rot.y = -fast_atan2(vec_distance_xy(pos, camera + 0x140), ((vu0_v4 *)(camera + 0x140))->z - pos->z);
    transform.rot.x = rand_angle();
    matrix_from_angles(&transform, &transform.rot);
    vec_sub_ba(&transform.dir, camera + 0x140, pos);
    vec_set_length(&transform.dir, &transform.dir, 0.25f);
    transform.m[3].x = pos->x + transform.dir.x;
    transform.m[3].y = pos->y + transform.dir.y;
    transform.m[3].z = pos->z + transform.dir.z;
    transform.m[3].w = 1.0f;
    size = rand_range(0.3f, 0.4f);
    vec_scale(&quad.m[0], &quad.m[0], size);
    vec_scale(&quad.m[1], &quad.m[1], size);
    vec_scale(&quad.m[2], &quad.m[2], size);
    vec_scale(&quad.m[3], &quad.m[3], size);
    fx_quad_draw(&quad, &transform, 0);
    vec_scale(&quad.m[0], &quad.m[0], 0.5f);
    vec_scale(&quad.m[1], &quad.m[1], 0.5f);
    vec_scale(&quad.m[2], &quad.m[2], 0.5f);
    vec_scale(&quad.m[3], &quad.m[3], 0.5f);
    alpha = rand_int(0x40, 0x7F);
    row_late = weapon_table_l01_0032CF90 + item_weapon_rows[0x15] * 0xF0;
    if (row_late[1] >= 2) {
        quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = (alpha << 24) + 0x803010;
    } else {
        quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = (alpha << 24) + 0x103080;
    }
    fx_quad_draw(&quad, &transform, 0);
    vec_scale(&quad.m[0], &quad.m[0], 0.5f);
    vec_scale(&quad.m[1], &quad.m[1], 0.5f);
    vec_scale(&quad.m[2], &quad.m[2], 0.5f);
    vec_scale(&quad.m[3], &quad.m[3], 0.5f);
    quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = (rand_int(0x40, 0x7F) << 24) + 0x7F7F7F;
    fx_quad_draw(&quad, &transform, 0);
}
/* localdecomp:end func_L01_0032CF90 */

/* localdecomp:start func_L01_0032D348 */
typedef struct {
    vu0_v4 m[4];
    u32 col[4];
    f32 uv[8];
    long l70;
    long l78;
    long l80;
    long l88;
} MiniturretQuad;

extern u8 item_weapon_rows[];
extern u8 weapon_table_l01_0032D348[];
extern vu0_v4 camera_position;
extern void miniturret_quad_init_0032D348(char *);
extern void miniturret_muzzle_glow_0032D348(void *, void *);
extern void moby_point_position(void *, s32, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 rand_range(f32, f32);
extern s32 func_0013D3E0(void);
extern long fx_tex0(s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void fx_quad_draw(void *, void *, s32);

/* Draws the muzzle flash: two textured streaks, a narrow one and a twice as wide one, along the
   barrel from joint point 1, with a random length and a randomly flipped texture. */
void miniturret_muzzle_draw(MiniturretMoby *moby) {
    MiniturretQuad inner_quad;
    MiniturretQuad outer_quad;
    vu0_v4 basis[4];
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 muzzle;
    vu0_v4 inner_half_width;
    vu0_v4 outer_half_width;
    u8 *q;
    u8 *r;
    u8 *vars;

    vars = moby->w68;
    moby_point_position(moby, 1, &muzzle);
    start = muzzle;
    vec_set_length(&end, vars + 0x30, rand_range(2.0f, 4.0f));
    vec_rotate_by_matrix(&end, &end, (u8 *)moby + 0xC0);
    vec_add_ab(&end, &end, &muzzle);
    miniturret_muzzle_glow_0032D348(moby, &start);
    inner_quad.l78 = fx_tex0(0x17);
    inner_quad.l70 = 0;
    inner_quad.l80 = 0x0000FF9000000260L;
    inner_quad.l88 = 0x0000008000000048L;
    q = weapon_table_l01_0032D348 + item_weapon_rows[0x15] * 0xF0;
    if (q[1] >= 2) {
        inner_quad.col[2] = inner_quad.col[3] = 0x803010;
        inner_quad.col[0] = inner_quad.col[1] = 0x7F803010;
    } else {
        inner_quad.col[2] = inner_quad.col[3] = 0x103080;
        inner_quad.col[0] = inner_quad.col[1] = 0x7F103080;
    }
    outer_quad.l78 = fx_tex0(0x17);
    outer_quad.l80 = 0x0000FF9000000260L;
    outer_quad.l88 = 0x0000008000000048L;
    outer_quad.l70 = 0;
    r = weapon_table_l01_0032D348 + item_weapon_rows[0x15] * 0xF0;
    if (r[1] >= 2) {
        outer_quad.col[2] = outer_quad.col[3] = 0x803010;
        outer_quad.col[0] = outer_quad.col[1] = 0x3F803010;
    } else {
        outer_quad.col[2] = outer_quad.col[3] = 0x103080;
        outer_quad.col[0] = outer_quad.col[1] = 0x3F103080;
    }
    *(vu0_q *)&inner_half_width = 0;
    *(vu0_q *)&outer_half_width = 0;
    inner_half_width.w = 1.0f;
    outer_half_width.w = 1.0f;
    inner_half_width.z = rand_range(0.1f, 0.3f);
    outer_half_width.z = inner_half_width.z + inner_half_width.z;
    miniturret_quad_init_0032D348((char *)&inner_quad);
    miniturret_quad_init_0032D348((char *)&outer_quad);
    if ((func_0013D3E0() & 1) == 0) {
        inner_quad.uv[0] = 0.0f;
        inner_quad.uv[1] = 0.0f;
        inner_quad.uv[2] = 0.0f;
        inner_quad.uv[3] = 1.0f;
        inner_quad.uv[4] = 1.0f;
        inner_quad.uv[5] = 0.0f;
        inner_quad.uv[6] = 1.0f;
        inner_quad.uv[7] = 1.0f;
        outer_quad.uv[0] = 0.0f;
        outer_quad.uv[1] = 0.0f;
        outer_quad.uv[2] = 0.0f;
        outer_quad.uv[3] = 1.0f;
        outer_quad.uv[4] = 1.0f;
        outer_quad.uv[5] = 0.0f;
        outer_quad.uv[6] = 1.0f;
        outer_quad.uv[7] = 1.0f;
    } else {
        inner_quad.uv[0] = 0.0f;
        inner_quad.uv[1] = 1.0f;
        inner_quad.uv[2] = 0.0f;
        inner_quad.uv[3] = 0.0f;
        inner_quad.uv[4] = 1.0f;
        inner_quad.uv[5] = 1.0f;
        inner_quad.uv[6] = 1.0f;
        inner_quad.uv[7] = 0.0f;
        outer_quad.uv[0] = 0.0f;
        outer_quad.uv[1] = 1.0f;
        outer_quad.uv[2] = 0.0f;
        outer_quad.uv[3] = 0.0f;
        outer_quad.uv[4] = 1.0f;
        outer_quad.uv[5] = 1.0f;
        outer_quad.uv[6] = 1.0f;
        outer_quad.uv[7] = 0.0f;
    }
    vec_sub_ba(&basis[0], &end, &start);
    vec_set_length(&basis[0], &basis[0], 1.0f);
    vec_sub_ba(&basis[1], &camera_position, &start);
    vec3_cross(&basis[2], &basis[1], &basis[0]);
    vec_set_length(&basis[2], &basis[2], 1.0f);
    vec3_cross(&basis[1], &basis[0], &basis[2]);
    basis[3] = start;
    inner_quad.m[0] = inner_half_width;
    outer_quad.m[0] = outer_half_width;
    vec_scale(&inner_quad.m[1], &inner_quad.m[0], -1.0f);
    vec_scale(&outer_quad.m[1], &outer_quad.m[0], -1.0f);
    vec4_transform(&inner_quad.m[0], &inner_quad.m[0], basis);
    vec4_transform(&inner_quad.m[1], &inner_quad.m[1], basis);
    vec4_transform(&outer_quad.m[0], &outer_quad.m[0], basis);
    vec4_transform(&outer_quad.m[1], &outer_quad.m[1], basis);
    inner_half_width.z = inner_half_width.z * 0.15f;
    basis[3] = end;
    outer_half_width.z = inner_half_width.z + inner_half_width.z;
    inner_quad.m[2] = inner_half_width;
    outer_quad.m[2] = outer_half_width;
    vec_scale(&inner_quad.m[3], &inner_quad.m[2], -1.0f);
    vec_scale(&outer_quad.m[3], &outer_quad.m[2], -1.0f);
    vec4_transform(&inner_quad.m[2], &inner_quad.m[2], basis);
    vec4_transform(&inner_quad.m[3], &inner_quad.m[3], basis);
    vec4_transform(&outer_quad.m[2], &outer_quad.m[2], basis);
    vec4_transform(&outer_quad.m[3], &outer_quad.m[3], basis);
    fx_quad_draw(&inner_quad, 0, 0);
    fx_quad_draw(&outer_quad, 0, 0);
}
/* localdecomp:end func_L01_0032D348 */

/* localdecomp:start func_L01_0032D7E8 */
#include "vu0.h"

typedef struct {
    vu0_v4 m[4];
    u32 col[4];
    u8 pad50[0x20];
    long l70;
    long l78;
    long l80;
    long l88;
} A_0032D7E8;
typedef struct {
    vu0_v4 m[4];
    vu0_v4 rot;
    vu0_v4 dir;
} B_0032D7E8;

extern u8 item_weapon_rows[];
extern u8 weapon_table_l01_0032D7E8[];
extern u8 game_camera_0032D7E8[];
extern void miniturret_quad_init_0032D7E8(char *);
extern long fx_tex0(s32);
extern s32 rand_int(s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 rand_angle(void);
extern void matrix_from_angles(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void fx_quad_draw(void *, void *, s32);

/* Draws the glow of a shot as three camera-facing sprites of shrinking size; the outer color
   depends on the weapon's level. */
void miniturret_shot_glow(void *m, vu0_v4 *pos) {
    A_0032D7E8 quad;
    B_0032D7E8 transform;
    f32 size;
    u8 *camera;
    u8 *row;
    long texture;
    s32 alpha;

    miniturret_quad_init_0032D7E8((char *)&quad);
    texture = fx_tex0(0xB);
    quad.l70 = 0;
    quad.l78 = texture;
    quad.l80 = 0x0000FF9000000260L;
    quad.l88 = 0x0000008000000048L;
    alpha = rand_int(0x30, 0x40);
    row = weapon_table_l01_0032D7E8 + item_weapon_rows[0x15] * 0xF0;
    if (row[1] >= 2) {
        quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = (alpha << 24) + 0x806060;
    } else {
        quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = (alpha << 24) + 0x80;
    }
    camera = game_camera_0032D7E8;
    transform.rot.w = 0.0f;
    transform.rot.z = fast_atan2(((vu0_v4 *)(camera + 0x140))->x - pos->x, ((vu0_v4 *)(camera + 0x140))->y - pos->y);
    transform.rot.y = -fast_atan2(vec_distance_xy(pos, camera + 0x140), ((vu0_v4 *)(camera + 0x140))->z - pos->z);
    transform.rot.x = rand_angle();
    matrix_from_angles(&transform, &transform.rot);
    vec_sub_ba(&transform.dir, camera + 0x140, pos);
    vec_set_length(&transform.dir, &transform.dir, 0.25f);
    transform.m[3].x = pos->x;
    transform.m[3].y = pos->y;
    transform.m[3].z = pos->z;
    transform.m[3].w = 1.0f;
    size = rand_range(0.03f, 0.0625f);
    vec_scale(&quad.m[0], &quad.m[0], size);
    vec_scale(&quad.m[1], &quad.m[1], size);
    vec_scale(&quad.m[2], &quad.m[2], size);
    vec_scale(&quad.m[3], &quad.m[3], size);
    fx_quad_draw(&quad, &transform, 0);
    vec_scale(&quad.m[0], &quad.m[0], 0.5f);
    vec_scale(&quad.m[1], &quad.m[1], 0.5f);
    vec_scale(&quad.m[2], &quad.m[2], 0.5f);
    vec_scale(&quad.m[3], &quad.m[3], 0.5f);
    quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = (rand_int(0x40, 0x7F) << 24) + 0x1F1F1F;
    fx_quad_draw(&quad, &transform, 0);
    vec_scale(&quad.m[0], &quad.m[0], 0.5f);
    vec_scale(&quad.m[1], &quad.m[1], 0.5f);
    vec_scale(&quad.m[2], &quad.m[2], 0.5f);
    vec_scale(&quad.m[3], &quad.m[3], 0.5f);
    quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = (rand_int(0x40, 0x7F) << 24) + 0x7F7F7F;
    fx_quad_draw(&quad, &transform, 0);
}
/* localdecomp:end func_L01_0032D7E8 */

/* localdecomp:start func_L01_0032DB08 */
typedef struct {
    vu0_v4 m[4];
    u32 col[4];
    f32 uv[8];
    long l70;
    long l78;
    long l80;
    long l88;
} A_0032DB08;

extern u8 item_weapon_rows[];
extern u8 weapon_table_l01_0032DB08[];
extern vu0_v4 camera_position;
extern void miniturret_quad_init_0032DB08(char *);
extern void miniturret_shot_glow_0032DB08(void *, void *);
extern long fx_tex0(s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void fx_quad_draw(void *, void *, s32);

/* Draws one shot: its glow at the head and two textured streaks from there to the tail point. */
void miniturret_shot_draw(void *turret, void *head_point, void *tail_point) {
    vu0_v4 *head = head_point;
    vu0_v4 *tail = tail_point;
    A_0032DB08 core_quad;
    A_0032DB08 glow_quad;
    vu0_v4 basis[4];
    vu0_v4 core_half_width;
    vu0_v4 glow_half_width;
    u8 *q;
    u8 *r;

    core_quad.l78 = fx_tex0(0xE);
    core_quad.col[0] = core_quad.col[1] = 0x7F7F7F7F;
    core_quad.l80 = 0x0000FF9000000260L;
    core_quad.l70 = 0;
    core_quad.l88 = 0x0000008000000048L;
    glow_quad.l78 = fx_tex0(0xE);
    glow_quad.l80 = 0x0000FF9000000260L;
    glow_quad.l88 = 0x0000008000000048L;
    glow_quad.l70 = 0;
    q = weapon_table_l01_0032DB08 + item_weapon_rows[0x15] * 0xF0;
    if (q[1] >= 2) {
        glow_quad.col[0] = glow_quad.col[1] = 0x7F806060;
    } else {
        glow_quad.col[0] = glow_quad.col[1] = 0x7F000080;
    }
    *(vu0_q *)&core_half_width = 0;
    *(vu0_q *)&glow_half_width = 0;
    core_half_width.z = 0.015f;
    glow_half_width.z = 0.0824999958f;
    core_half_width.w = 1.0f;
    glow_half_width.w = 1.0f;
    miniturret_quad_init_0032DB08((char *)&core_quad);
    miniturret_quad_init_0032DB08((char *)&glow_quad);
    miniturret_shot_glow_0032DB08(turret, head);
    core_quad.uv[0] = 0.0f;
    core_quad.uv[1] = 0.0f;
    core_quad.uv[2] = 0.0f;
    core_quad.uv[3] = 1.0f;
    core_quad.uv[4] = 1.0f;
    core_quad.uv[5] = 0.0f;
    core_quad.uv[6] = 1.0f;
    core_quad.uv[7] = 1.0f;
    glow_quad.uv[0] = 0.0f;
    glow_quad.uv[1] = 0.0f;
    glow_quad.uv[2] = 0.0f;
    glow_quad.uv[3] = 1.0f;
    glow_quad.uv[4] = 1.0f;
    glow_quad.uv[5] = 0.0f;
    glow_quad.uv[6] = 1.0f;
    glow_quad.uv[7] = 1.0f;
    vec_sub_ba(&basis[0], tail, head);
    vec_set_length(&basis[0], &basis[0], 1.0f);
    vec_sub_ba(&basis[1], &camera_position, head);
    vec3_cross(&basis[2], &basis[1], &basis[0]);
    vec_set_length(&basis[2], &basis[2], 1.0f);
    vec3_cross(&basis[1], &basis[0], &basis[2]);
    basis[3] = *head;
    core_quad.m[0] = core_half_width;
    glow_quad.m[0] = glow_half_width;
    vec_scale(&core_quad.m[1], &core_quad.m[0], -1.0f);
    vec_scale(&glow_quad.m[1], &glow_quad.m[0], -1.0f);
    vec4_transform(&core_quad.m[0], &core_quad.m[0], basis);
    vec4_transform(&core_quad.m[1], &core_quad.m[1], basis);
    vec4_transform(&glow_quad.m[0], &glow_quad.m[0], basis);
    vec4_transform(&glow_quad.m[1], &glow_quad.m[1], basis);
    basis[3] = *tail;
    r = weapon_table_l01_0032DB08 + item_weapon_rows[0x15] * 0xF0;
    if (r[1] >= 2) {
        glow_quad.col[2] = glow_quad.col[3] = 0x806060;
    } else {
        glow_quad.col[2] = glow_quad.col[3] = 0x80;
    }
    core_half_width.z = core_half_width.z * 0.25f;
    glow_half_width.z = core_half_width.z * 5.5f;
    core_quad.m[2] = core_half_width;
    glow_quad.m[2] = glow_half_width;
    vec_scale(&core_quad.m[3], &core_quad.m[2], -1.0f);
    vec_scale(&glow_quad.m[3], &glow_quad.m[2], -1.0f);
    vec4_transform(&core_quad.m[2], &core_quad.m[2], basis);
    vec4_transform(&core_quad.m[3], &core_quad.m[3], basis);
    vec4_transform(&glow_quad.m[2], &glow_quad.m[2], basis);
    vec4_transform(&glow_quad.m[3], &glow_quad.m[3], basis);
    fx_quad_draw(&core_quad, 0, 0);
    fx_quad_draw(&glow_quad, 0, 0);
}
/* localdecomp:end func_L01_0032DB08 */

/* localdecomp:start func_L01_0032DED0 */
extern vu0_v4 camera_position;
extern f32 miniturret_sparkle_speed_min;
__asm__(".extern D_L01_001DCE90, 4");
extern f32 miniturret_sparkle_speed_max;
__asm__(".extern D_L01_001DCE94, 4");
extern f32 miniturret_sparkle_rise_min;
__asm__(".extern D_L01_001DCE98, 4");
extern f32 miniturret_sparkle_rise_max;
__asm__(".extern D_L01_001DCE9C, 4");
extern f32 D_L01_001DCEA0;
__asm__(".extern D_L01_001DCEA0, 4");
extern f32 miniturret_sparkle_size_min;
__asm__(".extern D_L01_001DCEA4, 4");
extern f32 miniturret_sparkle_size_max;
__asm__(".extern D_L01_001DCEA8, 4");
extern u8 item_weapon_rows[];
extern u8 weapon_table_l01[];
extern void gravity_up(void *, void *);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range_signed(f32, f32);
extern s32 func_0013D3E0(void);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, u32, s32, s32, void *, f32, s32);

/* Spawns the given number of pairs of sparkle particles at a shot's impact point, thrown out
   around the surface's up direction. */
void miniturret_hit_sparkles(u8 *pos, s32 count) {
    vu0_v4 velocity, at, to_camera, world_up, base, camera_push;
    f32 size, speed;
    s32 spin, i;
    u32 colour;
    u8 *sparkle;
    u8 *row;

    vec_sub_ab(&to_camera, &camera_position, pos);
    gravity_up(pos, &world_up);
    speed = vec3_dot(&world_up, &to_camera);
    vec_scale(&base, &world_up, speed);
    vec_sub_ab(&to_camera, &to_camera, &base);
    for (i = 0; i < count; i++) {
            colour = 0x7F000080;
            size = rand_range(miniturret_sparkle_size_min, miniturret_sparkle_size_max);
            spin = rand_below(2);
            if (spin == 0) spin--;
            vec_rotate_axis(&velocity, &to_camera, &world_up, rand_range(-1.0471976f, 1.0471976f));
            speed = rand_range(miniturret_sparkle_speed_min, miniturret_sparkle_speed_max) * 0.020000001f;
            vec_set_length(&velocity, &velocity, speed);
            velocity.z = rand_range(miniturret_sparkle_rise_min, miniturret_sparkle_rise_max) * 0.020000001f;
            *(vu0_q *)&at = *(vu0_q *)pos;
            at.x += rand_range_signed(0.0f, 0.15f);
            at.y += rand_range_signed(0.0f, 0.15f);
            at.z += rand_range_signed(0.0f, 0.15f);
            row = weapon_table_l01 + item_weapon_rows[0x15] * 0xF0;
            if (row[1] >= 2) colour = 0x7F806060;
            if ((func_0013D3E0() & 1) == 0) {
                vec_scale(&velocity, &velocity, 1.5f);
                sparkle = particle_spawn_sparkle(&at, 0x32, size * 0.1f * 3.5f, size, colour, 0, spin, &velocity, D_L01_001DCEA0 * 1.44f, 1);
                if (sparkle) sparkle[9] = 0x74;
                sparkle = particle_spawn_sparkle(&at, 0x32, size * 0.07f * 3.5f, size * 0.7f, 0x7F7F7F7F, 1, -spin, &velocity, D_L01_001DCEA0 * 1.44f, 1);
                if (sparkle) sparkle[9] = 0x74;
            } else {
                vec_sub_ba(&camera_push, &camera_position, &at);
                vec_set_length(&camera_push, &camera_push, speed);
                vec_add_ab(&velocity, &velocity, &camera_push);
                sparkle = particle_spawn_sparkle(&at, 0x21, size * 0.1f * 20.5f, size, colour, 0, spin, &velocity, D_L01_001DCEA0 * 1.44f, 1);
                if (sparkle) sparkle[9] = 0x74;
                sparkle = particle_spawn_sparkle(&at, 0x21, size * 0.07f * 20.5f, size * 0.7f, 0x7F7F7F7F, 1, -spin, &velocity, D_L01_001DCEA0 * 1.44f, 1);
                if (sparkle) sparkle[9] = 0x74;
            }
        }
}
/* localdecomp:end func_L01_0032DED0 */

/* localdecomp:start func_L01_0032E2B0 */
/* Switches a Miniturret that is not already being destroyed to state 8, which blows it up. */
void miniturret_turret_expire(void *moby) {
    if ((u8) (*(u8 *)((u8 *)moby + 0x20)) < 8U) {
        *(u8 *)((u8 *)moby + 0x20) = 8U;
    }
}
/* localdecomp:end func_L01_0032E2B0 */

/* localdecomp:start func_L01_0032E2D0 */
typedef struct {
    vu0_v4 start, to, velocity;
    u8 *hit;
    s32 *ignore;
    s32 ignore_count;
    f32 radius, bounce_keep, scale;
    s32 zero48, zero4c, enabled;
    u8 *material;
    s32 enabled58;
    f32 skin;
} ShotBounceQuery;

extern s32 miniturret_next_platform_slot;
__asm__(".extern D_L01_001DCE4C, 16");
extern f32 megaturret_gravity;
__asm__(".extern D_L01_001DCEB0, 4");
extern f32 megaturret_bounce_keep;
__asm__(".extern D_L01_001DCEB8, 4");
extern void *water_tiles;
__asm__(".extern D_L01_001E1090, 4");
extern void *water_tile_count;
__asm__(".extern D_L01_001E1098_0032E2D0, 16");
extern u8 megaturret_list[];
extern u8 *miniturret_platform_mobys[];
extern f32 miniturret_platform_offsets[][3];
extern u8 *carry_platform;
extern s32 level_custom_gravity, gravity_cylinder_mode;
__asm__(".extern D_L01_001D673C_0032E2D0, 16");
__asm__(".extern D_L01_001D6740_0032E2D0, 16");
extern u8 *ball_touched_mobys[];
extern vu0_v4 hero_position;
extern s32 hero_state[];

extern void gravity_up(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void vec_scale(void *, void *, f32);
extern void front_mat3_from_quat(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void projectile_curve_update(s32, void *, s32);
extern void projectile_gravity(void *, void *, f32);
extern s32 shot_bounce_resolve(ShotBounceQuery *, s32);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern s32 material_class(void *);
extern void water_grid_disturb(void *, void *, s32, f32, f32, f32, f32);
extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
extern s32 moby_list_add(void *, void *);
extern void megaturret_list_pick_nearest(void);
extern s32 class_sound_play(s32, s32, void *, s32);
extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
extern void projectile_curve_release(s32);
extern void matrix_transpose_rotation(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 moby_anim_frame_number(void *);
extern void megaturret_target_find_0032E2D0(void *);
extern s32 projectile_curve_acquire(void *, s32, f32, f32, f32);
extern f32 dist2_xy(void *, void *);
extern s32 timer_tick_short(void *);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern s32 rand_int(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void megaturret_missile_fire_0032E2D0(void *);
extern void megaturret_target_aim_0032E2D0(void *);
extern s32 joint_layer_alloc(void *, s32);
extern void megaturret_turret_sink_0032E2D0(void *);
extern void megaturret_sink_bubbles_0032E2D0(void *);
extern void small_blast_spawn(void *, void *, s32, f32, f32);
extern void joint_layer_free(s32);
extern void moby_list_remove(void *, s32);
extern void moby_remove(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_fade_move(void *, void *, void *, void *, void *, s32, s32, s32, u32, u32);
extern void rand_direction(void *, f32, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern s32 megaturret_ground_below_0032E2D0(void *, void *, void *, f32);
extern void megaturret_turn_step(void *);
extern s32 timer_tick(u8 *);
extern void megaturret_joint_collision_check_0032E2D0(void *);
extern void megaturret_ride_moby_0032E2D0(void *);
extern void draw_callback_add(void (*)(void *), void *);
extern void megaturret_turret_draw(void *);

typedef struct { u8 pad[0x100]; s32 slot[16]; } MegaturretList;
extern MegaturretList megaturret_list_0032E2D0;
typedef struct { u8 pad0[0x80]; vu0_v4 pos; u8 pad90[0x368 - 0x90]; s16 h368; u8 pad36a[0x25C0 - 0x36A]; u8 *moby; } MegaturretHeroView;
extern MegaturretHeroView hero_0032E2D0;
/* Copies three floats. */
static __inline__ void copy3_0032E2D0(f32 *d, f32 *s) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}
/* Update of the upgraded, missile-firing Miniturret. States 1 to 9 follow the plain turret (fly,
   deploy, search, fire, fold, wait, sink, explode, remove); 10 and 11 move it to a new spot near
   the hero, which it does when enemies are near the hero but the turret is far away. */
void megaturret_turret_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 old_position;
    s32 ignored_classes[2];
    vu0_v4 world_up, barrel_axis, tilt_quat, tilt_axis, tilt_matrix[3];
    ShotBounceQuery sweep;
    vu0_v4 offset, platform_inverse[4];
    s32 sweep_result, surface_class, idx, n, found;
    f32 half_angle;
    u8 *other;
    u8 **unused_it;

    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 1;
        {
            s32 id = miniturret_next_platform_slot;
            *(s32 *)(vars + 0x6C) = id;
            miniturret_next_platform_slot = (id + 1) % 100;
        }
        *(s16 *)(vars + 0x90) = 150;
        *(s32 *)(moby + 0x98) = 0;
    case 1:
        gravity_up(moby + 0x10, &world_up);
        vec_set_length(&barrel_axis, moby + 0xE0, 1.0f);
        vec3_cross(&tilt_axis, &barrel_axis, &world_up);
        half_angle = vec3_dot(&barrel_axis, &world_up) * 0.5f;
        vec_scale(&tilt_quat, &tilt_axis, fast_sin(half_angle));
        tilt_quat.w = fast_cos(half_angle);
        front_mat3_from_quat(&tilt_quat, tilt_matrix);
        matrix_multiply(moby + 0xC0, tilt_matrix, moby + 0xC0);
        old_position = *(vu0_v4 *)(moby + 0x10);
        vec_add_ba(moby + 0x10, moby + 0x10, vars);
        projectile_curve_update(*(s8 *)(vars + 0x4F), vars, 0);
        projectile_gravity(moby + 0x10, vars, megaturret_gravity * 0.00040000002f);
        ignored_classes[0] = 0;
        ignored_classes[1] = 0xC5A;
        sweep.start = old_position;
        sweep.to = *(vu0_v4 *)(moby + 0x10);
        sweep.velocity = *(vu0_v4 *)vars;
        sweep.ignore = ignored_classes;
        sweep.radius = 0.13f;
        sweep.bounce_keep = megaturret_bounce_keep;
        sweep.scale = 0.5555556f;
        sweep.skin = 0.0962f;
        sweep.hit = moby;
        sweep.ignore_count = 2;
        sweep.zero48 = 0;
        sweep.zero4c = 0;
        sweep.enabled = 1;
        sweep.enabled58 = 1;
        sweep_result = shot_bounce_resolve(&sweep, -1);
        *(vu0_v4 *)(moby + 0x10) = sweep.to;
        *(vu0_v4 *)vars = sweep.velocity;
        if (hero_ground_carry_check() != 0) {
            vec_copy_unless_flag(moby + 0x10, moby + 0x10);
        }
        if (sweep_result != 2) {
            break;
        }
        if (sweep.hit == 0 || (*(s16 *)(sweep.hit + 0xAA) != 0xCB && *(s16 *)(sweep.hit + 0xAA) != 0x1366 &&
                               *(s16 *)(sweep.hit + 0xAA) != 0x1367)) {
            u8 *hit;
            qzero(vars);
            hit = sweep.hit;
            *(u8 **)(vars + 0x70) = hit;
            if (hit != 0) {
                *(f32 *)(vars + 0x74) = *(f32 *)(hit + 0x10);
                *(f32 *)(vars + 0x78) = *(f32 *)(hit + 0x14);
                *(f32 *)(vars + 0x7C) = *(f32 *)(hit + 0x18);
            }
            surface_class = material_class(sweep.material);
            if (surface_class == sweep_result) {
                *(f32 *)(vars + 8) = -0.030000001f;
                moby[0x20] = 7;
                if (sweep.material == 0) {
                    u8 *effect;
                    water_grid_disturb(water_tiles, water_tile_count, 1, *(f32 *)(moby + 0x10), *(f32 *)(moby + 0x14), 0.5f, -0.35f);
                    effect = fx_ring_spawn_level(moby + 0x10, 3, 2.0f, 1.025f);
                    if (effect != 0) {
                        effect[0x23] = 0x70;
                    }
                }
            } else if (surface_class == 1) {
                moby[0x20] = 8;
            } else {
                *(s8 *)(vars + 0x4E) = moby_list_add(&megaturret_list_0032E2D0, moby);
                megaturret_list_pick_nearest();
                if (megaturret_list_0032E2D0.slot[*(s8 *)(vars + 0x4E)] != 0) {
                    moby[0x20] = 2;
                    class_sound_play(1, 0, moby, 0x1367);
                    moby_anim_blend_flags(moby, 1, 0, 0, 0);
                } else {
                    moby[0x20] = 6;
                }
            }
            projectile_curve_release(*(s8 *)(vars + 0x4F));
            miniturret_platform_mobys[*(s32 *)(vars + 0x6C)] = carry_platform;
            if (carry_platform != 0) {
                vec_sub_ab(&offset, moby + 0x10, carry_platform + 0x10);
                matrix_transpose_rotation(platform_inverse, miniturret_platform_mobys[*(s32 *)(vars + 0x6C)] + 0xC0);
                vec4_transform(&offset, &offset, platform_inverse);
                copy3_0032E2D0(miniturret_platform_offsets[*(s32 *)(vars + 0x6C)], (f32 *)&offset);
            }
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        } else {
            vec_scale(vars, vars, 1.1f);
        }
        break;
    case 2:
        if (6.5f <= moby_anim_frame_number(moby)) {
            moby_anim_blend_flags(moby, 2, 0, 0, 0);
            moby[0x20] = 3;
        }
        break;
    case 3:
        megaturret_target_find_0032E2D0(moby);
        other = *(u8 **)(vars + 0x70);
        if (other != 0) {
            if (other[0x20] == 0xFE) {
                *(s32 *)(moby + 0x98) = 0;
                *(s8 *)(vars + 0x4F) = projectile_curve_acquire(moby, 0, 1.0f, 1.0f, 1.0f);
                moby[0x20] = 1;
                *(s32 *)(vars + 0x70) = 0;
            } else if (other[0x20] == 0xFD) {
                *(s32 *)(moby + 0x98) = 0;
                *(s8 *)(vars + 0x4F) = projectile_curve_acquire(moby, 0, 1.0f, 1.0f, 1.0f);
                moby[0x20] = 1;
                *(s32 *)(vars + 0x70) = 0;
            }
        }
        if (hero_0032E2D0.h368 == 0 && level_custom_gravity == 0 && gravity_cylinder_mode == 0) {
            if (400.0f < dist2_xy(&hero_0032E2D0.pos, moby + 0x10) && timer_tick_short(vars + 0x90) != 0) {
                s32 j;
                found = 0;
                n = ball_damage(&hero_0032E2D0.pos, 1, hero_0032E2D0.moby, 0, 20.0f);
                for (j = 0; j < n; j++) {
                    other = ball_touched_mobys[j];
                    if (other != 0 && *(u8 **)(other + 0x24) != 0 && (*(u8 **)(other + 0x24))[0x46] == 5) {
                        found = 1;
                    }
                }
                if (found != 0) {
                    *(s16 *)(vars + 0x90) = (rand_int(180, 240) * 5 + 2) / 6;
                    moby_set_state(moby, 10, -1);
                }
            }
        }
        break;
    case 4:
        megaturret_target_aim_0032E2D0(moby);
        megaturret_missile_fire_0032E2D0(moby);
        other = *(u8 **)(vars + 0x70);
        if (other != 0) {
            if (other[0x20] == 0xFE) {
                *(s32 *)(moby + 0x98) = 0;
                *(s8 *)(vars + 0x4F) = projectile_curve_acquire(moby, 0, 1.0f, 1.0f, 1.0f);
                moby[0x20] = 1;
                *(s32 *)(vars + 0x70) = 0;
            } else if (other[0x20] == 0xFD) {
                *(s32 *)(moby + 0x98) = 0;
                *(s8 *)(vars + 0x4F) = projectile_curve_acquire(moby, 0, 1.0f, 1.0f, 1.0f);
                moby[0x20] = 1;
                *(s32 *)(vars + 0x70) = 0;
            }
        }
        break;
    case 5:
        if (moby_anim_frame_number(moby) <= 1.0f) {
            moby_anim_blend_flags(moby, 0, 0, 0, 0);
            *(f32 *)(moby + 0x48) = 1.0f;
            moby[0x20] = 6;
        }
        break;
    case 6:
        if (megaturret_list_0032E2D0.slot[*(s8 *)(vars + 0x4E)] != 0) {
            moby[0x20] = 2;
            class_sound_play(1, 0, moby, 0x1367);
            moby_anim_blend_flags(moby, 1, 0, 0, 0);
            *(s32 *)(vars + 0x48) = joint_layer_alloc(moby, 0);
        }
        break;
    case 7:
        megaturret_turret_sink_0032E2D0(moby);
        megaturret_sink_bubbles_0032E2D0(moby);
        break;
    case 8:
        class_sound_play(3, 0, moby, 0x1367);
        small_blast_spawn(moby, moby + 0x10, -1, 0.5f, 13.0f);
        moby[0x20] = 9;
        *(u16 *)(moby + 0x34) = *(u16 *)(moby + 0x34) | 0x41;
        break;
    case 9:
        if (*(s32 *)(vars + 0x48) != -1) {
            joint_layer_free(*(s32 *)(vars + 0x48));
        }
        if (*(s8 *)(vars + 0x4E) != -1) {
            moby_list_remove(&megaturret_list_0032E2D0, *(s8 *)(vars + 0x4E));
        }
        moby_remove(moby);
        return;
    case 11:
        if (*(s16 *)(vars + 0x9E) == 2) {
            moby_set_state(moby, 3, -1);
            break;
        }
        if ((*(unsigned long *)(vars + 0x98) & 0xFFFFFFFF00000000UL) == 0x0001002100000000UL) {
            moby_play_sound(5, 0, moby);
        }
        moby_fade_move(moby, vars + 0x9C, vars + 0x9E, vars + 0x80, moby + 0xF0, 2, 3, 0x25, 0xFF8040, 0x8F1010);
        break;
    case 10:
        rand_direction(&offset, 3.0f, 6.5f);
        vec_add_ab(&offset, &offset, &hero_position);
        if (offset.z < hero_position.z) {
            offset.z = hero_position.z;
        }
        offset.z = raycast_down_height_front(&offset, 0, 0, 0.5f) + 1.0f;
        if (megaturret_ground_below_0032E2D0(vars + 0x80, &offset, moby, 10.0f) != 0 &&
            400.0f < dist2_xy(&hero_position, moby + 0x10) && hero_ground_carry_check() == 0) {
            moby_set_state(moby, 11, -1);
            moby_play_sound(5, 0, moby);
            *(s16 *)(vars + 0x9E) = 0;
            *(s16 *)(vars + 0x9C) = 0x25;
            break;
        }
        moby_set_state(moby, 3, -1);
        break;
    case 12:
        break;
    default:
        break;
    }
    if (moby[0x20] >= 2 && miniturret_platform_mobys[*(s32 *)(vars + 0x6C)] != 0) {
        copy3_0032E2D0((f32 *)&world_up, miniturret_platform_offsets[*(s32 *)(vars + 0x6C)]);
        world_up.w = 0.0f;
        vec_rotate_by_matrix(&world_up, &world_up, miniturret_platform_mobys[*(s32 *)(vars + 0x6C)] + 0xC0);
        vec_add_ab(moby + 0x10, miniturret_platform_mobys[*(s32 *)(vars + 0x6C)] + 0x10, &world_up);
    }
    if (moby[0x20] == 3 || moby[0x20] == 4) {
        megaturret_turn_step(moby);
    }
    timer_tick_seconds(vars + 0x5C);
    if (timer_tick(vars + 0x40) != 0 || hero_state[0] == 0x74) {
        if (moby[0x20] != 9) {
            moby[0x20] = 8;
        }
    }
    if (moby[0x20] == 3 || moby[0x20] == 4) {
        megaturret_joint_collision_check_0032E2D0(moby);
        if (megaturret_list_0032E2D0.slot[*(s8 *)(vars + 0x4E)] == 0) {
            moby_anim_blend_flags(moby, 1, 9, 0, 0);
            moby[0x20] = 5;
            *(f32 *)(moby + 0x48) = -1.0f;
            joint_layer_free(*(s32 *)(vars + 0x48));
            *(s32 *)(vars + 0x48) = -1;
            *(s16 *)(vars + 0x4C) = 1;
            *(s32 *)(vars + 0x50) = 0;
            *(s32 *)(vars + 0x44) = 0;
            *(s32 *)(vars + 0x64) = 0;
            *(vu0_v4 *)(vars + 0x30) = *(vu0_v4 *)(vars + 0x10);
            *(vu0_v4 *)(vars + 0x20) = *(vu0_v4 *)(vars + 0x10);
        }
    }
    if (moby[0x20] < 8 && *(u8 **)(vars + 0x70) != 0) {
        if (*(s32 *)(*(u8 **)(vars + 0x70) + 0x24) != 0) {
            megaturret_ride_moby_0032E2D0(moby);
        } else {
            *(s32 *)(vars + 0x70) = 0;
        }
    }
    draw_callback_add(megaturret_turret_draw, moby);
}
/* localdecomp:end func_L01_0032E2D0 */

/* localdecomp:start func_L01_0032EE48 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x18];
    s32 m18;
    u8 pad1c[0x20 - 0x1C];
    vu0_q m20;
} CollisionResult;
extern CollisionResult coll_result_0032EE48;
extern s32 hero_moby[];
extern void gravity_up_0032EE48(void *, void *);
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 collision_hit_material(void);
extern s32 coll_sphere_push_0032EE48(f32 *, s32, u8 *, f32);

/* Looks for standing room below a point, along the moby's up direction. On acceptable ground it
   writes the hit point, records the moby stood on (pvars +0x70) and returns 1; otherwise returns
   0. */
s32 megaturret_ground_below(vu0_q *hit_point, f32 *pos, u8 *moby, f32 depth) {
    vu0_v4 up;
    vu0_v4 end;
    u32 material;
    u8 *vars;
    s32 ratchet_moby;
    s32 ground_moby;
    vu0_q *coll_point;

    gravity_up_0032EE48(moby + 0x10, &up);
    vec_scale(&up, &up, -depth);
    vec_add_ba(&end, pos, &up);
    if (coll_line(pos, &end, 0x10, moby, 0) != 0) {
        material = collision_hit_material();
        if (material >= 2) {
            if (material != 11 && material != 7 && material != 13 && material != 14) {
                vars = *(u8 **)(moby + 0x68);
                coll_point = &coll_result_0032EE48.m20;
                *hit_point = *coll_point;
                ratchet_moby = hero_moby[0];
                if (coll_result_0032EE48.m18 != ratchet_moby) {
                    if (coll_sphere_push_0032EE48(pos, 2, (u8 *)ratchet_moby, 0.9f) != 0) {
                        return 0;
                    }
                    ground_moby = coll_result_0032EE48.m18;
                    if (ground_moby != 0 && vars != 0) {
                        *(s32 *)(vars + 0x70) = ground_moby;
                    } else {
                        *(s32 *)(vars + 0x70) = 0;
                    }
                    return 1;
                }
            }
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0032EE48 */

/* localdecomp:start func_L01_0032EF88 */
#include "vu0.h"
extern float megaturret_gravity;
__asm__(".extern D_L01_001DCEB0, 4");
extern void projectile_gravity(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 pad21[0x68 - 0x21];
    vu0_v4 *vel;
} GeObj;
/* Moves the upgraded turret while it sinks in liquid, with a tenth of the normal gravity, and
   switches to state 8 when it hits something. */
void megaturret_turret_sink(GeObj *moby) {
    vu0_v4 old_position;
    vu0_v4 *velocity = moby->vel;
    old_position = moby->pos;
    vec_add_ab(&moby->pos, &moby->pos, velocity);
    projectile_gravity(&moby->pos, velocity, megaturret_gravity * 0.00040000002f * 0.1f);
    if (coll_line(&old_position, &moby->pos, 0x10, moby, 0) != 0) {
        moby->b20 = 8;
    }
}
/* localdecomp:end func_L01_0032EF88 */

/* localdecomp:start func_L01_0032F020 */
extern s32 rand_below(s32);
extern f32 surface_height_at(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 particle_spawn_bubble(s32, s32, f32, f32, s32);

/* Spawns a bubble at the sinking upgraded turret, on about one call in four. */
void megaturret_sink_bubbles(u8 *moby) {
    f32 velocity[4];
    f32 surface_height;
    u8 *vars = *(u8 **)(moby + 0x68);

    if (rand_below(4) != 0) {
        return;
    }
    surface_height = surface_height_at(moby + 0x10, velocity);
    vec_scale(velocity, vars, 0.25f);
    particle_spawn_bubble((s32)(moby + 0x10), (s32)velocity, rand_range(0.05f, 0.1f) * 210000.0f, surface_height, 0x88A0A0A0);
}
/* localdecomp:end func_L01_0032F020 */

/* localdecomp:start func_L01_0032F0D8 */
extern void moby_point_position(void *, s32, void *);
extern s32 coll_sphere_push(f32 *, s32, u8 *, f32);
extern s32 collision_hit_count[];

/* Destroys the upgraded turret (state 8) when a small sphere at its joint point 0 is pushed out
   of collision and `collision_hit_count` is positive. */
void megaturret_joint_collision_check(u8 *moby) {
    f32 point[4];

    moby_point_position(moby, 0, point);
    if (coll_sphere_push(point, 2, moby, 0.25f) && collision_hit_count[0] > 0) {
        moby[32] = 8;
    }
}
/* localdecomp:end func_L01_0032F0D8 */

/* localdecomp:start func_L01_0032F138 */
extern s32 moby_carry_pose(u8 *, s32, u8 *, u8 *, u8 *, u8 *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern void *coll_hit_moby[];

/* Carries the upgraded turret along with the moby it stands on (pvars +0x70). On level 7 it also
   lets go when the ground probe below finds no moby. */
void megaturret_ride_moby(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);

    moby_carry_pose(moby, *(s32 *)(vars + 0x70), moby + 0x10, moby + 0xF0, moby + 0x10, moby + 0xF0);
    if (level_current == 7) {
        raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
        if (coll_hit_moby[0] == 0) {
            *(s32 *)(vars + 0x70) = 0;
        }
    }
}
/* localdecomp:end func_L01_0032F138 */

/* localdecomp:start func_L01_0032F1B8 */
typedef struct { s32 w[3]; } MegaturretSkipClasses;
typedef struct { f32 x, y, z, w; } Vec_0032F1B8;
typedef struct {
    u8 p0[0x10];
    vu0_q q10;
    Vec_0032F1B8 v20;
    vu0_q q30;
    u8 p40[0xC];
    s16 h4C;
    u8 p4E[6];
    s32 w54;
    u8 p58[4];
    s32 w5C;
    u8 *w60;
    u8 *w64;
    u8 p68[4];
} MegaturretSearchVars;
extern MegaturretSkipClasses D_L01_001DCED8_0032F1B8;
extern u8 D_L01_001DAFF0;
__asm__(".extern D_L01_001DAFF0, 16");
extern f32 megaturret_target_range;
__asm__(".extern D_L01_001DCEC4, 4");
extern void gravity_up(void *, void *);
extern void moby_point_position(void *, s32, void *);
extern u8 *gun_aim_target(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *, s32, s32, s32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void matrix_to_angles(void *, void *);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 rand_range(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);

/* Searches for a target for the upgraded turret; on finding one it starts firing (state 4).
   Without one, each time the current turn has finished it picks a new random direction to sweep
   towards. */
void megaturret_target_find(u8 *moby) {
    MegaturretSearchVars *vars = *(MegaturretSearchVars **)(moby + 0x68);
    vu0_v4 world_up;
    vu0_v4 muzzle;
    MegaturretSkipClasses params;
    vu0_v4 angles;
    vu0_v4 basis[4];
    vu0_v4 axis;
    Vec_0032F1B8 aim_hit;
    f32 yaw;
    f32 pitch;

    gravity_up(moby + 0x10, &world_up);
    moby_point_position(moby, 0, &muzzle);
    if (vars->w64 == 0) {
        params = D_L01_001DCED8_0032F1B8;
        if (D_L01_001DAFF0 != 0) {
            vars->w64 = gun_aim_target(&muzzle, moby + 0xC0, 6.2831855f, 6.2831855f, 35.0f, &aim_hit, 0, 0, 0, 0.0f, 0.0f, 0, &params, 1, -1, 0);
        } else {
            vars->w64 = gun_aim_target(&muzzle, moby + 0xC0, 6.2831855f, 6.2831855f, megaturret_target_range, &aim_hit, 0, 0, 0, 0.0f, 0.0f, 0, &params, 1, -1, 0);
        }
        if (vars->w64 != 0) {
            moby[0x20] = 4;
            vars->w5C = 0;
        }
    }
    if (vars->h4C != 0 || vars->w64 != 0) {
        if (vars->w64 == 0) {
            *(vu0_q *)&axis = 0;
            axis.z = 1.0f;
            basis[0] = *(vu0_v4 *)&vars->q30;
            vec3_cross(&basis[1], &basis[0], &axis);
            vec_set_length(&basis[1], &basis[1], 1.0f);
            vec3_cross(&basis[2], &basis[1], &basis[0]);
            basis[3].x = 0.0f;
            basis[3].y = 0.0f;
            basis[3].z = 0.0f;
            basis[3].w = 1.0f;
            matrix_to_angles(&basis[0], &angles);
            pitch = rand_range_signed(0.7853982f, 1.5707964f);
            yaw = angle_add(angles.z, pitch);
            pitch = rand_range(-0.1f, 0.45f);
            dir_from_angles(&vars->v20, 1.0f, yaw, pitch);
        }
        vars->h4C = 0;
        vars->w54 = 0;
        vars->q10 = vars->q30;
    }
}
/* localdecomp:end func_L01_0032F1B8 */

/* localdecomp:start func_L01_0032F3E0 */
#include "vu0.h"

extern u8 *moby_damage_record(void *);
extern void gravity_up_0032F3E0(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void moby_point_position(void *, s32, void *);
extern void matrix_invert_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);

/* Aims the upgraded turret at its target: stores the direction from joint point 0 to the target,
   in the turret's own frame, as the direction to turn to. Drops back to state 3 when the target
   is gone or no longer targetable. */
void megaturret_target_aim(u8 *moby) {
    vu0_v4 aim_point, world_up, muzzle, offset;
    vu0_v4 inverse[3];
    u8 *vars;
    u8 *damage_record;
    u8 *target;

    vars = *(u8 **)(moby + 0x68);
    damage_record = moby_damage_record(*(void **)(vars + 0x64));
    gravity_up_0032F3E0(moby + 0x10, &world_up);
    *(vu0_q *)&aim_point = *(vu0_q *)(*(u8 **)(vars + 0x64) + 0x10);
    if (damage_record != 0) {
        vec_scale(&offset, *(u8 **)(vars + 0x64) + 0xE0, *(f32 *)(damage_record + 0x10));
        vec_add_ab(&aim_point, &aim_point, &offset);
    }
    target = *(u8 **)(vars + 0x64);
    if (target == 0 || target[0x20] == 0xFE || target[0x20] == 0xFD || !(*(u16 *)(target + 0x34) & 0x1000)) {
        moby[0x20] = 3;
        *(u8 **)(vars + 0x64) = 0;
    } else {
        moby_point_position(moby, 0, &muzzle);
        vec_sub_ab(&offset, &aim_point, &muzzle);
        matrix_invert_rotation(inverse, moby + 0xC0);
        vec_rotate_by_matrix(vars + 0x20, &offset, inverse);
    }
}
/* localdecomp:end func_L01_0032F3E0 */

/* localdecomp:start func_L01_0032F4E0 */
#include "vu0.h"

extern s32 frame_counter;
extern s32 megaturret_lifetime;
__asm__(".extern D_L01_001DCEC8_0032F4E0, 4");
extern u8 item_weapon_rows[];
extern u8 weapon_table_l01_0032F4E0[];
extern void moby_point_position(void *, s32, void *);
extern void gravity_up_0032F4E0(void *, void *);
extern u8 *moby_damage_record(void *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 class_sound_play_0032F4E0(s32, s32, void *, s32);
extern u8 *small_missile_spawn(void *, void *, u8, u8, u8, u8, u16, f32, f32, f32, f32, void *, s32, s32);

/* Fires one missile once the fire delay has run out and the turn is nearly done, alternating
   between joint points 1 and 2. The turret is destroyed after its last missile. */
void megaturret_missile_fire(u8 *moby) {
    vu0_v4 world_up, aim_point, missile_velocity, muzzle, offset;
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *damage_record;
    u8 *missile;
    u8 *row;

    if (frame_counter & 1) {
        moby_point_position(moby, 1, &muzzle);
    } else {
        moby_point_position(moby, 2, &muzzle);
    }
    gravity_up_0032F4E0(moby + 0x10, &world_up);
    if (*(f32 *)(vars + 0x5C) == 0.0f && *(s32 *)(vars + 0x50) != 0 && *(void **)(vars + 0x64) != 0) {
        damage_record = moby_damage_record(*(void **)(vars + 0x64));
        *(vu0_q *)&aim_point = *(vu0_q *)(*(u8 **)(vars + 0x64) + 0x10);
        if (damage_record != 0) {
            vec_scale(&offset, *(u8 **)(vars + 0x64) + 0xE0, *(f32 *)(damage_record + 0x10));
            vec_add_ab(&aim_point, &aim_point, &offset);
        }
        vec_sub_ab(&missile_velocity, &aim_point, &muzzle);
        row = weapon_table_l01_0032F4E0 + item_weapon_rows[0x15] * 0xF0;
        vec_set_length(&missile_velocity, &missile_velocity, *(f32 *)(row + 0x4C) * 0.020000001f);
        class_sound_play_0032F4E0(0, 0, moby, 0x1367);
        missile = small_missile_spawn(&muzzle, &missile_velocity, 0x50, 0xC8, 1, 0, 0x10E, 2.0f, 15.0f, 0.5f,
                              *(f32 *)(weapon_table_l01_0032F4E0 + item_weapon_rows[0x15] * 0xF0 + 0x6C), *(void **)(vars + 0x64), 0, 0);
        if (missile != 0) {
            *(s32 *)(missile + 0xB8) = *(s32 *)(vars + 0x68);
        }
        *(s32 *)(vars + 0x40) = (megaturret_lifetime * 5 + 2) / 6;
        *(s32 *)(vars + 0x44) = 5;
        if (--*(s32 *)(vars + 0x60) <= 0) {
            moby[0x20] = 8;
        }
        *(f32 *)(vars + 0x5C) = 0.41666669f;
    }
}
/* localdecomp:end func_L01_0032F4E0 */
