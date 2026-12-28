#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/collision/shield_sphere_draw_mp.h"
#include "pvars/shared_collision.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "structs/vector.h"
#include "structs/particle.h"

/* declared by functions of L39_00563DB8.c, which this file was cut from */
extern void shield_sphere_draw_mp(struct Moby *);
extern void shield_trails_draw_mp(struct Moby *);

/* localdecomp:start func_L39_005640A0 */
#include "vu0.h"
#include "structs/camera.h"

typedef struct { vu0_v4 v[4]; s32 col[4]; f32 uv[8]; unsigned long tag[4]; } ShieldQuadPacketMp;
typedef struct {
    /* 0x00 */ f32 s, t;
} ShieldShellUvMp;

__asm__(".extern D_L39_0024B500, 4");
__asm__(".extern D_L39_0024B504, 4");
__asm__(".extern D_L39_0024B508, 4");
__asm__(".extern D_L39_0024B50C, 4");
__asm__(".extern D_L39_0024B510, 4");
extern s32 shield_shell_texture;
extern f32 shield_shell_scale;
extern f32 shield_ring_inner_radius_mp;
extern f32 shield_ring_outer_scale_mp;
extern s32 shield_shell_color_mp;
extern s32 split_screen_view_index;
__asm__(".extern D_L39_00241118, 16");
extern struct GameCamera mp_game_cameras[];
extern Vec3f shield_shell_world_vertices_mp[];
extern vu0_v4 shield_shell_model_vertices_mp[];
extern ShieldShellUvMp shield_shell_uvs_mp[];
extern vu0_v4 shield_ring_vertices_mp[];
extern s16 shield_ring_quad_indices_mp[][4];

extern long texture_tex0_get(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void fx_strip_vu1_setup(void);
extern void vec4_transform(void *, void *, void *);
extern void fx_strip(s32, void *, void *, void *, s32);
extern void fx_quad_draw(void *, void *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ u8 *unk_40;
} ShieldSphereDrawMpPvars;


/* Draws the shield's sphere: transforms 290 vertices by a basis facing the camera and draws them
   as three strips, then draws 32 quads of a second layer. */
void shield_sphere_draw_mp(struct Moby *moby)
{
    ShieldQuadPacketMp s;
    vu0_v4 basis[4];
    vu0_v4 to_camera;
    vu0_v4 e;
    vu0_v4 out;
    s32 colors[290];
    struct Shield5Vars *pvars;
    s32 i;
    s32 j;
    s32 color;
    s32 ring_color;
    s32 k;
    Vec3f *pv = shield_shell_world_vertices_mp;
    Vec3f *pv2;
    ShieldShellUvMp *puv;
    vu0_v4 *src;
    f32 inner_radius;
    f32 outer_radius;

    pvars = moby->pvar;
    s.tag[1] = texture_tex0_get(shield_shell_texture);
    s.tag[2] = 0xFF9000000260;
    s.tag[3] = 0x8000000044;
    s.tag[0] = 0;
    packet_set_gs_register(0x47, 0x53001);
    basis[3] = pvars->center;
    basis[3].w = 1.0f;
    vec_sub_ba(&to_camera, &mp_game_cameras[split_screen_view_index].position, &basis[3]);
    vec_set_length(&basis[0], &to_camera, 1.0f);
    vec_scale(&e, ((ShieldSphereDrawMpPvars *)(pvars))->unk_40 + 0x250, -1.0f);
    vec3_cross(&basis[1], &basis[0], &e);
    vec_set_length(&basis[1], &basis[1], 1.0f);
    vec3_cross(&basis[2], &basis[1], &basis[0]);
    vec_scale(&basis[0], &basis[0], shield_shell_scale);
    vec_scale(&basis[1], &basis[1], shield_shell_scale);
    vec_scale(&basis[2], &basis[2], shield_shell_scale);
    color = shield_shell_color_mp | pvars->color;
    s.col[3] = color;
    s.col[2] = color;
    s.col[1] = color;
    s.col[0] = color;
    packet_set_gs_register(6, texture_tex0_get(shield_shell_texture));
    packet_set_gs_register(0x42, 0x8000000044);
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x14, 0xFF9000000260);
    packet_set_gs_register(0x4A, 0);
    fx_strip_vu1_setup();
    src = shield_shell_model_vertices_mp;
    for (j = 0; j < 290; j++) {
        f32 x, y, z;
        vec4_transform(&out, src, basis);
        src++;
        x = out.x;
        y = out.y;
        z = out.z;
        pv->x = x;
        pv->y = y;
        pv->z = z;
        pv++;
        colors[j] = s.col[0];
    }
    pv2 = shield_shell_world_vertices_mp;
    puv = shield_shell_uvs_mp;
    fx_strip(0x94, &pv2[0], &colors[0], &puv[0], 1);
    fx_strip(0x6D, &pv2[0x92], &colors[0x92], &puv[0x92], 1);
    fx_strip(0x24, &pv2[0xFE], &colors[0xFE], &puv[0xFE], 1);
    s.tag[1] = texture_tex0_get(0xB);
    s.tag[3] = 0x8000000048;
    inner_radius = shield_ring_inner_radius_mp;
    outer_radius = inner_radius * shield_ring_outer_scale_mp;
    ring_color = pvars->color | 0x40000000;
    s.col[3] = 0;
    s.col[1] = ring_color;
    s.col[0] = ring_color;
    s.col[2] = 0;
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 4; j++) {
            k = shield_ring_quad_indices_mp[i][j];
            if (j >= 2) {
                vec_scale(&s.v[j], &shield_ring_vertices_mp[k], outer_radius);
            } else {
                vec_scale(&s.v[j], &shield_ring_vertices_mp[k], inner_radius);
            }
        }
        s.uv[0] = 0.5f;
        s.uv[1] = 0.5f;
        s.uv[2] = 0.5f;
        s.uv[3] = 0.5f;
        s.uv[4] = 0.5f;
        s.uv[5] = 1.0f;
        s.uv[6] = 0.5f;
        s.uv[7] = 1.0f;
        fx_quad_draw(&s, basis, 0);
    }
}
/* localdecomp:end func_L39_005640A0 */

/* localdecomp:start func_L39_00564498 */
#include "vu0.h"
extern vu0_v4 shield_trail_offsets[4][20];
extern s32 shield_trail_point_counts[] __attribute__((section(".sdata")));
extern vu0_v4 shield_trail_axis_0_mp[] __attribute__((section(".sdata")));
extern u8 particle_texture_table[];
__asm__(".extern D_L39_0024B518_00564498, 4");
extern f32 shield_trail_radius;
__asm__(".extern D_L39_0024B51C_00564498, 4");
extern s32 D_L39_0024B51C_00564498;
__asm__(".extern D_L39_0024B520_00564498, 4");
extern s32 D_L39_0024B520_00564498;
__asm__(".extern D_L39_0024B524_00564498, 4");
extern s32 D_L39_0024B524_00564498;
__asm__(".extern D_L39_0024B528_00564498, 4");
extern f32 D_L39_0024B528_00564498;
__asm__(".extern D_L39_0024B52C_00564498, 4");
extern f32 D_L39_0024B52C_00564498;
extern void quaternion_from_axis_angle(void *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern void vec_jitter(void *, f32);
extern f32 vec_length(void *);
extern struct Particle *particle_spawn_follow_sparkle(void *, s32, s32, s32);
extern void ribbon_trail_draw_mp(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xF8];
    /* 0xF8 */ u8 *unk_F8;
} ShieldSphereDrawMpData;


/* Advances and draws the shield's four trails: each keeps up to 20 points, rotates and jitters
   its head with the length held near the shield radius, spawns sparkles at its tail and draws a
   ribbon. */
void shield_trails_draw_mp(struct Moby *moby) {
    struct Shield5Vars *pvars;
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    vu0_v4 *v;
    vu0_v4 *e;
    struct Particle *particle;
    f32 length;
    f32 limit;
    vu0_v4 trail[20];
    vu0_v4 center;
    vu0_v4 rotation;

    pvars = moby->pvar;
    center = pvars->center;
    for (i = 0; i < 4; i++) {
        shield_trail_point_counts[i]++;
        if (shield_trail_point_counts[i] >= 20) {
            shield_trail_point_counts[i] = 20;
        }
        n = shield_trail_point_counts[i] - 1;
        for (j = n; j > 0; j--) {
            shield_trail_offsets[i][j] = shield_trail_offsets[i][j - 1];
            vec_add_ab(&trail[n - j], &center, &shield_trail_offsets[i][j]);
            trail[n - j].w = 0.05f;
        }
        v = shield_trail_offsets[i];
        quaternion_from_axis_angle(&rotation, &shield_trail_axis_0_mp[i], DEG_TO_RAD(6.0f));
        quat_rotate_vec(v, v, &rotation);
        vec_jitter(v, 0.025f);
        length = vec_length(v);
        limit = shield_trail_radius * 1.1f;
        if (limit < length) {
            vec_scale(v, v, limit / length);
        } else {
            limit = shield_trail_radius * 0.9f;
            if (length < limit) {
                vec_scale(v, v, limit / length);
            }
        }
        vec_add_ab(&trail[n], &center, &shield_trail_offsets[i][0]);
        trail[n].w = 0.05f;
        k = shield_trail_point_counts[i] - 1;
        e = &trail[k];
        particle = particle_spawn_follow_sparkle(e, 2, 0, 1);
        if (particle != 0) {
            ShieldSphereDrawMpData *g;
            f32 t = D_L39_0024B528_00564498 * 210000.0f;
            particle->color = D_L39_0024B51C_00564498 | pvars->color;
            particle->size = t;
            g = particle_texture_table;
            particle->texture = *(g->unk_F8 + 1);
        }
        particle = particle_spawn_follow_sparkle(e, 2, 0, 1);
        if (particle != 0) {
            particle->size = D_L39_0024B528_00564498 * 0.15f * 210000.0f;
            particle->color = 0x407F7F7F;
        }
        ribbon_trail_draw_mp(trail, 20, 14, 14, D_L39_0024B520_00564498, D_L39_0024B520_00564498 & 0xFFFFFF, D_L39_0024B524_00564498 | pvars->color, D_L39_0024B524_00564498, 0, shield_trail_point_counts[i] - 1, shield_trail_point_counts[i], 0.02f, 0.07f, D_L39_0024B52C_00564498);
    }
}
/* localdecomp:end func_L39_00564498 */
