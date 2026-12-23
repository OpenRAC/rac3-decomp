#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0054D5F8 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0054D5F8;
typedef struct {
    u8 p0[0x18]; u8 *w18; u8 p1C[0x20 - 0x1C]; V4_0054D5F8 v20; u8 p30[0x34 - 0x30]; s32 w34; s32 w38; f32 f3C;
    u8 p40[0x50 - 0x40]; V4_0054D5F8 v50;
} ShotTracerVars;
typedef struct {
    u8 p0[0x10]; V4_0054D5F8 pos; u8 b20; u8 p21[0x30 - 0x21]; u8 b30; u8 b31; s16 h32; u16 h34;
    u8 p36[0x68 - 0x36]; ShotTracerVars *p68; u8 p6C[0xB8 - 0x6C]; s32 wB8;
} ShotTracerMoby;

extern u8 *moby_spawn(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void shot_impact_sparks_mp(void *, u8 *);

/* Spawns a shot tracer (class 0x1093) that runs from the muzzle to hit_pos along dir and fades
   over 17 frames, with impact sparks at hit_pos. */
void *shot_tracer_spawn_mp(V4_0054D5F8 *muzzle, V4_0054D5F8 *dir, V4_0054D5F8 *hit_pos, s32 kind, s32 owner, u8 *ratchet) {
    V4_0054D5F8 tmp;
    ShotTracerMoby *tracer;
    ShotTracerVars *pvars;
    V4_0054D5F8 *pos;

    tracer = (ShotTracerMoby *)moby_spawn(0x1093, 0x80);
    if (tracer != 0) {
        pvars = tracer->p68;
        tracer->wB8 = owner;
        tracer->b20 = 0;
        tracer->b30 = 0xFF;
        tracer->h32 = 0xFF;
        tracer->b31 = 1;
        tracer->h34 |= 0x41;
        pos = &tracer->pos;
        vec_set_length(&pvars->v20, dir, 0.16000001f);
        *(vu0_q *)pos = *(vu0_q *)hit_pos;
        vec_set_length(&tmp, &pvars->v20, -1.5f);
        vec_add_ab(&pvars->v50, muzzle, &tmp);
        pvars->w34 = kind;
        pvars->w18 = ratchet;
        pvars->f3C = 0.058823530f;
        pvars->w38 = 0x11;
        shot_impact_sparks_mp(pos, ratchet);
    }
    return tracer;
}
/* localdecomp:end func_L39_0054D5F8 */

/* localdecomp:start func_L39_0054D728 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0054D728;
typedef int Q_0054D728 __attribute__((mode(TI)));
typedef struct {
    u8 p0[0x20]; V4_0054D728 v20; u8 p30[0x38 - 0x30]; u8 t38[0x50 - 0x38]; V4_0054D728 v50;
} P_0054D728;
typedef struct {
    u8 p0[0x10]; V4_0054D728 pos; u8 b20; u8 p21[0x68 - 0x21]; P_0054D728 *p68;
} O_0054D728;

extern f32 shot_tracer_double_flash_distance __attribute__((section(".sdata")));
extern f32 shot_tracer_flash_distance __attribute__((section(".sdata")));
extern f32 shot_tracer_cull_distance __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B09C, 4");
__asm__(".extern D_L39_0024B0A0, 4");
__asm__(".extern D_L39_0024B0A4, 4");
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 *sparkle_textures __attribute__((section(".data")));
extern void gravity_up_at_mp(void *, void *, s32);
extern s32 timer_tick(void *);
extern void moby_remove(void *);
extern s32 rand_below_mp(s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void draw_callback_add(void *, void *);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void shot_tracer_draw_mp(void *);

/* Per-frame update of a shot tracer: moves its tail, removes it when its timer ends, spawns
   flashes when close to the camera and queues its draw. */
void shot_tracer_update_mp(O_0054D728 *tracer) {
    V4_0054D728 old;
    V4_0054D728 up;
    V4_0054D728 cur;
    V4_0054D728 sphere;
    f32 view_distance[4];
    P_0054D728 *pvars;
    u8 *flash;
    s32 spin;

    pvars = tracer->p68;
    *(Q_0054D728 *)&old = *(Q_0054D728 *)&tracer->pos;
    gravity_up_at_mp(&tracer->pos, &up, 1);
    *(Q_0054D728 *)&cur = *(Q_0054D728 *)&tracer->pos;
    if (tracer->b20 == 0) {
        vec_add_ab(&pvars->v50, &pvars->v50, &pvars->v20);
        if (timer_tick(pvars->t38) != 0) {
            moby_remove(tracer);
            return;
        }
        *(Q_0054D728 *)&sphere = *(Q_0054D728 *)&tracer->pos;
        sphere.w = 0.5f;
        if (sphere_in_view_mp(&sphere, (s32)view_distance, shot_tracer_cull_distance) > 0) {
            if (view_distance[0] < shot_tracer_double_flash_distance * shot_tracer_double_flash_distance) {
                spin = rand_below_mp(0xFF);
                flash = particle_spawn_flame(&tracer->pos, zero_vector, 2, 0x202080, spin, 0x40, 0x10, 420000.0f, 420000.0f, 0.0f, 0);
                if (flash != 0) {
                    flash[2] = *sparkle_textures;
                }
                spin = (spin + 0x80) % 0xFF;
                flash = particle_spawn_flame(&tracer->pos, zero_vector, 2, 0x202080, spin, 0x40, 0x10, 420000.0f, 420000.0f, 0.0f, 0);
                if (flash != 0) {
                    flash[2] = *sparkle_textures;
                }
            } else if (view_distance[0] < shot_tracer_flash_distance * shot_tracer_flash_distance) {
                spin = rand_below_mp(0xFF);
                flash = particle_spawn_flame(&tracer->pos, zero_vector, 2, 0x202080, spin, 0x40, 0x10, 420000.0f, 420000.0f, 0.0f, 0);
                if (flash != 0) {
                    flash[2] = *sparkle_textures;
                }
            }
            draw_callback_add(shot_tracer_draw_mp, tracer);
        }
    }
    if (tracer->pos.x < 2.0f || tracer->pos.x > 1021.0f || tracer->pos.y < 2.0f || tracer->pos.y > 1021.0f || tracer->pos.z < 2.0f || tracer->pos.z > 1021.0f) {
        moby_remove(tracer);
    }
}
/* localdecomp:end func_L39_0054D728 */

/* localdecomp:start func_L39_0054D9D8 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0054D9D8;
typedef struct {
    V4_0054D9D8 v[4];
    u32 col[4];
    f32 uv[8];
    u8 p70[0x20];
} __attribute__((aligned(16))) Prim_0054D9D8;
typedef struct {
    u8 p0[0x18]; u8 *w18; u8 p1C[0x30 - 0x1C]; f32 f30; u8 p34[0x38 - 0x34]; s32 i38; f32 f3C;
    u8 p40[0x50 - 0x40]; V4_0054D9D8 v50;
} P_0054D9D8;
typedef struct {
    u8 p0[0x10]; V4_0054D9D8 pos; u8 b20; u8 p21[0x68 - 0x21]; P_0054D9D8 *p68;
} O_0054D9D8;

extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void fx_quad_draw(void *, s32, s32);

/* Draw callback of a shot tracer: draws the scrolling, fading streak as two strips from the moby
   to its tail and a narrower glow over them. */
void shot_tracer_draw_mp(void *moby) {
    O_0054D9D8 *tracer = moby;
    Prim_0054D9D8 quad;
    V4_0054D9D8 view_dir;
    V4_0054D9D8 half_length;
    V4_0054D9D8 end;
    V4_0054D9D8 side;
    P_0054D9D8 *pvars;
    f32 alpha;
    s32 i;

    if (tracer == 0 || tracer->b20 == 0xFE || tracer->b20 == 0xFD) {
        return;
    }
    pvars = tracer->p68;
    if (pvars == 0) {
        return;
    }
    alpha = (f32)pvars->i38 * pvars->f3C;
    fx_quad_setup(&quad, 0x17, 0, 0x80);
    quad.col[1] = ((s32)(alpha * 64.0f) << 24) | 0x108080;
    quad.col[0] = ((s32)(alpha * 64.0f) << 24) | 0x108080;
    quad.col[3] = ((s32)(alpha * 64.0f) << 24) | 0x101080;
    quad.col[2] = ((s32)(alpha * 64.0f) << 24) | 0x101080;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i * 2] = quad.uv[i * 2] - pvars->f30;
        if (quad.uv[i * 2] <= 7.0f) {
            quad.uv[i * 2] = quad.uv[i * 2] + 7.0f;
        }
    }
    pvars->f30 = pvars->f30 + 0.1f;
    if (4.0f <= pvars->f30) {
        pvars->f30 = pvars->f30 - 4.0f;
    }
    vec_sub_ab(&view_dir, &tracer->pos, pvars->w18 + 0x23A0);
    vec_sub_ba(&half_length, &pvars->v50, &tracer->pos);
    vec_scale(&half_length, &half_length, 0.5f);
    vec_add_ba(&end, &tracer->pos, &half_length);
    vec3_cross(&side, &view_dir, &half_length);
    vec_set_length(&side, &side, 0.1f);
    vec_add_ba(&quad.v[0], &tracer->pos, &side);
    vec_sub_ab(&quad.v[1], &tracer->pos, &side);
    vec_add_ba(&quad.v[2], &end, &side);
    vec_sub_ab(&quad.v[3], &end, &side);
    fx_quad_draw(&quad, 0, 0);
    quad.col[0] = quad.col[2];
    quad.col[1] = quad.col[3];
    quad.col[3] = 0x108080;
    quad.col[2] = 0x108080;
    *(vu0_q *)&quad.v[0] = *(vu0_q *)&quad.v[2];
    *(vu0_q *)&quad.v[1] = *(vu0_q *)&quad.v[3];
    vec_add_ba(&quad.v[2], &quad.v[2], &half_length);
    vec_add_ab(&quad.v[3], &quad.v[3], &half_length);
    fx_quad_draw(&quad, 0, 0);
    fx_quad_setup(&quad, 0xE, 1, 0x80);
    quad.col[1] = ((s32)(alpha * 64.0f) << 24) | 0x40FF;
    quad.col[0] = ((s32)(alpha * 64.0f) << 24) | 0x40FF;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    quad.col[3] = 0x40FF;
    quad.col[2] = 0x40FF;
    vec_set_length(&side, &side, 0.6f);
    vec_add_ba(&quad.v[0], &tracer->pos, &side);
    vec_sub_ab(&quad.v[1], &tracer->pos, &side);
    vec_add_ab(&end, &tracer->pos, &half_length);
    vec_add_ba(&end, &end, &half_length);
    vec_add_ab(&quad.v[2], &end, &side);
    vec_sub_ab(&quad.v[3], &end, &side);
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L39_0054D9D8 */

/* localdecomp:start func_L39_0054DD90 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0054DD90;
typedef int Q_0054DD90 __attribute__((mode(TI)));

extern f32 shot_tracer_spark_full_distance __attribute__((section(".sdata")));
extern f32 shot_tracer_spark_mid_distance __attribute__((section(".sdata")));
extern f32 shot_tracer_spark_cull_distance __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B090, 4");
__asm__(".extern D_L39_0024B094, 4");
__asm__(".extern D_L39_0024B098, 4");
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern f32 rand_range_mp(f32, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Throws sparks from the hit point, spread around the direction towards the hero: 15, 10 or 5
   depending on the camera distance, none when out of view. */
void shot_impact_sparks_mp(void *hit_pos_arg, u8 *ratchet) {
    V4_0054DD90 *hit_pos = hit_pos_arg;
    V4_0054DD90 to_hero;
    V4_0054DD90 sphere;
    V4_0054DD90 velocity;
    V4_0054DD90 pos;
    f32 view_distance[4];
    f32 heading;
    f32 scale;
    f32 pitch;
    s32 count;
    f32 size;
    s32 life;
    s32 i;
    f32 yaw;

    count = 15;
    vec_sub_ab(&to_hero, ratchet + 0x23A0, hit_pos);
    heading = fast_atan2(to_hero.x, to_hero.y);
    *(Q_0054DD90 *)&sphere = *(Q_0054DD90 *)hit_pos;
    sphere.w = 0.5f;
    if (sphere_in_view_mp(&sphere, (s32)view_distance, shot_tracer_spark_cull_distance) > 0) {
        if (!(view_distance[0] < shot_tracer_spark_full_distance * shot_tracer_spark_full_distance)) {
            if (view_distance[0] < shot_tracer_spark_mid_distance * shot_tracer_spark_mid_distance) {
                count = 10;
            } else {
                count = 5;
            }
        }
    } else {
        count = 0;
    }
    for (i = 0; i < count; i++) {
        scale = rand_range_mp(0.5f, 1.0f);
        life = rand_range_signed_mp(1.0f, 2.0f);
        size = rand_range_mp(0.05f, 0.2f) * 210000.0f;
        pitch = rand_range_mp(0.0f, 1.3962634f);
        yaw = angle_add(heading, rand_range_signed_mp(0.0f, 1.3962634f));
        dir_from_angles(&velocity, scale * 0.020000001f, yaw, pitch);
        pos.x = hit_pos->x + rand_range_signed_mp(0.0f, 0.1f);
        pos.y = hit_pos->y + rand_range_signed_mp(0.0f, 0.1f);
        pos.z = hit_pos->z + rand_range_signed_mp(0.0f, 0.1f);
        size = rand_range_mp(0.05f, 0.2f) * 210000.0f;
        particle_spawn_ember(&pos, &velocity, 0x19, 0x7F, 0x7F7F7F, life, size, 500.0f, 1.0f, 0.0f, 0.0f);
    }
}
/* localdecomp:end func_L39_0054DD90 */

/* localdecomp:start func_L39_0054E010 */
#include "vu0.h"
typedef int Q_0054E010 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0054E010;

typedef union {
    u8 b[8];
    u32 w[2];
} ScrambledValueBuffer;

typedef struct {
    u8 p0[0x10C]; f32 f10C; u8 p110[0x134 - 0x110]; f32 f134; u8 p138[0x13C - 0x138]; f32 f13C;
} SniperRiflePad;

typedef struct SniperRifleHero {
    u8 p0[0x14];
    void **vt;
    u8 p18[0x170 - 0x18];
    Q_0054E010 q170;
    u8 p180[0x3B0 - 0x180];
    V_0054E010 v3B0;
    u8 p3C0[0x3E0 - 0x3C0];
    s32 w3E0;
    u8 p3E4[0x474 - 0x3E4];
    s32 w474;
    u8 p478[0x1078 - 0x478];
    s32 w1078;
    u8 p107C[0x122C - 0x107C];
    s32 w122C;
    u8 p1230[0x1250 - 0x1230];
    f32 f1250;
    u8 p1254[0x1280 - 0x1254];
    u16 h1280;
    u8 p1282[0x12C0 - 0x1282];
    f32 f12C0;
    u8 p12C4[0x1338 - 0x12C4];
    s32 w1338;
    s32 w133C;
    u8 p1340[0x19E4 - 0x1340];
    u8 b19E4;
    u8 p19E5;
    u8 b19E6;
    u8 p19E7[0x1A07 - 0x19E7];
    u8 b1A07;
    u8 b1A08;
    u8 p1A09[0x1A0D - 0x1A09];
    u8 b1A0D;
    u8 p1A0E[0x1A14 - 0x1A0E];
    u8 b1A14;
    u8 p1A15[0x1A40 - 0x1A15];
    u8 b1A40[0x2470 - 0x1A40];
    s32 w2470;
    u8 p2474[0x24C9 - 0x2474];
    u8 b24C9;
    u8 p24CA[0x24FE - 0x24CA];
    u8 b24FE;
    u8 p24FF;
    u8 b2500;
    u8 p2501[0x2534 - 0x2501];
    SniperRiflePad *pad;
    u8 p2538[0x2544 - 0x2538];
    s32 w2544;
} SniperRifleHero;

typedef struct {
    s16 h0;
    u8 p2[2];
    f32 f4;
    f32 f8;
    f32 fC;
    s32 w10;
    s32 w14;
    u8 p18[0x20 - 0x18];
    s32 w20;
    s32 w24;
    u8 p28[0x2C - 0x28];
    s16 h2C;
    s16 h2E;
    s32 w30;
    u8 p34[0x3C - 0x34];
    SniperRifleHero *o;
    V_0054E010 v40;
} SniperRifleVars;

typedef struct {
    u8 p0[0x10];
    V_0054E010 pos;
    u8 b20;
    u8 p21[0x31 - 0x21];
    u8 b31;
    u8 p32[2];
    u16 h34;
    u8 p36[0x42 - 0x36];
    u8 b42;
    u8 b43;
    u8 p44[0x60 - 0x44];
    u8 b60;
    u8 p61[0x68 - 0x61];
    SniperRifleVars *m;
    u8 p6C[0xD0 - 0x6C];
    V_0054E010 vD0;
} SniperRifleMoby;

typedef struct {
    u8 p0[0x26];
    u8 b26;
    u8 p27[0x2C - 0x27];
    u32 w2C;
    f32 x30, y30, z30;
    f32 x3C, y3C, z3C;
    u8 p48[0x50 - 0x48];
} SniperShotEvent;

typedef struct {
    u8 p0[0xD0];
    u8 bD0;
    u8 pD1[0xDC - 0xD1];
    void *owner;
} SoundSlot;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    V_0054E010 v10;
} PointLight;

extern u8 hero_value_decode_table[];
extern f32 D_L39_0024B0A8[] __attribute__((section(".sdata")));
extern f32 D_L39_0024B0B8[] __attribute__((section(".sdata")));
extern f32 D_L39_0024B0C8[] __attribute__((section(".sdata")));
extern f32 D_L39_0024B0D8[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B0A8, 4");
__asm__(".extern D_L39_0024B0B8, 4");
__asm__(".extern D_L39_0024B0C8, 4");
__asm__(".extern D_L39_0024B0D8, 4");
extern f32 D_L39_0024B700[] __attribute__((section(".sdata")));
extern f32 D_L39_0024B710[] __attribute__((section(".sdata")));
extern f32 D_L39_0024B720[] __attribute__((section(".sdata")));
extern f32 D_L39_0024B730[] __attribute__((section(".sdata")));
extern s32 D_001D7AE8_sda;
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00241120, 16");
extern s32 D_L39_0024BD14[2];
extern f32 view_half_fov_tangent[];
typedef struct { u8 pA4[0xA4]; u8 flags[0x100]; } MpPlayerSettings;
extern MpPlayerSettings mp_player_settings;
extern u8 mp_sound_state[];
extern u8 sniper_rumble_pattern[];
extern PointLight point_lights[];

extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);
extern void zoom_scaled_distances_set(s32);
extern void frame_draw_callback_add(void *, void *);
extern void flux_scope_draw_mp(u8 *);
extern s32 hero_ammo_mp(u8 *, s32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 hero_camera_option_active_mp(void *);
extern u32 pulse_color_step(void *, void *, s32, f32);
extern f32 fast_atan2(f32, f32);
extern void mp_player_find_by_moby(u8 *, u8 **);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void sound_stop_mp(s32);
extern s32 gadget_event_take(void *p, s32 a1, s32 a2, s32 a3);
extern void hero_fire_anim_start_mp(void *, s32);
extern s32 rumble_start(void *, void *);
extern u8 *guber_find(s32);
extern void moby_point_position(void *, s32, void *);
extern f32 vec_distance(void *, void *);
extern s32 point_near_local_hero_in_view_mp(u8 *, f32 *);
extern u8 *moby_damage_record(void *);
extern void hero_raise_along_up(void *, void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 hero_up_component_mp(u8 *, f32 *);
extern f32 vec3_dot(void *, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void flux_rifle_fire_mp(u8 *, u8 *, s32, s32, s32);
extern void rumble_stop(s32, void *);
extern s32 timer_tick_seconds(void *);
extern void light_remove(s32);
extern s32 point_light_add_rgb_mp(void *, s32, f32, f32);

/* the obfuscated byte at p, decoded (key table `hero_value_decode_table`) */
static __inline__ u32 decode_0054E010(u8 *p) {
    ScrambledValueBuffer buf;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*p == 0) {
        return 0;
    }
    n = *p;
    k = ((u32)p - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)p;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* player state (o->b19E4, decoded) == 0x1D */
static __inline__ s32 respawning_0054E010(SniperRifleHero *o) {
    ScrambledValueBuffer buf;
    u8 *p = &o->b19E4;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;
    u32 r;

    if (*p == 0) {
        r = 0;
    } else {
        n = *p;
        k = ((u32)p - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        buf.w[0] ^= (u32)p;
        r = buf.w[1] ^ buf.w[0];
        buf.w[1] = r;
    }
    return (r ^ 0x1D) == 0;
}

/* the player is on this console */
static __inline__ s32 isLocal_0054E010(SniperRifleHero *o) {
    return o->b1A14;
}

/* set the local player's camera field of view */
static __inline__ void camera_0054E010(SniperRifleHero *o, f32 fov, f32 speed, f32 b) {
    if (o->b1A14 != 0) {
        camera_fov_set(o->b24C9, 0, 3, fov, speed, b, 0.0f);
    }
}

/* Builds a vector from 3 floats with w = 0. */
static __inline__ void vset_0054E010(V_0054E010 *out, f32 *in) {
    out->x = in[0];
    out->y = in[1];
    out->z = in[2];
    out->w = 0.0f;
}

/* Per-frame update of the held Flux Rifle: handles the scope (zoom, turn sensitivity, hiding the
   gun), works out the aim of a shot event and fires it, and runs the reload timer and muzzle
   light. */
void flux_rifle_update_mp(u8 *weapon) {
    SniperRifleMoby *rifle = (SniperRifleMoby *)weapon;
    V_0054E010 rifle_pos;
    SniperRifleVars *pvars;
    SniperRifleHero *holder;
    u8 *target_guber;
    u8 *target;
    SniperRifleHero *target_hero;
    u8 *damage_record;
    f32 dist;
    f32 aim_height;
    f32 zoom_fraction;
    s32 snd;
    s32 busy;
    s32 idx;
    s32 flag;
    s32 shot_event;
    SniperRifleHero *target_vehicle;
    s32 fl;
    s32 flag2;

    pvars = rifle->m;
    holder = pvars->o;
    if (rifle->b42 == rifle->b43 && (rifle->b60 & 2)) {
        moby_anim_blend_flags(weapon, 1, 0, 2, 0);
    }
    if (holder != 0 && holder->w474 == 3) {
        if (rifle->b20 == 0) {
            return;
        }
        idx = holder->b24C9;
        if (isLocal_0054E010(holder)) {
            D_L39_0024B710[idx] = D_L39_0024B0A8[idx];
            D_L39_0024B720[idx] = D_L39_0024B0B8[idx];
            D_L39_0024B730[idx] = D_L39_0024B0C8[idx];
            D_L39_0024B700[idx] = D_L39_0024B0D8[idx];
            camera_fov_set(idx, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
            D_001D7AE8_sda = 0xE0;
            zoom_scaled_distances_set(1);
        }
        if (pvars->w10 >= 0) {
            light_remove(pvars->w10);
        }
        pvars->w10 = -1;
        return;
    }
    rifle_pos = rifle->pos;
    /* State 0x1D is probably scoped aiming: the local player sees the scope overlay instead of
       the gun. */
    if (holder != 0 && respawning_0054E010(holder) && rifle->b20 != 0) {
        if (isLocal_0054E010(holder)) {
            rifle->b31 = 0;
            rifle->h34 |= 1;
            frame_draw_callback_add(flux_scope_draw_mp, weapon);
            if (*mp_local_player_count == 1) {
                D_L39_0024BD14[1] = 1;
            }
        }
        if (holder->b1A08 == 0 && holder->f1250 >= 1.0f) {
            pvars->h2C = 1;
            pvars->w30 = holder->w122C;
        } else {
            pvars->h2C = 0;
            pvars->w30 = 0;
        }
        if (holder->w2470 == 0 && pvars->h2C != 0) {
            pvars->h2E++;
            if (pvars->h2E >= 0x1A) {
                pvars->h2E = 0;
            }
            if (pvars->f4 <= 0.0f && hero_ammo_mp((u8 *)holder, -1) != 0 && pvars->h2E >= 5 && isLocal_0054E010(holder)) {
                reticle_marker_add(holder->b24C9, rifle, 0x200000FF, 0, 0x20, -1, 4, 0.8f, 0.0f, 90.0f, 0.5f, 0.5f,
                                  40.0f, 40.0f);
            }
        }
    } else if (holder != 0) {
        if (hero_camera_option_active_mp(holder) != 0) {
            u32 c = pulse_color_step(&holder->w1338, &holder->w133C, 0, 150.0f);

            if (isLocal_0054E010(holder)) {
                reticle_marker_add(holder->b24C9, rifle, c, 0, 0x20, -1, 4, 0.5f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f,
                                  40.0f);
            }
        }
        if (holder != 0 && isLocal_0054E010(holder)) {
            D_L39_0024BD14[1] = 0;
        }
    }
    switch (rifle->b20) {
    case 0:
        pvars->h0 = 0;
        pvars->f4 = 0.36666667f;
        rifle->b20 = 2;
        {
            f32 t = fast_atan2(1.0f, view_half_fov_tangent[0]) * 2.0f;

            pvars->f8 = t;
            pvars->fC = t + (0.17453292f - t) * 0.25f;
        }
        mp_player_find_by_moby(weapon, (u8 **)&pvars->o);
        holder = pvars->o;
        if (isLocal_0054E010(holder)) {
            s32 n = holder->b24C9;

            D_L39_0024B0A8[n] = D_L39_0024B710[n];
            D_L39_0024B0B8[n] = D_L39_0024B720[n];
            D_L39_0024B0C8[n] = D_L39_0024B730[n];
            D_L39_0024B0D8[n] = D_L39_0024B700[n];
        }
        pvars->w14 = 0;
        pvars->w10 = -1;
        pvars->w20 = -1;
        pvars->w24 = -1;
        pvars->h2C = 0;
        pvars->h2E = 0;
        pvars->w30 = 0;
        break;
    case 1: {
        V_0054E010 a;
        V_0054E010 b;

        flag = 0;
        if ((decode_0054E010(&holder->b19E4) ^ 1) == 0) {
            ((void (*)(void *, s32, s32, s32, s32))holder->vt[0x34 / 4])(holder, 0x1D, 1, 0, 1);
        }
        busy = 0;
        if ((decode_0054E010(&holder->b19E4) ^ 1) == 0 || respawning_0054E010(holder) || holder->b24FE != 0 ||
            holder->b2500 != 0) {
            busy = 1;
        }
        if ((u8)busy) {
            if (pvars->h0 == 0 && isLocal_0054E010(holder)) {
                D_001D7AE8_sda = 0;
            }
            pvars->h0 = 1;
        }
        if (holder->w3E0 != 0) {
            holder->w1078 = holder->w3E0;
        }
        busy = 0;
        if ((decode_0054E010(&holder->b19E4) ^ 1) == 0 || respawning_0054E010(holder) || holder->b24FE != 0 ||
            holder->b2500 != 0) {
            busy = 1;
        }
        if ((u8)busy) {
            f32 x;

            if (mp_player_settings.flags[holder->w2544] != 0) {
                x = -holder->pad->f10C;
            } else {
                x = holder->pad->f134;
                if (x < holder->pad->f13C) {
                    x = -holder->pad->f13C;
                }
            }
            if (fabs_asm(x) >= 1.0f) {
                x += x;
            }
            if (x > 0.0f && pvars->fC > 0.17453292f) {
                s32 snd = pvars->w20;

                if (snd == -1 || ((SoundSlot *)(mp_sound_state + (snd << 7)))->owner != rifle ||
                    ((SoundSlot *)(mp_sound_state + (snd << 7)))->bD0 == 0) {
                    pvars->w20 = moby_play_sound_mp(2, 4, rifle);
                }
                pvars->fC -= x * 0.02f;
            } else if (x < 0.0f && pvars->fC < pvars->f8) {
                s32 snd = pvars->w20;

                if (snd == -1 || ((SoundSlot *)(mp_sound_state + (snd << 7)))->owner != rifle ||
                    ((SoundSlot *)(mp_sound_state + (snd << 7)))->bD0 == 0) {
                    pvars->w20 = moby_play_sound_mp(3, 4, rifle);
                }
                pvars->fC -= x * 0.02f;
            } else {
                snd = pvars->w20;
                if (snd != -1) {
                    u8 *slot = mp_sound_state + (snd << 7);
                    if (*(SniperRifleMoby **)(slot + 0xDC) == rifle && slot[0xD0] != 0) {
                        sound_stop_mp(snd);
                    }
                }
                pvars->w20 = -1;
            }
            if (pvars->fC > pvars->f8) {
                pvars->fC = pvars->f8;
            } else if (pvars->fC < 0.17453292f) {
                pvars->fC = 0.17453292f;
            }
            camera_0054E010(holder, pvars->fC, 0.02f, 0.2f);
            if (isLocal_0054E010(holder)) {
                zoom_scaled_distances_set(0);
            }
            pvars->o->f12C0 = 200.0f;
            pvars->o->h1280 |= 0x20;
        } else {
            snd = pvars->w20;
            if (snd != -1) {
                u8 *slot = mp_sound_state + (snd << 7);
                if (*(SniperRifleMoby **)(slot + 0xDC) == rifle && slot[0xD0] != 0) {
                    sound_stop_mp(snd);
                }
            }
            pvars->w20 = -1;
            if (pvars->h0 != 0) {
                pvars->fC = pvars->f8 + (0.17453292f - pvars->f8) * 0.25f;
                camera_0054E010(holder, pvars->f8, 0.005f, 0.2f);
                pvars->h0 = 0;
                if (isLocal_0054E010(holder)) {
                    D_001D7AE8_sda = 0xE0;
                    zoom_scaled_distances_set(1);
                }
            }
            pvars->o->f12C0 = 75.0f;
            pvars->o->h1280 &= ~0x20;
        }
        zoom_fraction = (pvars->fC - 0.17453292f) / (pvars->f8 - 0.17453292f);
        if (isLocal_0054E010(holder)) {
            D_L39_0024B710[holder->b24C9] = (D_L39_0024B0A8[holder->b24C9] - 0.03f) * zoom_fraction + 0.03f;
            D_L39_0024B720[holder->b24C9] = (D_L39_0024B0B8[holder->b24C9] - 0.4f) * zoom_fraction + 0.4f;
            D_L39_0024B700[holder->b24C9] = (D_L39_0024B0D8[holder->b24C9] - 0.010471975f) * zoom_fraction + 0.010471975f;
        }
        {
        V_0054E010 pos;
        SniperShotEvent s;
        V_0054E010 v;

        shot_event = gadget_event_take(holder->b1A40, 0, 1, (s32)&s);
        if (shot_event == 8) {
            hero_fire_anim_start_mp(holder, -1);
            pvars->w24 = rumble_start(sniper_rumble_pattern, holder->pad);
            target_guber = guber_find(s.w2C);
            if (target_guber != 0) {
                target = ((u8 * (*)(u8 *))(*(void ***)(target_guber + 0x14))[0x10 / 4])(target_guber);
            } else {
                target = 0;
            }
            target_hero = 0;
            if (target_guber != 0 && (target_guber[3] & 0xF) == 0) {
                target_hero = (SniperRifleHero *)target_guber;
            }
            target_vehicle = 0;
            if (target_guber != 0 && (target_guber[3] & 0xF) == 3) {
                target_vehicle = (SniperRifleHero *)target_guber;
            }
            if (!isLocal_0054E010(holder)) {
                moby_point_position(rifle, 0, &pos);
                dist = 0.0f;
                flag2 = 0;
                if (target != 0) {
                    dist = vec_distance(&pos, target + 0x10);
                }
                if (s.b26 & 0x40) {
                    if (target != 0) {
                        fl = 1;
                    } else {
                        fl = 0;
                    }
                } else {
                    fl = 1;
                }
                if (s.b26 & 0x80) {
                    if (point_near_local_hero_in_view_mp(weapon, (f32 *)&pos) == 0) {
                        flag2 = 1;
                        vset_0054E010(&pos, &s.x30);
                    }
                }
                if (target == 0 || target[0x20] == 0xFE || target[0x20] == 0xFD || dist > 190.0f) {
                    if (holder->b1A08 == 1) {
                        vec_set_length(&pvars->v40, &rifle->vD0, -1.0f);
                    } else if (s.b26 & 0x40) {
                        if (target != 0 && s.w2C != 0xFFFFFFFF) {
                            vset_0054E010(&v, &s.x3C);
                            vec_add_ab(&pvars->v40, target + 0x10, &v);
                        } else {
                            vset_0054E010(&pvars->v40, &s.x3C);
                        }
                        vec_sub_ab(&pvars->v40, &pvars->v40, &pos);
                        vec_set_length(&pvars->v40, &pvars->v40, 1.0f);
                    } else {
                        vset_0054E010(&pvars->v40, &s.x3C);
                    }
                } else {
                    if (s.b26 & 0x40) {
                        vset_0054E010(&v, &s.x3C);
                        vec_add_ab(&v, &v, target + 0x10);
                    } else {
                        damage_record = moby_damage_record(target);
                        if (damage_record != 0) {
                            if (target_hero != 0) {
                                aim_height = *(f32 *)(damage_record + 0x10);
                                if ((decode_0054E010(&target_hero->b19E6) ^ 0xC) == 0) {
                                    aim_height -= 0.1f;
                                } else {
                                    aim_height += 0.5f;
                                }
                                hero_raise_along_up(target_hero, &v, target + 0x10, aim_height);
                            } else {
                                *(Q_0054E010 *)&v = *(Q_0054E010 *)(target + 0x10);
                                v.z += *(f32 *)(damage_record + 0x10);
                            }
                        }
                    }
                    {
                    V_0054E010 d;
                    V_0054E010 e;

                    if (flag2 == 0 && coll_line(&pos, &v, 2, 0, 0) != 0) {
                        vset_0054E010(&e, &s.x30);
                        vec_sub_ab(&d, &e, &pos);
                        hero_raise_along_up(holder, &pos, &pos, hero_up_component_mp((u8 *)holder, (f32 *)&d));
                    }
                    if (target_hero != 0) {
                        *(Q_0054E010 *)&a = target_hero->q170;
                    } else if (target_vehicle != 0) {
                        *(Q_0054E010 *)&a = *(Q_0054E010 *)((u8 *)target_vehicle + 0x270);
                    } else {
                        qzero(&a);
                    }
                    flag = 1;
                    vec_scale(&a, &a, (f32)(s32)(dist / 32.000004f + 0.9f));
                    vec_add_ba(&b, &v, &a);
                    vec_sub_ab(&d, &b, &pos);
                    vec_set_length(&pvars->v40, &d, 1.0f);
                    if (vec3_dot(&pvars->v40, &rifle->vD0) > 0.4f) {
                        vec_set_length(&pvars->v40, &rifle->vD0, -1.0f);
                        flag = 0;
                        moby_point_position(rifle, 0, &pos);
                    }
                    }
                }
            } else {
                vset_0054E010(&pvars->v40, &s.x3C);
                vset_0054E010(&pos, &s.x30);
                if (s.b26 & 0x40) {
                    fl = 1;
                } else {
                    fl = 0;
                }
            }
            moby_anim_blend(rifle, 2, 0, 0);
            snd = pvars->w20;
            if (snd != -1) {
                u8 *slot = mp_sound_state + (snd << 7);
                if (*(SniperRifleMoby **)(slot + 0xDC) == rifle && slot[0xD0] != 0) {
                    sound_stop_mp(snd);
                }
            }
            pvars->w20 = -1;
            moby_play_sound_mp(0, 0, rifle);
            flux_rifle_fire_mp(weapon, (u8 *)&pos, (s32)target, fl, flag ? (s32)&b : 0);
        } else if (shot_event == 4) {
            moby_play_sound_mp(1, 0, rifle);
        }
        if ((shot_event != 8 || holder->b1A07 == 0) && pvars->w24 >= 0) {
            rumble_stop(pvars->w24, holder->pad);
            pvars->w24 = -1;
        }
        }
        break;
    }
    case 2:
        holder->b1A0D = 1;
        if (timer_tick_seconds(&pvars->f4) != 0) {
            holder->b1A0D = 0;
            rifle->b20 = 1;
        }
        break;
    }
    if (pvars->w14 == 0) {
        return;
    }
    if (timer_tick(&pvars->w14) != 0) {
        if (pvars->w10 >= 0) {
            light_remove(pvars->w10);
        }
        pvars->w10 = -1;
    } else {
        if (pvars->w10 == -1) {
            pvars->w10 = ((s32 (*)(void *, f32, f32, s32))point_light_add_rgb_mp)(&rifle->pos, 10.0f, 0.0f, 0xFF0000FF);
        }
        if (pvars->w10 >= 0) {
            V_0054E010 a;
            V_0054E010 b;

            if (holder->b1A08 == 1) {
                moby_point_position(rifle, 0, &a);
                vec_set_length(&b, &rifle->vD0, -1.5f);
            } else {
                moby_point_position(rifle, 0, &a);
                vec_set_length(&b, &holder->v3B0, 1.5f);
            }
            vec_add_ab(&point_lights[pvars->w10].v10, &a, &b);
            point_lights[pvars->w10].v10.w = 10.0f;
            {
                f32 t = (f32)pvars->w14 / 25.0f;

                point_lights[pvars->w10].f4 = t;
                point_lights[pvars->w10].f0 = t * 0.75f;
            }
            point_lights[pvars->w10].f8 = 0.0f;
        }
    }
}
/* localdecomp:end func_L39_0054E010 */

/* localdecomp:start func_L39_0054F4E0 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad1[0x24 - 0x22];
    f32 f24;
    u8 pad2[0x30 - 0x28];
    f32 f30;
    u8 pad3[0x80 - 0x34];
} MpWeaponRow;

extern MpWeaponRow mp_weapon_table[];
extern u8 hero_value_decode_table[];
extern u8 coll_hit_point_mp[];
__asm__(".extern D_L39_00242930, 16");
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern s32 point_light_add_rgb_mp(void *, s32, f32, f32);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 vec_length(void *);
extern u8 *sniper_shot_spawn_mp(void *, void *, void *, s32, s32, s32, s32);
extern void moby_point_position(void *, s32, void *);
extern void rand_direction(void *, f32, f32);
extern s32 rand_int_mp(s32, s32);
extern void particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern u8 *particle_spawn_burst(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 a3, s32 spin,
                             void *velocity, s32 t2, s32 t3, s16 arg8, s32 arg9);

/* Fires a Flux Rifle shot from pos: muzzle light, damage around the muzzle, the shot itself
   (ending at a wall that is between gun and muzzle) and, unless the local player is scoped,
   muzzle particles. */
void flux_rifle_fire_mp(u8 *rifle, u8 *muzzle_pos, s32 target, s32 a3, s32 predicted_point) {
    vu0_v4 velocity;
    vu0_v4 tmp;
    u8 *pvars;
    u8 *ratchet;
    u8 *state_byte;
    u8 *shot;
    s32 ratchet_state;
    s32 i;
    s32 j;

    pvars = *(u8 **)(rifle + 0x68);
    ratchet = *(u8 **)(pvars + 0x3C);
    *(s32 *)(pvars + 0x10) = point_light_add_rgb_mp(muzzle_pos, 0xFF0000FF, 10.0f, 0.0f);
    *(s32 *)(pvars + 0x14) = 0x19;
    {
        s32 id = 3;
        MpWeaponRow *e;

        if (hero_weapon_upgraded_mp(ratchet, id)) {
            e = &mp_weapon_table[mp_weapon_table[id].b21];
        } else {
            e = &mp_weapon_table[id];
        }
        ball_damage_pushed(rifle, muzzle_pos, 0x110001, 0.3f, e->f30, 1.0f, 0, 1, 0);
    }
    {
        s32 id = 3;
        MpWeaponRow *e;

        if (hero_weapon_upgraded_mp(ratchet, id)) {
            e = &mp_weapon_table[mp_weapon_table[id].b21];
        } else {
            e = &mp_weapon_table[id];
        }
        vec_set_length(&velocity, pvars + 0x40, e->f24 * 0.020000001f);
    }
    state_byte = ratchet + 0x19E4;
    if (ratchet[0x1A14] != 0 && (({
            u8 *b;
            s32 n;
            s32 m;
            s32 k;
            s32 v;

            if (ratchet[0x19E4] == 0) {
                v = 0;
            } else {
                n = ratchet[0x19E4];
                m = n + 1;
                k = ((s32)state_byte - n) & 7;
                b = (u8 *)&tmp;
                for (i = 0; i < 40; i += 5) {
                    *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                ((u32 *)&tmp)[0] ^= (u32)(ratchet + 0x19E4);
                ((u32 *)&tmp)[1] ^= ((u32 *)&tmp)[0];
                v = ((u32 *)&tmp)[1];
            }
            v;
        }) ^ 0x1D) == 0) {
        shot = sniper_shot_spawn_mp(muzzle_pos, &velocity, *(void **)(pvars + 0x3C), target, 1, a3, 0);
        if (shot) {
            *(u8 **)(shot + 0xB8) = rifle;
        }
    } else {
        if (coll_line(rifle + 0x10, muzzle_pos, 0, *(void **)(*(u8 **)(pvars + 0x3C) + 0x424), 0)) {
            predicted_point = 0;
            vec_sub_ba(&tmp, coll_hit_point_mp, rifle + 0x10);
            vec_set_length(&tmp, &tmp, vec_length(&tmp) - 0.05f);
            vec_add_ba(muzzle_pos, &tmp, rifle + 0x10);
        }
        shot = sniper_shot_spawn_mp(muzzle_pos, &velocity, *(void **)(pvars + 0x3C), target, 0, a3, predicted_point);
        if (shot) {
            *(u8 **)(shot + 0xB8) = rifle;
        }
    }
    {
        u8 *b;
        s32 n;
        s32 m;
        s32 k;

        if (ratchet[0x19E4] == 0) {
            ratchet_state = 0;
        } else {
            n = ratchet[0x19E4];
            m = n + 1;
            k = ((s32)state_byte - n) & 7;
            b = (u8 *)&tmp;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            ((u32 *)&tmp)[0] ^= (u32)state_byte;
            ((u32 *)&tmp)[1] ^= ((u32 *)&tmp)[0];
            ratchet_state = ((u32 *)&tmp)[1];
        }
    }
    if ((ratchet_state ^ 0x1D) != 0 || ratchet[0x1A14] == 0) {
        vu0_v4 spark_velocity;

        moby_point_position(rifle, 0, &tmp);
        for (j = 0; j < 10; j++) {
            rand_direction(&spark_velocity, 0.100000009f, 0.200000018f);
            particle_spawn_moving_ray(&tmp, &spark_velocity, (rand_int_mp(10, 25) * 5 + 2) / 6, 0.075f, 0.25f, 0.5f, 0.5f,
                              0x80408020, 0xFF00, 0, 0);
        }
        particle_spawn_sparkle(&tmp, 0xE, 3.5f, 0.1f, 0xBF408020, 2, 1, zero_vector, 0.0f, 1);
        particle_spawn_sparkle(&tmp, 0xE, 2.5f, 0.1f, 0xBF406020, 2, -1, zero_vector, 0.0f, 1);
        particle_spawn_sparkle(&tmp, 0xE, 1.75f, 0.1f, 0xC0FFFFFF, 2, 1, zero_vector, 0.0f, 1);
        particle_spawn_sparkle(&tmp, 0xE, 1.25f, 0.1f, 0xB0FFFFFF, 2, -1, zero_vector, 0.0f, 1);
        particle_spawn_burst((u8 *)&tmp, 0x11, 0.71999997f, 0.56f, 0x46787878, 2, 2, zero_vector, 0, 2, 6, 1);
        particle_spawn_burst((u8 *)&tmp, 0x11, 1.36f, 0.56f, 0x46787878, 2, -1, zero_vector, 1, 2, 6, 1);
        particle_spawn_burst((u8 *)&tmp, 0x11, 1.6f, 1.2f, 0x2D787878, 2, 1, zero_vector, 1, 2, 6, 1);
    }
}
/* localdecomp:end func_L39_0054F4E0 */
