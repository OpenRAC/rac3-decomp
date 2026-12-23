#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad[0x2850];
    s32 w2850;
} Hero2850;

/* declared by functions of L20_003D61B8.c, which this file was cut from */
extern s32 final_boss_init(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 final_boss_hero_death_count;
extern s32 final_boss_phase_two_started;

/* localdecomp:start func_L20_003D65D0 */
#include "vu0.h"
extern s32 final_boss_hero_death_count;
__asm__(".extern D_L20_001D67A8, 16");
extern s32 final_boss_phase_two_started;
typedef int u128_003D65D0 __attribute__((mode(TI)));
struct FinalBossVars;
typedef struct FinalBossMoby {
    u8 pad_0[0x10];
    u128_003D65D0 pos; /* 0x10 */
    u8 pad_20[0x10];
    u8 f30; /* 0x30 */
    u8 pad_31[0x1];
    s16 f32; /* 0x32 */
    u16 flags; /* 0x34 */
    u8 pad_36[0xD];
    u8 f43; /* 0x43 */
    u8 pad_44[0x24];
    struct FinalBossVars * pvar; /* 0x68 */
    u8 pad_6C[0x2C];
    s32 f98; /* 0x98 */
    u8 pad_9C[0x24];
    u128_003D65D0 m0; /* 0xC0 */
    u128_003D65D0 m1; /* 0xD0 */
    u128_003D65D0 m2; /* 0xE0 */
    u8 pad_F0[0x10];
} FinalBossMoby;
typedef struct FinalBossVars {
    u8 pad_0[0x30];
    f32 health;     /* 0x30 */
    s16 max_health; /* 0x34 */
    u8 pad_36[0x3];
    u8 f39; /* 0x39 */
    u8 pad_3A[0x4];
    u8 f3E; /* 0x3E */
    u8 f3F; /* 0x3F */
    f32 f40; /* 0x40 */
    u8 f44; /* 0x44 */
    u8 f45; /* 0x45 */
    u8 f46; /* 0x46 */
    u8 pad_47[0x11];
    u8 f58; /* 0x58 */
    u8 pad_59[0x1];
    u8 f5A; /* 0x5A */
    u8 pad_5B[0x9];
    u8 f64; /* 0x64 */
    u8 pad_65[0xB];
    f32 f70; /* 0x70 */
    f32 f74; /* 0x74 */
    f32 f78; /* 0x78 */
    f32 f7C; /* 0x7C */
    f32 f80; /* 0x80 */
    u8 pad_84[0x18];
    f32 f9C; /* 0x9C */
    f32 fA0; /* 0xA0 */
    u8 pad_A4[0xCC];
    u8 f170; /* 0x170 */
    u8 pad_171[0x1F];
    f32 f190; /* 0x190 */
    f32 f194; /* 0x194 */
    u8 pad_198[0x4];
    f32 f19C; /* 0x19C */
    u8 pad_1A0[0x8];
    u8 f1A8; /* 0x1A8 */
    u8 pad_1A9[0x2E];
    u8 f1D7; /* 0x1D7 */
    u8 f1D8; /* 0x1D8 */
    u8 f1D9; /* 0x1D9 */
    u8 f1DA; /* 0x1DA */
    u8 f1DB; /* 0x1DB */
    u8 pad_1DC[0x3C];
    s32 f218; /* 0x218 */
    u8 pad_21C[0xDC];
    struct FinalBossMoby * right_arm; /* 0x2F8 */
    struct FinalBossMoby * left_arm;  /* 0x2FC */
    u8 pad_300[0x2B0];
    u128_003D65D0 f5B0; /* 0x5B0 */
    u8 pad_5C0[0xC];
    s32 phase; /* 0x5CC */
    u8 pad_5D0[0x44];
    s32 f614; /* 0x614 */
    struct FinalBossMoby * f618; /* 0x618 */
    u8 pad_61C[0x4];
    s32 f620; /* 0x620 */
    s32 f624; /* 0x624 */
    s32 f628; /* 0x628 */
    u8 pad_62C[0x24];
    s32 f650; /* 0x650 */
    u8 pad_654[0x24];
    s32 f678; /* 0x678 */
    struct FinalBossMoby * f67C; /* 0x67C */
} FinalBossVars;
extern FinalBossMoby *moby_spawn(s32, s32);
extern void moby_follow_parent(FinalBossMoby *, FinalBossMoby *);
extern void moby_sounds_stop(void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 challenge_mode_active(void);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 final_boss_defeated;
extern s32 final_boss_emitters_stopped;
extern f32 final_boss_trail_axis_length;
extern f32 final_boss_walk_speed_state7;
extern f32 final_boss_walk_accel_state7;
extern FinalBossMoby *moby_array;
__asm__(".extern D_L20_001DEBEC, 4");
__asm__(".extern D_L20_001DEBF0, 4");
__asm__(".extern D_L20_001DEBF4, 4");
__asm__(".extern D_L20_001DEBF8, 4");
__asm__(".extern D_L20_001DEBBC, 4");
__asm__(".extern D_L20_001DEBC0, 4");
__asm__(".extern D_L20_001E029C, 4");
extern s32 final_boss_trail_point_counts[4] __attribute__((section(".sdata")));
extern u8 final_boss_trail_points[];
extern u128_003D65D0 final_boss_trail_axes __attribute__((section(".sdata")));
extern u128_003D65D0 final_boss_trail_axis_x __attribute__((section(".sdata")));
extern u128_003D65D0 final_boss_trail_axis_y __attribute__((section(".sdata")));
extern u128_003D65D0 final_boss_trail_axis_diagonal __attribute__((section(".sdata")));

/* Sets up the final boss: spawns and hides its two attachments, builds the four orbiting trail
   vectors, sets combat and movement parameters and its health, which is lowered the more often
   the hero has died (and fixed at 32000 in challenge mode). Sets the health thresholds for the
   fight phases; returns 0. */
s32 final_boss_init(void *arg) {
    FinalBossMoby *moby = arg;
    FinalBossVars *pvars = moby->pvar;
    s32 i;
    s32 *ip;
    u128_003D65D0 *axis_y;
    u128_003D65D0 *axis_z;

    moby->flags |= 0x800;
    pvars->f5B0 = moby->pos;
    pvars->right_arm = moby_spawn(0x1CB4, 0x80);
    pvars->left_arm = moby_spawn(0x1CB4, 0x80);
    moby_follow_parent(pvars->right_arm, moby);
    moby_follow_parent(pvars->left_arm, moby);
    moby->f30 = 0xFF;
    moby->f32 = 0xFF;
    final_boss_phase_two_started = 0;
    final_boss_defeated = 0;
    final_boss_emitters_stopped = 0;
    pvars->right_arm->flags |= 0x41;
    pvars->right_arm->flags &= ~0x1000;
    pvars->right_arm->f98 = 0;
    moby_sounds_stop(pvars->right_arm, 1);
    pvars->left_arm->flags |= 0x41;
    pvars->left_arm->flags &= ~0x1000;
    pvars->left_arm->f98 = 0;
    moby_sounds_stop(pvars->left_arm, 1);
    i = 3;
    ip = &final_boss_trail_point_counts[3];
    for (; i >= 0; i--) {
        *ip-- = 0;
    }
    vec_set_length(final_boss_trail_points, &moby->m0, final_boss_trail_axis_length);
    axis_y = &moby->m1;
    axis_z = &moby->m2;
    final_boss_trail_axes = moby->m2;
    vec_set_length(final_boss_trail_points + 0x140, axis_y, final_boss_trail_axis_length);
    final_boss_trail_axis_x = moby->m0;
    vec_set_length(final_boss_trail_points + 0x280, axis_z, final_boss_trail_axis_length);
    final_boss_trail_axis_y = moby->m1;
    vec_add_ab(final_boss_trail_points + 0x3C0, &moby->m0, &moby->m2);
    vec_set_length(final_boss_trail_points + 0x3C0, final_boss_trail_points + 0x3C0, final_boss_trail_axis_length);
    vec3_cross(&final_boss_trail_axis_diagonal, final_boss_trail_points + 0x3C0, axis_y);
    if (pvars->f614 != -1) {
        pvars->f618 = &moby_array[pvars->f614];
        pvars->f618->flags |= 0x41;
    }
    if (pvars->f678 != -1) {
        pvars->f67C = &moby_array[pvars->f678];
        pvars->f67C->flags |= 0x41;
    }
    pvars->f170 = 0x23;
    pvars->f1A8 = 3;
    pvars->f1D7 = 1;
    pvars->f1DB = 0xFF;
    pvars->f1D8 = 0;
    pvars->f1D9 = 0;
    pvars->f1DA = 0;
    pvars->f190 = 0.5f;
    pvars->f194 = 0.5f;
    pvars->f74 = 0.5f;
    pvars->f19C = 0.15f;
    pvars->f218 = 1;
    pvars->f70 = 0.7f;
    pvars->f78 = 1.0f;
    pvars->f7C = 2.0f;
    pvars->f80 = 1.553343f;
    pvars->fA0 = 0.34906584f;
    pvars->f9C = 0.00392f;
    walker_set_params(moby, final_boss_walk_accel_state7 * 0.00040000002f, final_boss_walk_speed_state7 * 0.020000001f, 0.010053097f, 0.25132743f);
    pvars->f58 = 0x14;
    pvars->f5A = 0xE;
    if (pvars->max_health == 0) {
        pvars->max_health = 2000;
        pvars->health = 2000.0f;
    }
    if (pvars->f44 == 0) {
        pvars->f44 = 60;
        pvars->f45 = 60;
        pvars->f46 = 60;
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
    pvars->f620 = pvars->max_health * 0.75f;
    pvars->f40 = 2.0f;
    pvars->f624 = pvars->max_health * 0.5f;
    pvars->f3F = 0;
    pvars->f628 = pvars->max_health * 0.25f;
    pvars->f39 = pvars->phase = 1;
    pvars->f3E = 3;
    pvars->f64 = 0;
    pvars->f650 = pvars->max_health;
    moby_set_state(moby, 2, 0);
    if (moby->f43 != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L20_003D65D0 */
