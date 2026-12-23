#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_stand_transitions.h"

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

/* localdecomp:start func_L04_00512970 */
extern HeroStandView hero;
extern u8 D_1A4D40[];
extern s32 hero_walk_seq4_start_keyframe_marcadia;
extern u8 *hero_pad;

extern void hero_stick_move(s32, f32);
extern s32 pad_button_for(s32, s32);
extern s32 hero_change_state_marcadia(s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void hero_queue_sequence(s32, s32);
extern s32 hero_idle_anim(s32);
extern void vec_clamp_length(void *, f32);

/* Ground movement checks for the standing hero: changes to the state for a button press, stick
   movement or sliding speed, and otherwise picks the idle state and animation. */
void hero_stand_transitions(void) {
    hero.reset = 0;
    hero_stick_move(0, 1.0f);
    if (*(s32 *)(hero_pad + 0x1A0) & pad_button_for(8, 0)) {
        hero_change_state_marcadia(4, 0);
        hero_anim_set(0xD, 2, -2.0f);
        hero_queue_sequence(3, 0x12);
        return;
    }
    if (0.3f < hero.timer && hero.flag_1e0 == 0) {
        if (hero.flag_1474 != 0 || hero.flag_25ea != 0) {
            hero_change_state_marcadia(2, 1);
        } else {
            s32 blend_frames;
            if (!hero_change_state_marcadia(2, 0)) return;
            hero.frame = 1;
            blend_frames = 7;
            if (hero.level_46c > 4) blend_frames = 12;
            hero_anim_set(4, hero_walk_seq4_start_keyframe_marcadia, (f32)blend_frames);
            hero.flag_3ee = 1;
        }
        return;
    }
    if ((0.060000002f < hero.speed_178 && hero.level_46c > 2) || hero.mode == 0x10) {
        if (hero_change_state_marcadia(3, 0)) {
            hero_anim_set(5, 0, -1.0f);
            vec_clamp_length(D_1A4D40, 0.10000001f);
        }
        return;
    }
    if (hero.level_46c < 11 && (hero.flags_c08 & 2) == 0) return;
    if (!hero_change_state_marcadia(0, 0)) return;
    if (hero_idle_anim(0) == 0x4A) {
        hero_anim_set(hero_idle_anim(0), 0, 12.0f);
    } else if (hero.flags_c08 & 2) {
        hero_anim_set(hero_idle_anim(0), 0, -2.0f);
    }
}
/* localdecomp:end func_L04_00512970 */
