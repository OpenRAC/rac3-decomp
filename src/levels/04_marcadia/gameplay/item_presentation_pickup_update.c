#include "common.h"

/* localdecomp:start func_L04_003E3280 */
typedef int U128_3E3280 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_3E3280;

extern u8 D_001A4BE0[];
__asm__(".extern D_001A4BE0, 16");
extern u8 D_001A4C60[];
__asm__(".extern D_001A4C60, 16");
extern u8 D_001CCFD0[];
__asm__(".extern D_001CCFD0, 16");
extern u8 D_00142CB2[];
__asm__(".extern D_00142CB2, 16");
extern u8 *D_L04_001DFD9C;
__asm__(".extern D_L04_001DFD9C, 16");
extern u8 *D_L04_001DFDA0;
__asm__(".extern D_L04_001DFDA0, 16");
extern u8 *const D_L04_001DFDA0_003E3280;
__asm__(".extern D_L04_001DFDA0_003E3280, 16");
extern s32 D_L04_001DF75C;
__asm__(".extern D_L04_001DF75C, 16");
extern s32 D_L04_001DFB38;
__asm__(".extern D_L04_001DFB38, 16");
extern f32 D_001DF118_sda;
__asm__(".extern D_001DF118_sda, 4");
extern u8 *D_001DFDA0_sda;
__asm__(".extern D_001DFDA0_sda, 4");

extern void func_L04_003E3618(void *);
extern void func_L04_003E36B8(void *);
extern void func_L04_003E3978(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_L01_0040E570(void *, void *);
extern s32 func_L01_004561B8(void *);
extern void func_L01_004AA7E8(void *, s32);
extern void func_003A1798(void);
extern void func_003C2880(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_0038CB00(void *);
extern void func_L01_00419188(s32);
extern void func_L01_00451F60(s32, s32, s32);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_L01_003EB5E0(s32, s32);
extern void func_0039EC28(s32, s32);
extern void func_L01_0050FB40(s32, s32, f32);

/* Update of the pickup for item 0x12, removed at once if D_00142CB2 is set. It spins until the
   hero comes within 5 units, then plays the presentation with the One-Eyed Tyhrranoids hidden,
   and at its end gives the item, shows a message, puts the hero and camera back and removes
   itself. */
void func_L04_003E3280(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *other;
    u8 *busy;
    u16 flags;

    if (moby[0x20] == 0) {
        if (D_00142CB2[0] != 0) {
            func_003C2880(moby);
            return;
        }
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * D_001DF118_sda;
        *(U128_3E3280 *)pvars = *(U128_3E3280 *)(moby + 0x10);
        *(f32 *)(pvars + 0x14) = *(f32 *)(moby + 0xF8);
        func_L01_004450F0(moby, 1, -1);
    }

    switch (moby[0x20]) {
    case 1:
        *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), 0.09075713f);
        func_L04_003E3618(moby);
        if (func_L01_0040E570(D_001A4C60, moby + 0x10) < 25.0f) {
            func_L04_003E36B8(moby);
        }
        return;
    case 2: {
        u8 *hero_data;
        u8 *busy;
        if (func_L01_004561B8(moby) != 0) {
            other = D_L04_001DFD9C;
            while (other < D_L04_001DFDA0) {
                if (other != 0 && *(s16 *)(other + 0xAA) == 0x16BD) {
                    *(s32 *)(other + 0x98) = 0;
                    *(u16 *)(other + 0x34) = (*(u16 *)(other + 0x34) | 0x41) & 0xEFFF;
                    func_L01_004AA7E8(other, 1);
                }
                other += 0x100;
            }
        }
        busy = D_001CCFD0;
        if (*(s16 *)(busy + 0x76) == 0) {
            if (*(s16 *)(busy + 0x9E) == 3 && *(s16 *)(busy + 0x98) < 0x1B58) {
                func_003A1798();
            }
        }
        hero_data = D_001A4BE0;
        D_L04_001DFB38 = 1;
        *(s16 *)(hero_data + 0x1DC) = 3;
        func_L04_003E3978(moby);
        *(U128_3E3280 *)(moby + 0x10) = *(U128_3E3280 *)(hero_data + 0x80);
        *(U128_3E3280 *)(moby + 0xF0) = *(U128_3E3280 *)(hero_data + 0x90);
        if (*(s32 *)(hero_data + 0xC08) & 2) {
            func_L01_0050FB40(0, 0, 25.0f);
        }
        if (moby[0x42] != 1) {
            return;
        }
        if ((moby[0x60] & 2) == 0) {
            return;
        }
        if (moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, 0);
        }
        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) = *(u16 *)(moby + 0x34) | 1;
        func_L01_004450F0(moby, 3, -1);
        return;
    }
    case 3: {
        V4_3E3280 rotation;
        u8 *position;
        u8 *enemy;
        u8 *busy;
        if (func_0038CB00(pvars + 0x18) == 0) {
            return;
        }
        func_L01_00419188(0x12);
        func_L01_00451F60(0xAEF, -1, 1);
        do { D_L04_001DF75C = 0; } while (0);
        position = D_001A4C60 + 0x10;
        rotation = *(V4_3E3280 *)position;
        rotation.z = func_0038DAB8(rotation.z, 3.1415927f);
        func_L01_004F50C8(position - 0x10, &rotation, 0, 0);
        func_L01_003EB5E0(0, 0);
        func_0039EC28(0, -1);
        enemy = D_L04_001DFD9C;
        while (enemy < D_L04_001DFDA0_003E3280) {
            if (enemy != 0 && *(s16 *)(enemy + 0xAA) == 0x16BD) {
                flags = *(u16 *)(enemy + 0x34) & 0xFFBE;
                *(u16 *)(enemy + 0x34) = flags;
                busy = *(u8 **)(enemy + 0x24);
                flags = flags | (*(u16 *)(busy + 0x44) & 0x1000);
                *(u16 *)(enemy + 0x34) = flags;
                *(s32 *)(enemy + 0x98) = *(s32 *)(busy + 0x10);
            }
            enemy += 0x100;
        }
        func_003C2880(moby);
        return;
    }
    }
}
/* localdecomp:end func_L04_003E3280 */
