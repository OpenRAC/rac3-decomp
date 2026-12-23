#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

typedef struct {
    /* 0x000 */ u8 pad0[0x178];
    /* 0x178 */ f32 speed_178;
    /* 0x17C */ u8 pad1[0x1E0 - 0x17C];
    /* 0x1E0 */ s16 flag_1e0;
    /* 0x1E2 */ u8 pad2[0x3EE - 0x1E2];
    /* 0x3EE */ u8 flag_3ee;
    /* 0x3EF */ u8 pad3[0x46C - 0x3EF];
    /* 0x46C */ u8 level_46c;
    /* 0x46D */ u8 pad4[0xC08 - 0x46D];
    /* 0xC08 */ s32 flags_c08;
    /* 0xC0C */ u8 pad5[0x1474 - 0xC0C];
    /* 0x1474 */ u8 flag_1474;
    /* 0x1475 */ u8 pad6[0x25C4 - 0x1475];
    /* 0x25C4 */ s32 mode;
    /* 0x25C8 */ s32 frame;
    /* 0x25CC */ u8 pad7[0x25EA - 0x25CC];
    /* 0x25EA */ u8 flag_25ea;
    /* 0x25EB */ u8 pad8[0x280C - 0x25EB];
    /* 0x280C */ s32 reset;
    /* 0x2810 */ u8 pad9[0x2838 - 0x2810];
    /* 0x2838 */ f32 timer;
} HeroStandView;

/* localdecomp:start func_L04_0050E6F0 */
extern HeroStandView D_1A4BE0;
extern u8 D_1A4D40[];
extern s32 hero_walk_seq4_start_keyframe_marcadia_us;
extern u8 *hero_pad_us;

extern void hero_stick_move(s32, f32);
extern s32 func_0039E928(s32, s32);
extern s32 hero_change_state_marcadia_us(s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void hero_queue_sequence(s32, s32);
extern s32 hero_idle_anim(s32);
extern void func_003BF640(void *, f32);

/* Chooses what the hero does next from the game state (timer, speed, level, flags): queues one of
 * several actions via `hero_change_state_marcadia_us` and `hero_anim_set` with different amounts, or returns
 * without doing anything. */
void hero_stand_transitions(void) {
    D_1A4BE0.reset = 0;
    hero_stick_move(0, 1.0f);
    if (*(s32 *)(hero_pad_us + 0x1A0) & func_0039E928(8, 0)) {
        hero_change_state_marcadia_us(4, 0);
        hero_anim_set(0xD, 2, -2.0f);
        hero_queue_sequence(3, 0x12);
        return;
    }
    if (0.3f < D_1A4BE0.timer && D_1A4BE0.flag_1e0 == 0) {
        if (D_1A4BE0.flag_1474 != 0 || D_1A4BE0.flag_25ea != 0) {
            hero_change_state_marcadia_us(2, 1);
        } else {
            s32 amount;
            if (!hero_change_state_marcadia_us(2, 0)) return;
            D_1A4BE0.frame = 1;
            amount = 8;
            if (D_1A4BE0.level_46c > 5) amount = 14;
            hero_anim_set(4, hero_walk_seq4_start_keyframe_marcadia_us, (f32)amount);
            D_1A4BE0.flag_3ee = 1;
        }
        return;
    }
    if ((0.050000004f < D_1A4BE0.speed_178 && D_1A4BE0.level_46c > 3) || D_1A4BE0.mode == 0x10) {
        if (hero_change_state_marcadia_us(3, 0)) {
            hero_anim_set(5, 0, -1.0f);
            func_003BF640(D_1A4D40, 0.0833333358f);
        }
        return;
    }
    if (D_1A4BE0.level_46c < 13 && (D_1A4BE0.flags_c08 & 2) == 0) return;
    if (!hero_change_state_marcadia_us(0, 0)) return;
    if (hero_idle_anim(0) == 0x4A) {
        hero_anim_set(hero_idle_anim(0), 0, 15.0f);
    } else if (D_1A4BE0.flags_c08 & 2) {
        hero_anim_set(hero_idle_anim(0), 0, -2.0f);
    }
}
/* localdecomp:end func_L04_0050E6F0 */
