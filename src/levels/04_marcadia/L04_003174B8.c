#include "common.h"

/* localdecomp:start func_L04_003174B8 */
typedef struct {
    s32 w00;
    s32 w04, w08, w0C, w10;
    s32 w14;
    s32 w18;
    s32 w1C;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2C;
    s32 w30;
    s32 w34;
    u8 *w38;
    s32 w3C, w40;
    s32 w44;
    s32 w48;
    s32 w4C;
    s32 w50;
    s32 w54;
    s32 w58;
    s32 w5C;
    s32 w60;
    s32 w64;
    s32 w68;
    s32 w6C;
    s32 w70;
    s32 w74;
} S_003174B8;

typedef struct {
    u16 h0;
    u16 h2;
    u32 w4;
    u32 w8;
} H_003174B8;

typedef struct {
    u8 pad0[0x1BC];
    u16 h1BC;
    u8 pad1BE[2];
    u32 w1C0;
    u32 w1C4;
} T7C10_003174B8;

typedef struct {
    u8 pad0[0x24];
    s32 w24;
    u8 pad28[0x6C - 0x28];
    s32 w6C;
    u8 pad70[0x76 - 0x70];
    s16 h76;
    u8 pad78[0x94 - 0x78];
    s32 w94;
    s16 h98;
    u8 pad9A[0x9E - 0x9A];
    s16 h9E;
} TCFD0_003174B8;

extern u8 D_001426E0[];
extern s32 D_00143964 __attribute__((section(".data")));
typedef struct {
    u8 pad0[0x25C4];
    s32 w25C4;
} T4BE0_003174B8;
extern T4BE0_003174B8 D_001A4BE0;
extern u8 D_001A4C60[];
extern T7C10_003174B8 D_001A7C10;
typedef struct { H_003174B8 s[0x1800]; } HS_003174B8;
extern HS_003174B8 D_001A7E18;
extern u8 D_001BBC40[];
extern TCFD0_003174B8 D_001CCFD0;
extern s32 D_001D4C38;
extern s32 D_001D545C;
extern s32 D_L04_001DF940;
extern u8 *D_L04_001DFD9C;
extern u8 *D_L04_001DFDA8;
extern s32 D_L04_001DFDD8;
extern s32 D_L04_001F2AC0 __attribute__((section(".data")));
extern u16 *D_L04_0021C9A0[];

extern s32 func_00382380(void *, s32, s32);
extern s32 func_L01_00513EF0(void);
extern s32 func_L01_0041A5B0(s32, s32);
extern void *func_L01_0043B548(s32, s32);
extern s32 func_L01_00456250(void *);
extern s32 func_0039EF28(void);
extern s32 func_L01_0043B568(s32, s32, s32);
extern f32 func_L01_0040E548(void *, void *);
extern s32 func_003A1798(void);
extern void func_L01_0043B510(s32);
extern void func_003A2B68(s32, s32);
extern void func_L01_00446BC8(void *, void *, s32, void *, f32);
extern void func_L01_0045F1E8(s32, s32);

/* Update of Marcadia's event moby. While the hero is in the cuboids its pvars name, or other
   conditions hold, it asks for help messages (noting them in help_slots so they are not
   repeated), starts a voice stream, and hits the mobys of one group that stand in a cuboid. It
   also switches between two music tracks as D_L04_001F2AC0 changes. */
void func_L04_003174B8(u8 *moby) {
    S_003174B8 *pvars;
    s32 now;
    s32 message, message_slot, other_message;
    u8 *other;
    u16 *entry;
    s32 kill_count;
    s32 interface;

    pvars = *(S_003174B8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        moby[0x30] = 0xFF;
        moby[0x20] = 1;
        pvars->w18 = D_001426E0[0xF];
        pvars->w1C = D_001426E0[0x11];
        pvars->w38 = 0;
        pvars->w50 = 0;
        break;
    case 1:
        if (func_00382380(D_001A4C60, pvars->w00, 0)) {
            if ((u32)((D_001D4C38 * 5 + 2) / 6 - D_001A7C10.w1C0) > 0x2BF20 && func_L01_00513EF0() == 0) {
                if (!(D_001A7E18.s[0x19].w8 & 0x80000000)) {
                    func_L01_0041A5B0(0xB76, 0x19);
                }
            }
        }
        if (func_L01_00513EF0() == 0) {
            if ((*(s32 (**)(void))((u8 *)func_L01_0043B548(0x19E1, 0x6C) + 0x4C))()) {
                if (D_001A7C10.h1BC == 0 || (u32)((D_001D4C38 * 5 + 2) / 6 - D_001A7C10.w1C0) > 0xEA60) {
                    if (D_001A7E18.s[0xCD6].h0 == 0) {
                        message = 0xCD6;
                        message_slot = 0x7F;
                        other_message = 0xCD7;
                    } else {
                        message = 0xCD7;
                        message_slot = 0x80;
                        other_message = 0xCD6;
                    }
                    if (!(D_001A7E18.s[other_message].w8 & 0x80000000)) {
                        func_L01_0041A5B0(message, message_slot);
                        if (D_001A7E18.s[message].h0 == 0) {
                            D_001A7E18.s[message].h0 = 1;
                        }
                        D_001A7E18.s[other_message].h0 = 0;
                        if (D_001A7C10.h1BC < 0xFFFF) {
                            D_001A7C10.h1BC++;
                        }
                        now = (D_001D4C38 * 5 + 2) / 6;
                        if (D_001A7C10.w1C0 < now) {
                            D_001A7C10.w1C0 = now;
                        }
                        D_001A7C10.w1C4 = D_001A7C10.w1C4 | (1 << D_001D545C) | 0x80000000;
                    }
                }
            }
        }
        if (pvars->w1C == 0) {
            if (D_001BBC40[pvars->w14 + D_001D545C * 16] & 0x80) {
                D_001426E0[0x11] = 1;
                func_0039EF28();
                pvars->w1C = 1;
            }
        }
        if (func_L01_00513EF0() == 0) {
            if (D_001A7E18.s[0xCA6].h0 == 0) {
                if (func_L01_00456250(D_L04_001DFD9C + (pvars->w54 << 8))) {
                    if (D_001A7E18.s[0xCA6].h0 == 0) {
                        D_001A7E18.s[0xCA6].h0 = 1;
                    }
                } else if (func_00382380(D_001A4C60, pvars->w20, 0)) {
                    if ((u32)((D_001D4C38 * 5 + 2) / 6 - D_001A7E18.s[0x69].w4) > 0x5DC || D_001A7E18.s[0x69].w4 == 0) {
                        func_L01_0041A5B0(0xCA6, 0x69);
                    }
                    if (!(D_001A7E18.s[0x69].w8 & 0x80000000)) {
                        func_L01_0041A5B0(0xCA6, 0x69);
                    }
                }
            }
        } else {
            if (D_001A7E18.s[0x17E6].h0 == 0) {
                if (func_L01_00456250(D_L04_001DFD9C + (pvars->w54 << 8))) {
                    if (D_001A7E18.s[0x17E6].h0 == 0) {
                        D_001A7E18.s[0x17E6].h0 = 1;
                    }
                } else if (func_00382380(D_001A4C60, pvars->w20, 0)) {
                    if ((u32)((D_001D4C38 * 5 + 2) / 6 - D_001A7E18.s[0x156].w4) > 0x5DC || D_001A7E18.s[0x156].w4 == 0) {
                        func_L01_0041A5B0(0x17E6, 0x156);
                    }
                    if (!(D_001A7E18.s[0x156].w8 & 0x80000000)) {
                        func_L01_0041A5B0(0x17E6, 0x156);
                    }
                }
            }
        }
        if (func_L01_00513EF0() == 0) {
            if (D_001A7E18.s[0xA46].h0 == 0) {
                if (func_L01_00456250(D_L04_001DFD9C + (pvars->w58 << 8))) {
                    if (D_001A7E18.s[0xA46].h0 == 0) {
                        D_001A7E18.s[0xA46].h0 = 1;
                    }
                } else if (func_00382380(D_001A4C60, pvars->w28, 0)) {
                    if (!(D_001A7E18.s[0x10].w8 & 0x80000000)) {
                        func_L01_0041A5B0(0xA46, 0x10);
                    }
                }
            }
        } else {
            if (D_001A7E18.s[0x17E7].h0 == 0) {
                if (func_L01_00456250(D_L04_001DFD9C + (pvars->w58 << 8))) {
                    if (D_001A7E18.s[0x17E7].h0 == 0) {
                        D_001A7E18.s[0x17E7].h0 = 1;
                    }
                } else if (func_00382380(D_001A4C60, pvars->w28, 0)) {
                    if (!(D_001A7E18.s[0x157].w8 & 0x80000000)) {
                        func_L01_0041A5B0(0x17E7, 0x157);
                    }
                }
            }
        }
        if (D_001A7E18.s[0xB8C].h0 == 0) {
            if (func_00382380(D_001A4C60, pvars->w2C, 0)) {
                func_L01_0041A5B0(0xB8C, 0x2F);
                if (D_001A7E18.s[0xB8C].h0 == 0) {
                    D_001A7E18.s[0xB8C].h0 = 1;
                }
                now = (D_001D4C38 * 5 + 2) / 6;
                if (D_001A7E18.s[0x12D].w4 < now) {
                    D_001A7E18.s[0x12D].w4 = now;
                }
            }
        }
        if (D_001A7E18.s[0x15F6].h0 == 0) {
            if (func_L01_00456250(D_L04_001DFD9C + (pvars->w30 << 8))) {
                if (D_001A7E18.s[0x15F6].h0 == 0) {
                    D_001A7E18.s[0x15F6].h0 = 1;
                }
            } else if (func_00382380(D_001A4C60, pvars->w2C, 0)) {
                if (*(s32 *)(D_001A4C60 + 0x11A8) == 0x12) {
                    if ((u32)((D_001D4C38 * 5 + 2) / 6 - D_001A7E18.s[0x12D].w4) > 0xBB8 || D_001A7E18.s[0x12D].w4 == 0) {
                        func_L01_0041A5B0(0x15F6, 0x12D);
                    }
                }
            }
        }
        if (D_L04_001DF940 == 0x28) {
            if (D_001A7E18.s[0xB89].h0 == 0) {
                if (D_00143964 != 0) {
                    func_L01_0041A5B0(0xB89, 0x2C);
                    if (D_001A7E18.s[0xB89].h0 == 0) {
                        D_001A7E18.s[0xB89].h0 = 1;
                    }
                }
            }
        }
        if (D_001A7E18.s[0xB8B].h0 == 0) {
            if (pvars->w38 == 0 && D_001A4BE0.w25C4 == 0x37) {
                for (other = D_L04_001DFDA8; other != 0; other = *(u8 **)(other + 0x28)) {
                    if (func_L01_0043B568(*(s16 *)(other + 0xAA), 6, 4) &&
                        func_L01_0040E548(other + 0x10, D_001A4C60) < 9.0f) {
                        pvars->w38 = other;
                        break;
                    }
                }
            }
            if (pvars->w38 != 0 && D_001A4BE0.w25C4 != 0x37) {
                interface = func_L01_0043B568(*(s16 *)(pvars->w38 + 0xAA), 6, 4);
                if (interface != 0 && (**(f32 (**)(void *))interface)(pvars->w38) != 1.0f) {
                    kill_count = ++pvars->w34;
                    if (kill_count == 3 || kill_count == 6) {
                        func_L01_0041A5B0(0xB8B, 0x2E);
                    }
                }
                pvars->w38 = 0;
            }
        }
        if (pvars->w44 != -1) {
            if (D_001A7E18.s[0x162E].h0 == 0) {
                if (pvars->w50 != 0) {
                    if (D_001CCFD0.h76 == 0 && D_001CCFD0.h9E == 3 && D_001CCFD0.h98 < 0x1B58) {
                        func_003A1798();
                        func_L01_0043B510(pvars->w4C);
                        pvars->w50 = 0;
                    }
                } else if (!(D_001BBC40[pvars->w4C + D_001D545C * 16] & 0x80) && D_001CCFD0.w6C == 0 &&
                           D_001CCFD0.w24 == -1 && D_001CCFD0.w94 == 0 &&
                           func_00382380(D_001A4C60, pvars->w48, 0)) {
                    func_003A2B68((pvars->w44 & 0x3FFF) + 0x7D0, 0);
                    pvars->w50 = 1;
                    if (D_001A7E18.s[0x162E].h0 == 0) {
                        D_001A7E18.s[0x162E].h0 = 1;
                    }
                }
            }
        } else {
            if (D_001A7E18.s[0x162E].h0 == 0) {
                if (func_00382380(D_001A4C60, pvars->w48, 0)) {
                    if (!(D_001A7E18.s[0x13A].w8 & (1 << D_001D545C))) {
                        func_L01_0041A5B0(0x162E, 0x13A);
                    }
                    if (D_001A7E18.s[0x162E].h0 == 0) {
                        D_001A7E18.s[0x162E].h0 = 1;
                    }
                }
            }
        }
        if (func_00382380(D_001A4C60, pvars->w68, 0)) {
            /* Once per visit to the cuboid: every moby of the group inside the second cuboid
               takes a 9999 hit. */
            if (pvars->w5C == 0) {
            for (entry = D_L04_0021C9A0[pvars->w70];
                 (pvars->w70 & 0xFF) != 0xFF && D_L04_001DFDD8 >= pvars->w70 && entry != 0 &&
                 (*(s16 *)(entry - 1) >= 0 || entry == D_L04_0021C9A0[pvars->w70]);
                 entry++) {
                other = D_L04_001DFD9C + ((entry[0] & 0x7FFF) << 8);
                if (other == 0) {
                    break;
                }
                if (func_00382380(other + 0x10, pvars->w6C, 0)) {
                    func_L01_00446BC8(other, moby, 0x10000, D_001A4C60, 9999.0f);
                }
            }
            pvars->w5C = 1;
            }
        } else {
            pvars->w5C = 0;
        }
        if (func_00382380(D_001A4C60, pvars->w74, 0)) {
            if (!(D_001A7E18.s[0xC9].w8 & (1 << D_001D545C))) {
                func_L01_0041A5B0(0x105A, 0xC9);
            }
        }
        break;
    }
    switch (moby[0xBC]) {
    case 0:
        if (D_L04_001F2AC0 == 1) {
            func_L01_0045F1E8(pvars->w64, -1);
            moby[0xBC] = 1;
        }
        break;
    case 1:
        if (D_L04_001F2AC0 != 1) {
            func_L01_0045F1E8(pvars->w60, -1);
            moby[0xBC] = 0;
        }
        break;
    }
}
/* localdecomp:end func_L04_003174B8 */
