#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `final_boss_init`. Constants changed from PAL to NTSC-U: 0.0004 ->
 * 0.000277778; 0.02 -> 0.0166667; 0.00392 -> 0.00272222; 0.0100531 -> 0.00698132; 0.251327 ->
 * 0.20944.
 */
extern s32 final_boss_init_us(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 D_L20_001D67A8_003D4B20;
extern s32 final_boss_phase_two_started_us;

/* localdecomp:start func_L20_003D4B20 */
#include "vu0.h"
__asm__(".extern D_L20_001D67A8_003D4B20, 16");
struct FinalBossVars;
typedef struct FinalBossVars {
    u8 pad_0[0x30];
    f32 health; /* 0x30 */
    s16 max_health; /* 0x34 */
    u8 pad_36[0x3];
    u8 unk_39; /* 0x39 */
    u8 pad_3A[0x4];
    u8 unk_3E; /* 0x3E */
    u8 life_state; /* 0x3F */
    f32 unk_40; /* 0x40 */
    u8 unk_44; /* 0x44 */
    u8 damage; /* 0x45 */
    u8 unk_46; /* 0x46 */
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
    struct Moby * child; /* 0x2F8 */
    struct Moby * child2; /* 0x2FC */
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
    s32 unk_678; /* 0x678 */
    struct Moby * unk_67C; /* 0x67C */
} FinalBossVars;
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_follow_parent(struct Moby *, struct Moby *);
extern void moby_sounds_stop(void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 challenge_mode_active(void);
extern s32 final_boss_defeated_us;
extern s32 final_boss_emitters_stopped_us;
extern f32 D_L20_001DEC38_003D4B20;
extern f32 D_L20_001DEBFC_003D4B20;
extern f32 D_L20_001DEC00_003D4B20;
extern struct Moby *D_L20_001E029C_003D4B20;
__asm__(".extern D_L20_001DEC2C, 4");
__asm__(".extern D_L20_001DEC30, 4");
__asm__(".extern D_L20_001DEC34, 4");
__asm__(".extern D_L20_001DEC38_003D4B20, 4");
__asm__(".extern D_L20_001DEBFC_003D4B20, 4");
__asm__(".extern D_L20_001DEC00_003D4B20, 4");
__asm__(".extern D_L20_001E029C_003D4B20, 4");
extern s32 D_L20_001E2640_003D4B20[4] __attribute__((section(".sdata")));
extern u8 D_L20_002A2940_003D4B20[];
extern vu0_q D_L20_001E2600_003D4B20 __attribute__((section(".sdata")));
extern vu0_q D_L20_001E2610_003D4B20 __attribute__((section(".sdata")));
extern vu0_q D_L20_001E2620_003D4B20 __attribute__((section(".sdata")));
extern vu0_q D_L20_001E2630_003D4B20 __attribute__((section(".sdata")));

/* Sets up the final boss: spawns and hides its two attachments, builds the four orbiting trail
   vectors, sets combat and movement parameters and its health, which is lowered the more often
   the hero has died (and fixed at 32000 in challenge mode). Sets the health thresholds for the
   fight phases; returns 0. */
s32 final_boss_init_us(void *arg) {
    struct Moby *a0 = arg;
    FinalBossVars *p = *(struct FinalBossVars **)&a0->pvar;
    s32 i;
    s32 *ip;
    vu0_q *vb;
    vu0_q *vc;

    a0->mode_flags |= 0x800;
    p->unk_5B0 = *(vu0_q *)&a0->position;
    p->child = moby_spawn_us(0x1CB4, 0x80);
    p->child2 = moby_spawn_us(0x1CB4, 0x80);
    moby_follow_parent(p->child, a0);
    moby_follow_parent(p->child2, a0);
    a0->update_dist = 0xFF;
    a0->draw_dist = 0xFF;
    final_boss_phase_two_started_us = 0;
    final_boss_defeated_us = 0;
    final_boss_emitters_stopped_us = 0;
    p->child->mode_flags |= 0x41;
    p->child->mode_flags &= ~0x1000;
    p->child->collision = 0;
    moby_sounds_stop(p->child, 1);
    p->child2->mode_flags |= 0x41;
    p->child2->mode_flags &= ~0x1000;
    p->child2->collision = 0;
    moby_sounds_stop(p->child2, 1);
    i = 3;
    ip = &D_L20_001E2640_003D4B20[3];
    for (; i >= 0; i--) {
        *ip-- = 0;
    }
    vec_set_length_us(D_L20_002A2940_003D4B20, &*(vu0_q *)&a0->matrix, D_L20_001DEC38_003D4B20);
    vb = &*(vu0_q *)&a0->matrix[1];
    vc = &*(vu0_q *)&a0->matrix[2];
    D_L20_001E2600_003D4B20 = *(vu0_q *)&a0->matrix[2];
    vec_set_length_us(D_L20_002A2940_003D4B20 + 0x140, vb, D_L20_001DEC38_003D4B20);
    D_L20_001E2610_003D4B20 = *(vu0_q *)&a0->matrix;
    vec_set_length_us(D_L20_002A2940_003D4B20 + 0x280, vc, D_L20_001DEC38_003D4B20);
    D_L20_001E2620_003D4B20 = *(vu0_q *)&a0->matrix[1];
    vec_add_ab(D_L20_002A2940_003D4B20 + 0x3C0, &*(vu0_q *)&a0->matrix, &*(vu0_q *)&a0->matrix[2]);
    vec_set_length_us(D_L20_002A2940_003D4B20 + 0x3C0, D_L20_002A2940_003D4B20 + 0x3C0, D_L20_001DEC38_003D4B20);
    vec3_cross_us(&D_L20_001E2630_003D4B20, D_L20_002A2940_003D4B20 + 0x3C0, vb);
    if (p->moby_index != -1) {
        p->unk_618 = &D_L20_001E029C_003D4B20[p->moby_index];
        p->unk_618->mode_flags |= 0x41;
    }
    if (p->unk_678 != -1) {
        p->unk_67C = &D_L20_001E029C_003D4B20[p->unk_678];
        p->unk_67C->mode_flags |= 0x41;
    }
    p->unk_170 = 0x23;
    p->unk_1A8 = 3;
    p->unk_1D7 = 1;
    p->death_key = 0xFF;
    p->no_flinch = 0;
    p->light_hit_key = 0;
    p->heavy_hit_key = 0;
    p->unk_190 = 0.5f;
    p->probe_range = 0.5f;
    p->walker_radius = 0.5f;
    p->unk_19C = 0.15f;
    p->unk_218 = 1;
    p->unk_70 = 0.7f;
    p->clearance = 1.0f;
    p->step_up = 2.0f;
    p->step_down = DEG_TO_RAD(89.0f);
    p->gravity = DEG_TO_RAD(20.0f);
    p->unk_9C = 0.00272222236f;
    walker_set_params(a0, D_L20_001DEC00_003D4B20 * 0.000277777785f, D_L20_001DEBFC_003D4B20 * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    p->unk_58 = 0x14;
    p->unk_5A = 0xE;
    if (p->max_health == 0) {
        p->max_health = 2000;
        p->health = 2000.0f;
    }
    if (p->unk_44 == 0) {
        p->unk_44 = 60;
        p->damage = 60;
        p->unk_46 = 60;
    }
    if (challenge_mode_active() != 0) {
        p->max_health = 32000;
        p->health = 32000.0f;
    }
    if (D_L20_001D67A8_003D4B20 == 5 || D_L20_001D67A8_003D4B20 == 6) {
        p->max_health = p->max_health * 0.9f;
        p->health = p->max_health;
    } else if (D_L20_001D67A8_003D4B20 == 7) {
        p->max_health = p->max_health * 0.8f;
        p->health = p->max_health;
    } else if (D_L20_001D67A8_003D4B20 == 8) {
        p->max_health = p->max_health * 0.75f;
        p->health = p->max_health;
    } else if (D_L20_001D67A8_003D4B20 >= 9) {
        p->max_health = p->max_health * 0.5f;
        p->health = p->max_health;
    }
    p->unk_620 = p->max_health * 0.75f;
    p->unk_40 = 2.0f;
    p->unk_624 = p->max_health * 0.5f;
    p->life_state = 0;
    p->unk_628 = p->max_health * 0.25f;
    p->unk_39 = p->phase = 1;
    p->unk_3E = 3;
    p->unk_64 = 0;
    p->unk_650 = p->max_health;
    moby_set_state(a0, 2, 0);
    if (a0->cur_seq != 0) {
        moby_anim_blend_us(a0, 0, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L20_003D4B20 */
