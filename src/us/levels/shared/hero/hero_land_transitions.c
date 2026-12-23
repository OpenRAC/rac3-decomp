#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00506BB0 (src/levels/shared/L01_005063E8.c). */
#include "common.h"
typedef struct {
    u8 pad0[0x1A0];
    u32 held;
    s32 pressed;
    u8 pad1A8[0x1B8 - 0x1A8];
    s32 released;
} HeroPad;
extern u8 hero_us[];
extern void hero_anim_set(s32, s32, f32);
extern u8 hero_us[];
extern u8 hero_us[];

/* localdecomp:start func_L01_00502C58 */
typedef struct {
    u8 pad0[0x160];
    f32 f160;                      /* 0x160 */
    u8 pad164[0x174 - 0x164];
    f32 f174;                      /* 0x174 */
    f32 f178;                      /* 0x178 */
    u8 pad17C[0x1E0 - 0x17C];
    s16 h1E0;                      /* 0x1E0 */
    u8 pad1E2[0x3EE - 0x1E2];
    u8 b3EE;                       /* 0x3EE */
    u8 pad3EF[0x46C - 0x3EF];
    u8 b46C;                       /* 0x46C */
    u8 pad46D[0xC08 - 0x46D];
    u32 anim_flags;                /* 0xC08 */
    u8 padC0C[0x1474 - 0xC0C];
    u8 b1474;                      /* 0x1474 */
    u8 pad1475[0x25C4 - 0x1475];
    s32 state;                     /* 0x25C4 */
    s32 f25C8;                     /* 0x25C8 */
    u8 pad25CC[0x25EA - 0x25CC];
    u8 b25EA;                      /* 0x25EA */
    u8 pad25EB[0x280C - 0x25EB];
    s32 f280C;                     /* 0x280C */
    u8 pad2810[0x2838 - 0x2810];
    f32 stick_mag;                 /* 0x2838 */
} HeroLanding;
extern void func_L01_004EAA78_00502C58(s32, f32);
extern void hero_anim_set(s32, s32, f32);
extern void hero_queue_sequence(s32, s32);
extern void func_003BF640(void *, f32);
extern s32 func_L01_004DC0D0_00502C58(s32);
extern s32 hero_land_run_start_keyframe_us;
extern HeroPad *hero_pad_us;
extern s32 func_0039E928(s32, s32);
extern void func_L01_004FC518_00502C58(s32, s32);

void hero_land_transitions(void) {
    ((HeroLanding *)hero_us)->f280C = 0;
    if (((HeroLanding *)hero_us)->b1474 != 0 && 0.00833333377f < ((HeroLanding *)hero_us)->f174) {
        func_L01_004FC518_00502C58(0x2E, 1);
        return;
    }
    func_L01_004EAA78_00502C58(0, 1.0f);
    if (hero_pad_us->held & func_0039E928(8, 0)) {
        func_L01_004FC518_00502C58(4, 0);
        hero_anim_set(13, 2, -2.0f);
        hero_queue_sequence(3, 18);
        return;
    }
    if (0.3f < ((HeroLanding *)hero_us)->stick_mag && ((HeroLanding *)hero_us)->h1E0 == 0) {
        if (((HeroLanding *)hero_us)->b1474 != 0 || ((HeroLanding *)hero_us)->b25EA != 0) {
            func_L01_004FC518_00502C58(2, 1);
            return;
        }
        if (((s32 (*)(s32, s32))func_L01_004FC518_00502C58)(2, 0)) {
            s32 frames = ((HeroLanding *)hero_us)->b46C >= 6 ? 14 : 8;
            ((HeroLanding *)hero_us)->f25C8 = 1;
            hero_anim_set(4, hero_land_run_start_keyframe_us, frames);
            ((HeroLanding *)hero_us)->b3EE = 1;
        }
        return;
    }
    if ((0.0500000045f < ((HeroLanding *)hero_us)->f178 && ((HeroLanding *)hero_us)->b46C >= 4)
        || ((HeroLanding *)hero_us)->state == 16) {
        if (((s32 (*)(s32, s32))func_L01_004FC518_00502C58)(3, 0)) {
            hero_anim_set(5, 0, -1.0f);
            func_003BF640(&((HeroLanding *)hero_us)->f160, 0.0833333358f);
        }
        return;
    }
    if (((HeroLanding *)hero_us)->b46C < 13 && !(((HeroLanding *)hero_us)->anim_flags & 2)) {
        return;
    }
    if (!((s32 (*)(s32, s32))func_L01_004FC518_00502C58)(0, 0)) {
        return;
    }
    if (func_L01_004DC0D0_00502C58(0) == 0x4A) {
        hero_anim_set(func_L01_004DC0D0_00502C58(0), 0, 15.0f);
        return;
    }
    if (((HeroLanding *)hero_us)->anim_flags & 2) {
        hero_anim_set(func_L01_004DC0D0_00502C58(0), 0, -2.0f);
    }
}
/* localdecomp:end func_L01_00502C58 */
