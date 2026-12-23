#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
/* localdecomp:start func_L39_005B8978 */
#include "vu0.h"
typedef struct { s32 v[6]; } ExplosionColourTable;
typedef struct { f32 dir[4]; f32 rnd[4]; } __attribute__((aligned(16))) Vecs_005B8978;
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec_005B8978;
typedef struct { vu0_v4 v0; u8 pad10[8]; u8 f18; u8 f19; u16 f1A; u8 pad1C[0x14]; } ExplosionDamageEvent;
typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
} ExplosionCameraShake;
typedef struct {
    u8 pad0[0x20];
    f32 f20;
    f32 f24;
    f32 f28;
} ExplosionLightTemplate;
typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    vu0_v4 pos;
    u8 pad30[0x28];
    s32 f58;
    u8 pad5C[0x24];
} ExplosionSoundSlot;

extern f32 frame_time_fraction_mp;
extern f32 render_time_fraction_mp;
extern vu0_v4 view_camera_mp;
extern s32 *mp_local_player_count;
extern ExplosionColourTable mp_explosion_first_colours;
extern ExplosionColourTable mp_explosion_second_colours;
extern ExplosionCameraShake mp_game_cameras;
extern ExplosionLightTemplate mp_explosion_light_template;
extern ExplosionLightTemplate mp_explosion_swapped_light_template;
typedef struct {
    u8 pad0[0xC0];
    ExplosionSoundSlot slots[1];
} ExplosionSoundState;
extern ExplosionSoundState mp_sound_state;

extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern void ball_damage(f32, void *, s32, void *, void *);
extern f32 rand_range_mp(f32, f32);
extern f32 rand_angle_mp(void);
extern s32 rand_below_mp(s32);
extern s32 rand_int_mp(s32, s32);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 colour_swap_channels(s32, u8);
extern void *particle_spawn_with_velocity_mp(void *, void *, s32, s32, f32, s32, s32, s32, s32, s32);
extern void func_L39_005C6E90(void *, void *, s32, s32, f32, s32, s32, f32, s32, s32);
extern void particle_spawn_animated_puff(void *, void *, s32, s32, s32, f32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void clamp_vector_length(void *, void *, f32);
extern void *debris_piece_spawn(void *, void *, s32, s32, s32, s32);
extern void explosion_dome_spawn(void *, void *, void *, f32, s32, s32, s32, s32, s32);
extern s32 sphere_frustum_classify(void *, f32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void light_moby_spawn(void *, void *, s32, s32);

/* Spawns an explosion at pos (or at the moby): area damage, sparks, flying debris, fire puffs
   and particles, expanding domes, a camera effect, a sound and a light. Counts of 0 and sizes of
   0 leave a part out; reduced shortens particle lifetimes (-1 decides from the load). */
void spawn_explosion_effects_mp(u8 *moby, s32 a1, vu0_v4 *pos, s32 spark_count, s32 puff_count, s32 particle_count, s32 sound_id, s32 camera_effect,
                       s32 debris_count, s32 reduced, u8 colour_swap, s32 damage_flags, f32 damage_radius, f32 damage, f32 dome_size, f32 white_dome_size,
                       f32 inner_dome_min_distance, f32 scale, f32 light_size) {
    vu0_v4 zero;
    vu0_v4 d;
    f32 camera_distance;
    f32 fade;
    f32 smokeF;
    f32 load;
    s32 n;
    s32 i;
    s32 k;

    load = render_time_fraction_mp + frame_time_fraction_mp;
    *(vu0_q *)&zero = 0;
    zero.z = scale * 0.16000001132f;
    if (reduced == -1) {
        if (1.7f < load) {
            reduced = 1;
        }
    }
    /* Three or more local players always get the reduced effect. */
    if (!(*mp_local_player_count < 3)) {
        reduced = 1;
    }
    if (pos == 0) {
        if (moby == 0) {
            return;
        }
        pos = (vu0_v4 *)(moby + 0x10);
    }

    if (0.0f < damage_radius) {
        ExplosionDamageEvent ev;
        {
        damage_info_fill_unpushed(&ev, moby, damage_flags, damage);
        ev.f18 = 2;
        ev.f19 = 1;
        ev.f1A = *(u16 *)(moby + 0xAA);
        ball_damage(damage_radius, pos, 0x10, moby, &ev);
        }
    }

    if (spark_count > 0) {
        Vec_005B8978 vel;
        f32 a, b, c;
        s32 c0, c1, life;
        do {
            spark_count--;
            a = rand_range_mp(0.2617994f, 1.3962634f);
            b = rand_angle_mp();
            c = rand_range_mp(7.0f, 10.5f) * 0.020000001f;
            dir_from_angles(&vel, scale * c, b, a);
            vel.v[2] += 0.060000002f;
            c0 = colour_swap_channels(0x4F007FFF, colour_swap);
            c1 = colour_swap_channels(0x1F00007F, colour_swap);
            life = rand_int_mp(0x32, 0x64) - reduced * 10;
            particle_spawn_with_velocity_mp(pos, &vel, c0, c1, scale * 40000.0f, life, 1, -1, -1, 0);
        } while (spark_count != 0);
    }

    vec_sub_ba(&d, &view_camera_mp, pos);
    camera_distance = vec_length(&d);

    if (debris_count != 0) {
        {
        Vecs_005B8978 v;
        f32 a, b, c;
        s32 j;
        *(vu0_q *)v.rnd = 0;
        v.rnd[0] = rand_range_mp(-1.0f, 1.0f);
        v.rnd[1] = rand_range_mp(-1.0f, 1.0f);
        v.rnd[2] = rand_range_mp(-1.0f, 1.0f);
        *(vu0_q *)v.dir = *(vu0_q *)v.rnd;
        if (camera_distance < 14.0f) {
            d.z += camera_distance * 0.5f;
            vec_set_length(v.dir, v.dir, camera_distance / 5.0f * 0.020000001f);
            vec_set_length(&d, &d, (camera_distance + camera_distance) * 0.020000001f);
            vec_add_ab(v.dir, v.dir, &d);
            clamp_vector_length(v.dir, v.dir, 0.20000002f);
            debris_piece_spawn(pos, v.dir, rand_int_mp(0x32, 0x4B), 0, 0, 0);
        }
        debris_count--;
        for (j = 0; j < debris_count; j++) {
            a = rand_range_mp(0.2617994f, 1.3089969f);
            b = rand_angle_mp();
            c = rand_range_mp(7.0f, 10.5f) * 0.020000001f;
            dir_from_angles(v.rnd, scale * c, b, a);
            v.rnd[2] += 0.040000003f;
            k = 0;
            if (j % 3 == 0) {
                k = 1;
            }
            debris_piece_spawn(pos, v.rnd, rand_int_mp(0x32, 0x4B), k, 0, 0);
        }
        }
    }

    smokeF = puff_count;
    n = puff_count;
    if (camera_distance < smokeF + smokeF) {
        n = (s32)camera_distance / 2;
    }
    fade = 0.0f;
    if (camera_distance < 7.0f) {
        fade = 7.0f - camera_distance;
    }
    for (i = 0; i < n; i++) {
        ExplosionColourTable tabA;
        ExplosionColourTable tabB;
        f32 a, b;
        s32 c0, c1, life, life2;
            a = rand_range_mp(8.0f, 10.0f) * 0.020000001f;
            tabA = mp_explosion_first_colours;
            tabB = mp_explosion_second_colours;
            a -= fade * 0.020000001f;
            c0 = colour_swap_channels(tabA.v[rand_below_mp(6)], colour_swap);
            a *= scale;
            c1 = colour_swap_channels(tabB.v[rand_below_mp(6)], colour_swap);
            b = scale * 400000.0f;
            life = rand_int_mp(0xC, 0x11) - reduced * 3;
            func_L39_005C6E90(pos, &zero, c0, c1, b, life, rand_int_mp(0x19, 0x25) - reduced * 5, a, 0, 0);
            life2 = rand_int_mp(4, 8) - reduced * 2;
            func_L39_005C6E90(pos, &zero, 0x7FFFFFFF, 0xFFFFFF, b, life2, rand_int_mp(0xC, 0x11) - reduced * 3,
                              a * 0.5f, 0, 0);
    }

    for (i = 0; i < particle_count; i++) {
        ExplosionColourTable tabA;
        ExplosionColourTable tabB;
        vu0_v4 vel;
        vu0_v4 rnd;
        f32 c;
        s32 c0, c1, life;
            tabA = mp_explosion_first_colours;
            tabB = mp_explosion_second_colours;
            *(vu0_q *)&rnd = 0;
            rnd.x = rand_range_mp(-1.0f, 1.0f);
            rnd.y = rand_range_mp(-1.0f, 1.0f);
            rnd.z = rand_range_mp(-1.0f, 1.0f);
            vel = rnd;
            c = rand_range_mp(0.0f, 3.0f) * 0.020000001f;
            vec_set_length(&vel, &vel, scale * c);
            c0 = colour_swap_channels(tabA.v[rand_below_mp(6)], colour_swap);
            c1 = colour_swap_channels(tabB.v[rand_below_mp(6)], colour_swap);
            life = rand_int_mp(0x19, 0x25) - reduced * 5;
            particle_spawn_animated_puff(pos, &vel, c0, c1, life, 200000.0f);
    }

    if (moby != 0 && 0.0f < dome_size) {
        u8 r0 = 0x96;
        u8 g0 = 0x96;
        u8 b0 = 0x96;
        s32 r1 = 0x7F;
        s32 g1 = 0x7F;
        u8 b1 = 0;
        if (colour_swap != 0) {
            if (!(colour_swap & 4)) {
                r0 = 0x46;
                b0 = 0x46;
                r1 = 0x3C;
            } else {
                r0 = 0x23;
                g0 = 0;
                b0 = 0xFA;
                r1 = 0x20;
                g1 = 0;
                b1 = 0x64;
            }
        }
        if (frame_time_fraction_mp < 0.95f && inner_dome_min_distance < camera_distance) {
            explosion_dome_spawn(moby, pos, &zero, dome_size, 0xD, r0, g0, b0, 0x20);
            explosion_dome_spawn(moby, pos, &zero, dome_size, 0x12, (u8)r1, (u8)g1, b1 + 0x50, 0x20);
        }
        explosion_dome_spawn(moby, pos, &zero, dome_size, 0x19, (u8)r1, (u8)g1, b1, 0x30);
    }
    if (moby != 0 && 0.0f < white_dome_size) {
        explosion_dome_spawn(moby, pos, &zero, white_dome_size, 0x16, 0xFF, 0xFF, 0xFF, 0x20);
    }

    if (camera_effect != 0) {
        Vec_005B8978 p;
        p = *(Vec_005B8978 *)pos;
        p.v[3] = 2.0f;
        if (sphere_frustum_classify(&p, 10.0f) != -1) {
            ExplosionCameraShake *cam = &mp_game_cameras;
            if (camera_distance < 20.0f) {
                cam->f20 = 0.4f - camera_distance * 0.0175f;
            } else {
                cam->f20 = 0.050000012f;
            }
            mp_game_cameras.f28 = 0x15;
            mp_game_cameras.f2C = 0;
        }
    }

    if (moby != 0 && sound_id != -1) {
        s32 slot = moby_play_sound_mp(sound_id, 0, moby);
        if (slot != -1) {
            *(vu0_q *)&mp_sound_state.slots[slot].pos = *(vu0_q *)pos;
            mp_sound_state.slots[slot].f58 = 0;
            mp_sound_state.slots[slot].f1C = 0;
        }
    }

    if (light_size != 0.0f && reduced == 0) {
        Vec_005B8978 p;
        p = *(Vec_005B8978 *)pos;
        p.v[3] = light_size;
        if (sphere_frustum_classify(&p, 100.0f) != -1) {
            if (0.0f < light_size) {
                mp_explosion_light_template.f24 = light_size;
                mp_explosion_light_template.f28 = light_size;
                mp_explosion_light_template.f20 = light_size;
            } else {
                mp_explosion_light_template.f24 = 15.0f;
                mp_explosion_light_template.f28 = 15.0f;
                mp_explosion_light_template.f20 = 15.0f;
            }
            if (colour_swap != 0) {
                light_moby_spawn(&mp_explosion_swapped_light_template, pos, 0, 0);
            } else {
                light_moby_spawn(&mp_explosion_light_template, pos, 0, 0);
            }
        }
    }
}
/* localdecomp:end func_L39_005B8978 */

