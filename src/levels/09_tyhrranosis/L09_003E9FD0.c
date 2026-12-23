#include "common.h"

/* localdecomp:start func_L09_003E9FD0 */
#include "vu0.h"

extern u8 D_001A4BE0[];
extern u8 *D_001D52FC;
extern s32 D_L09_002D1E30[];
extern u8 *D_L09_001E009C;
extern f32 D_L09_001DF9D0;
__asm__(".extern D_L09_001DF2F0, 8");
extern s32 D_L09_001DF2F0[2];
__asm__(".extern D_L09_001DF300, 8");
extern s32 D_L09_001DF300[2];
__asm__(".extern D_L09_001DF310, 8");
extern s32 D_L09_001DF310[2];
__asm__(".extern D_L09_001DF320, 8");
extern s32 D_L09_001DF320[2];
extern f32 D_L09_001DF308;
extern f32 D_L09_001DF328;
extern s32 D_L09_001F2EC0[];
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L09_003EA810(u8 *);
extern s32 func_L01_004561B8(void *);
extern void func_L01_004AA760(s32, void *);
extern void func_L01_00445188(u8 *, u8);
extern s32 func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00511A40(void *, s32, f32);
extern s32 func_L01_00511A98(void);
extern void func_L01_003E8BD0(s32, s32, f32, f32);
extern void func_L01_00511AE8(void);
extern void func_L09_005164C0(s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_0038CB00(void *);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_L01_0042B068(s32, s32);
extern f32 func_003C3BE8(f32, f32, f32);
extern void func_003C4DA8(void *, void *, void *, void *);

/* Update for a lift that moves 10 units with a cosine ease. At one end a message offers to use
   it and the triangle button walks the hero into place; rides change the loaded level chunk,
   with a fade (probably) driven by D_L09_001DF9D0. */
void func_L09_003E9FD0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 movement;
    u8 *hero_base;

    func_L09_003EA810(moby);
    switch (moby[0x20]) {
    case 1:
        if (func_L01_004561B8(moby)) {
            func_L01_004AA760(0, moby);
            func_L01_00445188(moby, 0);
        }
        {
        s32 phase = moby[0xBC];
        s16 y = phase;
        u8 b;
        if (phase == 0 && D_001A4BE0[0x25E4] == 0 && *(s16 *)(D_001A4BE0 + 0x288C) == 0
            && *(u8 **)(D_001A4BE0 + 0x35C) == moby && *(s32 *)(D_001A4BE0 + 0x360) >= 2) {
            func_L01_00452560(0, 9, 0x11EA, 1, 0, 0, 0);
            if (D_L09_002D1E30[0] == 9 && (*(s32 *)(D_001D52FC + 0x1A4) & 0x10)) {
                func_L01_00445188(D_L09_001E009C + (*(s32 *)(pvars + 0x78) << 8), 1);
                func_L01_00511A40(moby + 0x10, 0, D_L09_001DF328);
                func_L01_00445188(moby, 1);
            }
        } else if ((b = y) == 1) {
            if (func_L01_00511A98() == 2) {
                func_L01_003E8BD0(0, 0, 2.5f, 0.003f);
                func_L01_00511AE8();
                func_L09_005164C0(0x74, 1);
                func_L01_004450F0(moby, 2, -1);
            } else if (moby[0xBC] == b) {
                if (func_L01_00511A98()) {
                    func_L01_003E8BD0(0, 0, 2.5f, 0.003f);
                }
            }
        }
        }
        if (D_L09_001F2EC0[0] == 1) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            *(s16 *)(pvars + 0x74) = 150;
            *(f32 *)(pvars + 0x70) = 0.006666667f;
            func_003A52A0(0, 4, moby);
        }
        if (func_0038CB00(pvars + 0x74)) {
            if (D_L09_001F2EC0[0] != 1) {
                func_L01_004F50C8(D_L09_001DF310, D_L09_001DF320, 0x74, 1);
                D_L09_001DF9D0 = 1.5f;
                func_L01_0042B068(1, 0);
            }
            func_L01_004450F0(moby, 3, -1);
        } else {
            *(f32 *)(moby + 0x18) = func_003C3BE8(*(f32 *)(pvars + 0x7C) + 10.0f, *(f32 *)(pvars + 0x7C),
                                                (f32)*(s16 *)(pvars + 0x74) * *(f32 *)(pvars + 0x70));
            func_L01_003E8BD0(0, 0, 2.5f, 0.003f);
            if (*(s16 *)(pvars + 0x74) < 50) {
                D_L09_001DF9D0 += 0.060000002f;
                if (D_L09_001DF9D0 >= 1.0f) {
                    D_L09_001DF9D0 = 1.0f;
                }
            }
        }
        break;
    case 3:
        if (func_L01_004561B8(moby)) {
            func_L01_004AA760(0, moby);
            func_L01_00445188(moby, 0);
        }
        hero_base = D_001A4BE0;
        if ((*(u8 **)(hero_base + 0x35C) == moby && *(s32 *)(hero_base + 0x360) >= 2)
            || D_L09_001F2EC0[0] == 2) {
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            *(s16 *)(pvars + 0x74) = 150;
            *(f32 *)(pvars + 0x70) = 0.006666667f;
            func_003A52A0(0, 4, moby);
        }
        if (func_0038CB00(pvars + 0x74)) {
            if (moby[0xBC] == 1) {
                func_L09_005164C0(0, 1);
            }
            func_L01_004450F0(moby, 1, -1);
        } else {
            *(f32 *)(moby + 0x18) = func_003C3BE8(*(f32 *)(pvars + 0x7C), *(f32 *)(pvars + 0x7C) + 10.0f,
                                                (f32)*(s16 *)(pvars + 0x74) * *(f32 *)(pvars + 0x70));
            if (*(s16 *)(pvars + 0x74) < 0x85) {
                D_L09_001DF9D0 -= 0.060000002f;
                if (D_L09_001DF9D0 <= 0.0f) {
                    D_L09_001DF9D0 = 0.0f;
                }
            }
        }
        break;
    case 5:
        if (func_L01_004561B8(moby)) {
            func_L01_004AA760(0, moby);
            func_L01_00445188(moby, 0);
        }
        hero_base = D_001A4BE0;
        if ((*(u8 **)(hero_base + 0x35C) == moby && *(s32 *)(hero_base + 0x360) >= 2)
            || D_L09_001F2EC0[0] == 1) {
            func_L01_004450F0(moby, 6, -1);
        }
        break;
    case 6:
        if (func_L01_004561B8(moby)) {
            *(s16 *)(pvars + 0x74) = 150;
            *(f32 *)(pvars + 0x70) = 0.006666667f;
            func_003A52A0(0, 4, moby);
        }
        if (func_0038CB00(pvars + 0x74)) {
            if (moby[0xBC] == 1) {
                func_L09_005164C0(0, 1);
            }
            func_L01_004450F0(moby, 7, -1);
        } else {
            *(f32 *)(moby + 0x18) = func_003C3BE8(*(f32 *)(pvars + 0x7C), *(f32 *)(pvars + 0x7C) - 10.0f,
                                                (f32)*(s16 *)(pvars + 0x74) * *(f32 *)(pvars + 0x70));
            if (*(s16 *)(pvars + 0x74) < 0x85) {
                D_L09_001DF9D0 -= 0.060000002f;
                if (D_L09_001DF9D0 <= 0.0f) {
                    D_L09_001DF9D0 = 0.0f;
                }
            }
        }
        break;
    case 7:
        if (func_L01_004561B8(moby)) {
            func_L01_004AA760(0, moby);
            func_L01_00445188(moby, 0);
        }
        {
        s32 phase = moby[0xBC];
        s16 y = phase;
        u8 b;
        if (phase == 0 && D_001A4BE0[0x25E4] == 0 && *(s16 *)(D_001A4BE0 + 0x288C) == 0
            && *(u8 **)(D_001A4BE0 + 0x35C) == moby && *(s32 *)(D_001A4BE0 + 0x360) >= 2) {
            func_L01_00452560(0, 9, 0x11EB, 1, 0, 0, 0);
            if (D_L09_002D1E30[0] == 9 && (*(s32 *)(D_001D52FC + 0x1A4) & 0x10)) {
                func_L01_00445188(D_L09_001E009C + (*(s32 *)(pvars + 0x78) << 8), 1);
                func_L01_00511A40(moby + 0x10, 0, D_L09_001DF308);
                func_L01_00445188(moby, 1);
            }
        } else if ((b = y) == 1) {
            if (func_L01_00511A98() == 2) {
                func_L01_003E8BD0(0, 0, 2.5f, 0.003f);
                func_L01_00511AE8();
                func_L09_005164C0(0x74, 1);
                func_L01_004450F0(moby, 8, -1);
            } else if (moby[0xBC] == b) {
                if (func_L01_00511A98()) {
                    func_L01_003E8BD0(0, 0, 2.5f, 0.003f);
                }
            }
        }
        }
        if (D_L09_001F2EC0[0] == 2) {
            func_L01_004450F0(moby, 8, -1);
        }
        break;
    case 8:
        if (func_L01_004561B8(moby)) {
            *(s16 *)(pvars + 0x74) = 150;
            *(f32 *)(pvars + 0x70) = 0.006666667f;
            func_003A52A0(0, 4, moby);
        }
        if (func_0038CB00(pvars + 0x74)) {
            if (D_L09_001F2EC0[0] != 2 && D_L09_001F2EC0[0] != 0) {
                func_L01_004F50C8(D_L09_001DF2F0, D_L09_001DF300, 0x74, 1);
                D_L09_001DF9D0 = 1.5f;
                func_L01_0042B068(2, 0);
            }
            func_L01_004450F0(moby, 5, -1);
        } else {
            *(f32 *)(moby + 0x18) = func_003C3BE8(*(f32 *)(pvars + 0x7C) - 10.0f, *(f32 *)(pvars + 0x7C),
                                                (f32)*(s16 *)(pvars + 0x74) * *(f32 *)(pvars + 0x70));
            func_L01_003E8BD0(0, 0, 2.5f, 0.003f);
            if (*(s16 *)(pvars + 0x74) < 50) {
                D_L09_001DF9D0 += 0.060000002f;
                if (D_L09_001DF9D0 >= 1.0f) {
                    D_L09_001DF9D0 = 1.0f;
                }
            }
        }
        break;
    }
    vec_sub_ba(&movement, moby + 0x10, pvars + 0x80);
    func_003C4DA8(pvars + 0x30, &movement, moby + 0xF0, moby + 0xF0);
    *(vu0_v4 *)(pvars + 0x80) = *(vu0_v4 *)(moby + 0x10);
}
/* localdecomp:end func_L09_003E9FD0 */
