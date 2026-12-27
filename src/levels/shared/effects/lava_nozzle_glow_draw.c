#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "structs/shared_effects_records.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_weapons.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_00305D30 */
extern void fx_quad_init_centered(FxQuadPacket *);
extern long fx_tex0(s32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 rand_angle(void);
extern void matrix_from_angles(f32 *, f32 *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(f32 *, f32 *, f32);
extern void fx_quad_draw(FxQuadPacket *, f32 *, s32);
extern f32 game_camera[];

/* Draws an additive glow of texture 0x2C at pos, turned to face the camera with a random roll,
   pulled a quarter of the way toward it and sized by scale. The second argument is not read. */
void lava_nozzle_glow_draw(f32 scale, s32 unused, f32 *pos, s32 color) {
    FxQuadPacket quad;
    vu0_v4 to_camera;
    f32 flat_distance;

    fx_quad_init_centered(&quad);
    quad.unk_50 = 0;
    quad.unk_5C = 1.0f;
    quad.unk_60 = 1.0f;
    quad.unk_68 = 1.0f;
    quad.unk_6C = 1.0f;
    quad.unk_54 = 0;
    quad.unk_58 = 0;
    quad.unk_64 = 0;
    quad.tex0 = fx_tex0(0x2C);
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_88 = 0x8000000048L;
    quad.unk_4C = color;
    quad.unk_48 = color;
    quad.unk_44 = color;
    quad.unk_40 = color;
    quad.unk_70 = 0;
    quad.rot[3] = 0.0f;
    quad.rot[2] = fast_atan2(game_camera[0x140 / 4] - pos[0], game_camera[0x144 / 4] - pos[1]);
    flat_distance = vec_distance_xy(pos, &game_camera[0x140 / 4]);
    quad.rot[1] = -fast_atan2(flat_distance, game_camera[0x148 / 4] - pos[2]);
    quad.rot[0] = rand_angle();
    matrix_from_angles(quad.r[0], quad.rot);
    vec_sub_ba(&to_camera, &game_camera[0x140 / 4], pos);
    vec_set_length(&to_camera, &to_camera, 0.25f);
    quad.r[3][0] = pos[0] + to_camera.x;
    quad.r[3][1] = pos[1] + to_camera.y;
    quad.r[3][2] = pos[2] + to_camera.z;
    quad.r[3][3] = 1.0f;
    vec_scale(quad.m[0], quad.m[0], scale);
    vec_scale(quad.m[1], quad.m[1], scale);
    vec_scale(quad.m[2], quad.m[2], scale);
    vec_scale(quad.m[3], quad.m[3], scale);
    fx_quad_draw(&quad, quad.r[0], 0);
}
/* localdecomp:end func_L01_00305D30 */

/* localdecomp:start func_L01_00305F00 */
#include "structs/weapon.h"
typedef struct {
    vu0_v4 m[4];
    s32 c[4];
    f32 uv[8];
    long unk_70, tex0, unk_80, unk_88;
} Ribbon;
typedef struct {
    vu0_v4 origin;
    u8 pad10[0x44 - 0x10];
    s32 count;
    s32 head;
    u8 pad4C[0x58 - 0x4C];
    f32 u;
    f32 v;
} Trail;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern vu0_v4 camera_position;
extern vu0_v4 *lava_stream_points;
__asm__(".extern D_L01_001DC5C4, 4");
extern void vec3_cross(void *, void *, void *);
extern void vec4_transform(void *, void *, void *);
extern f32 rand_range(f32, f32);

/* Returns the weapon-table row for item at its current level. */
static inline struct WeaponRow *weapon_row_00305F00(s32 item) {
    return weapon_table_l01 + item_weapon_rows[item];
}

/* Draws the Lava Gun's stream as three camera-facing ribbons (core, band and glow) through the
   stream points from the nozzle, narrowing toward the end. */
void lava_stream_ribbon(struct Moby *gun, f32 scale) {
    Trail *pvars = gun->pvar;
    Ribbon core, band, glow;
    vu0_v4 frame[4];
    vu0_v4 half_width, glow_half_width, point, next_point;
    vu0_v4 *points;
    f32 w;
    f32 h;
    s32 idx;
    s32 i;
    s32 older;

    if (pvars->count == 0) {
        return;
    }
    if (weapon_row_00305F00(0x11)->level >= 4) {
        core.tex0 = fx_tex0(0x45);
    } else {
        core.tex0 = fx_tex0(10);
    }
    core.unk_80 = 0xFF9000000260L;
    core.unk_88 = 0x4000000064L;
    core.unk_70 = 0;
    core.c[0] = core.c[1] = core.c[2] = core.c[3] = 0x609F9F9F;
    band.tex0 = fx_tex0(0xE);
    band.unk_80 = 0xFF9000000260L;
    band.unk_88 = 0x4000000068L;
    band.unk_70 = 0;
    band.c[0] = band.c[1] = band.c[2] = band.c[3] = 0x507F7F7F;
    glow.tex0 = fx_tex0(0x2B);
    glow.unk_70 = 0;
    glow.unk_80 = 0xFF9000000260L;
    glow.unk_88 = 0x5000000068L;
    if (weapon_row_00305F00(0x11)->level >= 4) {
        glow.c[0] = glow.c[1] = glow.c[2] = glow.c[3] = 0x55803010;
    } else {
        glow.c[0] = glow.c[1] = glow.c[2] = glow.c[3] = 0x55103080;
    }
    w = scale * 0.5f;
    *(vu0_q *)&half_width = 0;
    half_width.w = 1.0f;
    h = rand_range(w, scale);
    half_width.z = h;
    *(vu0_q *)&glow_half_width = 0;
    glow_half_width.w = 1.0f;
    if (weapon_row_00305F00(0x11)->level >= 4) {
        glow_half_width.z = h * 3.0f;
    } else {
        glow_half_width.z = h * 6.0f;
    }
    fx_quad_init_centered((FxQuadPacket *)&core);
    core.uv[0] = pvars->u + 0.0f;
    core.uv[1] = pvars->v + 0.0f;
    core.uv[2] = pvars->u + 0.0f;
    core.uv[3] = pvars->v + 1.0f;
    core.uv[4] = pvars->u + 1.0f;
    core.uv[5] = pvars->v + 0.0f;
    core.uv[6] = pvars->u + 1.0f;
    core.uv[7] = pvars->v + 1.0f;
    band.uv[0] = pvars->u + 0.0f;
    band.uv[1] = 0.0f;
    band.uv[2] = pvars->u + 0.0f;
    band.uv[3] = 1.0f;
    band.uv[4] = pvars->u + 1.0f;
    band.uv[5] = 0.0f;
    band.uv[6] = pvars->u + 1.0f;
    band.uv[7] = 1.0f;
    glow.uv[0] = pvars->u + 0.0f;
    glow.uv[1] = 0.0f;
    glow.uv[2] = pvars->u + 0.0f;
    glow.uv[3] = 1.0f;
    glow.uv[4] = pvars->u + 1.0f;
    glow.uv[5] = 0.0f;
    glow.uv[6] = pvars->u + 1.0f;
    glow.uv[7] = 1.0f;
    points = lava_stream_points;
    point = pvars->origin;
    idx = pvars->head;
    next_point = points[idx * 4];
    vec_sub_ba(&frame[0], &next_point, &point);
    vec_set_length(&frame[0], &frame[0], 1.0f);
    vec_sub_ba(&frame[1], &camera_position, &point);
    vec3_cross(&frame[2], &frame[1], &frame[0]);
    vec_set_length(&frame[2], &frame[2], 1.0f);
    vec3_cross(&frame[1], &frame[0], &frame[2]);
    frame[3] = point;
    core.m[0] = half_width;
    vec_scale((f32 *)&core.m[1], (f32 *)&core.m[0], -1.0f);
    vec4_transform(&core.m[0], &core.m[0], frame);
    vec4_transform(&core.m[1], &core.m[1], frame);
    band.m[0] = core.m[0];
    band.m[1] = core.m[1];
    glow.m[0] = glow_half_width;
    vec_scale((f32 *)&glow.m[1], (f32 *)&glow.m[0], -1.0f);
    vec4_transform(&glow.m[0], &glow.m[0], frame);
    vec4_transform(&glow.m[1], &glow.m[1], frame);
    for (i = 1; i < pvars->count; i++) {
        core.m[2] = half_width;
        scale *= 0.94f;
        vec_scale((f32 *)&core.m[3], (f32 *)&core.m[2], -1.0f);
        w *= 0.94f;
        glow.m[2] = glow_half_width;
        vec_scale((f32 *)&glow.m[3], (f32 *)&glow.m[2], -1.0f);
        points = lava_stream_points;
        point = points[idx * 4];
        older = idx - 1;
        if (older < 0) older = 34;
        next_point = points[older * 4];
        vec_sub_ba(&frame[0], &next_point, &point);
        vec_set_length(&frame[0], &frame[0], 1.0f);
        vec_sub_ba(&frame[1], &camera_position, &point);
        vec3_cross(&frame[2], &frame[1], &frame[0]);
        vec_set_length(&frame[2], &frame[2], 1.0f);
        vec3_cross(&frame[1], &frame[0], &frame[2]);
        frame[3] = point;
        vec4_transform(&core.m[2], &core.m[2], frame);
        vec4_transform(&core.m[3], &core.m[3], frame);
        vec4_transform(&glow.m[2], &glow.m[2], frame);
        vec4_transform(&glow.m[3], &glow.m[3], frame);
        band.m[2] = core.m[2];
        band.m[3] = core.m[3];
        fx_quad_draw((FxQuadPacket *)&core, 0, 0);
        fx_quad_draw((FxQuadPacket *)&band, 0, 0);
        fx_quad_draw((FxQuadPacket *)&glow, 0, 0);
        idx = (idx - 1 >= 0) ? idx - 1 : 34;
        core.m[0] = core.m[2];
        core.m[1] = core.m[3];
        band.m[0] = band.m[2];
        band.m[1] = band.m[3];
        glow.m[0] = glow.m[2];
        glow.m[1] = glow.m[3];
        core.c[0] = core.c[1] = core.c[2];
        band.c[0] = band.c[1] = band.c[2];
        glow.c[0] = glow.c[1] = glow.c[2];
        h = rand_range(w, scale);
        half_width.z = h;
        if (weapon_row_00305F00(0x11)->level >= 4) {
            glow_half_width.z = h * 3.0f;
        } else {
            glow_half_width.z = h * 6.0f;
        }
    }
    frame[3] = next_point;
    vec4_transform(&core.m[2], &core.m[2], frame);
    vec4_transform(&core.m[3], &core.m[3], frame);
}
/* localdecomp:end func_L01_00305F00 */

/* localdecomp:start func_L01_00306628 */

__asm__(".extern D_L01_001DC5C8, 4");
extern struct LavaPools *lava_pools;
extern void fx_quad_init_upright(void *);
extern s32 random_next(void);

/* Lights a burning pool where the stream hit: takes the first free of 10 pool slots, sets up its
   two flames with random size, position and texture scroll, and stores the surface normal and
   rotation. Does nothing when all are in use; the first argument is not read. */
void lava_pool_spawn(s32 gun, f32 *hit_point, vu0_q *normal, vu0_q *rotation) {
    s32 i;
    s32 j;
    struct LavaPools *pool;
    struct LavaPoolFlame *flame;
    s32 flame_offset;
    u8 *base;
    f32 width_scale, height_scale, jitter_x, jitter_y;

    for (i = 0; i < 10; i++) {
        pool = (struct LavaPools *)(i * sizeof(struct LavaPools) + (u32)lava_pools);
        if (pool->active == 0) {
            base = (u8 *)pool;
            for (j = 0; j < 2; j++) {
                flame_offset = j * 0x90;
                flame = (struct LavaPoolFlame *)(base + flame_offset);
                fx_quad_init_upright(base + (flame_offset + 0x2A0));
                fx_quad_init_upright(base + (flame_offset + 0x60));
                width_scale = rand_range(0.3f, 0.5f);
                flame->unk_64 *= width_scale;
                flame->unk_74 *= width_scale;
                flame->unk_84 *= width_scale;
                flame->unk_94 *= width_scale;
                height_scale = rand_range(0.9f, 1.0f);
                flame->unk_78 *= height_scale;
                flame->unk_98 *= height_scale;
                flame->unk_74 *= 0.4f;
                flame->unk_94 *= 0.4f;
                jitter_x = rand_range(-0.1f, 0.1f);
                ((f32 *)&pool->flame_pos[j])[0] = hit_point[0] + jitter_x;
                jitter_y = rand_range(-0.1f, 0.1f);
                ((f32 *)&pool->flame_pos[j])[1] = hit_point[1] + jitter_y;
                ((f32 *)&pool->flame_pos[j])[2] = hit_point[2];
                ((f32 *)&pool->flame_pos[j])[3] = 1.0f;
                pool->u_speed[j] = rand_range(-0.02f, -0.01f);
                pool->unk_500[j] = rand_range(-7.99f, 0.0f);
                pool->kind[j] = random_next() % 2;
            }
            pool->strength = 0.0f;
            pool->active = 1;
            pool->phase = 0;
            pool->rate = 0.0f;
            pool->unk_10 = *rotation;
            pool->unk_00 = *normal;
            return;
        }
    }
}
/* localdecomp:end func_L01_00306628 */
