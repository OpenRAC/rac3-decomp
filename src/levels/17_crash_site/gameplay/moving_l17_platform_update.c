#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_17.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L17_003B3790 */
extern void vec_scale(void *, void *, f32);
extern void vec3_scale_in_place(void *, void *, f32);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern s32 moby_play_sound(s32, s32, void *);

/* Breaks the moby: throws its first four pieces upwards, plays sound 0 of its class, and leaves
   it hidden and without collision in state 3. */
void crash_site_break_apart(u8 *moby) {
    vu0_v4 velocity, lift, d, sum;

    vec_scale(&velocity, moby + 0xD0, -0.1f);
    vec_scale(&lift, moby + 0xE0, 0.03f);
    vec_add_ab(&sum, &velocity, &lift);
    d = sum;
    velocity = sum;
    func_L01_00451FE0(moby, 0xF, &velocity, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                      3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
    vec3_scale_in_place(&d, &velocity, 0.1f);
    moby_play_sound(0, 0, moby);
    moby[0x20] = 3;
    *(u16 *)(moby + 0x34) |= 1;
    *(s32 *)(moby + 0x98) = 0;
}
/* localdecomp:end func_L17_003B3790 */

/* localdecomp:start func_L17_003B38B0 */
typedef struct { u8 p0[0x68]; u8 *pvars; } S_38B0_O;
extern u8 hero_position[];
extern f32 hero_position_z[];
extern u8 *cuboids_crash_site;
__asm__(".extern D_L17_001DF180, 16");
extern f32 vec_distance(void *, void *);
/* Tells which end of a moving platform's travel the hero is closer to: returns 1 for the start
   and 0 for the far end. The far end is the last path cuboid, or, with no last cuboid, the
   height pvar +0xA4 above the moby; returns 2 when that height is 0. */
s32 moving_l17_platform_nearer_end(S_38B0_O *moby) {
    u8 *pvars = moby->pvars;
    s32 result;
    if (*(s32 *)(pvars + 0xC0) != -1) {
        f32 start_distance = vec_distance(hero_position, pvars + 0x70);
        f32 end_distance = vec_distance(hero_position, cuboids_crash_site + (*(s32 *)(pvars + 0xC0) << 7) + 0x30);
        result = 0;
        if (!(end_distance < start_distance)) result = 1;
        return result;
    } else {
        f32 rise = *(f32 *)(pvars + 0xA4);
        f32 height, here_distance, raised_distance;
        if (rise == 0.0f) return 2;
        height = *(f32 *)((u8 *)moby + 0x18);
        here_distance = fabs_asm(hero_position_z[0] - height);
        raised_distance = fabs_asm(hero_position_z[0] - (height + rise));
        result = 0;
        if (!(raised_distance < here_distance)) result = 1;
        return result;
    }
}
/* localdecomp:end func_L17_003B38B0 */

/* localdecomp:start func_L17_003B3980 */
typedef struct { u8 p0[0x70]; f32 home[4]; u8 p80[0x28]; s32 cuboids[7]; f32 fractions[7]; } S_3980_P;
typedef struct { u8 p0[0x68]; S_3980_P *pvars; } S_3980_O;
extern u8 *cuboids_crash_site;
__asm__(".extern D_L17_001DF180, 16");
extern f32 vec_distance(void *, void *);
/* Measures a platform's path, from its home position through the seven cuboids in its pvars, and
   stores for each point the fraction of the total length travelled on reaching it. */
void moving_l17_platform_measure_path(S_3980_O *moby) {
    S_3980_P *pvars = moby->pvars;
    f32 *fractions;
    f32 length, scale;
    s32 i;

    fractions = pvars->fractions;
    length = vec_distance(pvars->home, cuboids_crash_site + (pvars->cuboids[0] << 7) + 0x30);
    fractions[0] = length;
    for (i = 1; i < 7; i++) {
        length += vec_distance(cuboids_crash_site + (pvars->cuboids[i - 1] << 7) + 0x30, cuboids_crash_site + (pvars->cuboids[i] << 7) + 0x30);
        pvars->fractions[i] = length;
    }
    scale = 1.0f / length;
    for (i = 0; i < 6; i++) {
        fractions[i] *= scale;
    }
    fractions[6] = 1.0f;
}
/* localdecomp:end func_L17_003B3980 */

/* localdecomp:start func_L17_003B3A78 */
typedef struct { u8 p0[0x70]; vu0_v4 home; vu0_v4 home_angles; u8 p90[4]; f32 progress; u8 p98[0x10]; s32 cuboids[7]; f32 fractions[7]; } S_3A78_P;
typedef struct { u8 p0[0x30]; vu0_v4 position; u8 p40[0x30]; vu0_v4 angles; } PathCuboidL17;
extern u8 *cuboids_crash_site;
__asm__(".extern D_L17_001DF180, 16");
extern f32 fast_cos(f32);
extern void pose_lerp_to_cuboid(void *, void *, void *, void *, s32, f32);
/* Places a platform along its path from its progress (clamped to 0..1), eased with a cosine:
   finds the segment holding that fraction of the length and blends position and angles between
   its two ends. */
void moving_l17_platform_place_on_path(u8 *moby) {
    S_3A78_P *pvars = *(S_3A78_P **)(moby + 0x68);
    vu0_v4 from[2];
    f32 cosine, eased, start_fraction;
    s32 i;

    if (1.0f < pvars->progress) {
        pvars->progress = 1.0f;
    } else if (pvars->progress < 0.0f) {
        pvars->progress = 0.0f;
    }
    cosine = fast_cos(pvars->progress * 3.1415927f);
    eased = (1.0f - cosine) * 0.5f;
    i = 0;
    while (pvars->fractions[i] < eased) i++;
    start_fraction = 0.0f;
    if (i == 0) {
        from[0] = pvars->home;
        from[1] = pvars->home_angles;
    } else {
        start_fraction = pvars->fractions[i - 1];
        from[0] = ((PathCuboidL17 *)cuboids_crash_site)[pvars->cuboids[i - 1]].position;
        from[1] = ((PathCuboidL17 *)cuboids_crash_site)[pvars->cuboids[i - 1]].angles;
    }
    pose_lerp_to_cuboid(moby + 0x10, moby + 0xF0, &from[0], &from[1], pvars->cuboids[i], (eased - start_fraction) / (pvars->fractions[i] - start_fraction));
}
/* localdecomp:end func_L17_003B3A78 */

/* localdecomp:start func_L17_003B3BF0 */
typedef struct { u8 p0[0x30]; u8 motion[0x3C]; s32 f6C; vu0_v4 home; vu0_v4 homerot; f32 travel_frames; f32 progress; s8 start_idle_seq; s8 depart_seq; s8 end_idle_seq; s8 return_seq; u8 triggered; u8 ride_count; u8 move_sound; u8 sound_loops; s32 sound_slot; } MovingPlatformL17Vars;
typedef struct { u8 p0[0x35C]; u8 *ground_moby; s32 ground_frames; u8 p364[0xA]; s16 h36E; } HeroGroundContactL17;
extern HeroGroundContactL17 hero;
extern s32 level_current;
extern s32 game_mode_current;
extern u8 sound_slots_base[];
extern s32 level_chunk_is_current_at(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_anim_cut(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moving_l17_platform_measure_path();
extern s32 moving_l17_platform_nearer_end();
extern void moving_l17_platform_place_on_path();
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void moby_record_motion(void *, void *, void *, void *);

/* Update of a moving platform that travels along its path and back. It waits at either end until
   it is triggered, the hero has stood on it for a while, or he is nearer the other end; it then
   moves with its sounds and animations and carries along what is on it. On level 10 it can be
   hidden and silenced. */
void moving_l17_platform_update(u8 *moby) {
    MovingPlatformL17Vars *pvars = *(MovingPlatformL17Vars **)(moby + 0x68);
    vu0_v4 old_position, old_angles, movement;
    s32 sequence_ready, hero_at_other_end;

    old_position = *(vu0_v4 *)(moby + 0x10);
    old_angles = *(vu0_v4 *)(moby + 0xF0);
    if (level_chunk_is_current_at(moby + 0x10) == 0) return;
    if (hero.ground_moby == moby && hero.ground_frames >= 2 && hero.h36E <= 0) {
        pvars->ride_count++;
    } else if (hero.ground_moby != moby && pvars->ride_count != 0) {
        pvars->ride_count--;
    }
    if (pvars->ride_count >= 9) pvars->ride_count = 8;
    if (level_current == 10) {
        if (game_mode_current == 2) {
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
        } else {
            *(u16 *)(moby + 0x34) &= 0xFFBE;
            *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
    }
    switch (moby[0x20]) {
    case 0:
        pvars->f6C |= 1;
        pvars->home = *(vu0_v4 *)(moby + 0x10);
        pvars->homerot = *(vu0_v4 *)(moby + 0xF0);
        pvars->triggered = 0;
        if (pvars->start_idle_seq != -1) moby_anim_cut(moby, pvars->start_idle_seq, 0);
        pvars->progress = 0.0f;
        moby_set_state(moby, 1, -1);
        moving_l17_platform_measure_path(moby);
        break;
    case 1:
        sequence_ready = 1;
        if (moby[0x60] & 2) {
            if (pvars->start_idle_seq != -1) {
                if (moby[0x43] != pvars->start_idle_seq) moby_anim_blend(moby, pvars->start_idle_seq, 0, 5);
                else *(s32 *)(moby + 0x48) = 0;
            } else {
                *(s32 *)(moby + 0x48) = 0;
            }
        }
        if (pvars->start_idle_seq != -1 && moby[0x42] != pvars->start_idle_seq) sequence_ready = 0;
        hero_at_other_end = moving_l17_platform_nearer_end(moby) == 0;
        if (sequence_ready && pvars->triggered == 0) {
            if (moby_is_triggered(moby) != 0 || hero_at_other_end || pvars->ride_count >= 8) {
                pvars->triggered = 1;
                if (pvars->depart_seq != -1 && moby[0x43] != pvars->depart_seq) moby_anim_blend(moby, pvars->depart_seq, 0, 5);
                moby_set_state(moby, 2, -1);
                break;
            }
        }
        if (moby_is_triggered(moby) == 0 && pvars->ride_count == 0) pvars->triggered = 0;
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (pvars->sound_loops) pvars->sound_slot = moby_play_sound(pvars->move_sound, 4, moby);
            else moby_play_sound(pvars->move_sound, 0, moby);
        }
        pvars->progress += 1.0f / ((pvars->travel_frames * 5.0f + 2.0f) / 6.0f);
        moving_l17_platform_place_on_path(moby);
        if (moby[0x60] & 2) {
            if (pvars->end_idle_seq != -1) {
                if (moby[0x43] != pvars->end_idle_seq) moby_anim_blend(moby, pvars->end_idle_seq, 0, 5);
                else *(s32 *)(moby + 0x48) = 0;
            } else {
                *(s32 *)(moby + 0x48) = 0;
            }
        }
        if (1.0f <= pvars->progress) {
            if (pvars->sound_loops) {
                if (pvars->sound_slot != -1) {
                    u8 *e = &sound_slots_base[pvars->sound_slot << 7];
                    if (*(u8 **)(e + 0xDC) == moby && e[0xD0] != 0) sound_stop(pvars->sound_slot);
                }
                pvars->sound_slot = -1;
            }
            pvars->progress = 1.0f;
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        sequence_ready = 1;
        if (moby[0x60] & 2) {
            if (pvars->end_idle_seq != -1) {
                if (moby[0x43] != pvars->end_idle_seq) moby_anim_blend(moby, pvars->end_idle_seq, 0, 5);
                else *(s32 *)(moby + 0x48) = 0;
            } else {
                *(s32 *)(moby + 0x48) = 0;
            }
        }
        if (pvars->end_idle_seq != -1 && moby[0x42] != pvars->end_idle_seq) sequence_ready = 0;
        hero_at_other_end = moving_l17_platform_nearer_end(moby) == 1;
        if (sequence_ready && pvars->triggered == 0) {
            if (moby_is_triggered(moby) != 0 || hero_at_other_end || pvars->ride_count >= 8) {
                pvars->triggered = 1;
                if (pvars->return_seq != -1 && moby[0x43] != pvars->return_seq) moby_anim_blend(moby, pvars->return_seq, 0, 5);
                moby_set_state(moby, 4, -1);
                break;
            }
        }
        if (moby_is_triggered(moby) == 0 && pvars->ride_count == 0) pvars->triggered = 0;
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            if (pvars->sound_loops) pvars->sound_slot = moby_play_sound(pvars->move_sound, 4, moby);
            else moby_play_sound(pvars->move_sound, 0, moby);
        }
        pvars->progress -= 1.0f / ((pvars->travel_frames * 5.0f + 2.0f) / 6.0f);
        moving_l17_platform_place_on_path(moby);
        if (moby[0x60] & 2) {
            if (pvars->start_idle_seq != -1) {
                if (moby[0x43] != pvars->start_idle_seq) moby_anim_blend(moby, pvars->start_idle_seq, 0, 5);
                else *(s32 *)(moby + 0x48) = 0;
            } else {
                *(s32 *)(moby + 0x48) = 0;
            }
        }
        if (pvars->progress <= 0.0f) {
            if (pvars->sound_loops) {
                if (pvars->sound_slot != -1) {
                    u8 *e = &sound_slots_base[pvars->sound_slot << 7];
                    if (*(u8 **)(e + 0xDC) == moby && e[0xD0] != 0) sound_stop(pvars->sound_slot);
                }
                pvars->sound_slot = -1;
            }
            pvars->progress = 0.0f;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 5:
        *(u16 *)(moby + 0x34) |= 2;
        break;
    }
    if (moby[0x20] < 5) {
        vec_sub_ba(&movement, moby + 0x10, &old_position);
        moby_record_motion(pvars->motion, &movement, &old_angles, moby + 0xF0);
    }
}
/* localdecomp:end func_L17_003B3BF0 */
