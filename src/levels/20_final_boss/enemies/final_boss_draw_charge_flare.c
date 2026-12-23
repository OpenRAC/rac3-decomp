#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/20_final_boss/enemies/final_boss_draw_charge_flare.h"

/* localdecomp:start func_L20_003D6F30 */
#include "vu0.h"

typedef struct {
    vu0_v4 v[4];
    s32 c[4];
    u8 pad50[0x40];
} FinalBossChargeQuad;
typedef struct {
    u8 pad0[0x150];
    s16 h150;
    s16 h152;
} S_1CFEC0_003D6F30;

extern vu0_v4 final_boss_game_camera;
extern S_1CFEC0_003D6F30 screen_state_003D6F30[];

extern void moby_point_position(void *, s32, void *);
extern void screen_flare_draw(void *, s32, s32, f32, f32, f32, f32);
extern void gravity_direction(void *, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(void *, void *, s32);
extern void packet_set_gs_register(s32 reg, long value);
extern void fx_screen_rect(s32, s32, s32, s32, s32);

/* Draw callback for the boss's shot charge: draws the flare overlay at point 3 of the moby and,
   while the pvars +0x2F0 timer runs, a camera-facing quad and a faint full-screen tint in the
   shot's color. */
void final_boss_draw_charge_flare(u8 *moby) {
    vu0_v4 muzzle;
    FinalBossChargeQuad quad;
    vu0_v4 origin;
    vu0_v4 direction;
    vu0_v4 to_camera;
    vu0_v4 d;
    vu0_v4 e;
    vu0_v4 f;
    vu0_v4 quad_base;
    vu0_v4 t;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 color;

    moby_point_position(moby, 3, &muzzle);
    screen_flare_draw(&muzzle, 0x42, *(s32 *)(pvars + 0x2EC) * 5, 1.0f, 0.0f, 0.0f, 0.9f);
    origin = muzzle;
    gravity_direction(&origin, &direction, 1);
    vec_sub_ba(&to_camera, &final_boss_game_camera, &origin);
    vec_set_length(&to_camera, &to_camera, 1.0f);
    vec_scale(&d, &direction, 6.0f);
    vec_add_ab(&e, &origin, &d);
    if (*(s32 *)(pvars + 0x2F0) != 0) {
        quad_base = origin;
        color = -1;
        if (*(s32 *)(pvars + 0x5E0) == 0) {
            color = 0xFF7C0030;
        } else if (*(s32 *)(pvars + 0x5E0) == 1) {
            color = 0xFF06065C;
        } else if (*(s32 *)(pvars + 0x5E0) == 2) {
            color = 0xFF007C30;
        }
        fx_quad_setup(&quad, 0xB, 0, 0x80);
        quad.c[3] = color;
        quad.c[2] = color;
        quad.c[1] = color;
        quad.c[0] = color;
        vec_scale(&t, &to_camera, -0.1f);
        vec_add_ba(&quad_base, &final_boss_game_camera, &t);
        vec3_cross(&f, &to_camera, &direction);
        vec_set_length(&f, &f, 0.04f);
        vec3_cross(&d, &f, &to_camera);
        vec_set_length(&d, &d, 0.04f);
        vec_add_ba(&e, &quad_base, &d);
        vec_add_ab(&quad.v[0], &e, &f);
        vec_sub_ab(&quad.v[1], &e, &f);
        vec_sub_ab(&e, &quad_base, &d);
        vec_add_ab(&quad.v[2], &e, &f);
        vec_sub_ab(&quad.v[3], &e, &f);
        fx_quad_draw(&quad, 0, 0);
        if (*(s32 *)(pvars + 0x5E0) == 0) {
            color = 0x207C0030;
        } else if (*(s32 *)(pvars + 0x5E0) == 1) {
            color = 0x2006065C;
        } else if (*(s32 *)(pvars + 0x5E0) == 2) {
            color = 0x20007C30;
        }
        quad.c[3] = color;
        quad.c[2] = color;
        quad.c[1] = color;
        quad.c[0] = color;
        packet_set_gs_register(0x42, 0x48);
        fx_screen_rect(0, screen_state_003D6F30->h152, 0, screen_state_003D6F30->h150, quad.c[0]);
    }
}
/* localdecomp:end func_L20_003D6F30 */

/* localdecomp:start func_L20_003D7220 */
typedef struct { u8 pad[0x150]; s16 width,height; } Screen_0036DB78;
extern Screen_0036DB78 screen_state;
typedef struct { s32 a,b,buffer; } Buffer_0036DB78;
extern Buffer_0036DB78 gs_buffer_addresses[1];
extern s32 video_wide_buffer;
extern s32 final_boss_overlay_rect_texture;
__asm__(".extern D_L20_001DEC48, 4");
extern s32 final_boss_overlay_rect_u1;
__asm__(".extern D_L20_001DEC40, 4");
extern s32 final_boss_overlay_rect_v1;
__asm__(".extern D_L20_001DEC44, 4");
extern s32 final_boss_overlay_blend_b;
__asm__(".extern D_L20_001DEC1C, 4");
extern s32 final_boss_overlay_blend_a;
__asm__(".extern D_L20_001DEC18, 4");
extern s32 final_boss_overlay_blend_c;
__asm__(".extern D_L20_001DEC20, 4");
extern s32 final_boss_overlay_blend_d;
__asm__(".extern D_L20_001DEC24, 4");
extern s32 final_boss_overlay_texture;
__asm__(".extern D_L20_001DEC10, 4");
extern s32 final_boss_overlay_rect_blend_a;
__asm__(".extern D_L20_001DEC28, 4");
extern s32 D_L20_001DEC2C_003D7220;
__asm__(".extern D_L20_001DEC2C_003D7220, 4");
extern s32 D_L20_001DEC30_003D7220;
__asm__(".extern D_L20_001DEC30_003D7220, 4");
extern s32 D_L20_001DEC34_003D7220;
__asm__(".extern D_L20_001DEC34_003D7220, 4");
extern s32 final_boss_overlay_rect_color;
__asm__(".extern D_L20_001DEC14, 4");
extern s32 final_boss_overlay_rect_u0;
__asm__(".extern D_L20_001DEC38, 4");
extern s32 final_boss_overlay_rect_v0;
__asm__(".extern D_L20_001DEC3C, 4");
/* Draws a screen overlay: calls `gs_alpha_blend_state_add` with the position and the four values, draws
   one texture mirrored into the four quarters of the screen at the given alpha, then a second
   full-screen textured rectangle with tunable blending. */
void screen_flare_draw(void *pos, s32 texture_id, s32 alpha, f32 a, f32 b, f32 c, f32 d) {
    extern void gs_alpha_blend_state_add(void *,s32,f32,f32,f32,f32);
    extern void append_fullscreen_setup_strips(void);
    extern long fx_tex0(s32);
    extern void fx_screen_rect_textured(s32,s32,s32,s32,s32,s32,s32,s32,long,unsigned long);
    unsigned long texture;
    long color;
    gs_alpha_blend_state_add(pos,texture_id,a,b,c,d);
    if (video_wide_buffer != 0) {
        final_boss_overlay_rect_texture=-1;
        final_boss_overlay_rect_u1=0xEC;
        final_boss_overlay_rect_v1=0xF0;
    }
    packet_set_gs_register(0x4E, (gs_buffer_addresses[0].buffer >> 13) | 0x01000000UL | 0x100000000UL);
    packet_set_gs_register(0x42, (long)final_boss_overlay_blend_a | ((long)final_boss_overlay_blend_b<<2) | ((long)final_boss_overlay_blend_c<<4) | ((long)final_boss_overlay_blend_d<<6) | 0x8000000000UL);
    append_fullscreen_setup_strips();
    texture=fx_tex0(final_boss_overlay_texture);
    color=(alpha<<24)|0x7F7F7F;
    fx_screen_rect_textured(0,0,(s32)(screen_state.width*0.5f),(s32)(screen_state.height*0.5f),0,0,255,255,color,texture);
    fx_screen_rect_textured(screen_state.width,0,-(s32)(screen_state.width*0.5f),(s32)(screen_state.height*0.5f),0,0,255,255,color,texture);
    fx_screen_rect_textured(0,screen_state.height,(s32)(screen_state.width*0.5f),-(s32)(screen_state.height*0.5f),0,0,255,255,color,texture);
    fx_screen_rect_textured(screen_state.width,screen_state.height,-(s32)(screen_state.width*0.5f),-(s32)(screen_state.height*0.5f),0,0,255,255,color,texture);
    packet_set_gs_register(0x42, (long)final_boss_overlay_blend_a | ((long)final_boss_overlay_blend_b<<2) | ((long)final_boss_overlay_blend_c<<4) | ((long)final_boss_overlay_blend_d<<6) | 0x8000000000UL);
    packet_set_gs_register(0x42, (long)final_boss_overlay_rect_blend_a | ((long)D_L20_001DEC2C_003D7220<<2) | ((long)D_L20_001DEC30_003D7220<<4) | ((long)D_L20_001DEC34_003D7220<<6) | 0x8000000000UL);
    fx_screen_rect_textured(0,0,screen_state.width,screen_state.height,final_boss_overlay_rect_u0,final_boss_overlay_rect_v0,final_boss_overlay_rect_u1,final_boss_overlay_rect_v1,final_boss_overlay_rect_color,fx_tex0(final_boss_overlay_rect_texture));
    packet_set_gs_register(0x4E, 0x01000000UL | (gs_buffer_addresses[0].buffer >> 13));
}
/* localdecomp:end func_L20_003D7220 */

/* localdecomp:start func_L20_003D7558 */
typedef struct {
    vu0_v4 v[4];
    s32 c[4];
    f32 uv[8];
    unsigned long q[4];
} FinalBossShieldQuad;

typedef struct {
    vu0_v4 r[4];
} FinalBossShieldBasis;

typedef struct {
    s16 i[4];
} FinalBossSpikeIndices;

extern s32 final_boss_shield_texture;
extern f32 final_boss_shield_radius_scale;
extern f32 final_boss_shield_spike_inner_scale;
extern f32 final_boss_shield_spike_outer_ratio;
extern s32 final_boss_shield_alpha;
__asm__(".extern D_L20_001DEC4C, 4");
__asm__(".extern D_L20_001DEC50, 4");
__asm__(".extern D_L20_001DEC54, 4");
__asm__(".extern D_L20_001DEC58, 4");
__asm__(".extern D_L20_001DEC5C, 4");
extern f32 final_boss_camera_position[];
extern f32 final_boss_shield_world_vertices[][3];
extern vu0_v4 final_boss_shield_model_vertices[];
extern unsigned long final_boss_shield_vertex_uvs[];
extern vu0_v4 final_boss_spike_vertices[];
extern FinalBossSpikeIndices final_boss_spike_quad_indices[];
extern u8 hero_gravity_down[];

extern long fx_tex0(s32);
extern void fx_strip_vu1_setup(void);
extern void vec4_transform(void *, void *, void *);
extern void fx_strip(s32, void *, void *, void *, s32);

/* Draw callback for the boss's shield (probably): draws a tinted 290-vertex shell around the
   moby, turned toward the camera, then 32 additive quads around it. */
void final_boss_draw_shield(u8 *moby) {
    FinalBossShieldQuad quad;
    FinalBossShieldBasis basis;
    vu0_v4 to_camera;
    vu0_v4 up;
    vu0_v4 vertex;
    u32 colors[0x122];
    s32 color;
    s32 i;
    s32 j;
    f32 inner_scale;
    f32 outer_scale;

    quad.q[1] = fx_tex0(final_boss_shield_texture);
    quad.q[2] = 0xFF9000000260;
    quad.q[3] = 0x8000000044;
    quad.q[0] = 0;
    packet_set_gs_register(0x47, 0x53001);
    basis.r[3] = *(vu0_v4 *)(moby + 0x10);
    basis.r[3].w = 1.0f;
    basis.r[3].z += 2.0f;
    vec_sub_ab(&to_camera, final_boss_camera_position, &basis.r[3]);
    vec_set_length(&basis.r[0], &to_camera, 1.0f);
    vec_scale(&up, hero_gravity_down, -1.0f);
    vec3_cross(&basis.r[1], &basis.r[0], &up);
    vec_set_length(&basis.r[1], &basis.r[1], 1.0f);
    vec3_cross(&basis.r[2], &basis.r[1], &basis.r[0]);
    vec_scale(&basis.r[0], &basis.r[0], final_boss_shield_radius_scale);
    vec_scale(&basis.r[1], &basis.r[1], final_boss_shield_radius_scale);
    vec_scale(&basis.r[2], &basis.r[2], final_boss_shield_radius_scale);
    color = final_boss_shield_alpha | 0xA06565;
    quad.c[3] = color;
    quad.c[2] = color;
    quad.c[1] = color;
    quad.c[0] = color;
    packet_set_gs_register(6, fx_tex0(final_boss_shield_texture));
    packet_set_gs_register(0x42, 0x8000000044);
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x14, 0xFF9000000260);
    packet_set_gs_register(0x4A, 0);
    fx_strip_vu1_setup();
    for (j = 0; j < 0x122; j++) {
        vec4_transform(&vertex, &final_boss_shield_model_vertices[j], &basis);
        final_boss_shield_world_vertices[j][0] = vertex.x;
        final_boss_shield_world_vertices[j][1] = vertex.y;
        final_boss_shield_world_vertices[j][2] = vertex.z;
        colors[j] = quad.c[0];
    }
    fx_strip(0x94, final_boss_shield_world_vertices, colors, final_boss_shield_vertex_uvs, 1);
    fx_strip(0x6D, final_boss_shield_world_vertices[0x92], &colors[0x92], &final_boss_shield_vertex_uvs[0x92], 1);
    fx_strip(0x24, final_boss_shield_world_vertices[0xFE], &colors[0xFE], &final_boss_shield_vertex_uvs[0xFE], 1);
    quad.q[1] = fx_tex0(0xB);
    quad.q[3] = 0x8000000048;
    inner_scale = final_boss_shield_spike_inner_scale;
    outer_scale = inner_scale * final_boss_shield_spike_outer_ratio;
    quad.c[1] = 0x40A06565;
    quad.c[0] = 0x40A06565;
    quad.c[3] = 0;
    quad.c[2] = 0;
    for (i = 0; i < 0x20; i++) {
        for (j = 0; j < 4; j++) {
            s16 idx = final_boss_spike_quad_indices[i].i[j];
            if (j >= 2) {
                vec_scale(&quad.v[j], &final_boss_spike_vertices[idx], outer_scale);
            } else {
                vec_scale(&quad.v[j], &final_boss_spike_vertices[idx], inner_scale);
            }
        }
        quad.uv[0] = 0.5f;
        quad.uv[1] = 0.5f;
        quad.uv[2] = 0.5f;
        quad.uv[3] = 0.5f;
        quad.uv[4] = 0.5f;
        quad.uv[5] = 1.0f;
        quad.uv[6] = 0.5f;
        quad.uv[7] = 1.0f;
        fx_quad_draw(&quad, &basis, 0);
    }
}
/* localdecomp:end func_L20_003D7558 */

/* localdecomp:start func_L20_003D7950 */
typedef struct { u8 pad[0xF8]; u8 *fF8; } S_220258_7950;
extern S_220258_7950 final_boss_particle_texture_lists;
extern s32 final_boss_trail_point_counts[] __attribute__((section(".sdata")));
extern vu0_v4 final_boss_trail_axes[] __attribute__((section(".sdata")));
extern vu0_v4 final_boss_trail_points[][20];
extern f32 final_boss_trail_axis_length;
extern s32 final_boss_trail_spark_color;
extern s32 final_boss_trail_ribbon_color;
extern s32 final_boss_trail_streak_color;
extern f32 final_boss_trail_spark_scale;
extern f32 final_boss_trail_streak_stretch;
__asm__(".extern D_L20_001DEBF8_003D7950, 4");
__asm__(".extern D_L20_001DEBFC, 4");
__asm__(".extern D_L20_001DEC00, 4");
__asm__(".extern D_L20_001DEC04, 4");
__asm__(".extern D_L20_001DEC08, 4");
__asm__(".extern D_L20_001DEC0C, 4");
extern void quaternion_from_axis_angle(void *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern void vec_jitter(void *, f32);
extern f32 vec_length(void *);
typedef struct {
    u8 pad0[2];
    u8 b2;
    u8 pad3;
    s32 color;
    u8 pad8[4];
    f32 scale;
} FinalBossSparkleParticle;
extern FinalBossSparkleParticle *particle_spawn_follow_sparkle(void *, s32, s32, s32);
extern void fx_l20_ribbon_trail_draw(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Draw callback for four spark trails circling the boss: rotates each trail head about its axis,
   keeps its length within 10% of the set radius, records up to 20 past positions, adds sparkles
   at the tail end and draws the ribbon. */
void final_boss_draw_orbit_trails(u8 *moby) {
    vu0_v4 trail[20];
    vu0_v4 position;
    vu0_v4 delta;
    s32 i;
    s32 j;
    s32 last;
    f32 angle = 6.0f;
    f32 length;
    f32 limit;
    FinalBossSparkleParticle *particle;
    vu0_v4 *end;
    position = *(vu0_v4 *)(moby + 0x10);
    position.z += 2.0f;
    for (i = 0; i < 4; i++) {
        final_boss_trail_point_counts[i]++;
        if (final_boss_trail_point_counts[i] >= 20) {
            final_boss_trail_point_counts[i] = 20;
        }
        last = final_boss_trail_point_counts[i] - 1;
        j = last;
        for (; j > 0; j--) {
            final_boss_trail_points[i][j] = final_boss_trail_points[i][j - 1];
            vec_add_ba(&trail[last - j], &position, &final_boss_trail_points[i][j]);
            trail[last - j].w = 0.05f;
        }
        quaternion_from_axis_angle(&delta, &final_boss_trail_axes[i], angle * 0.017453292f);
        quat_rotate_vec(&final_boss_trail_points[i][0], &final_boss_trail_points[i][0], &delta);
        vec_jitter(&final_boss_trail_points[i][0], 0.025f);
        length = vec_length(&final_boss_trail_points[i][0]);
        limit = final_boss_trail_axis_length * 1.1f;
        if (limit < length) {
            vec_scale(&final_boss_trail_points[i][0], &final_boss_trail_points[i][0], limit / length);
        } else {
            limit = final_boss_trail_axis_length * 0.9f;
            if (length < limit) {
                vec_scale(&final_boss_trail_points[i][0], &final_boss_trail_points[i][0], limit / length);
            }
        }
        vec_add_ab(&trail[last], &position, &final_boss_trail_points[i][0]);
        trail[last].w = 0.05f;
        end = (vu0_v4 *)((u8 *)trail + ((final_boss_trail_point_counts[i] - 1) << 4));
        particle = particle_spawn_follow_sparkle(end, 2, 0, 1);
        if (particle != 0) {
            particle->color = final_boss_trail_spark_color | 0xA06565;
            particle->scale = final_boss_trail_spark_scale * 210000.0f;
            particle->b2 = final_boss_particle_texture_lists.fF8[1];
        }
        particle = particle_spawn_follow_sparkle(end, 2, 0, 1);
        if (particle != 0) {
            particle->color = 0x407F7F7F;
            particle->scale = final_boss_trail_spark_scale * 0.15f * 210000.0f;
        }
        fx_l20_ribbon_trail_draw(trail, 20, 15, 15, final_boss_trail_ribbon_color,
            final_boss_trail_ribbon_color & 0xFFFFFF, final_boss_trail_streak_color | 0xA06565, final_boss_trail_streak_color,
            0, final_boss_trail_point_counts[i] - 1, final_boss_trail_point_counts[i], 0.02f, 0.07f, final_boss_trail_streak_stretch);
    }
}
/* localdecomp:end func_L20_003D7950 */
