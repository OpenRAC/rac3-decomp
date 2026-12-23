#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "vu0.h"

/* localdecomp:start func_L01_0044AF78 */
typedef struct {
    s32 v[6];
} SmallBlastColors;
typedef struct {
    u8 pad0[0x20];
    f32 r;
    f32 g;
    f32 b;
} SmallBlastLight;
typedef struct {
    f32 origin[4];
    void *owner;
    s32 flags;
    u8 kind;
    u8 enabled;
    u16 uid;
    f32 damage;
    s32 reserved;
} BlastDamageRecord;
typedef struct {
    f32 vector[4];
    f32 random[4];
} BlastDebrisVectors;
typedef struct {
    u8 pad0[0x20];
    f32 shake;
    s32 pad24;
    s32 timer;
    s32 phase;
} BlastCameraShake;
__asm__(".extern D_L01_001DFB50, 16");
extern f32 frame_load;
__asm__(".extern D_L01_001DFB4C, 16");
extern f32 frame_load_ratio_l01;
extern u8 camera_position[];
extern BlastCameraShake camera_transform;
extern SmallBlastColors small_blast_start_colors;
extern SmallBlastColors small_blast_end_colors;
extern SmallBlastLight blast_light_template;
extern SmallBlastLight blast_swapped_light_template;
extern u8 sound_slot_positions[];
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void dir_from_angles(void *, f32, f32, f32);
extern u32 colour_swap_channels(u32, s32);
extern void particle_spawn_fire_puff(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void clamp_vector_length(void *, void *, f32);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern s32 ball_damage(f32, void *, s32, void *, void *);
extern void *debris_piece_spawn(void *, void *, s32, s32, s32, s32);
extern void particle_spawn_fireball(u8 *, vu0_v4 *, s32, s32, f32, s32, s32, s32, s32, f32);
extern void particle_spawn_animated_puff(void *, void *, s32, s32, s32, f32);
extern void explosion_dome_spawn(u8 *, u8 *, vu0_v4 *, f32, s32, s32, s32, s32, s32);
extern s32 sphere_frustum_classify(void *, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void light_moby_spawn(u8 *, u8 *, s32, s32);

/* Spawns the effects and damage of an explosion at position (the moby's own if none): area
   damage, fire puffs, debris, fireballs, smoke, domes, camera shake, sound and a light, each
   switched by its argument. channels swaps the color channels, and a high frame load shortens
   the particles. */
void blast_pieces_spawn(u8 *moby, void *direction, f32 *position, f32 radius, f32 damage, s32 fire_puffs,
                       s32 fireballs, s32 smoke, f32 dome_size, f32 white_dome_size, f32 dome_distance, f32 scale, s32 sound,
                       f32 light_radius, s32 shake, s32 debris, s32 detail_cut, u8 channels, s32 damage_flags) {
    vu0_v4 drift;
    vu0_v4 from_camera;
    f32 camera_distance;
    f32 load = frame_load + frame_load_ratio_l01;

    *(vu0_q *)&drift = 0;
    drift.z = scale * 0.16000001f;
    /* -1 means automatic: cut particle lifetimes when the frame is overloaded. */
    if (detail_cut == -1 && load > 1.7f) {
        detail_cut = 1;
    }
    if (position == 0) {
        if (moby == 0) {
            return;
        }
        position = (f32 *)(moby + 0x10);
    }
    if (radius > 0.0f) {
    {
        BlastDamageRecord msg;
        damage_info_fill_unpushed(&msg, moby, damage_flags, damage);
        msg.kind = 2;
        msg.enabled = 1;
        msg.uid = *(u16 *)(moby + 0xAA);
        ball_damage(radius, position, 16, moby, &msg);
        }
    }
    {
        s32 i;
        for (i = 0; i < fire_puffs; i++) {
        {
            vu0_v4 vector;
            f32 angle;
            f32 azimuth;
            f32 speed;
            s32 c1;
            s32 c2;
            s32 life;
            angle = rand_range(0.2617994f, 1.39626336f);
            azimuth = rand_angle();
            speed = rand_range(7.0f, 10.5f);
            dir_from_angles(&vector, scale * (speed * 0.020000001f), azimuth, angle);
            vector.z += 0.060000002f;
            c1 = colour_swap_channels(0x4F007FFF, channels);
            c2 = colour_swap_channels(0x1F00007F, channels);
            life = rand_int(50, 100);
            particle_spawn_fire_puff(position, &vector, c1, c2, life - detail_cut * 10, 1, -1, -1, 0, scale * 40000.0f);
            }
        }
    }
    vec_sub_ba(&from_camera, camera_position, position);
    camera_distance = vec_length(&from_camera);
    if (debris) {
    {
        BlastDebrisVectors v;
        s32 i;
        *(vu0_q *)v.random = 0;
        v.random[0] = rand_range(-1.0f, 1.0f);
        v.random[1] = rand_range(-1.0f, 1.0f);
        v.random[2] = rand_range(-1.0f, 1.0f);
        *(vu0_q *)v.vector = *(vu0_q *)v.random;
        if (camera_distance < 14.0f) {
            from_camera.z += camera_distance * 0.5f;
            vec_set_length(v.vector, v.vector, camera_distance / 5.0f * 0.020000001f);
            vec_set_length(&from_camera, &from_camera, (camera_distance + camera_distance) * 0.020000001f);
            vec_add_ab(v.vector, v.vector, &from_camera);
            clamp_vector_length(v.vector, v.vector, 0.20000002f);
            debris_piece_spawn(position, v.vector, rand_int(50, 75), 0, 0, 0);
        }
        debris--;
        for (i = 0; i < debris; i++) {
            s32 special;
            f32 angle;
            f32 azimuth;
            f32 speed;
            s32 life;
            angle = rand_range(0.2617994f, 1.30899692f);
            azimuth = rand_angle();
            speed = rand_range(7.0f, 10.5f);
            dir_from_angles(v.random, scale * (speed * 0.020000001f), azimuth, angle);
            v.random[2] += 0.040000003f;
            {
                s32 rem = i % 3;
                s32 one = 1;
                s32 zero = 0;
                special = zero;
                if (rem == 0) {
                    special = one;
                }
            }
            life = rand_int(50, 75);
            debris_piece_spawn(position, v.random, life, special, 0, 0);
        }
        }
    }
    {
        s32 count;
        f32 under;
        s32 i;
        if (camera_distance < (f32)fireballs * 2.0f) {
            count = (s32)camera_distance / 2;
        } else {
            count = fireballs;
        }
        under = 0.0f;
        if (camera_distance < 7.0f) {
            under = 7.0f - camera_distance;
        }
        for (i = 0; i < count; i++) {
        {
            SmallBlastColors colors1;
            SmallBlastColors colors2;
            f32 size;
            f32 big;
            s32 c1;
            s32 c2;
            size = rand_range(8.0f, 10.0f) * 0.020000001f;
            colors1 = small_blast_start_colors;
            colors2 = small_blast_end_colors;
            size = size - under * 0.020000001f;
            c1 = rand_below(6);
            size *= scale;
            c1 = colour_swap_channels(colors1.v[c1], channels);
            c2 = colour_swap_channels(colors2.v[rand_below(6)], channels);
            big = scale * 400000.0f;
            {
                s32 life = rand_int(12, 17) - detail_cut * 3;
                s32 life2 = rand_int(25, 37) - detail_cut * 5;
                particle_spawn_fireball((u8 *)position, &drift, c1, c2, big, life, life2, 0, 0, size);
            }
            {
                s32 life = rand_int(4, 8) - detail_cut * 2;
                s32 life2 = rand_int(12, 17) - detail_cut * 3;
                particle_spawn_fireball((u8 *)position, &drift, 0x7FFFFFFF, 0xFFFFFF, big, life, life2, 0, 0, size * 0.5f);
            }
            }
        }
    }
    {
        s32 i;
        for (i = 0; i < smoke; i++) {
        {
            SmallBlastColors colors1;
            SmallBlastColors colors2;
            BlastDebrisVectors v;
            f32 speed;
            s32 c1;
            s32 c2;
            colors1 = small_blast_start_colors;
            colors2 = small_blast_end_colors;
            *(vu0_q *)v.random = 0;
            v.random[0] = rand_range(-1.0f, 1.0f);
            v.random[1] = rand_range(-1.0f, 1.0f);
            v.random[2] = rand_range(-1.0f, 1.0f);
            *(vu0_q *)v.vector = *(vu0_q *)v.random;
            speed = rand_range(0.0f, 3.0f);
            vec_set_length(v.vector, v.vector, scale * (speed * 0.020000001f));
            c1 = colour_swap_channels(colors1.v[rand_below(6)], channels);
            c2 = colour_swap_channels(colors2.v[rand_below(6)], channels);
            particle_spawn_animated_puff(position, v.vector, c1, c2, rand_int(25, 37) - detail_cut * 5, 200000.0f);
            }
        }
    }
    if (moby && dome_size > 0.0f) {
        s32 r = 150, g = 150, b = 150, r2 = 127, g2 = 127, b2 = 0;
        if (channels) {
            if (!(channels & 4)) {
                r = 70;
                b = 70;
                r2 = 60;
            } else {
                r = 35;
                g = 0;
                b = 250;
                r2 = 32;
                g2 = 0;
                b2 = 100;
            }
        }
        if (frame_load_ratio_l01 < 0.95f && dome_distance < camera_distance) {
            explosion_dome_spawn(moby, (u8 *)position, &drift, dome_size, 13, r, g, b, 32);
            explosion_dome_spawn(moby, (u8 *)position, &drift, dome_size, 18, r2 & 255, g2 & 255, b2 + 80, 32);
        }
        explosion_dome_spawn(moby, (u8 *)position, &drift, dome_size, 25, r2 & 255, g2 & 255, b2, 48);
    }
    if (moby && white_dome_size > 0.0f) {
        explosion_dome_spawn(moby, (u8 *)position, &drift, white_dome_size, 22, 255, 255, 255, 32);
    }
    if (shake) {
    {
        vu0_v4 vector;
        *(vu0_q *)&vector = *(vu0_q *)position;
        vector.w = 2.0f;
        if (sphere_frustum_classify(&vector, 10.0f) != -1) {
            BlastCameraShake *camera = &camera_transform;
            if (camera_distance < 20.0f) {
                camera->shake = 0.4f - camera_distance * 0.0175f;
            } else {
                camera->shake = 0.050000012f;
            }
            {
                BlastCameraShake *state = &camera_transform;
                state->timer = 21;
                state->phase = 0;
            }
        }
        }
    }
    if (moby && sound != -1) {
        s32 h = moby_play_sound(sound, 0, moby);
        if (h != -1) {
            u8 *e;
            *(vu0_q *)(sound_slot_positions + (h << 7)) = *(vu0_q *)position;
            e = sound_slot_positions - 0xE0 + (h << 7);
            *(s32 *)(e + 0x118) = 0;
            *(s32 *)(e + 0xDC) = 0;
        }
    }
    if (light_radius != 0.0f && detail_cut == 0) {
    {
        vu0_v4 vector;
        *(vu0_q *)&vector = *(vu0_q *)position;
        vector.w = light_radius;
        if (sphere_frustum_classify(&vector, 100.0f) != -1) {
            if (light_radius > 0.0f) {
                SmallBlastLight *effect = &blast_light_template;
                effect->g = light_radius;
                effect->b = light_radius;
                effect->r = light_radius;
            } else {
                SmallBlastLight *effect = &blast_light_template;
                effect->g = 15.0f;
                effect->b = 15.0f;
                effect->r = 15.0f;
            }
            if (channels) {
                light_moby_spawn((u8 *)&blast_swapped_light_template, (u8 *)position, 0, 0);
            } else {
                light_moby_spawn((u8 *)&blast_light_template, (u8 *)position, 0, 0);
            }
        }
        }
    }
}
/* localdecomp:end func_L01_0044AF78 */
