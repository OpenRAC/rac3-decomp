#include "common.h"
#include "version.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `vidcomic_camera_position`: the four edge clamps also scale their second rate
 * (`vidcomic_camera_spring_damping_us`).
 */
#include "vu0.h"
#include "structs/gameplay_types.h"

/* declared by functions of L30_003A8D68.c, which this file was cut from */
extern s32 vidcomic_hero_view_clamp_enabled_us;
extern s32 vidcomic_camera_override_enabled_us;
extern vu0_q vidcomic_camera_zone_positions_us[];

/* localdecomp:start func_L30_003A7318 */
__asm__(".extern D_L30_001DEAF0, 4");
__asm__(".extern D_L30_001DEAF4, 4");
__asm__(".extern D_L30_001DEB18, 4");
__asm__(".extern D_L30_001DEAF8, 4");
__asm__(".extern D_L30_001DEAFC, 4");
__asm__(".extern D_L30_001DEB00, 4");
__asm__(".extern D_L30_001DEB04, 4");
__asm__(".extern D_L30_001DEB08, 4");
__asm__(".extern D_L30_001DEB0C, 4");
__asm__(".extern D_L30_001DF2C0, 4");
extern u8 hero_us[], hero_position_us[];
extern s32 frame_counter_vidcomic_us;
extern f32 vidcomic_camera_snap_view_margin_us, vidcomic_camera_spring_gain_us, vidcomic_camera_spring_damping_us, vidcomic_camera_spring_max_speed_us, vidcomic_camera_outer_bounds_scale_us, vidcomic_camera_inner_bounds_scale_us, vidcomic_camera_edge_spring_boost_us;
extern f32 D_L30_001E1BC4_003A7318, D_L30_001E1BC0_003A7318, D_L30_001E1BCC_003A7318, D_L30_001E1BC8_003A7318;
typedef struct {
    s32 zone;
    u8 pad[0x18];
    f32 weight;
} VidcomicCameraZone;

typedef struct {
    vu0_v4 pos;
    vu0_v4 acc;
    f32 vel[3];
    f32 total_weight;
    VidcomicCameraZone rows[32];
} VidcomicCameraState;


/* Computes the vid-comic camera position: blends the positions of the camera zones the hero is in
   by depth and weight, springs towards the result, keeps the hero within the view's margins,
   applies an optional override moby and one-shot x and z limits, and writes it to both vectors.
   */
void vidcomic_camera_position_us(struct Moby *m, vu0_v4 *out, vu0_v4 *input, struct Moby *other) {
    extern s32 point_in_shape_group(void *, s32);
    extern s32 func_U_L30_0034C9F8(void *, f32);
    extern void vidcomic_camera_zone_position(void *, void *, void *);
    extern f32 shape_group_depth_xz(s32, void *);
    extern void fe_func_0038CE20(void *, void *, f32);
    extern void game_spring(void *, void *, f32, f32, f32, f32);
    extern void vidcomic_view_bounds(f32 *, f32 *, f32 *, f32 *, f32);
    extern f32 range_fraction_clamped(s32, f32, f32, f32);
    vu0_v4 original, tmp, delta;
    f32 a, b, c, d, e, f, g, h;
    struct Hero *hero = hero_us;
    VidcomicCameraState *v = m->pvar;
    s32 i, j, k;

    *out = *input;
    v->total_weight = 0;
    original = *input;
    if (hero->state == 159 || hero->state == 161 || hero->state == 160) return;
    for (i = 0; i < 32; i++) {
        if (v->rows[i].zone != -1 && point_in_shape_group(hero_position_us, v->rows[i].zone) && v->rows[i].weight > 0.0f) {
            f32 weight, blend;
            vidcomic_camera_zone_position(&v->rows[i], &tmp, &vidcomic_camera_zone_positions_us[i]);
            weight = v->rows[i].weight * shape_group_depth_xz(v->rows[i].zone, hero_position_us);
            blend = weight / (weight + v->total_weight);
            fe_func_0038CE20(&tmp, &tmp, blend);
            fe_func_0038CE20(&v->acc, &v->acc, 1.0f - blend);
            vec_add_ab(&v->acc, &v->acc, &tmp);
            v->total_weight += weight;
        }
    }
    for (i = 0; i < 32; i++) {
        if (v->rows[i].zone != -1 && !point_in_shape_group(hero_position_us, v->rows[i].zone)) {
            vidcomic_camera_zone_positions_us[i] = *(vu0_q *)&v->acc;
        }
    }
    if (!func_U_L30_0034C9F8(hero_position_us, vidcomic_camera_snap_view_margin_us) || frame_counter_vidcomic_us < 20) {
        *out = v->acc;
        v->vel[0] = 0; v->vel[1] = 0; v->vel[2] = 0;
    } else {
        game_spring(&out->x, &v->vel[0], v->acc.x, vidcomic_camera_spring_gain_us, vidcomic_camera_spring_damping_us, vidcomic_camera_spring_max_speed_us);
        game_spring(&out->y, &v->vel[1], v->acc.y, vidcomic_camera_spring_gain_us, vidcomic_camera_spring_damping_us, vidcomic_camera_spring_max_speed_us);
        game_spring(&out->z, &v->vel[2], v->acc.z, vidcomic_camera_spring_gain_us, vidcomic_camera_spring_damping_us, vidcomic_camera_spring_max_speed_us);
    }
    if (vidcomic_hero_view_clamp_enabled_us && frame_counter_vidcomic_us > 20) {
        f32 x, z, scale;
        struct Hero *hero = hero_us;
        vidcomic_view_bounds(&a, &b, &c, &d, vidcomic_camera_outer_bounds_scale_us);
        vidcomic_view_bounds(&e, &f, &g, &h, vidcomic_camera_inner_bounds_scale_us);
        x = out->x - (e + f) * 0.5f;
        z = out->z - (g + h) * 0.5f;
        a += x; b += x; e += x; f += x; c += z; d += z; g += z; h += z;
        tmp = *out;
        if (hero->pos.x < a) {
            scale = 1.0f + (vidcomic_camera_edge_spring_boost_us - 1.0f) * range_fraction_clamped(0, hero->pos.x, e, a);
            game_spring(&out->x, &v->vel[0], out->x - (a - hero->pos.x), scale * vidcomic_camera_spring_gain_us, ASIA_OR(vidcomic_camera_spring_damping_us, scale * vidcomic_camera_spring_damping_us), scale * vidcomic_camera_spring_max_speed_us);
        }
        if (hero->pos.z < c && hero->ground_point.z > 2.0f && hero->state != 161) {
            scale = 1.0f + (vidcomic_camera_edge_spring_boost_us - 1.0f) * range_fraction_clamped(0, hero->pos.z, g, c);
            game_spring(&out->z, &v->vel[2], out->z - (c - hero->pos.z), scale * vidcomic_camera_spring_gain_us, ASIA_OR(vidcomic_camera_spring_damping_us, scale * vidcomic_camera_spring_damping_us), scale * vidcomic_camera_spring_max_speed_us);
        }
        {
        struct Hero *hero = hero_us;
        if (b < hero->pos.x) {
            scale = 1.0f + (vidcomic_camera_edge_spring_boost_us - 1.0f) * range_fraction_clamped(1, hero->pos.x, b, f);
            game_spring(&out->x, &v->vel[0], out->x + (hero->pos.x - b), scale * vidcomic_camera_spring_gain_us, ASIA_OR(vidcomic_camera_spring_damping_us, scale * vidcomic_camera_spring_damping_us), scale * vidcomic_camera_spring_max_speed_us);
        }
        if (hero->pos.z > d) {
            scale = 1.0f + (vidcomic_camera_edge_spring_boost_us - 1.0f) * range_fraction_clamped(1, hero->pos.z, d, h);
            game_spring(&out->z, &v->vel[2], out->z + (hero->pos.z - d), scale * vidcomic_camera_spring_gain_us, ASIA_OR(vidcomic_camera_spring_damping_us, scale * vidcomic_camera_spring_damping_us), scale * vidcomic_camera_spring_max_speed_us);
        }
        }
        vec_sub_ba(&delta, out, &tmp);
        for (k = 0; k < 32; k++) {
            if (v->rows[k].zone != -1 && point_in_shape_group(hero_position_us, v->rows[k].zone)) {
                vec_add_ab(&vidcomic_camera_zone_positions_us[k], &vidcomic_camera_zone_positions_us[k], &delta);
            }
        }
    }
    if (vidcomic_camera_override_enabled_us && other && (u8 *)other->pvar) {
        *out = ((VidcomicCameraPositionVarsView *)other->pvar)->unk_C0;
        v->vel[0] = 0; v->vel[1] = 0; v->vel[2] = 0;
    }
    if (D_L30_001E1BC4_003A7318 > 0.0f) { if (out->x < D_L30_001E1BC4_003A7318) out->x = D_L30_001E1BC4_003A7318; D_L30_001E1BC4_003A7318 = 0.0f; }
    if (D_L30_001E1BC0_003A7318 > 0.0f) { if (out->x > D_L30_001E1BC0_003A7318) out->x = D_L30_001E1BC0_003A7318; D_L30_001E1BC0_003A7318 = 0.0f; }
    if (D_L30_001E1BCC_003A7318 > 0.0f) { if (out->z < D_L30_001E1BCC_003A7318) out->z = D_L30_001E1BCC_003A7318; D_L30_001E1BCC_003A7318 = 0.0f; }
    if (D_L30_001E1BC8_003A7318 > 0.0f) { if (out->z > D_L30_001E1BC8_003A7318) out->z = D_L30_001E1BC8_003A7318; D_L30_001E1BC8_003A7318 = 0.0f; }
    *input = *out;
    v->pos = *(vu0_v4 *)hero_position_us;
}
/* localdecomp:end func_L30_003A7318 */
