#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef struct VidcomicHeroWeaponView {
    u8 pad0[0x1B04];
    s32 x1B04;
    u8 pad1[0x1B24 - 0x1B08];
    u8 *x1B24;
    u8 pad2[0x25C0 - 0x1B28];
    u8 *x25C0;
} VidcomicHeroWeaponView;

typedef struct {
    u8 pad0[0x25C0];
    u8 *p25C0;
    s32 w25C4;
} VidcomicHeroStateView;

extern VidcomicHeroStateView hero;
extern u8 *moby_spawn(s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void hero_change_state_vidcomic(s32, s32);

typedef struct {
    u8 pad0[0x43];
    u8 b43;
} VidcomicRecoilBody;
typedef struct {
    u8 pad0[0xC08];
    s32 w_C08;
    u8 pad1[0x1AC0 - 0xC0C];
    s32 w_1AC0;
    u8 pad2[0x25C0 - 0x1AC4];
    VidcomicRecoilBody *p_25C0;
    s32 w_25C4;
    u8 pad3[0x25CC - 0x25C8];
    s32 w_25CC;
    u8 pad4[0x25E9 - 0x25D0];
    u8 b_25E9;
    u8 pad5[0x25EB - 0x25EA];
    u8 b_25EB;
} VidcomicHeroRecoilView;

/* localdecomp:start func_L30_004E5158 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_004E5158;
typedef struct {
    u8 pad0[0x34]; u16 h34;
    u8 pad1[0x42 - 0x36]; u8 b42; u8 b43;
} VidcomicMeleeBody;
typedef struct {
    u8 pad0[0x84]; f32 f84;
    u8 pad1[0xBDC - 0x88]; s16 hBDC;
    u8 pad2[0xC0C - 0xBDE]; s32 wC0C;
    u8 pad3[0xC18 - 0xC10]; f32 fC18;
    u8 pad4[0x1AC0 - 0xC1C]; u8 *p1AC0;
    u8 pad5[0x1ACC - 0x1AC4]; f32 f1ACC;
    u8 pad6[0x1AE0 - 0x1AD0]; f32 f1AE0[4];
    u8 pad7[0x25C0 - 0x1AF0]; VidcomicMeleeBody *p25C0;
    s32 w25C4;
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

/* Runs the hit of the vid-comic hero's melee attack while he is in state 0x9D (or the object at
   hero +0x1AC0 has 0x21 at +0x23): plays sound 7 on a cue frame and, while the animation frame
   is inside the attack row's window, damages what is at the point beside his hand. */
void vidcomic_melee_hit(void) {
    V4_004E5158 hand_pos;
    V4_004E5158 hit_pos;
    V4_004E5158 offset;
    s32 holding_item = 0;
    s32 hand_point;
    f32 anim_frame;
    f32 offset_length;

    if (((VidcomicMeleeHeroView *)&hero)->p1AC0 != 0) {
        holding_item = ((VidcomicMeleeHeroView *)&hero)->p1AC0[0x23] == 0x21;
    }
    if (((VidcomicMeleeHeroView *)&hero)->w25C4 != 0x9D && !holding_item) {
        return;
    }
    if (((VidcomicMeleeHeroView *)&hero)->hBDC == 1 || ((VidcomicMeleeHeroView *)&hero)->hBDC == 3) {
        hand_point = 1;
    } else {
        hand_point = 0;
    }
    moby_point_position(((VidcomicMeleeHeroView *)&hero)->p25C0, hand_point, &hand_pos);
    anim_frame = ((VidcomicMeleeHeroView *)&hero)->fC18;
    if (holding_item) {
        anim_frame = ((VidcomicMeleeHeroView *)&hero)->f1ACC;
    }
    moby_point_position(((VidcomicMeleeHeroView *)&hero)->p25C0, hand_point, &hit_pos);
    if (((VidcomicMeleeHeroView *)&hero)->hBDC == 2) {
        offset_length = -0.5f;
    } else {
        offset_length = -0.2f;
    }
    vec_set_length(&offset, &hero, offset_length);
    vec_add_ab(&hit_pos, &hit_pos, &offset);
    hit_pos.y = ((VidcomicMeleeHeroView *)&hero)->f84;
    if (anim_frame_crossed(D_001DBF80_sda[((VidcomicMeleeHeroView *)&hero)->hBDC]) != 0
        && ((VidcomicMeleeHeroView *)&hero)->p25C0->b42 == ((VidcomicMeleeHeroView *)&hero)->p25C0->b43) {
        hero_play_sound(7, 0);
    }
    if (((VidcomicMeleeHeroView *)&hero)->wC0C == 0) {
        if (D_001DBF80_sda[((VidcomicMeleeHeroView *)&hero)->hBDC] <= anim_frame && anim_frame <= D_001DBF90_sda[((VidcomicMeleeHeroView *)&hero)->hBDC]) {
            V4_004E5158 up = { 1.0f };

            up.w = 1.0f;
            if (((VidcomicMeleeHeroView *)&hero)->p25C0->h34 & 0x8000) {
                vec_scale(&up, &up, -1.0f);
            }
            vidcomic_ball_damage(((VidcomicMeleeHeroView *)&hero)->p25C0, &up, 0, -1, (s32)&hit_pos, 0,
                              ((VidcomicMeleeHeroView *)&hero)->f1AE0[((VidcomicMeleeHeroView *)&hero)->hBDC], D_001DBF70_sda[((VidcomicMeleeHeroView *)&hero)->hBDC]);
        }
    }
}
/* localdecomp:end func_L30_004E5158 */
