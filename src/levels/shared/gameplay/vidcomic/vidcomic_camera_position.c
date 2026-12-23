#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* declared by functions of L30_003A8D68.c, which this file was cut from */
extern s32 vidcomic_hero_view_clamp_enabled;
extern s32 vidcomic_camera_override_enabled;
extern vu0_q vidcomic_camera_zone_positions[];

/* localdecomp:start func_L30_003A8E10 */
__asm__(".extern D_L30_001DEAB0, 4");
__asm__(".extern D_L30_001DEAB4, 4");
__asm__(".extern D_L30_001DEAD8, 4");
__asm__(".extern D_L30_001DEAB8, 4");
__asm__(".extern D_L30_001DEABC, 4");
__asm__(".extern D_L30_001DEAC0, 4");
__asm__(".extern D_L30_001DEAC4, 4");
__asm__(".extern D_L30_001DEAC8, 4");
__asm__(".extern D_L30_001DEACC, 4");
__asm__(".extern D_L30_001DF2C0, 4");
extern u8 hero[], hero_position[];
extern s32 frame_counter;
extern f32 vidcomic_camera_snap_view_margin, vidcomic_camera_spring_gain, vidcomic_camera_spring_damping, vidcomic_camera_spring_max_speed, vidcomic_camera_outer_bounds_scale, vidcomic_camera_inner_bounds_scale, vidcomic_camera_edge_spring_boost;
extern f32 vidcomic_camera_min_x_limit, vidcomic_camera_max_x_limit, vidcomic_camera_min_z_limit, vidcomic_camera_max_z_limit;
typedef struct {
    s32 shape_group;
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

/* Computes the vid-comic camera position: blends the positions of the camera zones the hero is
   in by depth and weight, springs towards the result, keeps the hero within the view's margins,
   applies an optional override moby and one-shot x and z limits, and writes it to both vectors. */
void vidcomic_camera_position(u8 *moby, vu0_v4 *out, vu0_v4 *input, u8 *override_moby) {
    extern s32 point_in_shape_group(void *, s32);
    extern s32 vidcomic_point_in_view(void *, f32);
    extern void vidcomic_camera_zone_position(void *, void *, void *);
    extern f32 shape_group_depth_xz(s32, void *);
    extern void vec_scale(void *, void *, f32);
    extern void game_spring(void *, void *, f32, f32, f32, f32);
    extern void vidcomic_view_bounds(f32 *, f32 *, f32 *, f32 *, f32);
    extern f32 range_fraction_clamped(s32, f32, f32, f32);
    vu0_v4 original, zone_pos, shift;
    f32 min_x, max_x, min_z, max_z, inner_min_x, inner_max_x, inner_min_z, inner_max_z;
    u8 *ratchet = hero;
    VidcomicCameraState *state = *(VidcomicCameraState **)(moby + 0x68);
    s32 i, j, k;

    *out = *input;
    state->total_weight = 0;
    original = *input;
    if (*(s32 *)(ratchet + 0x25c4) == 159 || *(s32 *)(ratchet + 0x25c4) == 161 || *(s32 *)(ratchet + 0x25c4) == 160) return;
    for (i = 0; i < 32; i++) {
        if (state->rows[i].shape_group != -1 && point_in_shape_group(hero_position, state->rows[i].shape_group) && state->rows[i].weight > 0.0f) {
            f32 weight, blend;
            vidcomic_camera_zone_position(&state->rows[i], &zone_pos, &vidcomic_camera_zone_positions[i]);
            weight = state->rows[i].weight * shape_group_depth_xz(state->rows[i].shape_group, hero_position);
            blend = weight / (weight + state->total_weight);
            vec_scale(&zone_pos, &zone_pos, blend);
            vec_scale(&state->acc, &state->acc, 1.0f - blend);
            vec_add_ab(&state->acc, &state->acc, &zone_pos);
            state->total_weight += weight;
        }
    }
    for (i = 0; i < 32; i++) {
        /* Zones the hero is outside of follow the current blend, so entering one does not jump. */
        if (state->rows[i].shape_group != -1 && !point_in_shape_group(hero_position, state->rows[i].shape_group)) {
            vidcomic_camera_zone_positions[i] = *(vu0_q *)&state->acc;
        }
    }
    if (!vidcomic_point_in_view(hero_position, vidcomic_camera_snap_view_margin) || frame_counter < 20) {
        *out = state->acc;
        state->vel[0] = 0; state->vel[1] = 0; state->vel[2] = 0;
    } else {
        game_spring(&out->x, &state->vel[0], state->acc.x, vidcomic_camera_spring_gain, vidcomic_camera_spring_damping, vidcomic_camera_spring_max_speed);
        game_spring(&out->y, &state->vel[1], state->acc.y, vidcomic_camera_spring_gain, vidcomic_camera_spring_damping, vidcomic_camera_spring_max_speed);
        game_spring(&out->z, &state->vel[2], state->acc.z, vidcomic_camera_spring_gain, vidcomic_camera_spring_damping, vidcomic_camera_spring_max_speed);
    }
    if (vidcomic_hero_view_clamp_enabled && frame_counter > 20) {
        f32 x, z, scale;
        u8 *ratchet = hero;
        vidcomic_view_bounds(&min_x, &max_x, &min_z, &max_z, vidcomic_camera_outer_bounds_scale);
        vidcomic_view_bounds(&inner_min_x, &inner_max_x, &inner_min_z, &inner_max_z, vidcomic_camera_inner_bounds_scale);
        x = out->x - (inner_min_x + inner_max_x) * 0.5f;
        z = out->z - (inner_min_z + inner_max_z) * 0.5f;
        min_x += x; max_x += x; inner_min_x += x; inner_max_x += x; min_z += z; max_z += z; inner_min_z += z; inner_max_z += z;
        zone_pos = *out;
        if (*(f32 *)(ratchet + 0x80) < min_x) {
            scale = 1.0f + (vidcomic_camera_edge_spring_boost - 1.0f) * range_fraction_clamped(0, *(f32 *)(ratchet + 0x80), inner_min_x, min_x);
            game_spring(&out->x, &state->vel[0], out->x - (min_x - *(f32 *)(ratchet + 0x80)), scale * vidcomic_camera_spring_gain, vidcomic_camera_spring_damping, scale * vidcomic_camera_spring_max_speed);
        }
        if (*(f32 *)(ratchet + 0x88) < min_z && *(f32 *)(ratchet + 0x2f8) > 2.0f && *(s32 *)(ratchet + 0x25c4) != 161) {
            scale = 1.0f + (vidcomic_camera_edge_spring_boost - 1.0f) * range_fraction_clamped(0, *(f32 *)(ratchet + 0x88), inner_min_z, min_z);
            game_spring(&out->z, &state->vel[2], out->z - (min_z - *(f32 *)(ratchet + 0x88)), scale * vidcomic_camera_spring_gain, vidcomic_camera_spring_damping, scale * vidcomic_camera_spring_max_speed);
        }
        {
        u8 *ratchet = hero;
        if (max_x < *(f32 *)(ratchet + 0x80)) {
            scale = 1.0f + (vidcomic_camera_edge_spring_boost - 1.0f) * range_fraction_clamped(1, *(f32 *)(ratchet + 0x80), max_x, inner_max_x);
            game_spring(&out->x, &state->vel[0], out->x + (*(f32 *)(ratchet + 0x80) - max_x), scale * vidcomic_camera_spring_gain, vidcomic_camera_spring_damping, scale * vidcomic_camera_spring_max_speed);
        }
        if (*(f32 *)(ratchet + 0x88) > max_z) {
            scale = 1.0f + (vidcomic_camera_edge_spring_boost - 1.0f) * range_fraction_clamped(1, *(f32 *)(ratchet + 0x88), max_z, inner_max_z);
            game_spring(&out->z, &state->vel[2], out->z + (*(f32 *)(ratchet + 0x88) - max_z), scale * vidcomic_camera_spring_gain, vidcomic_camera_spring_damping, scale * vidcomic_camera_spring_max_speed);
        }
        }
        vec_sub_ba(&shift, out, &zone_pos);
        for (k = 0; k < 32; k++) {
            if (state->rows[k].shape_group != -1 && point_in_shape_group(hero_position, state->rows[k].shape_group)) {
                vec_add_ab(&vidcomic_camera_zone_positions[k], &vidcomic_camera_zone_positions[k], &shift);
            }
        }
    }
    if (vidcomic_camera_override_enabled && override_moby && *(u8 **)(override_moby + 0x68)) {
        *out = *(vu0_v4 *)(*(u8 **)(override_moby + 0x68) + 0xc0);
        state->vel[0] = 0; state->vel[1] = 0; state->vel[2] = 0;
    }
    if (vidcomic_camera_min_x_limit > 0.0f) { if (out->x < vidcomic_camera_min_x_limit) out->x = vidcomic_camera_min_x_limit; vidcomic_camera_min_x_limit = 0.0f; }
    if (vidcomic_camera_max_x_limit > 0.0f) { if (out->x > vidcomic_camera_max_x_limit) out->x = vidcomic_camera_max_x_limit; vidcomic_camera_max_x_limit = 0.0f; }
    if (vidcomic_camera_min_z_limit > 0.0f) { if (out->z < vidcomic_camera_min_z_limit) out->z = vidcomic_camera_min_z_limit; vidcomic_camera_min_z_limit = 0.0f; }
    if (vidcomic_camera_max_z_limit > 0.0f) { if (out->z > vidcomic_camera_max_z_limit) out->z = vidcomic_camera_max_z_limit; vidcomic_camera_max_z_limit = 0.0f; }
    *input = *out;
    state->pos = *(vu0_v4 *)hero_position;
}
/* localdecomp:end func_L30_003A8E10 */
