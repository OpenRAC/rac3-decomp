#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"


/* declared by functions of L20_003D61B8.c, which this file was cut from */
extern s32 final_boss_init(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 final_boss_hero_death_count;
extern s32 final_boss_phase_two_started;

/* localdecomp:start func_L20_003D65D0 */
#include "vu0.h"
__asm__(".extern D_L20_001D67A8, 16");
struct FinalBossVars;
typedef struct FinalBossVars {
    u8 pad_0[0x30];
    f32 health;     /* 0x30 */
    s16 max_health; /* 0x34 */
    u8 pad_36[0x3];
    u8 unk_39; /* 0x39 */
    u8 pad_3A[0x4];
    u8 unk_3E; /* 0x3E */
    u8 life_state; /* 0x3F */
    f32 unk_40; /* 0x40 */
    u8 unk_44; /* 0x44 */
    u8 damage; /* 0x45 */
    u8 damage2; /* 0x46 */
    u8 pad_47[0x11];
    u8 unk_58; /* 0x58 */
    u8 pad_59[0x1];
    u8 unk_5A; /* 0x5A */
    u8 pad_5B[0x9];
    u8 unk_64; /* 0x64 */
    u8 pad_65[0xB];
    f32 unk_70; /* 0x70 */
    f32 walker_radius; /* 0x74 */
    f32 clearance; /* 0x78 */
    f32 step_up; /* 0x7C */
    f32 step_down; /* 0x80 */
    u8 pad_84[0x18];
    f32 unk_9C; /* 0x9C */
    f32 gravity; /* 0xA0 */
    u8 pad_A4[0xCC];
    u8 unk_170; /* 0x170 */
    u8 pad_171[0x1F];
    f32 unk_190; /* 0x190 */
    f32 probe_range; /* 0x194 */
    u8 pad_198[0x4];
    f32 unk_19C; /* 0x19C */
    u8 pad_1A0[0x8];
    u8 unk_1A8; /* 0x1A8 */
    u8 pad_1A9[0x2E];
    u8 unk_1D7; /* 0x1D7 */
    u8 no_flinch; /* 0x1D8 */
    u8 light_hit_key; /* 0x1D9 */
    u8 heavy_hit_key; /* 0x1DA */
    u8 death_key; /* 0x1DB */
    u8 pad_1DC[0x3C];
    s32 unk_218; /* 0x218 */
    u8 pad_21C[0xDC];
    struct Moby * right_arm; /* 0x2F8 */
    struct Moby * left_arm;  /* 0x2FC */
    u8 pad_300[0x2B0];
    vu0_q unk_5B0; /* 0x5B0 */
    u8 pad_5C0[0xC];
    s32 phase; /* 0x5CC */
    u8 pad_5D0[0x44];
    s32 moby_index; /* 0x614 */
    struct Moby * unk_618; /* 0x618 */
    u8 pad_61C[0x4];
    s32 unk_620; /* 0x620 */
    s32 unk_624; /* 0x624 */
    s32 unk_628; /* 0x628 */
    u8 pad_62C[0x24];
    s32 unk_650; /* 0x650 */
    u8 pad_654[0x24];
    s32 moby_index2; /* 0x678 */
    struct Moby * unk_67C; /* 0x67C */
} FinalBossVars;
extern struct Moby *moby_spawn(s32, s32);
extern void moby_follow_parent(struct Moby *, struct Moby *);
extern void moby_sounds_stop(void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 challenge_mode_active(void);
extern s32 final_boss_defeated;
extern s32 final_boss_emitters_stopped;
extern f32 final_boss_trail_axis_length;
extern f32 final_boss_walk_speed_state7;
extern f32 final_boss_walk_accel_state7;
extern struct Moby *moby_array;
__asm__(".extern D_L20_001DEBEC, 4");
__asm__(".extern D_L20_001DEBF0, 4");
__asm__(".extern D_L20_001DEBF4, 4");
__asm__(".extern D_L20_001DEBF8, 4");
__asm__(".extern D_L20_001DEBBC, 4");
__asm__(".extern D_L20_001DEBC0, 4");
__asm__(".extern D_L20_001E029C, 4");
extern s32 final_boss_trail_point_counts[4] __attribute__((section(".sdata")));
extern u8 final_boss_trail_points[];
extern vu0_q final_boss_trail_axes __attribute__((section(".sdata")));
extern vu0_q final_boss_trail_axis_x __attribute__((section(".sdata")));
extern vu0_q final_boss_trail_axis_y __attribute__((section(".sdata")));
extern vu0_q final_boss_trail_axis_diagonal __attribute__((section(".sdata")));

/* Sets up the final boss: spawns and hides its two attachments, builds the four orbiting trail
   vectors, sets combat and movement parameters and its health, which is lowered the more often
   the hero has died (and fixed at 32000 in challenge mode). Sets the health thresholds for the
   fight phases; returns 0. */
s32 final_boss_init(void *arg) {
    struct Moby *moby = arg;
    FinalBossVars *pvars = moby->pvar;
    s32 i;
    s32 *ip;
    vu0_q *axis_y;
    vu0_q *axis_z;

    moby->mode_flags |= 0x800;
    pvars->unk_5B0 = *(vu0_q *)&moby->position;
    pvars->right_arm = moby_spawn(0x1CB4, 0x80);
    pvars->left_arm = moby_spawn(0x1CB4, 0x80);
    moby_follow_parent(pvars->right_arm, moby);
    moby_follow_parent(pvars->left_arm, moby);
    moby->update_dist = 0xFF;
    moby->draw_dist = 0xFF;
    final_boss_phase_two_started = 0;
    final_boss_defeated = 0;
    final_boss_emitters_stopped = 0;
    pvars->right_arm->mode_flags |= 0x41;
    pvars->right_arm->mode_flags &= ~0x1000;
    pvars->right_arm->collision = 0;
    moby_sounds_stop(pvars->right_arm, 1);
    pvars->left_arm->mode_flags |= 0x41;
    pvars->left_arm->mode_flags &= ~0x1000;
    pvars->left_arm->collision = 0;
    moby_sounds_stop(pvars->left_arm, 1);
    i = 3;
    ip = &final_boss_trail_point_counts[3];
    for (; i >= 0; i--) {
        *ip-- = 0;
    }
    vec_set_length(final_boss_trail_points, &*(vu0_q *)&moby->matrix[0], final_boss_trail_axis_length);
    axis_y = &*(vu0_q *)&moby->matrix[1];
    axis_z = &*(vu0_q *)&moby->matrix[2];
    final_boss_trail_axes = *(vu0_q *)&moby->matrix[2];
    vec_set_length(final_boss_trail_points + 0x140, axis_y, final_boss_trail_axis_length);
    final_boss_trail_axis_x = *(vu0_q *)&moby->matrix[0];
    vec_set_length(final_boss_trail_points + 0x280, axis_z, final_boss_trail_axis_length);
    final_boss_trail_axis_y = *(vu0_q *)&moby->matrix[1];
    vec_add_ab(final_boss_trail_points + 0x3C0, &*(vu0_q *)&moby->matrix[0], &*(vu0_q *)&moby->matrix[2]);
    vec_set_length(final_boss_trail_points + 0x3C0, final_boss_trail_points + 0x3C0, final_boss_trail_axis_length);
    vec3_cross(&final_boss_trail_axis_diagonal, final_boss_trail_points + 0x3C0, axis_y);
    if (pvars->moby_index != -1) {
        pvars->unk_618 = &moby_array[pvars->moby_index];
        pvars->unk_618->mode_flags |= 0x41;
    }
    if (pvars->moby_index2 != -1) {
        pvars->unk_67C = &moby_array[pvars->moby_index2];
        pvars->unk_67C->mode_flags |= 0x41;
    }
    pvars->unk_170 = 0x23;
    pvars->unk_1A8 = 3;
    pvars->unk_1D7 = 1;
    pvars->death_key = 0xFF;
    pvars->no_flinch = 0;
    pvars->light_hit_key = 0;
    pvars->heavy_hit_key = 0;
    pvars->unk_190 = 0.5f;
    pvars->probe_range = 0.5f;
    pvars->walker_radius = 0.5f;
    pvars->unk_19C = 0.15f;
    pvars->unk_218 = 1;
    pvars->unk_70 = 0.7f;
    pvars->clearance = 1.0f;
    pvars->step_up = 2.0f;
    pvars->step_down = 1.553343f;
    pvars->gravity = 0.34906584f;
    pvars->unk_9C = 0.00392f;
    walker_set_params(moby, final_boss_walk_accel_state7 * 0.00040000002f, final_boss_walk_speed_state7 * 0.020000001f, 0.010053097f, 0.25132743f);
    pvars->unk_58 = 0x14;
    pvars->unk_5A = 0xE;
    if (pvars->max_health == 0) {
        pvars->max_health = 2000;
        pvars->health = 2000.0f;
    }
    if (pvars->unk_44 == 0) {
        pvars->unk_44 = 60;
        pvars->damage = 60;
        pvars->damage2 = 60;
    }
    if (challenge_mode_active() != 0) {
        pvars->max_health = 32000;
        pvars->health = 32000.0f;
    }
    if (final_boss_hero_death_count == 5 || final_boss_hero_death_count == 6) {
        pvars->max_health = pvars->max_health * 0.9f;
        pvars->health = pvars->max_health;
    } else if (final_boss_hero_death_count == 7) {
        pvars->max_health = pvars->max_health * 0.8f;
        pvars->health = pvars->max_health;
    } else if (final_boss_hero_death_count == 8) {
        pvars->max_health = pvars->max_health * 0.75f;
        pvars->health = pvars->max_health;
    } else if (final_boss_hero_death_count >= 9) {
        pvars->max_health = pvars->max_health * 0.5f;
        pvars->health = pvars->max_health;
    }
    pvars->unk_620 = pvars->max_health * 0.75f;
    pvars->unk_40 = 2.0f;
    pvars->unk_624 = pvars->max_health * 0.5f;
    pvars->life_state = 0;
    pvars->unk_628 = pvars->max_health * 0.25f;
    pvars->unk_39 = pvars->phase = 1;
    pvars->unk_3E = 3;
    pvars->unk_64 = 0;
    pvars->unk_650 = pvars->max_health;
    moby_set_state(moby, 2, 0);
    if (moby->cur_seq != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L20_003D65D0 */
