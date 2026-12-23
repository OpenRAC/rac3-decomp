#include "common.h"

/* localdecomp:start func_L02_00313B38 */
typedef struct { u8 pad0[0x20]; u8 state; u8 pad21[0xF]; u8 f30; u8 pad31[0x37]; void *p; } A_313B38;
typedef struct { s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34; f32 f38; s32 f3C, f40, f44, f48, f4C, f50, f54, f58; } P_313B38;
typedef int u128_t __attribute__((mode(TI)));

typedef struct { u16 h0; u8 pad2[0x16]; u16 h18; u8 pad1A[0x16]; u16 h30; u8 pad32[0xA]; u16 h3C; u8 pad3E[0x15A]; u16 h198; u8 pad19A[0x3A]; u16 h1D4; } T7C10_313B38;
typedef struct { u8 pad0[0xD8]; u16 hD8; u8 padDA[0x6]; u32 wE0; u8 padE4[0x24]; u16 h108; u8 pad10A[0x2]; u32 w10C; u8 pad110[0x60]; u32 w170; u8 pad174[0x30]; u16 h1A4; u8 pad1A6[0x12]; u32 w1B8; u8 pad1BC[0x8]; u32 w1C4; u16 h1C8; u8 pad1CA[0xA]; u16 h1D4; u8 pad1D6[0x12]; u32 w1E8; u8 pad1EC[0x4]; u32 w1F0; u8 pad1F4[0x478]; u16 h66C; u8 pad66E[0xA]; u16 h678; u8 pad67A[0x9A]; u16 h714; u8 pad716[0x556]; u16 hC6C; u8 padC6E[0x6]; u32 wC74; u8 padC78[0x3E0]; u32 w1058; } T7E18_313B38;
typedef struct { u8 pad0[0x1298]; s32 w1298; u8 pad129C[0x12A8]; s32 w2544; } T4C60_313B38;
typedef struct { u8 pad0[0x25C4]; s32 w25C4; u8 pad25C8[0x288]; s32 w2850; } T4BE0_313B38;
extern T7C10_313B38 D_001A7C10;
__asm__(".extern D_001A7C10, 16");
extern T4C60_313B38 D_001A4C60;
__asm__(".extern D_001A4C60, 16");
extern T7E18_313B38 D_001A7E18;
__asm__(".extern D_001A7E18, 16");
extern T4BE0_313B38 D_001A4BE0;
__asm__(".extern D_001A4BE0, 16");
extern s32 D_001C5290[][16];
__asm__(".extern D_001C5290, 16");
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern s32 D_001D4C38;
__asm__(".extern D_001D4C38, 16");
extern s32 D_001D4C38_sda;
__asm__(".extern D_001D4C38_sda, 4");
extern u8 D_001D5570;
__asm__(".extern D_001D5570, 16");
extern f32 D_L02_001DFAC0;
__asm__(".extern D_L02_001DFAC0, 16");

extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_00382380(void *, s32, s32);
extern s32 func_L01_00513EF0(void);
extern void func_L01_0041A5B0(s32, s32);
extern s32 func_0038CAD0(void *);
extern s32 func_L02_003E71A8(void *, void *, f32);
extern void func_L01_00459C50(s32);

/* Update of the level 2 helper moby that watches which cuboid the hero is in and asks for the
   matching help messages (some only after two deaths in an area, or not too soon after the last
   time). It also probably awards skill point 1 for getting through a section without a tracked
   value dropping. */
void func_L02_00313B38(A_313B38 *moby) {
    P_313B38 *pvars = moby->p;
    s32 now;
    u32 last_shown;
    f32 bonus;
    f32 spot[4] __attribute__((aligned(16)));
    f32 tracked_total;

    switch (moby->state) {
    case 0:
        moby->f30 = 0xFF;
        pvars->f3C = 0;
        pvars->f54 = 0;
        pvars->f4C = 100;
        pvars->f50 = 150;
        pvars->f58 = 100;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (D_001A7C10.h3C < 2 && func_00382380(&D_001A4C60, pvars->f0, 0)) {
            if (pvars->f18 < 100) pvars->f18++;
            if (pvars->f18 > 0x32) {
                if (func_L01_00513EF0()) {
                    if (D_001A7E18.h66C == 0) func_L01_0041A5B0(0xCE0, 0x89);
                } else {
                    if (D_001A7E18.h1C8 == 0) func_L01_0041A5B0(0xB83, 0x26);
                }
            }
        }
        if (D_001A7C10.h30 < 2 && func_00382380(&D_001A4C60, pvars->f4, 0)) {
            if (func_L01_00513EF0()) {
                if (D_001A7E18.h678 == 0) func_L01_0041A5B0(0xCE1, 0x8A);
            } else {
                if (D_001A7E18.h1D4 == 0) func_L01_0041A5B0(0xB84, 0x27);
            }
        }
        if (D_001A7C10.h18 < 2 && func_00382380(&D_001A4C60, pvars->fC, 0)) {
            if (D_001A4C60.w1298 == 3) {
                if (!(D_001A7E18.w1058 & (1 << D_001D545C))) func_L01_0041A5B0(0x1863, 0x15C);
            } else {
                if (!(D_001A7E18.w1E8 & (1 << D_001D545C))) func_L01_0041A5B0(0xB85, 0x28);
            }
        }
        if (func_00382380(&D_001A4C60, pvars->f8, 0)) {
            if (func_0038CAD0(&pvars->f54)) {
                now = (D_001D4C38_sda * 5 + 2) / 6;
                last_shown = D_001A7E18.w10C;
                if ((u32)(now - last_shown) > 0x384 || last_shown == 0) func_L01_0041A5B0(0xB42, 0x16);
                else if (last_shown < now) D_001A7E18.w10C = now;
            }
        }
        if (func_00382380(&D_001A4C60, pvars->f10, 0)) {
            D_001A7E18.h108 = 0xFFFF;
            if (func_0038CAD0(&pvars->f4C)) {
                if (!(D_001A7E18.wE0 & (1 << D_001D545C_sda))) func_L01_0041A5B0(0xA49, 0x12);
            }
        }
        if (D_001A4BE0.w25C4 == 0x76) D_001A7E18.hD8 = 0xFFFF;
        if (func_00382380((u8 *)&D_001A4BE0 + 0x80, pvars->f28, 0)) {
            if (func_0038CAD0(&pvars->f50)) {
                if (!(D_001A7E18.wC74 & (1 << D_001D545C))) func_L01_0041A5B0(0x1407, 0x109);
            }
        }
        if (func_00382380(&D_001A4C60, pvars->fC, 0)) D_001A7E18.hC6C = 0xFFFF;
        func_00382380(&D_001A4C60, pvars->f40, 0);
        func_00382380(&D_001A4C60, pvars->f14, 0);
        if (D_001A7E18.h1A4 == 0 && D_001A4C60.w2544 != 0x65) func_0038CAD0(&pvars->f58);
        if (func_00382380(&D_001A4C60, pvars->f1C, 0) && (&D_001D5570)[3] == 0) {
            now = (D_001D4C38 * 5 + 2) / 6;
            last_shown = D_001A7E18.w1F0;
            if ((u32)(now - last_shown) > 0x384 || last_shown == 0) func_L01_0041A5B0(0xB86, 0x29);
            else if (last_shown < now) D_001A7E18.w1F0 = now;
        }
        if (D_001A7C10.h0 < 2 && func_00382380(&D_001A4C60, pvars->f20, 0)) {
            if (!(D_001A7E18.w1C4 & (1 << D_001D545C))) func_L01_0041A5B0(0xB82, 0x25);
        }
        if (D_001A7C10.h198 < 3 && func_00382380(&D_001A4C60, pvars->f24, 0) && !func_L01_00513EF0()) {
            if (!(D_001A7E18.w1B8 & (1 << D_001D545C))) func_L01_0041A5B0(0xB81, 0x24);
        }
        if (D_001C5290[D_001D545C][pvars->f44] == 2 || D_001C5290[D_001D545C][pvars->f48] == 2) {
            if (!(D_001A7E18.w170 & (1 << D_001D545C))) func_L01_0041A5B0(0xB7B, 0x1E);
        }
        *(u128_t *)spot = 0;
        spot[0] = 501.0f;
        spot[1] = 553.89f;
        spot[2] = 315.4f;
        if (func_L02_003E71A8(spot, &D_001A4C60, 7.0f)) {
            if (D_001A7E18.h714 == 0) {
                if (D_001A7C10.h1D4 == 0) {
                    func_L01_0041A5B0(0xCF0, 0x97);
                }
            }
        }
        bonus = D_L02_001DFAC0;
        tracked_total = (f32)D_001A4BE0.w2850 + bonus;
        if (!func_00382380((u8 *)&D_001A4BE0 + 0x80, pvars->f34, 0)) pvars->f3C = 0;
        if (pvars->f3C == 0) {
            if (func_00382380((u8 *)&D_001A4BE0 + 0x80, pvars->f2C, 0)) {
                pvars->f3C = 1;
                pvars->f38 = (f32)D_001A4BE0.w2850;
            }
        }
        if (pvars->f3C == 1) {
            if (pvars->f38 < tracked_total) pvars->f38 = tracked_total;
            else if (tracked_total < pvars->f38) pvars->f3C = -1;
            if (pvars->f3C == 1) {
                if (func_00382380(&D_001A4C60, pvars->f30, 0)) func_L01_00459C50(1);
            }
        }
    }
}
/* localdecomp:end func_L02_00313B38 */
