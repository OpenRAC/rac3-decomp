/* NTSC-U counterpart of func_L01_00506BB0 (src/levels/shared/L01_005063E8.c). */
#include "common.h"
typedef struct {
    u8 pad0[0x1A0];
    u32 held;
    s32 pressed;
    u8 pad1A8[0x1B8 - 0x1A8];
    s32 released;
} Pad_5075D8;
extern u8 D_001A4BE0[];
extern void func_L01_0050BB98(s32, s32, f32);
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];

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
} H_00506BB0;
extern void func_L01_004EAA78_00502C58(s32, f32);
extern void func_L01_0050BB98(s32, s32, f32);
extern void func_L01_0050BEE0(s32, s32);
extern void func_003BF640(void *, f32);
extern s32 func_L01_004DC0D0_00502C58(s32);
extern s32 D_L01_001DBE74;
extern Pad_5075D8 *D_001D52FC;
extern s32 func_0039E928(s32, s32);
extern void func_L01_004FC518_00502C58(s32, s32);

void func_L01_00502C58(void) {
    ((H_00506BB0 *)D_001A4BE0)->f280C = 0;
    if (((H_00506BB0 *)D_001A4BE0)->b1474 != 0 && 0.00833333377f < ((H_00506BB0 *)D_001A4BE0)->f174) {
        func_L01_004FC518_00502C58(0x2E, 1);
        return;
    }
    func_L01_004EAA78_00502C58(0, 1.0f);
    if (D_001D52FC->held & func_0039E928(8, 0)) {
        func_L01_004FC518_00502C58(4, 0);
        func_L01_0050BB98(13, 2, -2.0f);
        func_L01_0050BEE0(3, 18);
        return;
    }
    if (0.3f < ((H_00506BB0 *)D_001A4BE0)->stick_mag && ((H_00506BB0 *)D_001A4BE0)->h1E0 == 0) {
        if (((H_00506BB0 *)D_001A4BE0)->b1474 != 0 || ((H_00506BB0 *)D_001A4BE0)->b25EA != 0) {
            func_L01_004FC518_00502C58(2, 1);
            return;
        }
        if (((s32 (*)(s32, s32))func_L01_004FC518_00502C58)(2, 0)) {
            s32 frames = ((H_00506BB0 *)D_001A4BE0)->b46C >= 6 ? 14 : 8;
            ((H_00506BB0 *)D_001A4BE0)->f25C8 = 1;
            func_L01_0050BB98(4, D_L01_001DBE74, frames);
            ((H_00506BB0 *)D_001A4BE0)->b3EE = 1;
        }
        return;
    }
    if ((0.0500000045f < ((H_00506BB0 *)D_001A4BE0)->f178 && ((H_00506BB0 *)D_001A4BE0)->b46C >= 4)
        || ((H_00506BB0 *)D_001A4BE0)->state == 16) {
        if (((s32 (*)(s32, s32))func_L01_004FC518_00502C58)(3, 0)) {
            func_L01_0050BB98(5, 0, -1.0f);
            func_003BF640(&((H_00506BB0 *)D_001A4BE0)->f160, 0.0833333358f);
        }
        return;
    }
    if (((H_00506BB0 *)D_001A4BE0)->b46C < 13 && !(((H_00506BB0 *)D_001A4BE0)->anim_flags & 2)) {
        return;
    }
    if (!((s32 (*)(s32, s32))func_L01_004FC518_00502C58)(0, 0)) {
        return;
    }
    if (func_L01_004DC0D0_00502C58(0) == 0x4A) {
        func_L01_0050BB98(func_L01_004DC0D0_00502C58(0), 0, 15.0f);
        return;
    }
    if (((H_00506BB0 *)D_001A4BE0)->anim_flags & 2) {
        func_L01_0050BB98(func_L01_004DC0D0_00502C58(0), 0, -2.0f);
    }
}
/* localdecomp:end func_L01_00502C58 */
