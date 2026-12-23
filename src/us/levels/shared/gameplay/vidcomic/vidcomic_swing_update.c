#include "common.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L30_004E6ED8 (src/levels/shared/L30_004E6AD0.c) */
typedef struct {
    u8 pad0[0x25C0];
    u8 *p25C0;
    s32 w25C4;
} VidcomicHeroStateView;
extern VidcomicHeroStateView hero_us;
extern void hero_anim_set(s32, s32, f32);
extern s32 hero_play_sound(s32, s32);

/* localdecomp:start func_L30_004E2FD8 */
typedef int Q_004E6ED8 __attribute__((mode(TI)));

typedef struct VidcomicMeleePush {
    f32 x, y, z, w;
} __attribute__((aligned(16))) VidcomicMeleePush;

typedef struct VidcomicHeroMeleeView {
    u8 pad0[0xC08];
    s32 xC08;
    s32 xC0C;
    u8 pad1[0xC18 - 0xC10];
    f32 xC18;
    u8 pad2[0x1AE4 - 0xC1C];
    f32 x1AE4;
    u8 pad3[0x1B3C - 0x1AE8];
    s16 x1B3C;
    u8 pad4[0x25C0 - 0x1B3E];
    u8 *x25C0;
    u8 pad5[0x25CC - 0x25C4];
    s32 x25CC;
} VidcomicHeroMeleeView;

extern f32 vidcomic_melee_sound_frame_us;
__asm__(".extern D_L30_001DC014, 4");
extern void func_003886E8(void *, void *, f32);
extern s32 anim_frame_crossed(f32);
extern s32 hero_play_sound(s32, s32);
extern void vidcomic_ball_damage(void *, void *, s32, s32, s32, s32, f32, f32);
extern s32 vidcomic_armed_sequence(s32);

/* Per-frame hero check while a special animation (0x3A) is active: spawns an effect at certain
 * times, switches the hero animation by hero_anim_set on frame thresholds and flags, and clears its
 * flag when the animation changes. */
void vidcomic_swing_update_us(void) {
    VidcomicMeleePush v;

    if (((VidcomicHeroMeleeView *)&hero_us)->x1B3C == 0) {
        return;
    }
    *(Q_004E6ED8 *)&v = 0;
    v.x = 1.0f;
    v.w = 1.0f;
    if (*(u16 *)(((VidcomicHeroMeleeView *)&hero_us)->x25C0 + 0x34) & 0x8000) {
        func_003886E8(&v, &v, -1.0f);
    }
    if (anim_frame_crossed(vidcomic_melee_sound_frame_us) != 0) {
        hero_play_sound(7, 0);
    }
    if (((VidcomicHeroMeleeView *)&hero_us)->xC0C == 0 && 11.0f < ((VidcomicHeroMeleeView *)&hero_us)->xC18
        && ((VidcomicHeroMeleeView *)&hero_us)->xC18 < 19.0f) {
        vidcomic_ball_damage(((VidcomicHeroMeleeView *)&hero_us)->x25C0, &v, 0, 0, 0, 0, ((VidcomicHeroMeleeView *)&hero_us)->x1AE4, 0.75f);
    }
    if (((VidcomicHeroMeleeView *)&hero_us)->x25CC == 2 && ((VidcomicHeroMeleeView *)&hero_us)->x25C0[0x43] == 0x3A
        && 27.5f <= ((VidcomicHeroMeleeView *)&hero_us)->xC18 && ((VidcomicHeroMeleeView *)&hero_us)->xC0C == 0) {
        hero_anim_set(0x2D, 0, 7.0f);
    }
    if (((VidcomicHeroMeleeView *)&hero_us)->x25CC == 0 && ((VidcomicHeroMeleeView *)&hero_us)->x25C0[0x43] == 0x3A
        && (((VidcomicHeroMeleeView *)&hero_us)->xC08 & 2)) {
        hero_anim_set(vidcomic_armed_sequence(1), 0, 5.0f);
    }
    if (((VidcomicHeroMeleeView *)&hero_us)->x25C0[0x43] != 0x3A) {
        ((VidcomicHeroMeleeView *)&hero_us)->x1B3C = 0;
    }
}
/* localdecomp:end func_L30_004E2FD8 */
