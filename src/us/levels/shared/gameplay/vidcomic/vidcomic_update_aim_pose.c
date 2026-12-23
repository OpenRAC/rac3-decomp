#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L30_004E5410 (src/levels/shared/L30_004E5370.c) */
typedef struct {
    u8 pad0[0x25C0];
    u8 *p25C0;
    s32 w25C4;
} VidcomicHeroStateView;
extern VidcomicHeroStateView hero_us;
extern void hero_anim_set(s32, s32, f32);

/* localdecomp:start func_L30_004E1510 */
#include "vu0.h"
/* log: (s32)`round_to_places`(...) switch; -4 passed through an s32 local (retail converts it
 * at run time with cvt.s.w; a literal folds to lui 0xc080); fabs_asm (not __builtin_fabsf)
 * fixes the f2260/f2264 load order -> MATCH. */
typedef struct {
    u8 pad0[0x43];
    u8 b43;
} VidcomicAimBody;

typedef struct {
    u8 pad0[0xC08];
    s32 wC08;
    u8 pad1[0x1B24 - 0xC0C];
    void *p1B24;
    u8 pad2[0x2260 - 0x1B28];
    f32 f2260;
    f32 f2264;
    u8 pad3[0x25C0 - 0x2268];
    VidcomicAimBody *p25C0;
    u8 pad4[0x2838 - 0x25C4];
    f32 f2838;
} VidcomicHeroAimView;

extern u8 *hero_pad_us;
extern f32 func_00388A28(f32, f32);
extern f32 round_to_places(s32, f32);

/* Chooses the hero's animation from the stick direction (atan2 of the two stick values in 45-degree
 * steps) and starts it with hero_anim_set, or the idle animation 0x10 when there is little input. */
void vidcomic_update_aim_pose_us(void) {
    f32 v[2];
    s32 anim;
    s32 cur;
    s32 blend = -4;

    if ((((VidcomicHeroAimView *)&hero_us)->f2838 < 0.2f && !(*(s32 *)(hero_pad_us + 0x1A0) & 0x20))
        || ((VidcomicHeroAimView *)&hero_us)->p1B24 == 0) {
        if (((VidcomicHeroAimView *)&hero_us)->p25C0->b43 != 0x10) {
            hero_anim_set(0x10, 0, 7.0f);
        }
        return;
    }
    anim = 0x17;
    v[0] = fabs_asm(((VidcomicHeroAimView *)&hero_us)->f2260);
    v[1] = ((VidcomicHeroAimView *)&hero_us)->f2264;
    switch ((s32)round_to_places(0, func_00388A28(v[0], v[1]) / 0.7853982f)) {
    case -1:
        anim = 0x1A;
        break;
    case 1:
        anim = 0x14;
        break;
    case 2:
        anim = 0x11;
        break;
    case -2:
        anim = 0x1D;
        break;
    }
    cur = ((VidcomicHeroAimView *)&hero_us)->p25C0->b43;
    if (cur == anim) {
        return;
    }
    if (!(((VidcomicHeroAimView *)&hero_us)->wC08 & 2) && (u32)(cur - 0x11) < 0xF) {
        return;
    }
    hero_anim_set(anim, 0, blend);
}
/* localdecomp:end func_L30_004E1510 */
