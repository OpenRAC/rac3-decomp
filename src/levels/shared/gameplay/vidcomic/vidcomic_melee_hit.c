#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"


extern struct Hero hero;


/* localdecomp:start func_L30_004E5158 */
#include "vu0.h"
typedef struct {
    /* 0x0000 */ u8 pad0[0x84];
    /* 0x0084 */ f32 unk_84;
    /* 0x0088 */ u8 pad1[0xBDC - 0x88];
    /* 0x0BDC */ s16 attack_record;
    /* 0x0BDE */ u8 pad2[0xC0C - 0xBDE];
    /* 0x0C0C */ s32 anim_changing;
    /* 0x0C10 */ u8 pad3[0xC18 - 0xC10];
    /* 0x0C18 */ f32 anim_frame;
    /* 0x0C1C */ u8 pad4[0x1AC0 - 0xC1C];
    /* 0x1AC0 */ u8 *unk_1AC0;
    /* 0x1AC4 */ u8 pad5[0x1ACC - 0x1AC4];
    /* 0x1ACC */ f32 unk_1ACC;
    /* 0x1AD0 */ u8 pad6[0x1AE0 - 0x1AD0];
    /* 0x1AE0 */ f32 unk_1AE0[4];
    /* 0x1AF0 */ u8 pad7[0x25C0 - 0x1AF0];
    /* 0x25C0 */ struct Moby *body_moby;
    /* 0x25C4 */ s32 state;
} VidcomicMeleeHeroView;
extern f32 D_001DBF70_sda[] __attribute__((section(".sdata")));
extern f32 D_001DBF80_sda[] __attribute__((section(".sdata")));
extern f32 D_001DBF90_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DBF70_sda, 8");
__asm__(".extern D_001DBF80_sda, 8");
__asm__(".extern D_001DBF90_sda, 8");
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern s32 anim_frame_crossed(f32);
extern s32 hero_play_sound(s32, s32);
extern void vidcomic_ball_damage(void *, void *, s32, s32, s32, s32, f32, f32);

/*
 * Runs the hit of the vid-comic hero's melee attack while he is in state 0x9D (or the object at
 * hero +0x1AC0 has 0x21): plays sound 7 on a cue frame and, while the animation frame is inside
 * the attack row's window, damages what is at the point beside his hand.
 */
void vidcomic_melee_hit(void) {
    vu0_v4 hand_pos;
    vu0_v4 hit_pos;
    vu0_v4 offset;
    s32 holding_item = 0;
    s32 hand_point;
    f32 anim_frame;
    f32 offset_length;

    if (((VidcomicMeleeHeroView *)&(*(struct Hero *)&hero))->unk_1AC0 != 0) {
        holding_item = ((VidcomicMeleeHeroView *)&(*(struct Hero *)&hero))->unk_1AC0[0x23] == 0x21;
    }
    if (hero.state != 0x9D && !holding_item) {
        return;
    }
    if (hero.attack_record == 1 || hero.attack_record == 3) {
        hand_point = 1;
    } else {
        hand_point = 0;
    }
    moby_point_position(hero.body_moby, hand_point, &hand_pos);
    anim_frame = hero.anim_frame;
    if (holding_item) {
        anim_frame = hero.anim_layers[1].anim_frame;
    }
    moby_point_position(hero.body_moby, hand_point, &hit_pos);
    if (hero.attack_record == 2) {
        offset_length = -0.5f;
    } else {
        offset_length = -0.2f;
    }
    vec_set_length(&offset, &hero, offset_length);
    vec_add_ab(&hit_pos, &hit_pos, &offset);
    hit_pos.y = hero.pos.y;
    if (anim_frame_crossed(D_001DBF80_sda[hero.attack_record]) != 0
        && ((struct Moby *)hero.body_moby)->prev_seq == ((struct Moby *)hero.body_moby)->cur_seq) {
        hero_play_sound(7, 0);
    }
    if (hero.anim_changing == 0) {
        if (D_001DBF80_sda[hero.attack_record] <= anim_frame && anim_frame <= D_001DBF90_sda[hero.attack_record]) {
            vu0_v4 up = { 1.0f };

            up.w = 1.0f;
            if (((struct Moby *)hero.body_moby)->mode_flags & 0x8000) {
                vec_scale(&up, &up, -1.0f);
            }
            vidcomic_ball_damage(hero.body_moby, &up, 0, -1, (s32)&hit_pos, 0,
                              (&hero.unk_1AE0)[hero.attack_record], D_001DBF70_sda[hero.attack_record]);
        }
    }
}
/* localdecomp:end func_L30_004E5158 */
