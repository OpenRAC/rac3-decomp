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
} VidcomicAimHeroView;

extern VidcomicAimHeroView hero;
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

typedef struct VidcomicFidgetHeroView {
    u8 pad0[0x208];
    s16 h208;
    u8 pad20A[0x1B08 - 0x20A];
    s32 w1B08;
} VidcomicFidgetHeroView;
typedef struct VidcomicFidgetSlot {
    u8 pad0[0x58];
    f32 rate;
    u8 pad5C[4];
    s32 busy;
    u8 pad64[0xC];
} VidcomicFidgetSlot;

/* localdecomp:start func_L30_004E6988 */
/* Returns the aim angle in radians of the vid-comic hero's current aiming sequence (0, +-pi/4 or
   +-pi/2, only in state 0xA3), mirrored when he faces the other way. */
f32 vidcomic_aim_angle(void) {
    s32 sequence = hero.p25C0[0x43];
    f32 angle = 0.0f;
    if (hero.w25C4 == 0xA3) {
        if ((u32)(sequence - 0x11) < 3) {
            angle = 1.5707964f;
        }
        if ((u32)(sequence - 0x14) < 3) {
            angle = 0.7853982f;
        }
        if ((u32)(sequence - 0x1A) < 3) {
            angle = -0.7853982f;
        }
        if ((u32)(sequence - 0x1D) < 3) {
            angle = -1.5707964f;
        }
    }
    if (*(u16 *)(hero.p25C0 + 0x34) & 0x8000) {
        angle = 3.1415927f - angle;
    }
    return angle;
}
/* localdecomp:end func_L30_004E6988 */
