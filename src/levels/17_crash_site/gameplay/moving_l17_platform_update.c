#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_17.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"
#include "pvars/crash_site.h"
#include "structs/crash_site_records.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "vu0.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L17_003B3790 */
extern void vec_scale(void *, void *, f32);
extern void vec3_scale_in_place(void *, void *, f32);
extern void crate_debris_spawn(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern s32 moby_play_sound(s32, s32, void *);

/* Breaks the moby: throws its first four pieces upwards, plays sound 0 of its class, and leaves
   it hidden and without collision in state 3. */
void crash_site_break_apart(struct Moby *moby) {
    vu0_v4 velocity, lift, d, sum;

    vec_scale(&velocity, &moby->matrix[1], -0.1f);
    vec_scale(&lift, &moby->matrix[2], 0.03f);
    vec_add_ab(&sum, &velocity, &lift);
    d = sum;
    velocity = sum;
    crate_debris_spawn(moby, 0xF, &velocity, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                      3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
    vec3_scale_in_place(&d, &velocity, 0.1f);
    moby_play_sound(0, 0, moby);
    moby->state = 3;
    moby->mode_flags |= 1;
    moby->collision = 0;
}
/* localdecomp:end func_L17_003B3790 */

/* localdecomp:start func_L17_003B38B0 */
extern u8 hero_position[];
extern f32 hero_position_z[];
extern u8 *cuboids_crash_site;
__asm__(".extern D_L17_001DF180, 16");
extern f32 vec_distance(void *, void *);
/* Tells which end of a moving platform's travel the hero is closer to: returns 1 for the start
   and 0 for the far end. The far end is the last path cuboid, or, with no last cuboid, the
   height pvar +0xA4 above the moby; returns 2 when that height is 0. */
s32 moving_l17_platform_nearer_end(struct Moby *moby) {
    struct MovingPlatformNearerVars *pvars = moby->pvar;
    s32 result;
    if (pvars->cuboid_index != -1) {
        f32 start_distance = vec_distance(hero_position, &pvars->unk_70);
        f32 end_distance = vec_distance(hero_position, cuboids_crash_site + (pvars->cuboid_index << 7) + 0x30);
        result = 0;
        if (!(end_distance < start_distance)) result = 1;
        return result;
    } else {
        f32 rise = pvars->rise;
        f32 height, here_distance, raised_distance;
        if (rise == 0.0f) return 2;
        height = moby->position.z;
        here_distance = fabs_asm(hero_position_z[0] - height);
        raised_distance = fabs_asm(hero_position_z[0] - (height + rise));
        result = 0;
        if (!(raised_distance < here_distance)) result = 1;
        return result;
    }
}
/* localdecomp:end func_L17_003B38B0 */

/* localdecomp:start func_L17_003B3980 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ f32 home[4];
    /* 0x80 */ u8 unk_80[0x28];
    /* 0xA8 */ s32 cuboids[7];
    /* 0xC4 */ f32 fractions[7];
} S_3980_P;
__asm__(".extern D_L17_001DF180, 16");
/* Measures a platform's path, from its home position through the seven cuboids in its pvars, and
   stores for each point the fraction of the total length travelled on reaching it. */
void moving_l17_platform_measure_path(struct Moby *moby) {
    S_3980_P *pvars = moby->pvar;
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
typedef struct {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ vu0_v4 home;
    /* 0x80 */ vu0_v4 home_angles;
    /* 0x90 */ u8 unk_90[4];
    /* 0x94 */ f32 progress;
    /* 0x98 */ u8 unk_98[0x10];
    /* 0xA8 */ s32 cuboids[7];
    /* 0xC4 */ f32 fractions[7];
} S_3A78_P;
__asm__(".extern D_L17_001DF180, 16");
extern f32 fast_cos(f32);
extern void pose_lerp_to_cuboid(void *, void *, void *, void *, s32, f32);
/* Places a platform along its path from its progress (clamped to 0..1), eased with a cosine:
   finds the segment holding that fraction of the length and blends position and angles between
   its two ends. */
void moving_l17_platform_place_on_path(struct Moby *moby) {
    S_3A78_P *pvars = moby->pvar;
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
        from[0] = ((Cuboid *)cuboids_crash_site)[pvars->cuboids[i - 1]].position;
        from[1] = ((Cuboid *)cuboids_crash_site)[pvars->cuboids[i - 1]].angles;
    }
    pose_lerp_to_cuboid(&moby->position, &moby->rotation, &from[0], &from[1], pvars->cuboids[i], (eased - start_fraction) / (pvars->fractions[i] - start_fraction));
}
/* localdecomp:end func_L17_003B3A78 */

/* localdecomp:start func_L17_003B3BF0 */
extern struct Hero hero;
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
extern void sound_stop(s32);
extern void moby_record_motion(void *, void *, void *, void *);

/* Update of a moving platform that travels along its path and back. It waits at either end until
   it is triggered, the hero has stood on it for a while, or he is nearer the other end; it then
   moves with its sounds and animations and carries along what is on it. On level 10 it can be
   hidden and silenced. */
void moving_l17_platform_update(struct Moby *moby) {
    struct MovingPlatformVars *pvars = moby->pvar;
    vu0_v4 old_position, old_angles, movement;
    s32 sequence_ready, hero_at_other_end;

    old_position = moby->position;
    old_angles = moby->rotation;
    if (level_chunk_is_current_at(&moby->position) == 0) return;
    if (hero.ground_moby == moby && hero.ground_frames >= 2 && hero.air_frames <= 0) {
        pvars->ride_count++;
    } else if (hero.ground_moby != moby && pvars->ride_count != 0) {
        pvars->ride_count--;
    }
    if (pvars->ride_count >= 9) pvars->ride_count = 8;
    if (level_current == 10) {
        if (game_mode_current == 2) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
        } else {
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
            moby->collision = moby->pclass->collision;
        }
    }
    switch (moby->state) {
    case 0:
        pvars->unk_6C |= 1;
        pvars->home = moby->position;
        pvars->homerot = moby->rotation;
        pvars->triggered = 0;
        if (pvars->start_idle_seq != -1) moby_anim_cut(moby, pvars->start_idle_seq, 0);
        pvars->progress = 0.0f;
        moby_set_state(moby, 1, -1);
        moving_l17_platform_measure_path(moby);
        break;
    case 1:
        sequence_ready = 1;
        if (moby->anim_flags & 2) {
            if (pvars->start_idle_seq != -1) {
                if (moby->cur_seq != pvars->start_idle_seq) moby_anim_blend(moby, pvars->start_idle_seq, 0, 5);
                else *(s32 *)&moby->anim_speed = 0;
            } else {
                *(s32 *)&moby->anim_speed = 0;
            }
        }
        if (pvars->start_idle_seq != -1 && moby->prev_seq != pvars->start_idle_seq) sequence_ready = 0;
        hero_at_other_end = moving_l17_platform_nearer_end(moby) == 0;
        if (sequence_ready && pvars->triggered == 0) {
            if (moby_is_triggered(moby) != 0 || hero_at_other_end || pvars->ride_count >= 8) {
                pvars->triggered = 1;
                if (pvars->depart_seq != -1 && moby->cur_seq != pvars->depart_seq) moby_anim_blend(moby, pvars->depart_seq, 0, 5);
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
        if (moby->anim_flags & 2) {
            if (pvars->end_idle_seq != -1) {
                if (moby->cur_seq != pvars->end_idle_seq) moby_anim_blend(moby, pvars->end_idle_seq, 0, 5);
                else *(s32 *)&moby->anim_speed = 0;
            } else {
                *(s32 *)&moby->anim_speed = 0;
            }
        }
        if (1.0f <= pvars->progress) {
            if (pvars->sound_loops) {
                if (pvars->sound_slot != -1) {
                    struct SoundSlot *e = &sound_slots_base[pvars->sound_slot << 7];
                    if (e->owner == moby && e->state != 0) sound_stop(pvars->sound_slot);
                }
                pvars->sound_slot = -1;
            }
            pvars->progress = 1.0f;
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        sequence_ready = 1;
        if (moby->anim_flags & 2) {
            if (pvars->end_idle_seq != -1) {
                if (moby->cur_seq != pvars->end_idle_seq) moby_anim_blend(moby, pvars->end_idle_seq, 0, 5);
                else *(s32 *)&moby->anim_speed = 0;
            } else {
                *(s32 *)&moby->anim_speed = 0;
            }
        }
        if (pvars->end_idle_seq != -1 && moby->prev_seq != pvars->end_idle_seq) sequence_ready = 0;
        hero_at_other_end = moving_l17_platform_nearer_end(moby) == 1;
        if (sequence_ready && pvars->triggered == 0) {
            if (moby_is_triggered(moby) != 0 || hero_at_other_end || pvars->ride_count >= 8) {
                pvars->triggered = 1;
                if (pvars->return_seq != -1 && moby->cur_seq != pvars->return_seq) moby_anim_blend(moby, pvars->return_seq, 0, 5);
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
        if (moby->anim_flags & 2) {
            if (pvars->start_idle_seq != -1) {
                if (moby->cur_seq != pvars->start_idle_seq) moby_anim_blend(moby, pvars->start_idle_seq, 0, 5);
                else *(s32 *)&moby->anim_speed = 0;
            } else {
                *(s32 *)&moby->anim_speed = 0;
            }
        }
        if (pvars->progress <= 0.0f) {
            if (pvars->sound_loops) {
                if (pvars->sound_slot != -1) {
                    struct SoundSlot *e = &sound_slots_base[pvars->sound_slot << 7];
                    if (e->owner == moby && e->state != 0) sound_stop(pvars->sound_slot);
                }
                pvars->sound_slot = -1;
            }
            pvars->progress = 0.0f;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 5:
        moby->mode_flags |= 2;
        break;
    }
    if (moby->state < 5) {
        vec_sub_ba(&movement, &moby->position, &old_position);
        moby_record_motion(&pvars->unk_00[48], &movement, &old_angles, &moby->rotation);
    }
}
/* localdecomp:end func_L17_003B3BF0 */
