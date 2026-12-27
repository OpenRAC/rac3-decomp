#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/shared_weapons_records.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/globals_weapons.h"
#include "structs/vehicles_types.h"
#include "structs/weapons_types.h"
#include "structs/particle.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_0054D5F8 */
#include "vu0.h"

extern u8 *moby_spawn(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void shot_impact_sparks_mp(void *, struct MpHero *);

/* Spawns a shot tracer (class 0x1093) that runs from the muzzle to hit_pos along dir and fades
   over 17 frames, with impact sparks at hit_pos. */
void *shot_tracer_spawn_mp(vu0_v4 *muzzle, vu0_v4 *dir, vu0_v4 *hit_pos, s32 kind, s32 owner, struct MpHero *ratchet) {
    vu0_v4 tmp;
    struct Moby *tracer;
    ShotTracerVars *pvars;
    vu0_v4 *pos;

    tracer = (struct Moby *)moby_spawn(0x1093, 0x80);
    if (tracer != 0) {
        pvars = tracer->pvar;
        tracer->parent = owner;
        tracer->state = 0;
        tracer->update_dist = 0xFF;
        tracer->draw_dist = 0xFF;
        tracer->in_view = 1;
        tracer->mode_flags |= 0x41;
        pos = &tracer->position;
        vec_set_length(&pvars->unk_20, dir, 0.16000001f);
        *(vu0_q *)pos = *(vu0_q *)hit_pos;
        vec_set_length(&tmp, &pvars->unk_20, -1.5f);
        vec_add_ab(&pvars->unk_50, muzzle, &tmp);
        pvars->kind = kind;
        pvars->ratchet = ratchet;
        pvars->unk_3C = 0.058823530f;
        pvars->unk_38 = 0x11;
        shot_impact_sparks_mp(pos, ratchet);
    }
    return tracer;
}
/* localdecomp:end func_L39_0054D5F8 */

/* localdecomp:start func_L39_0054D728 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[0x38 - 0x30];
    /* 0x38 */ u8 unk_38[0x50 - 0x38];
    /* 0x50 */ vu0_v4 unk_50;
} P_0054D728;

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
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void draw_callback_add(void *, void *);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void shot_tracer_draw_mp(void *);

/* Per-frame update of a shot tracer: moves its tail, removes it when its timer ends, spawns
   flashes when close to the camera and queues its draw. */
void shot_tracer_update_mp(struct Moby *tracer) {
    vu0_v4 old;
    vu0_v4 up;
    vu0_v4 cur;
    vu0_v4 sphere;
    f32 view_distance[4];
    P_0054D728 *pvars;
    struct Particle *flash;
    s32 spin;

    pvars = tracer->pvar;
    old = tracer->position;
    gravity_up_at_mp(&tracer->position, &up, 1);
    cur = tracer->position;
    if (tracer->state == 0) {
        vec_add_ab(&pvars->unk_50, &pvars->unk_50, &pvars->unk_20);
        if (timer_tick(pvars->unk_38) != 0) {
            moby_remove(tracer);
            return;
        }
        sphere = tracer->position;
        sphere.w = 0.5f;
        if (sphere_in_view_mp(&sphere, (s32)view_distance, shot_tracer_cull_distance) > 0) {
            if (view_distance[0] < shot_tracer_double_flash_distance * shot_tracer_double_flash_distance) {
                spin = rand_below_mp(0xFF);
                flash = particle_spawn_flame(&tracer->position, zero_vector, 2, 0x202080, spin, 0x40, 0x10, 420000.0f, 420000.0f, 0.0f, 0);
                if (flash != 0) {
                    flash->texture = *sparkle_textures;
                }
                spin = (spin + 0x80) % 0xFF;
                flash = particle_spawn_flame(&tracer->position, zero_vector, 2, 0x202080, spin, 0x40, 0x10, 420000.0f, 420000.0f, 0.0f, 0);
                if (flash != 0) {
                    flash->texture = *sparkle_textures;
                }
            } else if (view_distance[0] < shot_tracer_flash_distance * shot_tracer_flash_distance) {
                spin = rand_below_mp(0xFF);
                flash = particle_spawn_flame(&tracer->position, zero_vector, 2, 0x202080, spin, 0x40, 0x10, 420000.0f, 420000.0f, 0.0f, 0);
                if (flash != 0) {
                    flash->texture = *sparkle_textures;
                }
            }
            draw_callback_add(shot_tracer_draw_mp, tracer);
        }
    }
    if (tracer->position.x < 2.0f || tracer->position.x > 1021.0f || tracer->position.y < 2.0f || tracer->position.y > 1021.0f || tracer->position.z < 2.0f || tracer->position.z > 1021.0f) {
        moby_remove(tracer);
    }
}
/* localdecomp:end func_L39_0054D728 */

/* localdecomp:start func_L39_0054D9D8 */
#include "vu0.h"
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    f32 uv[8];
    u8 unk_70[0x20];
} __attribute__((aligned(16))) Prim;
typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 *unk_18;
    /* 0x1C */ u8 unk_1C[0x30 - 0x1C];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 unk_34[0x38 - 0x34];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x50 - 0x40];
    /* 0x50 */ vu0_v4 unk_50;
} P_0054D9D8;
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x68 - 0x21];
    /* 0x68 */ P_0054D9D8 *pvars;
} O_0054D9D8;

extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void fx_quad_draw(void *, s32, s32);

/* Draw callback of a shot tracer: draws the scrolling, fading streak as two strips from the moby
   to its tail and a narrower glow over them. */
void shot_tracer_draw_mp(void *moby) {
    O_0054D9D8 *tracer = moby;
    Prim quad;
    vu0_v4 view_dir;
    vu0_v4 half_length;
    vu0_v4 end;
    vu0_v4 side;
    P_0054D9D8 *pvars;
    f32 alpha;
    s32 i;

    if (tracer == 0 || tracer->unk_20 == 0xFE || tracer->unk_20 == 0xFD) {
        return;
    }
    pvars = tracer->pvars;
    if (pvars == 0) {
        return;
    }
    alpha = (f32)pvars->unk_38 * pvars->unk_3C;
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
        quad.uv[i * 2] = quad.uv[i * 2] - pvars->unk_30;
        if (quad.uv[i * 2] <= 7.0f) {
            quad.uv[i * 2] = quad.uv[i * 2] + 7.0f;
        }
    }
    pvars->unk_30 = pvars->unk_30 + 0.1f;
    if (4.0f <= pvars->unk_30) {
        pvars->unk_30 = pvars->unk_30 - 4.0f;
    }
    vec_sub_ab(&view_dir, &tracer->pos, pvars->unk_18 + 0x23A0);
    vec_sub_ba(&half_length, &pvars->unk_50, &tracer->pos);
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
    quad.v[0] = quad.v[2];
    quad.v[1] = quad.v[3];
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

extern f32 shot_tracer_spark_full_distance __attribute__((section(".sdata")));
extern f32 shot_tracer_spark_mid_distance __attribute__((section(".sdata")));
extern f32 shot_tracer_spark_cull_distance __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B090, 4");
__asm__(".extern D_L39_0024B094, 4");
__asm__(".extern D_L39_0024B098, 4");
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 rand_range_mp(f32, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Throws sparks from the hit point, spread around the direction towards the hero: 15, 10 or 5
   depending on the camera distance, none when out of view. */
void shot_impact_sparks_mp(void *hit_pos_arg, struct MpHero *ratchet) {
    vu0_v4 *hit_pos = hit_pos_arg;
    vu0_v4 to_hero;
    vu0_v4 sphere;
    vu0_v4 velocity;
    vu0_v4 pos;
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
    vec_sub_ab(&to_hero, &ratchet->camera_pos, hit_pos);
    heading = fast_atan2(to_hero.x, to_hero.y);
    sphere = *hit_pos;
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


typedef struct {
    u8 unk_00[0xD0];
    u8 unk_D0;
    u8 unk_D1[0xDC - 0xD1];
    void *owner;
} SoundSlot;

typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    vu0_v4 unk_10;
} ShotTracerSpawnPointLight;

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
typedef struct {
    /* 0x000 */ u8 pA4[0xA4];
    /* 0x0A4 */ u8 flags[0x100];
} MpPlayerSettings;
extern MpPlayerSettings mp_player_settings;
extern u8 mp_sound_state[];
extern u8 sniper_rumble_pattern[];
extern ShotTracerSpawnPointLight point_lights[];

extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);
extern void zoom_scaled_distances_set(s32);
extern void frame_draw_callback_add(void *, void *);
extern void flux_scope_draw_mp(u8 *);
extern s32 hero_ammo_mp(u8 *, s32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 hero_camera_option_active_mp(void *);
extern u32 pulse_color_step(void *, void *, s32, f32);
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
extern struct DamageRecord *moby_damage_record(void *);
extern void hero_raise_along_up(void *, void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 hero_up_component_mp(u8 *, f32 *);
extern f32 vec3_dot(void *, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void flux_rifle_fire_mp(struct Moby *, u8 *, s32, s32, s32);
extern void rumble_stop(s32, void *);
extern s32 timer_tick_seconds(void *);
extern void light_remove(s32);
extern s32 point_light_add_rgb_mp(void *, s32, f32, f32);

/* the obfuscated byte at p, decoded (key table `hero_value_decode_table`) */
static __inline__ u32 decode_0054E010(u8 *p) {
    VehicleType2ReleaseDriverScrambledValueBuffer buf;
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
    VehicleType2ReleaseDriverScrambledValueBuffer buf;
    u8 *p = &o->state;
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
    return o->is_local;
}

/* set the local player's camera field of view */
static __inline__ void camera_0054E010(SniperRifleHero *o, f32 fov, f32 speed, f32 b) {
    if (o->is_local != 0) {
        camera_fov_set(o->player, 0, 3, fov, speed, b, 0.0f);
    }
}

/* Builds a vector from 3 floats with w = 0. */
static __inline__ void vset_0054E010(vu0_v4 *out, f32 *in) {
    out->x = in[0];
    out->y = in[1];
    out->z = in[2];
    out->w = 0.0f;
}

/* Per-frame update of the held Flux Rifle: handles the scope (zoom, turn sensitivity, hiding the
   gun), works out the aim of a shot event and fires it, and runs the reload timer and muzzle
   light. */
void flux_rifle_update_mp(u8 *weapon) {
    struct Moby *rifle = (struct Moby *)weapon;
    vu0_v4 rifle_pos;
    SniperRifleVars *pvars;
    SniperRifleHero *holder;
    struct FluxRifleTargetGuber *target_guber;
    struct Moby *target;
    SniperRifleHero *target_hero;
    struct DamageRecord *damage_record;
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

    pvars = rifle->pvar;
    holder = pvars->o;
    if (rifle->prev_seq == rifle->cur_seq && (rifle->anim_flags & 2)) {
        moby_anim_blend_flags(weapon, 1, 0, 2, 0);
    }
    if (holder != 0 && holder->unk_474 == 3) {
        if (rifle->state == 0) {
            return;
        }
        idx = holder->player;
        if (isLocal_0054E010(holder)) {
            D_L39_0024B710[idx] = D_L39_0024B0A8[idx];
            D_L39_0024B720[idx] = D_L39_0024B0B8[idx];
            D_L39_0024B730[idx] = D_L39_0024B0C8[idx];
            D_L39_0024B700[idx] = D_L39_0024B0D8[idx];
            camera_fov_set(idx, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
            D_001D7AE8_sda = 0xE0;
            zoom_scaled_distances_set(1);
        }
        if (pvars->unk_10 >= 0) {
            light_remove(pvars->unk_10);
        }
        pvars->unk_10 = -1;
        return;
    }
    rifle_pos = rifle->position;
    /* State 0x1D is probably scoped aiming: the local player sees the scope overlay instead of
       the gun. */
    if (holder != 0 && respawning_0054E010(holder) && rifle->state != 0) {
        if (isLocal_0054E010(holder)) {
            rifle->in_view = 0;
            rifle->mode_flags |= 1;
            frame_draw_callback_add(flux_scope_draw_mp, weapon);
            if (*mp_local_player_count == 1) {
                D_L39_0024BD14[1] = 1;
            }
        }
        if (holder->wading == 0 && holder->look_cam_weight >= 1.0f) {
            pvars->unk_2C = 1;
            pvars->unk_30 = holder->look_cam_target;
        } else {
            pvars->unk_2C = 0;
            pvars->unk_30 = 0;
        }
        if (holder->unk_2470 == 0 && pvars->unk_2C != 0) {
            pvars->counter++;
            if (pvars->counter >= 0x1A) {
                pvars->counter = 0;
            }
            if (pvars->unk_04 <= 0.0f && hero_ammo_mp((u8 *)holder, -1) != 0 && pvars->counter >= 5 && isLocal_0054E010(holder)) {
                reticle_marker_add(holder->player, rifle, 0x200000FF, 0, 0x20, -1, 4, 0.8f, 0.0f, 90.0f, 0.5f, 0.5f,
                                  40.0f, 40.0f);
            }
        }
    } else if (holder != 0) {
        if (hero_camera_option_active_mp(holder) != 0) {
            u32 c = pulse_color_step(&holder->unk_1338, &holder->unk_133C, 0, 150.0f);

            if (isLocal_0054E010(holder)) {
                reticle_marker_add(holder->player, rifle, c, 0, 0x20, -1, 4, 0.5f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f,
                                  40.0f);
            }
        }
        if (holder != 0 && isLocal_0054E010(holder)) {
            D_L39_0024BD14[1] = 0;
        }
    }
    switch (rifle->state) {
    case 0:
        pvars->unk_00 = 0;
        pvars->unk_04 = 0.36666667f;
        rifle->state = 2;
        {
            f32 t = fast_atan2(1.0f, view_half_fov_tangent[0]) * 2.0f;

            pvars->fov = t;
            pvars->fov2 = t + (0.17453292f - t) * 0.25f;
        }
        mp_player_find_by_moby(weapon, (u8 **)&pvars->o);
        holder = pvars->o;
        if (isLocal_0054E010(holder)) {
            s32 n = holder->player;

            D_L39_0024B0A8[n] = D_L39_0024B710[n];
            D_L39_0024B0B8[n] = D_L39_0024B720[n];
            D_L39_0024B0C8[n] = D_L39_0024B730[n];
            D_L39_0024B0D8[n] = D_L39_0024B700[n];
        }
        pvars->timer = 0;
        pvars->unk_10 = -1;
        pvars->snd = -1;
        pvars->unk_24 = -1;
        pvars->unk_2C = 0;
        pvars->counter = 0;
        pvars->unk_30 = 0;
        break;
    case 1: {
        vu0_v4 a;
        vu0_v4 b;

        flag = 0;
        if ((decode_0054E010(&holder->state) ^ 1) == 0) {
            ((void (*)(void *, s32, s32, s32, s32))holder->vt[0x34 / 4])(holder, 0x1D, 1, 0, 1);
        }
        busy = 0;
        if ((decode_0054E010(&holder->state) ^ 1) == 0 || respawning_0054E010(holder) || holder->unk_24FE != 0 ||
            holder->unk_2500 != 0) {
            busy = 1;
        }
        if ((u8)busy) {
            if (pvars->unk_00 == 0 && isLocal_0054E010(holder)) {
                D_001D7AE8_sda = 0;
            }
            pvars->unk_00 = 1;
        }
        if (holder->lockon_target != 0) {
            holder->hand_gun_target = holder->lockon_target;
        }
        busy = 0;
        if ((decode_0054E010(&holder->state) ^ 1) == 0 || respawning_0054E010(holder) || holder->unk_24FE != 0 ||
            holder->unk_2500 != 0) {
            busy = 1;
        }
        if ((u8)busy) {
            f32 x;

            if (mp_player_settings.flags[holder->player_index] != 0) {
                x = -holder->pad->unk_10C;
            } else {
                x = holder->pad->unk_134;
                if (x < holder->pad->unk_13C) {
                    x = -holder->pad->unk_13C;
                }
            }
            if (fabs_asm(x) >= 1.0f) {
                x += x;
            }
            if (x > 0.0f && pvars->fov2 > 0.17453292f) {
                s32 snd = pvars->snd;

                if (snd == -1 || ((SoundSlot *)(mp_sound_state + (snd << 7)))->owner != rifle ||
                    ((SoundSlot *)(mp_sound_state + (snd << 7)))->unk_D0 == 0) {
                    pvars->snd = moby_play_sound_mp(2, 4, rifle);
                }
                pvars->fov2 -= x * 0.02f;
            } else if (x < 0.0f && pvars->fov2 < pvars->fov) {
                s32 snd = pvars->snd;

                if (snd == -1 || ((SoundSlot *)(mp_sound_state + (snd << 7)))->owner != rifle ||
                    ((SoundSlot *)(mp_sound_state + (snd << 7)))->unk_D0 == 0) {
                    pvars->snd = moby_play_sound_mp(3, 4, rifle);
                }
                pvars->fov2 -= x * 0.02f;
            } else {
                snd = pvars->snd;
                if (snd != -1) {
                    struct SoundSlot *slot = (struct SoundSlot *)(mp_sound_state + (snd << 7));
                    if (slot->owner == rifle && slot->state != 0) {
                        sound_stop_mp(snd);
                    }
                }
                pvars->snd = -1;
            }
            if (pvars->fov2 > pvars->fov) {
                pvars->fov2 = pvars->fov;
            } else if (pvars->fov2 < 0.17453292f) {
                pvars->fov2 = 0.17453292f;
            }
            camera_0054E010(holder, pvars->fov2, 0.02f, 0.2f);
            if (isLocal_0054E010(holder)) {
                zoom_scaled_distances_set(0);
            }
            pvars->o->look_cam_range = 200.0f;
            pvars->o->look_cam_flags |= 0x20;
        } else {
            snd = pvars->snd;
            if (snd != -1) {
                struct SoundSlot *slot = (struct SoundSlot *)(mp_sound_state + (snd << 7));
                if (slot->owner == rifle && slot->state != 0) {
                    sound_stop_mp(snd);
                }
            }
            pvars->snd = -1;
            if (pvars->unk_00 != 0) {
                pvars->fov2 = pvars->fov + (0.17453292f - pvars->fov) * 0.25f;
                camera_0054E010(holder, pvars->fov, 0.005f, 0.2f);
                pvars->unk_00 = 0;
                if (isLocal_0054E010(holder)) {
                    D_001D7AE8_sda = 0xE0;
                    zoom_scaled_distances_set(1);
                }
            }
            pvars->o->look_cam_range = 75.0f;
            pvars->o->look_cam_flags &= ~0x20;
        }
        zoom_fraction = (pvars->fov2 - 0.17453292f) / (pvars->fov - 0.17453292f);
        if (isLocal_0054E010(holder)) {
            D_L39_0024B710[holder->player] = (D_L39_0024B0A8[holder->player] - 0.03f) * zoom_fraction + 0.03f;
            D_L39_0024B720[holder->player] = (D_L39_0024B0B8[holder->player] - 0.4f) * zoom_fraction + 0.4f;
            D_L39_0024B700[holder->player] = (D_L39_0024B0D8[holder->player] - 0.010471975f) * zoom_fraction + 0.010471975f;
        }
        {
        vu0_v4 pos;
        SniperShotEvent s;
        vu0_v4 v;

        shot_event = gadget_event_take(holder->unk_1A40, 0, 1, (s32)&s);
        if (shot_event == 8) {
            hero_fire_anim_start_mp(holder, -1);
            pvars->unk_24 = rumble_start(sniper_rumble_pattern, holder->pad);
            target_guber = (struct FluxRifleTargetGuber *)guber_find(s.uid);
            if (target_guber != 0) {
                target = (struct Moby *)((u8 * (*)(u8 *))(((void **)target_guber->unk_14))[0x10 / 4])(target_guber);
            } else {
                target = 0;
            }
            target_hero = 0;
            if (target_guber != 0 && (target_guber->unk_03 & 0xF) == 0) {
                target_hero = (SniperRifleHero *)target_guber;
            }
            target_vehicle = 0;
            if (target_guber != 0 && (target_guber->unk_03 & 0xF) == 3) {
                target_vehicle = (SniperRifleHero *)target_guber;
            }
            if (!isLocal_0054E010(holder)) {
                moby_point_position(rifle, 0, &pos);
                dist = 0.0f;
                flag2 = 0;
                if (target != 0) {
                    dist = vec_distance(&pos, &target->position);
                }
                if (s.unk_26 & 0x40) {
                    if (target != 0) {
                        fl = 1;
                    } else {
                        fl = 0;
                    }
                } else {
                    fl = 1;
                }
                if (s.unk_26 & 0x80) {
                    if (point_near_local_hero_in_view_mp(weapon, (f32 *)&pos) == 0) {
                        flag2 = 1;
                        vset_0054E010(&pos, &s.unk_30);
                    }
                }
                if (target == 0 || target->state == 0xFE || target->state == 0xFD || dist > 190.0f) {
                    if (holder->wading == 1) {
                        vec_set_length(&pvars->unk_40, &rifle->matrix[1], -1.0f);
                    } else if (s.unk_26 & 0x40) {
                        if (target != 0 && s.uid != 0xFFFFFFFF) {
                            vset_0054E010(&v, &s.unk_3C);
                            vec_add_ab(&pvars->unk_40, &target->position, &v);
                        } else {
                            vset_0054E010(&pvars->unk_40, &s.unk_3C);
                        }
                        vec_sub_ab(&pvars->unk_40, &pvars->unk_40, &pos);
                        vec_set_length(&pvars->unk_40, &pvars->unk_40, 1.0f);
                    } else {
                        vset_0054E010(&pvars->unk_40, &s.unk_3C);
                    }
                } else {
                    if (s.unk_26 & 0x40) {
                        vset_0054E010(&v, &s.unk_3C);
                        vec_add_ab(&v, &v, &target->position);
                    } else {
                        damage_record = moby_damage_record(target);
                        if (damage_record != 0) {
                            if (target_hero != 0) {
                                aim_height = damage_record->aim_height;
                                if ((decode_0054E010(&target_hero->unk_19E6) ^ 0xC) == 0) {
                                    aim_height -= 0.1f;
                                } else {
                                    aim_height += 0.5f;
                                }
                                hero_raise_along_up(target_hero, &v, &target->position, aim_height);
                            } else {
                                v = target->position;
                                v.z += damage_record->aim_height;
                            }
                        }
                    }
                    {
                    vu0_v4 d;
                    vu0_v4 e;

                    if (flag2 == 0 && coll_line(&pos, &v, 2, 0, 0) != 0) {
                        vset_0054E010(&e, &s.unk_30);
                        vec_sub_ab(&d, &e, &pos);
                        hero_raise_along_up(holder, &pos, &pos, hero_up_component_mp((u8 *)holder, (f32 *)&d));
                    }
                    if (target_hero != 0) {
                        *(vu0_q *)&a = target_hero->level_velocity;
                    } else if (target_vehicle != 0) {
                        a = target_vehicle->last_ground;
                    } else {
                        qzero(&a);
                    }
                    flag = 1;
                    vec_scale(&a, &a, (f32)(s32)(dist / 32.000004f + 0.9f));
                    vec_add_ba(&b, &v, &a);
                    vec_sub_ab(&d, &b, &pos);
                    vec_set_length(&pvars->unk_40, &d, 1.0f);
                    if (vec3_dot(&pvars->unk_40, &rifle->matrix[1]) > 0.4f) {
                        vec_set_length(&pvars->unk_40, &rifle->matrix[1], -1.0f);
                        flag = 0;
                        moby_point_position(rifle, 0, &pos);
                    }
                    }
                }
            } else {
                vset_0054E010(&pvars->unk_40, &s.unk_3C);
                vset_0054E010(&pos, &s.unk_30);
                if (s.unk_26 & 0x40) {
                    fl = 1;
                } else {
                    fl = 0;
                }
            }
            moby_anim_blend(rifle, 2, 0, 0);
            snd = pvars->snd;
            if (snd != -1) {
                struct SoundSlot *slot = (struct SoundSlot *)(mp_sound_state + (snd << 7));
                if (slot->owner == rifle && slot->state != 0) {
                    sound_stop_mp(snd);
                }
            }
            pvars->snd = -1;
            moby_play_sound_mp(0, 0, rifle);
            flux_rifle_fire_mp(weapon, (u8 *)&pos, (s32)target, fl, flag ? (s32)&b : 0);
        } else if (shot_event == 4) {
            moby_play_sound_mp(1, 0, rifle);
        }
        if ((shot_event != 8 || holder->firing == 0) && pvars->unk_24 >= 0) {
            rumble_stop(pvars->unk_24, holder->pad);
            pvars->unk_24 = -1;
        }
        }
        break;
    }
    case 2:
        holder->unk_1A0D = 1;
        if (timer_tick_seconds(&pvars->unk_04) != 0) {
            holder->unk_1A0D = 0;
            rifle->state = 1;
        }
        break;
    }
    if (pvars->timer == 0) {
        return;
    }
    if (timer_tick(&pvars->timer) != 0) {
        if (pvars->unk_10 >= 0) {
            light_remove(pvars->unk_10);
        }
        pvars->unk_10 = -1;
    } else {
        if (pvars->unk_10 == -1) {
            pvars->unk_10 = ((s32 (*)(void *, f32, f32, s32))point_light_add_rgb_mp)(&rifle->position, 10.0f, 0.0f, 0xFF0000FF);
        }
        if (pvars->unk_10 >= 0) {
            vu0_v4 a;
            vu0_v4 b;

            if (holder->wading == 1) {
                moby_point_position(rifle, 0, &a);
                vec_set_length(&b, &rifle->matrix[1], -1.5f);
            } else {
                moby_point_position(rifle, 0, &a);
                vec_set_length(&b, &holder->aim_dir, 1.5f);
            }
            vec_add_ab(&point_lights[pvars->unk_10].unk_10, &a, &b);
            point_lights[pvars->unk_10].unk_10.w = 10.0f;
            {
                f32 t = (f32)pvars->timer / 25.0f;

                point_lights[pvars->unk_10].unk_04 = t;
                point_lights[pvars->unk_10].unk_00 = t * 0.75f;
            }
            point_lights[pvars->unk_10].unk_08 = 0.0f;
        }
    }
}
/* localdecomp:end func_L39_0054E010 */

/* localdecomp:start func_L39_0054F4E0 */
#include "vu0.h"


extern struct MpWeaponTable mp_weapon_table[];
extern u8 coll_hit_point_mp[];
__asm__(".extern D_L39_00242930, 16");
extern s32 hero_weapon_upgraded_mp(struct MpHero *, s32);
extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern f32 vec_length(void *);
extern u8 *sniper_shot_spawn_mp(void *, void *, void *, s32, s32, s32, s32);
extern void rand_direction(void *, f32, f32);
extern s32 rand_int_mp(s32, s32);
extern void particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
extern struct Particle *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern struct Particle *particle_spawn_burst(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 a3, s32 spin,
                             void *velocity, s32 t2, s32 t3, s16 arg8, s32 arg9);

/* Fires a Flux Rifle shot from pos: muzzle light, damage around the muzzle, the shot itself
   (ending at a wall that is between gun and muzzle) and, unless the local player is scoped,
   muzzle particles. */
void flux_rifle_fire_mp(struct Moby *rifle, u8 *muzzle_pos, s32 target, s32 a3, s32 predicted_point) {
    vu0_v4 velocity;
    vu0_v4 tmp;
    struct FluxRifleFireVars *pvars;
    struct MpHero *ratchet;
    u8 *state_byte;
    struct Moby *shot;
    s32 ratchet_state;
    s32 i;
    s32 j;

    pvars = rifle->pvar;
    ratchet = pvars->ratchet;
    pvars->unk_10 = point_light_add_rgb_mp(muzzle_pos, 0xFF0000FF, 10.0f, 0.0f);
    pvars->unk_14 = 0x19;
    {
        s32 id = 3;
        struct MpWeaponTable *e;

        if (hero_weapon_upgraded_mp(ratchet, id)) {
            e = &mp_weapon_table[mp_weapon_table[id].mp_weapon_index2];
        } else {
            e = &mp_weapon_table[id];
        }
        ball_damage_pushed(rifle, muzzle_pos, 0x110001, 0.3f, e->damage, 1.0f, 0, 1, 0);
    }
    {
        s32 id = 3;
        struct MpWeaponTable *e;

        if (hero_weapon_upgraded_mp(ratchet, id)) {
            e = &mp_weapon_table[mp_weapon_table[id].mp_weapon_index2];
        } else {
            e = &mp_weapon_table[id];
        }
        vec_set_length(&velocity, &pvars->unk_40, e->unk_24 * 0.020000001f);
    }
    state_byte = &ratchet->state;
    if (ratchet->is_local != 0 && (({
            u8 *b;
            s32 n;
            s32 m;
            s32 k;
            s32 v;

            if (ratchet->state == 0) {
                v = 0;
            } else {
                n = ratchet->state;
                m = n + 1;
                k = ((s32)state_byte - n) & 7;
                b = (u8 *)&tmp;
                for (i = 0; i < 40; i += 5) {
                    *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                ((u32 *)&tmp)[0] ^= (u32)(&ratchet->state);
                ((u32 *)&tmp)[1] ^= ((u32 *)&tmp)[0];
                v = ((u32 *)&tmp)[1];
            }
            v;
        }) ^ 0x1D) == 0) {
        shot = (struct Moby *)sniper_shot_spawn_mp(muzzle_pos, &velocity, pvars->ratchet, target, 1, a3, 0);
        if (shot) {
            shot->parent = rifle;
        }
    } else {
        if (coll_line(&rifle->position, muzzle_pos, 0, ((struct MpHero *)pvars->ratchet)->unk_424, 0)) {
            predicted_point = 0;
            vec_sub_ba(&tmp, coll_hit_point_mp, &rifle->position);
            vec_set_length(&tmp, &tmp, vec_length(&tmp) - 0.05f);
            vec_add_ba(muzzle_pos, &tmp, &rifle->position);
        }
        shot = (struct Moby *)sniper_shot_spawn_mp(muzzle_pos, &velocity, pvars->ratchet, target, 0, a3, predicted_point);
        if (shot) {
            shot->parent = rifle;
        }
    }
    {
        u8 *b;
        s32 n;
        s32 m;
        s32 k;

        if (ratchet->state == 0) {
            ratchet_state = 0;
        } else {
            n = ratchet->state;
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
    if ((ratchet_state ^ 0x1D) != 0 || ratchet->is_local == 0) {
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
