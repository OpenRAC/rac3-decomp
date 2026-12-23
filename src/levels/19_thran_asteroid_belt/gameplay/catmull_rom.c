#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/qualified.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l19_001e2100.h"
#include "names/variants/levels/19_thran_asteroid_belt/gameplay/catmull_rom.h"
#include "vu0.h"

typedef struct LaserCurveSettings {
    u8 pad_000[0x300];
    s32 f300;
    f32 f304;
    f32 f308;
    f32 f30C;
    f32 f310;
    f32 f314;
    f32 f318;
    f32 f31C;
    f32 f320;
    f32 f324;
    f32 f328;
    f32 f32C;
    f32 f330;
    s32 f334;
    s32 f338;
} LaserCurveSettings;
typedef struct RotatingLaserMoby {
    u8 pad_000[0x68];
    LaserCurveSettings *f68;
} RotatingLaserMoby;

/* localdecomp:start func_L19_003CDD90 */
/* Catmull-Rom spline: the value at t (0 to 1) between p1 and p2, with p0 and p3 as the
   neighboring control points. */
f32 catmull_rom(f32 t, f32 p0, f32 p1, f32 p2, f32 p3) {
    f32 t2, t3;
    t2 = t * t;
    t3 = t2 * t;
    return 0.5f * (2.0f * p1 + (-p0 + p2) * t + (2.0f * p0 - p1 * 5.0f + p2 * 4.0f - p3) * t2 + (-p0 + p1 * 3.0f - p2 * 3.0f + p3) * t3);
}
/* localdecomp:end func_L19_003CDD90 */

/* localdecomp:start func_L19_003CDE10 */
extern f32 catmull_rom(f32, f32, f32, f32, f32);

/* Catmull-Rom interpolation of the x, y and z of four points at t, written to out. */
void catmull_rom_vec3(f32 *out, f32 *p0, f32 *p1, f32 *p2, f32 *p3, f32 t) {
    out[0] = catmull_rom(t, p0[0], p1[0], p2[0], p3[0]);
    out[1] = catmull_rom(t, p0[1], p1[1], p2[1], p3[1]);
    out[2] = catmull_rom(t, p0[2], p1[2], p2[2], p3[2]);
}
/* localdecomp:end func_L19_003CDE10 */

/* localdecomp:start func_L19_003CDEC0 */
typedef struct { f32 x, y, z, w; } V_3CDEC0 __attribute__((aligned(16)));

__asm__(".extern D_001D66D0, 16");
__asm__(".extern D_001D545C, 16");
__asm__(".extern D_L19_001DF71C, 16");
__asm__(".extern D_L19_001DF800_003CDEC0_b, 16");
__asm__(".extern D_L19_001DF800_003CDEC0, 4");
__asm__(".extern D_L19_001DF050, 4");
extern s32 D_001D66D4;
extern s32 D_001D66D0;
extern s32 level_current;
extern u8 progress_flags[];
extern u8 *moby_array;
extern u8 *cuboids_003CDEC0_b;
extern u8 *cuboids_003CDEC0;
extern f32 screen_fade_level;
extern s32 message_slot_owner[];
extern u8 *hero_pad;
extern u16 D_001A7464[];
extern u8 hero_position[];
extern u8 hero[];
extern u8 camera_position[];
typedef struct { u8 pad0[0x20]; f32 f20; u8 pad24[4]; s32 f28; s32 f2C; } SequenceCameraShake;
extern SequenceCameraShake game_cameras;

extern s32 level_chunk_is_current_at(void *);
extern void moby_set_triggered(void *, s32);
extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void fade_to_black(s32);
extern void level_chunk_load(s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void hero_change_state_thran(s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_end_current(s32, s32);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void catmull_rom_vec3(f32 *, f32 *, f32 *, f32 *, f32 *, f32);

/* Update of the controller of a scripted sequence. It shows a prompt in a trigger cuboid (or
   starts from a second cuboid), then runs a scripted camera over cuboid positions, the last part
   along a Catmull-Rom path, holds the hero at the end cuboid meanwhile and finally turns the
   camera back over to him. Skipped once its progress flag is set. */
void scripted_sequence_controller_update(u8 *moby) {
    u8 *pvars;
    u8 *target_moby;
    u8 *target_pvars;
    u8 *target;
    u8 *cuboids;
    V_3CDEC0 camera_pos;
    V_3CDEC0 look_at;
    V_3CDEC0 camera_angles;
    V_3CDEC0 from;
    V_3CDEC0 to;
    V_3CDEC0 *angles;
    u8 *ratchet;
    f32 f;

    if (level_chunk_is_current_at(moby + 0x10) == 0)
        return;
    if (D_001D66D4 == 1 || D_001D66D4 == 2)
        return;
    if (D_001D66D0 == 1)
        return;
    if (D_001D66D0 == 2)
        return;
    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        if (progress_flags[*(s32 *)(pvars + 8) + level_current * 16] & 0x80) {
            moby_set_triggered(moby_array + (*(s32 *)(pvars + 0x14) << 8), 1);
            moby_set_state(moby, 3, -1);
        } else {
            *(s32 *)(pvars + 0xC) = 0;
            moby_set_state(moby, 1, -1);
        }
    }
    if (moby[0x20] == 1) {
        if ((progress_flags[*(s32 *)(pvars + 8) + level_current * 16] & 0x80) == 0) {
            if (moby_group_count(*(s32 *)(pvars + 4), -1, 0) == 0) {
                if (point_in_cuboid(hero_position, *(s32 *)(pvars + 0x20), 0) != 0 && moby[0xBC] == 0) {
                    moby_set_state(moby, 5, -1);
                } else if (point_in_cuboid(hero_position, *(s32 *)pvars, 0) != 0) {
                    message_slot_show(0, 9, 0x1420, 1, 0, 0, 0);
                    if (message_slot_owner[0] == 9 && *(s32 *)(hero_pad + 0x1A4) == 0x10) {
                        fade_to_black(0x19);
                        screen_fade_level = 1.0f;
                        level_chunk_load(1, 0);
                        hero_teleport(cuboids_003CDEC0_b + (*(s32 *)(pvars + 0x10) << 7) + 0x30,
                                          cuboids_003CDEC0_b + (*(s32 *)(pvars + 0x10) << 7) + 0x70, 0, 1);
                    }
                }
            }
        } else {
            D_001A7464[0] = 0;
            moby_set_triggered(moby_array + (*(s32 *)(pvars + 0x14) << 8), 1);
            moby_set_state(moby, 3, -1);
        }
    }
    if (moby[0x20] == 5) {
        if (moby_state_entered(moby) != 0) {
            camera_scripted_set(0, camera_position, camera_position + 0x10, 0, 0, 0);
            hero_change_state_thran(0x74, 1);
        }
        look_at = *(V_3CDEC0 *)((*(s32 *)(pvars + 0x28) << 8) + (s32)moby_array + 0x10);
        camera_pos = *(V_3CDEC0 *)((*(s32 *)(pvars + 0x44) << 7) + (s32)cuboids_003CDEC0_b + 0x30);
        if (*(u16 *)(moby + 0x96) >= 0x33) {
            moby_set_state(moby, 4, -1);
            hero_change_state_thran(0, 1);
        }
        camera_angles.x = 0.0f;
        camera_angles.y = -fast_atan2(vec_distance_xy(&camera_pos, &look_at), look_at.z - camera_pos.z);
        camera_angles.z = fast_atan2(look_at.x - camera_pos.x, look_at.y - camera_pos.y);
        camera_scripted_set_position(0, &camera_pos);
        camera_scripted_set_angles(0, &camera_angles);
    }
    if (moby[0x20] == 4) {
        target_moby = moby_array + (*(s32 *)(pvars + 0x40) << 8);
        if (moby_state_entered(moby) != 0) {
            target = moby_array + (*(s32 *)(pvars + 0x40) << 8);
            target_pvars = *(u8 **)(target + 0x68);
            cuboids = cuboids_003CDEC0_b;
            *(f32 *)(target_pvars + 0x88) = *(f32 *)(target_pvars + 0x88) + 3.1415927f;
            *(s32 *)(target_pvars + 0xA0) = -1;
            *(f32 *)(target_pvars + 0x94) = 50.0f;
            *(f32 *)((*(s32 *)(target_pvars + 0x90) << 7) + (s32)cuboids + 0x78) = *(f32 *)((*(s32 *)(target_pvars + 0x90) << 7) + (s32)cuboids + 0x78) + 3.1415927f;
            *(f32 *)(target_pvars + 0x98) = 1.0f;
            moby_set_state(target, 4, -1);
            *(u16 *)(target + 0x34) = *(u16 *)(target + 0x34) & 0xFFFD;
        }
        camera_pos = *(V_3CDEC0 *)((*(s32 *)(pvars + 0x24) << 7) + (s32)cuboids_003CDEC0_b + 0x30);
        look_at = *(V_3CDEC0 *)(target_moby + 0x10);
        look_at.z = look_at.z + 8.0f;
        if (moby[0xBC] == 0) {
            if (*(u16 *)(moby + 0x96) >= 0x33) {
                game_cameras.f20 = 0.4f;
                game_cameras.f28 = 0x4B;
                game_cameras.f2C = 0;
                moby_play_sound(1, 0, moby_array + (*(s32 *)(pvars + 0x40) << 8));
                moby[0xBC] = 1;
            }
        }
        camera_angles.x = 0.0f;
        camera_angles.y = -fast_atan2(vec_distance_xy(&camera_pos, &look_at), look_at.z - camera_pos.z);
        camera_angles.z = fast_atan2(look_at.x - camera_pos.x, look_at.y - camera_pos.y);
        camera_scripted_set_position(0, &camera_pos);
        camera_scripted_set_angles(0, &camera_angles);
        if (*(u16 *)(moby + 0x96) >= 0x7E)
            moby_set_state(moby, 6, -1);
    }
    if (moby[0x20] == 6) {
        f = (f32)*(u16 *)(moby + 0x96);
        if (f < 75.0f) {
            f = f / 75.0f;
            from = *(V_3CDEC0 *)((*(s32 *)(pvars + 0x24) << 7) + (s32)cuboids_003CDEC0 + 0x30);
            to = *(V_3CDEC0 *)((*(s32 *)(pvars + 0x44) << 7) + (s32)cuboids_003CDEC0 + 0x30);
            math_lerp_vec4(&camera_pos, &from, &to, f);
            look_at = *(V_3CDEC0 *)((*(s32 *)(pvars + 0x40) << 8) + (s32)moby_array + 0x10);
            from.x = 0.0f;
            look_at.z = look_at.z + 8.0f;
            from.y = -fast_atan2(vec_distance_xy(&camera_pos, &look_at), look_at.z - camera_pos.z);
            from.z = fast_atan2(look_at.x - camera_pos.x, look_at.y - camera_pos.y);
            look_at = *(V_3CDEC0 *)((*(s32 *)(pvars + 0x54) << 7) + (s32)cuboids_003CDEC0_b + 0x30);
            camera_angles.x = 0.0f;
            camera_angles.y = -fast_atan2(vec_distance_xy(&camera_pos, &look_at), look_at.z - camera_pos.z);
            camera_angles.z = fast_atan2(look_at.x - camera_pos.x, look_at.y - camera_pos.y) + 6.2831855f;
            math_lerp_vec4(&camera_angles, &from, &camera_angles, f);
            angles = &camera_angles;
        } else {
            f = f - 75.0f;
            f = f * 0.015f;
            if (f < 1.0f) {
                catmull_rom_vec3((f32 *)&camera_pos, (f32 *)(cuboids_003CDEC0_b + (*(s32 *)(pvars + 0x44) << 7) + 0x30),
                                  (f32 *)(cuboids_003CDEC0_b + (*(s32 *)(pvars + 0x44) << 7) + 0x30),
                                  (f32 *)(cuboids_003CDEC0_b + (*(s32 *)(pvars + 0x48) << 7) + 0x30),
                                  (f32 *)(cuboids_003CDEC0_b + (*(s32 *)(pvars + 0x4C) << 7) + 0x30), f);
            } else if (f < 2.0f) {
                catmull_rom_vec3((f32 *)&camera_pos, (f32 *)(cuboids_003CDEC0 + (*(s32 *)(pvars + 0x44) << 7) + 0x30),
                                  (f32 *)(cuboids_003CDEC0 + (*(s32 *)(pvars + 0x48) << 7) + 0x30),
                                  (f32 *)(cuboids_003CDEC0 + (*(s32 *)(pvars + 0x4C) << 7) + 0x30),
                                  (f32 *)(cuboids_003CDEC0 + (*(s32 *)(pvars + 0x50) << 7) + 0x30), f - 1.0f);
            } else if (f < 3.0f) {
                catmull_rom_vec3((f32 *)&camera_pos, (f32 *)(cuboids_003CDEC0_b + (*(s32 *)(pvars + 0x48) << 7) + 0x30),
                                  (f32 *)(cuboids_003CDEC0_b + (*(s32 *)(pvars + 0x4C) << 7) + 0x30),
                                  (f32 *)(cuboids_003CDEC0_b + (*(s32 *)(pvars + 0x50) << 7) + 0x30),
                                  (f32 *)(cuboids_003CDEC0_b + (*(s32 *)(pvars + 0x50) << 7) + 0x30), f - 2.0f);
            } else {
                camera_pos = *(V_3CDEC0 *)((*(s32 *)(pvars + 0x50) << 7) + (s32)cuboids_003CDEC0_b + 0x30);
            }
            f = f * 0.33333334f;
            if (f < 1.0f) {
                vec_sub_ba(&look_at, (void *)((*(s32 *)(pvars + 0x58) << 7) + (s32)cuboids_003CDEC0_b + 0x30),
                           (void *)((*(s32 *)(pvars + 0x54) << 7) + (s32)cuboids_003CDEC0_b + 0x30));
                vec_scale(&look_at, &look_at, f);
                vec_add_ab(&look_at, &look_at, (void *)((*(s32 *)(pvars + 0x54) << 7) + (s32)cuboids_003CDEC0_b + 0x30));
            } else {
                look_at = *(V_3CDEC0 *)((*(s32 *)(pvars + 0x58) << 7) + (s32)cuboids_003CDEC0_b + 0x30);
            }
            camera_angles.x = 0.0f;
            camera_angles.y = -fast_atan2(vec_distance_xy(&camera_pos, &look_at), look_at.z - camera_pos.z);
            camera_angles.z = fast_atan2(look_at.x - camera_pos.x, look_at.y - camera_pos.y);
            angles = &camera_angles;
        }
        camera_scripted_set_position(0, &camera_pos);
        camera_scripted_set_angles(0, angles);
        if (*(u16 *)(moby + 0x96) >= 0x12D) {
            hero_teleport(cuboids_003CDEC0_b + (*(s32 *)(pvars + 0x5C) << 7) + 0x30,
                              cuboids_003CDEC0_b + (*(s32 *)(pvars + 0x5C) << 7) + 0x70, 0, 0);
            ratchet = hero;
            *(f32 *)(ratchet + 0x98) = fast_atan2(look_at.x - *(f32 *)(ratchet + 0x80), look_at.y - *(f32 *)(ratchet + 0x84));
            camera_end_current(0, 2);
            moby_set_state(moby, 1, -1);
        }
    }
    switch (moby[0x20]) {
    case 5:
        if (*(u16 *)(moby + 0x96) < 10)
            break;
    case 4:
    case 6:
        camera_angles = *(V_3CDEC0 *)((*(s32 *)(pvars + 0x5C) << 7) + (s32)cuboids_003CDEC0_b + 0x30);
        camera_angles.z = camera_angles.z + 300.0f;
        hero_teleport(&camera_angles, cuboids_003CDEC0_b + (*(s32 *)(pvars + 0x5C) << 7) + 0x70, 0x74, 0);
        break;
    }
    if (moby[0x20] == 3)
        *(u16 *)(moby + 0x34) = *(u16 *)(moby + 0x34) | 2;
    if (*(u16 *)(moby + 0x96) < 0xFFFF)
        *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
}
/* localdecomp:end func_L19_003CDEC0 */

/* localdecomp:start func_L19_003CE990 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CE990;
extern u8 *moby_array;
extern s32 frame_counter;
extern s32 level_chunk_is_current_at(void *);
extern void turret_l19_init(u8 *);
extern void turret_aim(u8 *);
extern void turret_update_mount(u8 *);
extern s32 moby_state_entered(u8 *);
extern void moby_anim_cut(void *, s32, s32);
extern s32 timer_tick(void *);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(u8 *);
extern u8 *damage_queue_get(u8 *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void moby_colour_pulse_update(void *, void *);
extern void enemy_roster_add(void *, s32);

/* Update of what is probably a turret that carries the moby named in pvars+0x114. It tracks with
   that mount while it has health (pvars+0x30); at zero it folds up, smokes, waits pvars+0x10C
   frames and comes back with full health. A hit from class 0x185E destroys it. */
void turret_l19_update(u8 *moby) {
    u8 *pvars;
    u8 *hit;
    u8 *pulse;
    u8 *mount_pvars;
    V4_3CE990 velocity;
    V4_3CE990 velocity_end;
    V4_3CE990 smoke_pos;
    f32 angle;
    f32 radius;
    s32 timer;
    s32 fade_in, blend_frames, fade_out;
    s32 start_colour, end_colour;
    V4_3CE990 *velocity_ptr;

    if (level_chunk_is_current_at(moby + 0x10) == 0)
        return;
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        turret_l19_init(moby);
        moby_set_state(moby, 4, -1);
        break;
    case 2:
        if (moby_state_entered(moby))
            moby_anim_cut(moby, 0, 0);
        timer_tick(pvars + 0x10C);
        if (*(s32 *)(pvars + 0x10C) == 0) {
            *(f32 *)(pvars + 0x30) = (f32)*(s16 *)(pvars + 0x34);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby) && moby[0x43] != 1)
            moby_anim_blend(moby, 1, 0, 5);
        turret_aim(moby);
        if (moby[0x60] & 2) {
            moby_anim_cut(moby, 2, 0);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby))
            moby_anim_cut(moby, 2, 0);
        turret_aim(moby);
        break;
    case 1:
        mount_pvars = *(u8 **)((*(s32 *)(pvars + 0x114) << 8) + (s32)moby_array + 0x68);
        if (moby[0x42] == moby[0x43]) {
            if (moby[0x42] != 4 && *(s32 *)(mount_pvars + 0x18) == 0)
                moby_anim_blend(moby, 4, 0, 5);
            if (moby[0x42] == moby[0x43] && moby[0x42] == 4 && (moby[0x60] & 2)) {
                moby_anim_cut(moby, 0, 0);
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 5:
        explosion_spawn(moby + 0x10, 0, 0, 0x14, 0, 8, 0x28, 4, 1.0f, 2.0f, 0.0f, 0.0f,
            1, 1, 1, 1, 1, 0, 0, 0, 0xFF4020FF, 0xFF6020C0, 0, 0, 0xFF802040, 0, 0xFFF02060, 0xFF4020FF, 0xFF802040, 0);
        moby_remove(moby);
        return;
    }
    hit = damage_queue_get(moby, -1, 0);
    pulse = pvars + 0x70;
    if (hit != 0) {
        if (*(u8 **)(hit + 0x20) != moby_array + (*(s32 *)(pvars + 0x114) << 8)) {
            if ((u32)(moby[0x20] - 3) < 2 && frame_counter >= *(s32 *)(pvars + 0x118)) {
                pvars[0x77] = 0xFF;
                moby_hit_flash_start_front(moby, pulse);
                *(f32 *)(pvars + 0x30) = *(f32 *)(pvars + 0x30) - *(f32 *)(hit + 0x2C);
                if (*(f32 *)(pvars + 0x30) <= 0.0f) {
                    *(s32 *)(pvars + 0x10C) = (*(s32 *)(pvars + 0x108) * 5 + 2) / 6;
                    moby_set_state(moby, 1, -1);
                }
                if (*(u16 *)(hit + 0x2A) == 0x185E)
                    moby_set_state(moby, 5, -1);
            }
        }
        moby[0xA8] = 0xFF;
    }
    if (*(f32 *)(pvars + 0x30) <= 0.0f) {
        velocity_ptr = &velocity;
        qzero(&velocity);
        velocity.z = rand_range(0.020000001f, 0.030000001f);
        qzero(&velocity_end);
        velocity_end.w = 0.25f;
        velocity.w = 0.15f;
        angle = rand_angle();
        radius = rand_range(-0.25f, 0.25f);
        smoke_pos.x = fast_cos(angle) * radius;
        smoke_pos.y = fast_sin(angle) * radius;
        smoke_pos.z = 0.0f;
        vec_add_ba(&smoke_pos, &smoke_pos, moby + 0x10);
        timer = *(s32 *)(pvars + 0x10C);
        end_colour = ((timer >> 1) << 24) | 0x404040;
        start_colour = timer << 24;
        fade_in = (rand_int(5, 10) * 5 + 2) / 6;
        blend_frames = (rand_int(0x3C, 0x78) * 5 + 2) / 6;
        fade_out = (rand_int(0x1E, 0x3C) * 5 + 2) / 6;
        particle_spawn_three_phase(&smoke_pos, velocity_ptr, &velocity_end, start_colour, end_colour, fade_in, blend_frames, fade_out, -1);
    }
    turret_update_mount(moby);
    moby_colour_pulse_update(moby, pulse);
    if (0.0f < *(f32 *)(pvars + 0x30))
        enemy_roster_add(moby, 3);
}
/* localdecomp:end func_L19_003CE990 */

/* localdecomp:start func_L19_003CEEF8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CEEF8;
extern V4_3CEEF8 coll_hit_point_thran;
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void moby_point_position(void *, s32, void *);
extern void joint_layer_hook(void *, s32, void *);

/* First-frame setup of the turret: fills its health and pulse settings, snaps it to the ground
   along its up axis, finds where its aim point sits on that axis and hooks the two joint layers
   used for aiming. */
void turret_l19_init(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_3CEEF8 ray_start;
    V4_3CEEF8 ray_end;

    pvars[0x58] = 0xA;
    pvars[0x5A] = 2;
    *(f32 *)(pvars + 0x40) = 0.3f;
    pvars[0x3E] = 3;
    pvars[0x39] = 0;
    pvars[0x3F] = 0;
    pvars[0x64] = 0;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 1;
        *(f32 *)(pvars + 0x30) = 1.0f;
    }
    vec_add_ab(&ray_start, moby + 0x10, moby + 0xE0);
    vec_scale(&ray_end, moby + 0xE0, -10.0f);
    vec_add_ab(&ray_end, &ray_end, moby + 0x10);
    if (coll_line(&ray_start, &ray_end, 0, moby, 0) != 0)
        *(V4_3CEEF8 *)(moby + 0x10) = coll_hit_point_thran;
    *(s32 *)(pvars + 0x118) = 0;
    *(s32 *)(pvars + 0x110) = (*(s32 *)(pvars + 0x110) * 5 + 2) / 6;
    moby_anim_cut(moby, 2, 0);
    moby_point_position(moby, 1, pvars + 0x130);
    vec_sub_ba(pvars + 0x130, pvars + 0x130, moby + 0x10);
    vec_scale(pvars + 0x130, moby + 0xE0, vec3_dot(pvars + 0x130, moby + 0xE0));
    vec_add_ba(pvars + 0x130, pvars + 0x130, moby + 0x10);
    joint_layer_hook(moby, 2, pvars + 0x80);
    joint_layer_hook(moby, 0, pvars + 0xC0);
}
/* localdecomp:end func_L19_003CEEF8 */

/* localdecomp:start func_L19_003CF090 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CF090;
typedef struct { u8 pad[0x30]; V4_3CF090 v; u8 pad2[0x40]; } TurretSweepCuboid;
extern s32 frame_counter;
extern TurretSweepCuboid *cuboids_thran_asteroid_belt;
__asm__(".extern D_L19_001DEB30, 4");
extern f32 turret_yaw_offset;
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern f32 fast_sin(f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern void vec_to_moby_space(void *, void *, void *, s32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 vec_length_xy(void *);
extern void quat_from_axis_rotation(void *, s32, f32);

/* Aims the turret. The target point either circles (pvars+0x11C set) or sweeps between two
   cuboids, with a period of pvars+0x110 frames; the yaw and pitch joint layers are then turned
   toward it. */
void turret_aim(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_3CF090 v;
    V4_3CF090 w;
    f32 angle;
    f32 pitch;

    if (*(s32 *)(pvars + 0x11C) != 0) {
        u8 *target = pvars + 0x120;
        angle = (f32)(frame_counter % *(s32 *)(pvars + 0x110));
        angle = angle * 6.2831855f;
        angle = angle / (f32)*(s32 *)(pvars + 0x110);
        angle = angle - 3.1415927f;
        vec_scale(target, moby + 0xC0, 128.0f);
        vec_rotate_axis(target, target, moby + 0xE0, angle);
        vec_add_ab(pvars + 0x120, pvars + 0x120, pvars + 0x130);
    } else {
        angle = (f32)(frame_counter % *(s32 *)(pvars + 0x110)) * 6.2831855f / (f32)*(s32 *)(pvars + 0x110) - 3.1415927f;
        angle = fast_sin(angle);
        v = cuboids_thran_asteroid_belt[*(s32 *)(pvars + 0x100)].v;
        w = cuboids_thran_asteroid_belt[*(s32 *)(pvars + 0x104)].v;
        math_lerp_vec4(pvars + 0x120, &v, &w, angle * 0.5f + 0.5f);
    }
    vec_sub_ba(&v, pvars + 0x120, moby + 0x10);
    vec_to_moby_space(moby, &v, &v, 0);
    angle = angle_add(fast_atan2(v.x, v.y), turret_yaw_offset);
    pitch = fast_atan2(vec_length_xy(&v), v.z);
    quat_from_axis_rotation(pvars + 0x90, 1, -pitch);
    quat_from_axis_rotation(pvars + 0xD0, 2, angle);
}
/* localdecomp:end func_L19_003CF090 */

/* localdecomp:start func_L19_003CF280 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CF280;
extern s32 turret_mount_offset_axis;
__asm__(".extern D_L19_001DEB38, 4");
extern f32 turret_mount_offset_distance;
__asm__(".extern D_L19_001DEB34, 4");
extern void moby_joint_matrix(void *, s32, void *);
extern f32 vec_distance_xy(void *, void *);
extern void moby_set_triggered(void *, s32);

/* Places the moby named in pvars+0x114 at an offset from joint 1 of the turret, turned to face
   the aim point, and marks the turret triggered while it is in state 4. */
void turret_update_mount(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *mount = moby_array + (*(s32 *)(pvars + 0x114) << 8);
    V4_3CF280 joint_matrix[4];
    V4_3CF280 offset;
    u8 *mount_pvars;
    s32 n;

    moby_joint_matrix(moby, 1, joint_matrix);
    vec_scale(&offset, &joint_matrix[turret_mount_offset_axis], turret_mount_offset_distance);
    vec_add_ab(mount + 0x10, &offset, &joint_matrix[3]);
    *(f32 *)(mount + 0xF8) = fast_atan2(*(f32 *)(pvars + 0x120) - *(f32 *)(mount + 0x10), *(f32 *)(pvars + 0x124) - *(f32 *)(mount + 0x14));
    *(f32 *)(mount + 0xF4) = -fast_atan2(vec_distance_xy(mount + 0x10, pvars + 0x120), *(f32 *)(pvars + 0x128) - *(f32 *)(mount + 0x18));
    *(s32 *)(mount + 0xF0) = 0;
    *(s32 *)(mount + 0x98) = 0;
    mount_pvars = *(u8 **)(mount + 0x68);
    n = *(s32 *)(mount_pvars + 0x2C);
    if (n >= 2)
        n = 1;
    *(s32 *)(mount_pvars + 0x2C) = n;
    moby_set_triggered(moby, moby[0x20] == 4);
}
/* localdecomp:end func_L19_003CF280 */

/* localdecomp:start func_L19_003CF388 */
/* Sets the jagged-curve settings (from pvars+0x300) used to draw the laser beams. */
void rotating_laser_init_curve(RotatingLaserMoby *moby) {
    LaserCurveSettings *curve = moby->f68;

    curve->f300 = 4;
    curve->f304 = 0.33f;
    curve->f308 = 1200.0f;
    curve->f30C = 1500.0f;
    curve->f314 = 5.5f;
    curve->f318 = 0.1f;
    curve->f31C = 0.02f;
    curve->f320 = 0.05f;
    curve->f310 = 3.0f;
    curve->f324 = 3.0f;
    curve->f328 = 5.0f;
    curve->f32C = 0.2f;
    curve->f330 = 1.0f;
    curve->f334 = 0;
    curve->f338 = 0;
}
/* localdecomp:end func_L19_003CF388 */

/* localdecomp:start func_L19_003CF440 */
typedef struct {
    V4_3CF090 pos;
    V4_3CF090 x10;
    s32 x20;
    s32 x24;
    s32 x28;
    s32 x2C;
    u8 pad30[0x80];
} RotatingLaserBeam;
typedef struct {
    f32 x0;
    s32 x4;
    s32 x8;
    u8 padC[4];
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    u8 pad28[0x18];
    RotatingLaserBeam e[4];
    s32 x300;
} RotatingLaserVars;
typedef struct { u8 pad[8]; s32 x8; } HeroHealthView;
typedef struct { u8 pad[0x18]; u8 *x18; } CollisionHitMobyView;
__asm__(".extern D_L19_001DEB3C, 4");
extern f32 rotating_laser_detail_falloff;
extern HeroHealthView player_bolts;
extern CollisionHitMobyView coll_hit_result;
extern u8 sound_slots_base[];
extern u8 hero_position[];
extern u8 zero_vector[8];
extern s32 rand_below(s32);
extern void rotating_laser_init_curve(RotatingLaserMoby *);
extern void rotating_laser_cast_beams(u8 *);
extern void fx_curve_wobble_init(void *, void *);
extern void moby_set_state(u8 *, s32, s32);
extern f32 vec_distance(void *, void *);
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern void curve_handles_wobble(void *, void *);
extern void draw_callback_add(void *, void *);
extern void rotating_laser_draw(u8 *obj);
extern s32 damage_scale_for_armor(s32 a);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern void mat3_from_euler_vu0(void *, void *);

/* Update of a rotating laser emitter with up to four beams (pvars+8). It spins at the speed in
   pvars+0, recomputes where each beam ends, damages what the beams cross and lowers their curve
   detail with distance from the hero. */
void rotating_laser_update(u8 *moby) {
    RotatingLaserVars *pvars = *(RotatingLaserVars **)(moby + 0x68);
    RotatingLaserBeam *beam;
    u8 *angles;
    u8 *sound_slot;
    s32 i;
    s32 k;
    s32 beam_index;
    f32 size;
    f32 yaw;

    switch (moby[0x20]) {
    case 0:
        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) |= 1;
        if (pvars->x8 > 4)
            pvars->x8 = 4;
        else if (pvars->x8 <= 0)
            pvars->x8 = 1;
        rotating_laser_init_curve((RotatingLaserMoby *)moby);
        pvars->x4 = (pvars->x1C << 24) | (pvars->x18 << 16) | (pvars->x14 << 8) | pvars->x10;
        if (pvars->x4 <= 0) {
            k = 0xFF;
            k = (k << (rand_below(3) * 8)) | 0xDD000000;
            pvars->x4 = k;
        }
        rotating_laser_cast_beams(moby);
        for (i = 0; i < pvars->x8; i++) {
            beam = &pvars->e[i];
            beam->pos = *(V4_3CF090 *)(moby + 0x10);
            beam->x20 = -1;
            beam->x24 = -1;
            beam->x28 = pvars->x4;
            beam->x2C = pvars->x4;
            fx_curve_wobble_init(beam, &pvars->x300);
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (pvars->x20 == -1 || (sound_slot = sound_slots_base + (pvars->x20 << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0)
            pvars->x20 = moby_play_sound(0, 4, moby);
        k = 12;
        k -= (s32)(vec_distance(moby + 0x10, hero_position) * rotating_laser_detail_falloff);
        if (k > 12)
            k = 12;
        else if (k < 4)
            k = 4;
        pvars->x300 = k;
        rotating_laser_cast_beams(moby);
        size = rand_range(1.0f, 2.0f);
        particle_spawn_sparkle(moby + 0x10, 2, size, size, pvars->x4, 0, 0, zero_vector, 0.0f, 0);
        for (beam_index = 0; beam_index < pvars->x8; beam_index++) {
            curve_handles_wobble(&pvars->e[beam_index], &pvars->x300);
            draw_callback_add(rotating_laser_draw, moby);
            if (coll_line_damage(moby, moby + 0x10, &pvars->e[beam_index].x10, 0x410001, 0, 1, 0,
                                  (f32)damage_scale_for_armor(player_bolts.x8 / 5 + 1), 1.0f) != 0
                && coll_hit_result.x18 != 0 && pvars->x24 <= 0) {
                moby_play_sound(1, 0, moby);
                pvars->x24 = 0x11;
            }
        }
        angles = moby + 0xF0;
        yaw = *(f32 *)(moby + 0xF4);
        *(f32 *)(moby + 0xF4) = angle_add(yaw, pvars->x0 * 0.0200000014f);
        mat3_from_euler_vu0(moby + 0xC0, angles);
        break;
    }
}
/* localdecomp:end func_L19_003CF440 */

/* localdecomp:start func_L19_003CF7B8 */
typedef int u128_t __attribute__((mode(TI)));
extern s32 sphere_frustum_classify(void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern u8 zero_vector[8];
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);

/* If the point is in view, spawns a sparkle there with a random size between min_size and
   max_size, and a second, smaller-starting one spinning the other way when second_life and
   second_colour are non-zero. */
void laser_end_sparks_spawn(void *pos, s32 life, s32 colour, s32 second_life, s32 second_colour, f32 min_size, f32 max_size) {
    u128_t points[2];
    f32 size;
    f32 z;
    s32 spin;
    s32 r;
    points[0] = *(u128_t *)pos;
    points[1] = *(u128_t *)pos;
    ((f32 *)&points[1])[3] = 0.1f;
    if (sphere_frustum_classify(&points[1], 32.0f) > 0) {
        size = rand_range(min_size, max_size);
        spin = rand_below(2);
        z = 0.0f;
        if (spin == 0)
            spin--;
        particle_spawn_sparkle((u8 *)&points[0], (life * 5 + 2) / 6, size * 0.3f, size, colour, 0, spin, zero_vector, z, 0);
        if (second_life != 0 && second_colour != 0) {
            particle_spawn_sparkle((u8 *)&points[0], (second_life * 5 + 2) / 6, size * 0.04f, size * 0.4f, second_colour, 1, -spin, zero_vector, z, 0);
        }
    }
}
/* localdecomp:end func_L19_003CF7B8 */

/* localdecomp:start func_L19_003CF930 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CF930;
typedef struct { u8 pad[0x10]; V4_3CF930 pos; u8 pad2[0x90]; } RotatingLaserDrawBeam;
typedef struct { u8 pad[4]; s32 x4; s32 x8; u8 pad2[0x34]; RotatingLaserDrawBeam e[4]; u8 pad3[0x300 - 0x40 - 4 * 0xB0]; u8 x300[4]; } RotatingLaserDrawVars;
extern u8 hero_position[];
extern f32 vec_distance(void *, void *);
extern s32 sphere_frustum_classify(void *, f32);
extern void jagged_curve_draw(void *, void *);
extern s32 rand_below(s32);
extern void laser_end_sparks_spawn(void *, s32, s32, s32, s32, f32, f32);

/* Draw callback of the rotating laser: draws each beam when its end or the emitter is in view
   and throws sparks at its far end, less often the farther the hero is. */
void rotating_laser_draw(u8 *moby) {
    RotatingLaserDrawVars *pvars = *(RotatingLaserDrawVars **)(moby + 0x68);
    V4_3CF930 center;
    V4_3CF930 end;
    V4_3CF930 spark_pos;
    f32 hero_distance;
    s32 i;
    s32 life;
    s32 spark_rarity;
    V4_3CF930 *end_ptr;

    center = *(V4_3CF930 *)(moby + 0x10);
    center.w = 0.05f;
    hero_distance = vec_distance(moby + 0x10, hero_position);
    for (i = 0; i < pvars->x8; i++) {
        end_ptr = (V4_3CF930 *)((u8 *)pvars + 0x50 + i * 0xB0);
        end = *end_ptr;
        end.w = 1.0f;
        if (sphere_frustum_classify(&end, 64.0f) >= 0 || sphere_frustum_classify(&center, 64.0f) >= 0)
            jagged_curve_draw((u8 *)end_ptr - 0x10, pvars->x300);
        life = 0xF;
        spark_rarity = 1;
        /* Every distance of 10 or more takes this branch, so the three below it never run. */
        if (hero_distance >= 10.0f) {
            life = 0xA;
            spark_rarity = 2;
        } else if (hero_distance >= 20.0f) {
            life = 5;
            spark_rarity = 3;
        } else if (hero_distance >= 30.0f) {
            life = 1;
            spark_rarity = 4;
        } else if (hero_distance > 35.0f) {
            spark_rarity = 0;
        }
        if (spark_rarity == 1 || (spark_rarity > 0 && rand_below(spark_rarity) == 0)) {
            spark_pos = pvars->e[i].pos;
            laser_end_sparks_spawn(&spark_pos, (life * 5 + 2) / 6, pvars->x4, (life * 5 + 2) / 6, -1, 0.5f, 1.0f);
        }
    }
}
/* localdecomp:end func_L19_003CF930 */

/* localdecomp:start func_L19_003CFB20 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CFB20;
typedef struct { u8 pad[0x10]; V4_3CFB20 pos; u8 pad2[0x90]; } RotatingLaserCastBeam;
typedef struct { u8 pad[8]; s32 x8; f32 xC; u8 pad2[0x30]; RotatingLaserCastBeam e[4]; } RotatingLaserCastVars;
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);

/* Computes the end of each laser beam: 10 units from the moby, each beam turned pvars+0xC
   degrees further than the last, cut short where it hits the world. The moby's angles are
   restored afterwards. */
void rotating_laser_cast_beams(u8 *moby) {
    V4_3CFB20 old_angles;
    V4_3CFB20 end;
    RotatingLaserCastVars *pvars;
    s32 i;

    old_angles = *(V4_3CFB20 *)(moby + 0xF0);
    pvars = *(RotatingLaserCastVars **)(moby + 0x68);
    for (i = 0; i < pvars->x8; i++) {
        *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), pvars->xC * 0.017453292f);
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
        end = *(V4_3CFB20 *)(moby + 0xC0);
        vec_set_length(&end, &end, 10.0f);
        vec_add_ab(&end, &end, moby + 0x10);
        if (coll_line(moby + 0x10, &end, 2, moby, 0) != 0)
            end = *(V4_3CFB20 *)&coll_hit_point_thran;
        pvars->e[i].pos = end;
    }
    *(V4_3CFB20 *)(moby + 0xF0) = old_angles;
    mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
}
/* localdecomp:end func_L19_003CFB20 */
