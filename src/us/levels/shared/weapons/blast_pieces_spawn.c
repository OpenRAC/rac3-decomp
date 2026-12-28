#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/shared_weapons_records.h"
#include "structs/globals_camera.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L01_00447D00 */
__asm__(".extern D_L01_001DFBD0, 16");
extern f32 frame_load_veldin_us;
__asm__(".extern D_L01_001DFBCC, 16");
extern f32 frame_load_ratio_l01_us;
extern u8 D_L01_001E2A40_00447D00[];
extern struct CameraTransform camera_transform_us;
extern SmallBlastColors small_blast_start_colors_us;
extern SmallBlastColors small_blast_end_colors_us;
extern BlastPiecesSpawnSmallBlastLight blast_light_template_us;
extern BlastPiecesSpawnSmallBlastLight blast_swapped_light_template_us;
extern u8 sound_slot_positions[];
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern u32 colour_swap_channels(u32, s32);
extern void particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void clamp_vector_length(void *, void *, f32);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern s32 ball_damage_us(f32, void *, s32, void *, void *);
extern void *debris_piece_spawn_us(void *, void *, s32, s32, s32, s32);
extern void particle_spawn_fireball(u8 *, vu0_v4 *, s32, s32, f32, s32, s32, s32, s32, f32);
extern void particle_spawn_animated_puff(void *, void *, s32, s32, s32, f32);
extern void explosion_dome_spawn_us(struct Moby *, u8 *, vu0_v4 *, f32, s32, s32, s32, s32, s32);
extern s32 sphere_frustum_classify_us(void *, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void light_moby_spawn(u8 *, u8 *, s32, s32);


/* Spawns the effects and damage of an explosion at position (the moby's own if none): area
   damage, fire puffs, debris, fireballs, smoke, domes, camera shake, sound and a light, each
   switched by its argument. channels swaps the color channels, and a high frame load shortens the
   particles. */
void blast_pieces_spawn_us(struct Moby *owner, void *direction, f32 *position, f32 radius, f32 damage, s32 sparks,
                       s32 flashes, s32 smoke, f32 glow, f32 white, f32 cutoff, f32 scale, s32 sound,
                       f32 blast, s32 shake, s32 debris, s32 quality, u8 channels, s32 flags) {
    vu0_v4 drift;
    vu0_v4 delta;
    f32 distance;
    f32 load = frame_load_veldin_us + frame_load_ratio_l01_us;

    *(vu0_q *)&drift = 0;
    drift.z = scale * 0.13333334f;
    if (quality == -1 && load > 1.7f) {
        quality = 1;
    }
    if (position == 0) {
        if (owner == 0) {
            return;
        }
        position = &owner->position.x;
    }
    if (radius > 0.0f) {
    {
        BlastDamageRecord msg;
        damage_info_fill_unpushed(&msg, owner, flags, damage);
        msg.kind = 2;
        msg.enabled = 1;
        msg.uid = owner->oclass;
        ball_damage_us(radius, position, 16, owner, &msg);
        }
    }
    {
        s32 i;
        for (i = 0; i < sparks; i++) {
        {
            vu0_v4 vector;
            f32 angle;
            f32 azimuth;
            f32 speed;
            s32 c1;
            s32 c2;
            s32 life;
            angle = rand_range_us(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(80.0f));
            azimuth = rand_angle_us();
            speed = rand_range_us(7.0f, 10.5f);
            dir_from_angles_us(&vector, scale * (speed * NTSC_FRAME_TIME), azimuth, angle);
            vector.z += 0.0500000045f;
            c1 = colour_swap_channels(0x4F007FFF, channels);
            c2 = colour_swap_channels(0x1F00007F, channels);
            life = rand_int_us(60, 120);
            particle_spawn_fire_puff_us(position, &vector, c1, c2, life - quality * 10, 1, -1, -1, 0, scale * 40000.0f);
            }
        }
    }
    vec_sub_ba(&delta, D_L01_001E2A40_00447D00, position);
    distance = vec_length_us(&delta);
    if (debris) {
    {
        BlastDebrisVectors v;
        s32 i;
        *(vu0_q *)v.random = 0;
        v.random[0] = rand_range_us(-1.0f, 1.0f);
        v.random[1] = rand_range_us(-1.0f, 1.0f);
        v.random[2] = rand_range_us(-1.0f, 1.0f);
        *(vu0_q *)v.vector = *(vu0_q *)v.random;
        if (distance < 14.0f) {
            delta.z += distance * 0.5f;
            vec_set_length_us(v.vector, v.vector, distance / 5.0f * NTSC_FRAME_TIME);
            vec_set_length_us(&delta, &delta, (distance + distance) * NTSC_FRAME_TIME);
            vec_add_ab(v.vector, v.vector, &delta);
            clamp_vector_length(v.vector, v.vector, 0.166666672f);
            debris_piece_spawn_us(position, v.vector, rand_int_us(60, 90), 0, 0, 0);
        }
        debris--;
        for (i = 0; i < debris; i++) {
            s32 special;
            f32 angle;
            f32 azimuth;
            f32 speed;
            s32 life;
            angle = rand_range_us(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(75.0f));
            azimuth = rand_angle_us();
            speed = rand_range_us(7.0f, 10.5f);
            dir_from_angles_us(v.random, scale * (speed * NTSC_FRAME_TIME), azimuth, angle);
            v.random[2] += 0.0333333351f;
            {
                s32 rem = i % 3;
                s32 one = 1;
                s32 zero = 0;
                special = zero;
                if (rem == 0) {
                    special = one;
                }
            }
            life = rand_int_us(60, 90);
            debris_piece_spawn_us(position, v.random, life, special, 0, 0);
        }
        }
    }
    {
        s32 count;
        f32 under;
        s32 i;
        if (distance < (f32)flashes * 2.0f) {
            count = (s32)distance / 2;
        } else {
            count = flashes;
        }
        under = 0.0f;
        if (distance < 7.0f) {
            under = 7.0f - distance;
        }
        for (i = 0; i < count; i++) {
        {
            SmallBlastColors colors1;
            SmallBlastColors colors2;
            f32 size;
            f32 big;
            s32 c1;
            s32 c2;
            size = rand_range_us(8.0f, 10.0f) * NTSC_FRAME_TIME;
            colors1 = small_blast_start_colors_us;
            colors2 = small_blast_end_colors_us;
            size = size - under * NTSC_FRAME_TIME;
            c1 = rand_below_us(6);
            size *= scale;
            c1 = colour_swap_channels(colors1.v[c1], channels);
            c2 = colour_swap_channels(colors2.v[rand_below_us(6)], channels);
            big = scale * 400000.0f;
            {
                s32 life = rand_int_us(15, 20) - quality * 3;
                s32 life2 = rand_int_us(30, 45) - quality * 5;
                particle_spawn_fireball((u8 *)position, &drift, c1, c2, big, life, life2, 0, 0, size);
            }
            {
                s32 life = rand_int_us(5, 10) - quality * 2;
                s32 life2 = rand_int_us(15, 20) - quality * 3;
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
            colors1 = small_blast_start_colors_us;
            colors2 = small_blast_end_colors_us;
            *(vu0_q *)v.random = 0;
            v.random[0] = rand_range_us(-1.0f, 1.0f);
            v.random[1] = rand_range_us(-1.0f, 1.0f);
            v.random[2] = rand_range_us(-1.0f, 1.0f);
            *(vu0_q *)v.vector = *(vu0_q *)v.random;
            speed = rand_range_us(0.0f, 3.0f);
            vec_set_length_us(v.vector, v.vector, scale * (speed * NTSC_FRAME_TIME));
            c1 = colour_swap_channels(colors1.v[rand_below_us(6)], channels);
            c2 = colour_swap_channels(colors2.v[rand_below_us(6)], channels);
            particle_spawn_animated_puff(position, v.vector, c1, c2, rand_int_us(30, 45) - quality * 5, 200000.0f);
            }
        }
    }
    if (owner && glow > 0.0f) {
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
        if (frame_load_ratio_l01_us < 0.95f && cutoff < distance) {
            explosion_dome_spawn_us(owner, (u8 *)position, &drift, glow, 16, r, g, b, 32);
            explosion_dome_spawn_us(owner, (u8 *)position, &drift, glow, 22, r2 & 255, g2 & 255, b2 + 80, 32);
        }
        explosion_dome_spawn_us(owner, (u8 *)position, &drift, glow, 30, r2 & 255, g2 & 255, b2, 48);
    }
    if (owner && white > 0.0f) {
        explosion_dome_spawn_us(owner, (u8 *)position, &drift, white, 27, 255, 255, 255, 32);
    }
    if (shake) {
    {
        vu0_v4 vector;
        *(vu0_q *)&vector = *(vu0_q *)position;
        vector.w = 2.0f;
        if (sphere_frustum_classify_us(&vector, 10.0f) != -1) {
            struct CameraTransform *camera = &camera_transform_us;
            if (distance < 20.0f) {
                camera->shake = 0.4f - distance * 0.0175f;
            } else {
                camera->shake = 0.050000012f;
            }
            {
                struct CameraTransform *state = &camera_transform_us;
                state->timer = 25;
                state->timer_2C = 0;
            }
        }
        }
    }
    if (owner && sound != -1) {
        s32 h = moby_play_sound_us(sound, 0, owner);
        if (h != -1) {
            struct BlastPiecesSpawnRecord *e;
            ((SoundSlotPositionEntry *)sound_slot_positions)[h].unk_00 = *(vu0_q *)position;
            e = sound_slot_positions - 0xE0 + (h << 7);
            e->unk_118 = 0;
            e->unk_DC = 0;
        }
    }
    if (blast != 0.0f && quality == 0) {
    {
        vu0_v4 vector;
        *(vu0_q *)&vector = *(vu0_q *)position;
        vector.w = blast;
        if (sphere_frustum_classify_us(&vector, 100.0f) != -1) {
            if (blast > 0.0f) {
                BlastPiecesSpawnSmallBlastLight *effect = &blast_light_template_us;
                effect->g = blast;
                effect->b = blast;
                effect->r = blast;
            } else {
                BlastPiecesSpawnSmallBlastLight *effect = &blast_light_template_us;
                effect->g = 15.0f;
                effect->b = 15.0f;
                effect->r = 15.0f;
            }
            if (channels) {
                light_moby_spawn((u8 *)&blast_swapped_light_template_us, (u8 *)position, 0, 0);
            } else {
                light_moby_spawn((u8 *)&blast_light_template_us, (u8 *)position, 0, 0);
            }
        }
        }
    }
}
/* localdecomp:end func_L01_00447D00 */
