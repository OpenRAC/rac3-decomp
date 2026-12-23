#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l19_001df800.h"
#include "vu0.h"

/* localdecomp:start func_L19_003C9F00 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3C9F00;
typedef struct { V_3C9F00 v[4]; } CuboidFaceCorners;
typedef struct { u8 pad[0x30]; V_3C9F00 v; u8 pad2[0x40]; } ShuttlePlatformCuboidUs;
extern CuboidFaceCorners cuboid_face_corners[];
extern CuboidFaceCorners cuboid_face_corners_from_third[];
extern CuboidFaceCorners cuboid_face_corners_from_second[];
extern ShuttlePlatformCuboidUs *cuboids;
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void mat4_from_mat3(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);

/* Returns the VU0 difference of the vectors at a and b. */
static __inline__ V_3C9F00 vsub_3C9F00(void *a, void *b) {
    V_3C9F00 r;
    vec_sub_ba(&r, a, b);
    return r;
}

/* Returns the VU0 sum of the vectors at a and b. */
static __inline__ V_3C9F00 vadd_3C9F00(void *a, void *b) {
    V_3C9F00 r;
    vec_add_ab(&r, a, b);
    return r;
}

/* Writes to out a random point on a random edge of one of the faces of cuboid number
   cuboid_index. */
void cuboid_l19_random_edge_point(V_3C9F00 *out, s32 cuboid_index) {
    V_3C9F00 edge_start;
    V_3C9F00 edge_end;
    CuboidFaceCorners matrix;
    V_3C9F00 edge;
    s32 face;

    face = rand_int(0, 5);
    switch (rand_int(0, 3)) {
    case 0:
        edge_start = cuboid_face_corners[face].v[0];
        edge_end = *(V_3C9F00 *)((face << 6) + 0x10 + (u8 *)cuboid_face_corners);
        break;
    case 1:
        edge_start = cuboid_face_corners[face].v[0];
        edge_end = *(V_3C9F00 *)((face << 6) + 0x20 + (u8 *)cuboid_face_corners);
        break;
    case 2:
        edge_start = cuboid_face_corners_from_third[face].v[0];
        edge_end = *(V_3C9F00 *)((face << 6) + 0x10 + (u8 *)cuboid_face_corners_from_third);
        break;
    case 3:
        edge_start = cuboid_face_corners_from_second[face].v[0];
        edge_end = *(V_3C9F00 *)((face << 6) + 0x20 + (u8 *)cuboid_face_corners_from_second);
        break;
    }
    mat4_from_mat3(&matrix, &cuboids[cuboid_index]);
    matrix.v[3] = cuboids[cuboid_index].v;
    matrix.v[3].w = 1.0f;
    edge = vsub_3C9F00(&edge_end, &edge_start);
    vec_scale(&edge, &edge, rand_range(0.0f, 1.0f));
    *out = vadd_3C9F00(&edge_start, &edge);
    vec4_transform(out, out, &matrix);
}
/* localdecomp:end func_L19_003C9F00 */

/* localdecomp:start func_L19_003CA0A8 */
typedef int u128_t_3CA0A8 __attribute__((mode(TI)));
typedef struct {
    u128_t_3CA0A8 m[4];
    s32 c40, c44, c48, c4C;
    f32 uv[8];
    long x70, x78, x80, x88;
    f32 r[4][4];
} CuboidFaceQuadPacket;
extern void mat4_from_mat3(void *, void *);
extern long fx_tex0(s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void fx_quad_draw(CuboidFaceQuadPacket *, f32 *, s32);

/* Draws the six faces of the cuboid named in pvars+0 as textured quads. pvars+4 sets the alpha
   and how far the texture coordinates spread, pvars+0x10 is their rotation angle and pvars+0x1C
   their color. */
void cuboid_faces_draw(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *cuboid;
    CuboidFaceQuadPacket quad;
    f32 strength;
    f32 cos_offset;
    f32 sin_offset;
    f32 a;
    f32 b;
    s32 color;
    s32 i;

    cuboid = (u8 *)cuboids + *(s32 *)pvars * 0x80;
    mat4_from_mat3(quad.r[0], cuboid);
    *(u128_t_3CA0A8 *)quad.r[3] = *(u128_t_3CA0A8 *)(cuboid + 0x30);
    quad.r[3][3] = 1.0f;
    strength = *(f32 *)(pvars + 4);
    color = ((s32)(strength * 20.0f) << 24) | (pvars[0x1E] << 16) | (pvars[0x1D] << 8) | pvars[0x1C];
    strength = strength * strength;
    strength = strength * 0.2f;
    cos_offset = fast_cos(*(f32 *)(pvars + 0x10)) * 0.08f;
    sin_offset = fast_sin(*(f32 *)(pvars + 0x10)) * 0.08f;
    quad.x78 = fx_tex0(0x1E);
    quad.x80 = 0xFF9000000260L;
    quad.x70 = 4;
    quad.x88 = 0x8000000048L;
    quad.uv[0] = (0.5f - strength) + cos_offset;
    quad.uv[1] = (strength + 0.5f) + sin_offset;
    quad.uv[2] = (strength + 0.5f) - sin_offset;
    quad.uv[5] = (0.5f - strength) - sin_offset;
    quad.uv[4] = (0.5f - strength) - cos_offset;
    quad.uv[7] = (0.5f - strength) - cos_offset;
    quad.c4C = color;
    quad.c48 = color;
    quad.c44 = color;
    quad.uv[6] = (strength + 0.5f) + sin_offset;
    quad.c40 = color;
    quad.uv[3] = (strength + 0.5f) + cos_offset;
    for (i = 0; i < 6; i++) {
        *(CuboidFaceCorners *)quad.m = cuboid_face_corners[i];
        fx_quad_draw(&quad, quad.r[0], 0);
    }
}
/* localdecomp:end func_L19_003CA0A8 */

/* localdecomp:start func_L19_003CA288 */
extern s32 hero_health[];
extern u8 sound_slots_base[];
extern s32 moby_state_entered(u8 *);
extern s32 moby_play_sound(s32, s32, u8 *);
extern void sound_stop(s32);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick_seconds(void *);
extern void moby_record_motion(u8 *, void *, void *, void *);

/* Update of a moby that shuttles between its starting point and the cuboid in pvars+0x130,
   pausing at each end and looping a sound while it moves. Its movement is passed to
   `moby_record_motion` (probably to carry riders). Does nothing once the hero has no health. */
void shuttle_platform_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V_3C9F00 old_pos;
    V_3C9F00 old_angles;
    V_3C9F00 t;

    if (pvars == 0 || hero_health[0] <= 0)
        return;
    old_pos = *(V_3C9F00 *)(moby + 0x10);
    old_angles = *(V_3C9F00 *)(moby + 0xF0);
    switch (moby[0x20]) {
    case 0: {
        s32 id;
        *(V_3C9F00 *)(pvars + 0x150) = old_pos;
        *(s32 *)(pvars + 0x144) = -1;
        id = *(s32 *)(pvars + 0x130);
        if (id != -1) {
            *(V_3C9F00 *)(pvars + 0x160) = cuboids[id].v;
            moby_set_state(moby, 1, -1);
        } else {
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    case 1:
        if (moby_state_entered(moby) != 0) {
            s32 id;
            u8 *e;
            id = *(s32 *)(pvars + 0x144);
            if (id == -1 || (e = sound_slots_base + (id << 7), *(u8 **)(e + 0xDC) != moby) || e[0xD0] == 0)
                *(s32 *)(pvars + 0x144) = moby_play_sound(0, 4, moby);
        }
        if (vec_distance_xy(moby + 0x10, pvars + 0x160) <= 0.88f) {
            t = *(V_3C9F00 *)(pvars + 0x150);
            *(V_3C9F00 *)(pvars + 0x150) = *(V_3C9F00 *)(pvars + 0x160);
            *(V_3C9F00 *)(pvars + 0x160) = t;
            *(f32 *)(pvars + 0x13C) = (*(f32 *)(pvars + 0x138) * 5.0f + 2.0f) / 6.0f;
            moby_set_state(moby, 2, -1);
        } else {
            vec_sub_ba(&t, pvars + 0x160, moby + 0x10);
            vec_set_length(&t, &t, *(f32 *)(pvars + 0x134) * 0.0200000014f);
            vec_add_ba(moby + 0x10, &t, moby + 0x10);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            s32 id;
            u8 *e;
            id = *(s32 *)(pvars + 0x144);
            if (id != -1 && (e = sound_slots_base + (id << 7), *(u8 **)(e + 0xDC) == moby) && e[0xD0] != 0)
                sound_stop(id);
            *(s32 *)(pvars + 0x144) = -1;
        }
        if (timer_tick_seconds(pvars + 0x13C) != 0)
            moby_set_state(moby, 1, -1);
        break;
    }
    vec_sub_ba(&t, moby + 0x10, &old_pos);
    moby_record_motion(pvars + 0x30, &t, &old_angles, moby + 0xF0);
}
/* localdecomp:end func_L19_003CA288 */
