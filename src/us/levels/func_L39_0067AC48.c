#include "common.h"

/* NTSC-U counterpart of func_L39_0067D758 (src/levels/39_multiplayer_menu/L39_0067D410.c): 0.0779221 -> 0.0666667; one call less, and a call with two arguments where PAL passes three */
typedef struct { int a, b, c; } T;

/* declared by functions of L39_0067A788.c, which this file was cut from */

extern s32 func_L01_00512AB0(s32, s32, s32);
extern s32 func_L01_00512480(s32, f32, f32);
extern s32 func_L01_00513548(s32, f32, f32);
extern s32 fe_func_0038DBD8(s32, s32, f32);
extern s32 func_L01_005130C8(s32, s32);
extern s32 func_L01_00512C88(s32, s32, s32);
typedef struct { s32 f0; u8 pad[0x84]; s32 f88; } S_0067D688;
extern S_0067D688 *func_00137008(void *, s32);
extern s32 func_L01_00512FE8(s32, s32);
extern s32 D_L39_0024D210;
extern u8 D_L39_00370E00[];

/* localdecomp:start func_L39_0067AC48 */
typedef struct { s32 f0; s32 f4; u8 f8[0x40]; u8 f48[0x40]; u8 f88[0x40]; } S_0067D758;
__asm__(".extern D_001DB134_sda, 4");
__asm__(".extern D_001DB1D8_sda, 4");
__asm__(".extern D_001DB138_sda, 4");
__asm__(".extern D_001DB13C_sda, 4");
__asm__(".extern D_001DB140_sda, 4");
__asm__(".extern D_001DB144_sda, 4");
__asm__(".extern D_001DB148_sda, 4");
__asm__(".extern D_001DB14C_sda, 4");
__asm__(".extern D_001DB150_sda, 4");
__asm__(".extern D_001DB151_sda, 4");
__asm__(".extern D_001DB1B0_sda, 4");
__asm__(".extern D_001DB1B4_sda, 4");
__asm__(".extern D_001DB1B8_sda, 4");
__asm__(".extern D_001DB1BC_sda, 4");
typedef struct { u8 pad[0x1C4]; s32 f1C4; } Pad_0067D758;
extern s32 D_L39_00242A90;
extern f32 D_L39_00247B90;
extern u8 D_L39_00247B94;
extern s32 D_L39_00247B98;
extern s32 D_L39_002415C0;
extern Pad_0067D758 *D_L39_002412E4;
extern s32 D_L39_0024D210;
extern s32 D_L39_0024D250;
typedef struct { char s[8]; s32 id[11]; } Msg_0067D758;
extern Msg_0067D758 D_L39_00246900_0067D758 __attribute__((section(".sdata")));
typedef struct { u8 buf[0x28]; s32 a; s32 b; s32 c; } Net_0067D758;
extern Net_0067D758 D_L39_0024D118_0067D758 __attribute__((section(".sdata")));
extern f32 D_L39_00245DB8;
extern s32 D_L39_0024BC44;
extern u8 D_L39_00246A50[];
extern char D_L39_00246A58[];
extern char D_L39_00246A60[];
extern char D_L39_0036FE40[];
extern char D_L39_00370D40[];
extern u8 D_L39_00370E00[];
extern u8 D_L39_00371600[];
extern char D_L39_00372940_0067AC48[];
extern char D_L39_00372A40[];
extern s32 D_001A4568[];
extern s32 D_001DB134_sda;
extern s32 D_001DB1D8_sda;
extern s32 D_001DB138_sda;
extern s32 D_001DB13C_sda;
extern s32 D_001DB140_sda;
extern s32 D_001DB144_sda;
extern s32 D_001DB148_sda;
extern s32 D_001DB14C_sda;
extern u8 D_001DB150_sda;
extern u8 D_001DB151_sda;
extern f32 D_001DB1B0_sda;
extern f32 D_001DB1B4_sda;
extern f32 D_001DB1B8_sda;
extern s32 D_001DB1BC_sda;
extern f32 fe_func_003C4138(f32 *, f32, f32);
extern s32 func_L01_00512900(s32, f32);
extern s32 func_L01_00514020(s32, s32);
extern void func_L01_00514680(s32, s32, s32);
extern s32 fe_func_003E7F20(s32, s32);
extern s32 fe_func_003E8898(s32, f32, f32);
extern void func_L39_005BD7D8(s32, s32, s32, s32, s32);
extern s32 func_L39_005F0E48(s32, s32, void *);
extern void func_L39_0060EF10(s32, char *);
extern f32 fe_func_0038D0B0(f32);
extern void fe_func_0038E150(s32);
extern s32 fe_func_0038E548(char *, s32, f32);
extern void func_L01_00475040(void);
extern void func_U_L39_0067CE48(char *);
extern void func_L39_0067A3C8(void);
extern s32 func_L39_0067A390();
extern void func_L39_0067AB78(void);
extern void func_L39_0067A900(f32, f32, f32, f32, f32, s32, s32);
extern s32 func_L39_0067C078(void);
extern int func_L39_0067C0B0(void);
extern s32 func_00120048(char *, char *, ...);
extern void *func_001206F4(void *, void *);
extern s32 func_00120884(char *);
extern void func_00120D28(void *, void *, s32);
extern void func_001264E0(s32);
extern s32 func_00136ED0(void *, s32, void *);
extern s32 func_001370B8(void *, void *, void *);
extern s32 func_00137370(void *);
extern void func_00137490(void);
extern void func_001375B0(void *, void *, s32);
extern char *fe_func_00381FF0(s32);

void func_L39_0067AC48(void) {
    char buf[0x100];
    S_0067D758 *e;
    u8 *name;
    s32 now2, mode2, r2, i3, t8, now7, prev7, dt7, a, c, col, pad, found, i, idx, len, t;
    f32 y, ang;
    char *s, *pc;
    s32 id, tid;

    if (D_L39_00242A90 == -2) {
        if (D_L39_00247B94 != 0) {
            fe_func_003C4138(&D_L39_00247B90, 0.0f, 0.06666667f);
        } else {
            fe_func_003C4138(&D_L39_00247B90, 1.0f, 0.06666667f);
        }
        col = fe_func_0038DBD8(D_L39_00247B98 & 0xFFFFFF, D_L39_00247B98, D_L39_00247B90);
        func_L01_005130C8(0x450001, col);
        func_L01_005130C8(0x450002, col);
        if (D_L39_00247B94 != 0) {
            if (D_L39_00247B90 == 0.0f) {
                if (D_001DB134_sda == 12) {
                    a = 10;
                    D_L39_00242A90 = -2;
                } else {
                    D_L39_002415C0 = 0;
                    D_L39_00242A90 = -2;
                    a = 12;
                }
                func_L39_005BD7D8(a, 2, 0, 0, 0);
            }
            return;
        }
    }
    func_L01_00512AB0(0x450026, 1, 0);
    name = D_L39_00246A50;
    D_001DB1BC_sda++;
    switch (D_001DB134_sda) {
    case 1:
        if (D_001DB151_sda != 0) {
            D_001DB151_sda = 0;
            D_001DB134_sda = 3;
        } else {
            D_001DB151_sda = 0;
            D_001DB134_sda = 2;
        }
        break;
    case 2:
        now2 = func_L39_0067A390();
        mode2 = D_001A4568[0];
        if (mode2 != 2) {
            D_001DB144_sda = 0;
            func_00120048(D_L39_00372940_0067AC48, fe_func_00381FF0(D_L39_00246900_0067D758.id[1]), 1);
            D_001DB134_sda = 11;
            D_001DB138_sda = 2;
            D_001DB140_sda = 13;
            D_001DB13C_sda = 0;
            break;
        }
        if (D_001DB144_sda == 0 || now2 - D_001DB144_sda > 1000) {
            D_001DB144_sda = now2;
            D_L39_0024D250 = r2 = func_00136ED0(name, 6, D_L39_00370E00);
            if (r2 > 0) {
                D_001DB134_sda = 3;
            } else {
                if (r2 == -15) {
                    func_001206F4(D_L39_00372940_0067AC48, fe_func_00381FF0(D_L39_00246900_0067D758.id[2]));
                    D_001DB134_sda = 11;
                    D_001DB138_sda = 2;
                    D_001DB140_sda = 13;
                    D_001DB13C_sda = 0;
                } else if (r2 == 0) {
                    func_001206F4(D_L39_00372940_0067AC48, fe_func_00381FF0(D_L39_00246900_0067D758.id[0]));
                    D_001DB134_sda = 11;
                    D_001DB138_sda = 2;
                    D_001DB140_sda = 13;
                    D_001DB13C_sda = 0;
                } else {
                    func_001206F4(D_L39_00372940_0067AC48, fe_func_00381FF0(D_L39_00246900_0067D758.id[3]));
                    D_001DB134_sda = 11;
                    D_001DB138_sda = 2;
                    D_001DB140_sda = 13;
                    D_001DB13C_sda = 0;
                }
            }
        }
        break;
    case 3:
        if (D_001A4568[0] == 2) {
            D_L39_0024D210 = -1;
            for (i3 = 1; i3 < 5; i3++) {
                if (func_00137008(D_L39_00370E00, i3)->f0 >= 0) {
                    D_L39_0024D210 = i3;
                    break;
                }
            }
            if (D_L39_0024D210 >= 0) {
                D_001DB134_sda = 4;
            } else {
                func_00120048(D_L39_00372940_0067AC48, fe_func_00381FF0(D_001DB1D8_sda));
                D_001DB134_sda = 11;
                D_001DB13C_sda = 3;
                D_001DB140_sda = 13;
                D_001DB138_sda = 0;
            }
        } else {
            func_00120048(D_L39_00372940_0067AC48, fe_func_00381FF0(D_L39_00246900_0067D758.id[8]));
            D_001DB134_sda = 11;
            D_001DB138_sda = 2;
            D_001DB140_sda = 13;
            D_001DB13C_sda = 0;
        }
        break;
    case 4:
        if (D_001A4568[0] != 2) {
            D_001DB134_sda = 2;
            break;
        }
        func_L39_0067AB78();
        pad = D_L39_002412E4->f1C4;
        if (pad & 0x4000) {
            func_L39_005F0E48(3, 0, 0);
            found = 0;
            for (i = 1; i < 5; i++) {
                idx = D_L39_0024D210 + i;
                if (idx >= 5) {
                    idx -= 4;
                }
                if (func_00137008(D_L39_00370E00, idx)->f0 >= 0) {
                    D_L39_0024D210 = idx;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                func_001206F4(D_L39_00372940_0067AC48, fe_func_00381FF0(D_L39_00246900_0067D758.id[0]));
                D_001DB134_sda = 11;
                D_001DB13C_sda = 3;
                D_001DB140_sda = 13;
                D_001DB138_sda = 0;
            }
        } else if (pad & 0x1000) {
            func_L39_005F0E48(3, 0, 0);
            found = 0;
            for (i = 1; i < 5; i++) {
                idx = D_L39_0024D210 - i;
                if (idx <= 0) {
                    idx += 4;
                }
                if (func_00137008(D_L39_00370E00, idx)->f0 >= 0) {
                    D_L39_0024D210 = idx;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                func_001206F4(D_L39_00372940_0067AC48, fe_func_00381FF0(D_L39_00246900_0067D758.id[0]));
                D_001DB134_sda = 11;
                D_001DB13C_sda = 3;
                D_001DB140_sda = 13;
                D_001DB138_sda = 0;
            }
        } else if (pad & 0x840) {
            D_L39_00372940_0067AC48[0] = 0;
            D_L39_0036FE40[0] = 0;
            func_L39_005F0E48(4, 0, 0);
            D_001DB134_sda = 5;
        } else if (pad & 0x10) {
            func_L39_005F0E48(0x17, 0, 0);
            D_001DB134_sda = 13;
        } else if (pad & 0x80) {
            func_L39_005F0E48(4, 0, 0);
            func_L39_0067A3C8();
        }
        break;
    case 5:
        e = (S_0067D758 *)func_00137008(D_L39_00370E00, D_L39_0024D210);
        if (e != 0) {
            func_00120D28(D_L39_00372A40, e->f88, 0x31);
            D_L39_00372A40[0x32] = 0;
        }
        if (func_001370B8(name, e->f8, D_L39_00371600) < 0) {
            func_001206F4(D_L39_00372940_0067AC48, fe_func_00381FF0(D_L39_00246900_0067D758.id[4]));
            D_001DB134_sda = 11;
            D_001DB13C_sda = 5;
            D_001DB140_sda = 13;
            D_001DB138_sda = 0;
        } else {
            D_001DB134_sda = 6;
        }
        break;
    case 6:
        D_001DB134_sda = 7;
        break;
    case 7:
        now7 = func_L39_0067A390();
        prev7 = D_001DB148_sda;
        dt7 = prev7 < 0 ? 3000 : now7 - prev7;
        if (dt7 >= 3000) {
            D_001DB14C_sda = now7;
            func_001264E0(0);
            if (func_00137370(D_L39_00371600) == -1) {
                func_00120048(D_L39_00372940_0067AC48, fe_func_00381FF0(D_L39_00246900_0067D758.id[5]), D_L39_00372A40);
                D_001DB134_sda = 11;
                D_001DB138_sda = 1;
                D_001DB140_sda = 13;
                D_001DB13C_sda = 0;
            } else {
                func_00137490();
                D_001DB134_sda = 8;
            }
        }
        break;
    case 8:
        t8 = func_L39_0067A390() - D_001DB14C_sda;
        func_001375B0(&D_L39_0024D118_0067D758, D_L39_00372940_0067AC48, 0x100);
        if (D_L39_0024D118_0067D758.a == 4) {
            if (D_L39_0024D118_0067D758.b == 0) {
                func_001206F4(D_L39_00372940_0067AC48, fe_func_00381FF0(0x1285));
            } else if (D_L39_0024D118_0067D758.b == -302) {
                func_001206F4(D_L39_00372940_0067AC48, fe_func_00381FF0(0x1281));
            } else {
                func_001206F4(D_L39_00372940_0067AC48, fe_func_00381FF0(0x1281));
            }
        }
        if (D_L39_0024D118_0067D758.c == 3) {
            D_001DB134_sda = 12;
        } else if (D_L39_0024D118_0067D758.c == 5) {
            D_001DB134_sda = 9;
            D_001DB13C_sda = 7;
            D_001DB140_sda = 13;
            D_001DB138_sda = 0;
            D_001DB150_sda = 0;
        } else if (t8 > 30000) {
            func_001206F4(D_L39_00372940_0067AC48, fe_func_00381FF0(D_L39_00246900_0067D758.id[6]));
            D_001DB134_sda = 9;
            D_001DB13C_sda = 7;
            D_001DB140_sda = 13;
            D_001DB150_sda = 1;
            D_001DB138_sda = 0;
        }
        if (D_L39_002412E4->f1C4 & 0x10) {
            func_L39_005F0E48(0x17, 0, 0);
            D_001DB134_sda = 9;
            D_001DB138_sda = 13;
        }
        break;
    case 9:
        func_L39_0067C078();
        D_001DB134_sda = 10;
        break;
    case 10:
        func_001375B0(&D_L39_0024D118_0067D758, buf, 0x100);
        if (D_001DB138_sda == 13) {
            D_001DB134_sda = 13;
        } else if (D_L39_0024D118_0067D758.c == 5 || func_L39_0067C0B0() > 30000) {
            D_001DB134_sda = 11;
        }
        break;
    case 11:
        if ((D_001DB138_sda != 0 || D_001DB13C_sda != 0) && (D_L39_002412E4->f1C4 & 0x40)) {
            if (D_001DB138_sda != 0) {
                D_001DB134_sda = D_001DB138_sda;
                D_L39_00372940_0067AC48[0] = 0;
                D_001DB138_sda = 0;
                D_001DB13C_sda = 0;
                D_001DB140_sda = 0;
            } else if (D_001DB13C_sda != 0) {
                D_001DB134_sda = D_001DB13C_sda;
                D_L39_00372940_0067AC48[0] = 0;
                D_001DB138_sda = 0;
                D_001DB13C_sda = 0;
                D_001DB140_sda = 0;
            }
        } else if (D_001DB140_sda != 0 && (D_L39_002412E4->f1C4 & 0x10)) {
            func_L39_005F0E48(0x17, 0, 0);
            D_L39_00372940_0067AC48[0] = 0;
            D_001DB134_sda = D_001DB140_sda;
            D_001DB138_sda = 0;
            D_001DB13C_sda = 0;
            D_001DB140_sda = 0;
        } else if (D_L39_002412E4->f1C4 & 0x80) {
            func_L39_0067A3C8();
        }
        break;
    case 12:
    case 13:
        break;
    }
    for (id = 0x45000E; id <= 0x45001C; id++) {
        func_L01_00512AB0(id, 1, 0);
        D_L39_0036FE40[(id - 0x45000E) * 0x100] = 0;
    }
    func_L01_00512AB0(0x45001E, 1, 0);
    func_L01_00512C88(0x45000E, 1, 3);
    func_L01_00512AB0(0x45000C, 1, 0);
    switch (D_001DB134_sda) {
    case 1:
        func_00120048(D_L39_0036FE40, D_L39_00246A58, fe_func_00381FF0(0x12C0));
        func_L01_00512AB0(0x45000E, 1, 1);
        func_L01_00512C88(0x45000E, 3, 3);
        func_L01_00512480(0x45000E, 0.5f, 0.2f);
        func_L01_005130C8(0x45000E, 0x8066CCFF);
        func_L01_00512AB0(0x45000A, 1, 0);
        break;
    case 2:
        func_00120048(D_L39_0036FE40, D_L39_00246A58, fe_func_00381FF0(0x1193));
        func_L01_00512AB0(0x45000E, 1, 1);
        func_L01_00512480(0x45000E, 0.1f, 0.2f);
        func_L01_005130C8(0x45000E, 0x8066CCFF);
        func_L01_00512AB0(0x45000A, 1, 0);
        break;
    case 3:
        func_00120048(D_L39_0036FE40, D_L39_00246A58, fe_func_00381FF0(0x1193));
        func_L01_00512AB0(0x45000E, 1, 1);
        func_L01_00512480(0x45000E, 0.15f, 0.2f);
        func_L01_005130C8(0x45000E, 0x8066CCFF);
        func_L01_00512AB0(0x45000A, 1, 0);
        break;
    case 4:
        func_L01_00512AB0(0x450026, 1, 1);
        func_00120048(D_L39_0036FE40, fe_func_00381FF0(0x1194));
        func_L01_00512C88(0x45000E, 3, 3);
        func_L01_00512AB0(0x45000E, 1, 1);
        func_L01_00512AB0(0x45000E, 0x40, 1);
        func_L01_00512480(0x45000E, 0.5f, 0.2f);
        func_L01_005130C8(0x45000E, 0x8066CCFF);
        func_L01_00513548(0x45001F, 0.82f, D_001DB1B8_sda);
        func_L01_00512FE8(0x45000A, (s32)fe_func_00381FF0(0x124));
        func_L01_00512AB0(0x45000A, 1, 1);
        func_L01_00512AB0(0x450010, 1, 1);
        fe_func_0038E150(1);
        for (i = 1; i < 5; i++) {
            y = ((f32)(i - 1) - 1.5f) * (D_001DB1B8_sda - 0.02f) * 0.25f + 0.5f;
            tid = i + 0x450010;
            e = (S_0067D758 *)func_00137008(D_L39_00370E00, i);
            if (e->f0 >= 0) {
                if (i < 4) {
                    func_L01_00512480(i + 0x45001F, 0.5f,
                                      ((f32)(i - 1) + 0.5f - 1.5f) * (D_001DB1B8_sda - 0.02f) * 0.25f + 0.5f);
                }
                if (i == D_L39_0024D210) {
                    func_L39_0067A900(0.5f, y, 0.8f, D_001DB1B0_sda, D_001DB1B4_sda, i >= 2, i < 4);
                    t = D_001DB1BC_sda % 40;
                    c = fe_func_0038DBD8(0x8066CCFF, 0x80FFFFFF, fe_func_0038D0B0((f32)t * 3.1415927f / 20.0f) * 0.5f + 0.5f);
                } else {
                    c = 0x8066CCFF;
                }
                func_L01_005130C8(tid, c);
                fe_func_003E7F20(tid, 1);
                func_L01_00512480(tid, 0.12f, y);
                s = &D_L39_0036FE40[0x200] + (i << 8);
                func_00120048(s, D_L39_00246A60, i, e->f48);
                len = func_00120884(s);
                if ((f32)fe_func_0038E548(s, len, 1.0f) * (1.0f / D_L39_00245DB8) > 0.76f) {
                    do {
                        s[len - 1] = '.';
                        s[len] = '.';
                        s[len + 1] = '.';
                        s[len + 2] = 0;
                        len--;
                    } while ((f32)fe_func_0038E548(s, func_00120884(s), 1.0f) * (1.0f / D_L39_00245DB8) > 0.76f);
                }
                func_L39_0060EF10(tid, buf);
                func_L01_00512AB0(tid, 1, 1);
            } else {
                if (i < 4) {
                    func_L01_00512480(i + 0x45001F, 0.5f, 2.0f);
                }
                func_L01_005130C8(tid, 0x8066CCFF);
                func_L01_00512480(tid, 0.15f, (f32)(i - 1) * 0.05f + 0.3f);
                func_L01_00512AB0(tid, 1, 0);
                func_00120048(&D_L39_0036FE40[0x200] + (i << 8), fe_func_00381FF0(D_L39_00246900_0067D758.id[10]), i);
            }
        }
        func_L01_005130C8(0x45001C, 0x8066CCFF);
        func_L01_00512C88(0x45001C, 3, 3);
        func_L01_00512480(0x45001C, 0.5f, 0.93f);
        func_L01_00512AB0(0x45001C, 1, 1);
        func_L01_00512AB0(0x45001C, 0x40, 1);
        func_L01_00513548(0x45001C, 0.9f, 0.9f);
        func_00120048(&D_L39_0036FE40[0xE00], fe_func_00381FF0(0x12C1));
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        ang = (f32)(D_L39_0024BC44 % 60) * -6.2831855f / 60.0f + 3.1415927f;
        func_L01_00512AB0(0x45000C, 1, 1);
        func_L01_00512900(0x45000C, ang);
        func_00120048(D_L39_0036FE40, D_L39_00372940_0067AC48);
        func_L01_00512AB0(0x45000E, 1, 1);
        func_L01_00512480(0x45000E, 0.5f, 0.2f);
        func_L01_00512C88(0x45000E, 3, 3);
        func_L01_005130C8(0x45000E, 0x8066CCFF);
        func_L01_00514020(0x45000E, 1);
        fe_func_003E8898(0x45000E, 0.8f, 0.0f);
        func_L01_00512AB0(0x45000A, 1, 0);
        break;
    case 11:
        func_00120048(D_L39_0036FE40, fe_func_00381FF0(D_L39_00246900_0067D758.id[9]));
        func_L01_00512AB0(0x45000E, 1, 1);
        func_L01_00512480(0x45000E, 0.15f, 0.2f);
        func_L01_005130C8(0x45000E, 0x8066CCFF);
        func_00120048(D_L39_00370D40, D_L39_00372940_0067AC48);
        func_L01_00512AB0(0x45001E, 1, 1);
        func_L01_00512480(0x45001E, 0.5f, 0.3f);
        func_L01_00513548(0x45001E, 0.8f, 0.2f);
        func_L01_00514680(0x45001E, 1, 1);
        fe_func_003E7F20(0x45001E, 1);
        func_L01_005130C8(0x45001E, fe_func_0038DBD8(0x80000000, 0x8066CCFF, 0.75f));
        func_L01_00512FE8(0x45000A, (s32)fe_func_00381FF0(0x125D));
        func_L01_00512AB0(0x45000A, 1, 1);
        func_L01_005130C8(0x45001C, 0x8066CCFF);
        func_L01_00512C88(0x45001C, 3, 3);
        func_L01_00512480(0x45001C, 0.5f, 0.93f);
        func_L01_00512AB0(0x45001C, 1, 1);
        func_L01_00512AB0(0x45001C, 0x40, 1);
        func_L01_00513548(0x45001C, 0.9f, 0.9f);
        func_00120048(&D_L39_0036FE40[0xE00], fe_func_00381FF0(0x12C1));
        break;
    case 12:
    case 13:
        break;
    }
    func_L01_00475040();
    if (D_001DB134_sda == 13) {
        D_L39_00247B94 = 1;
    } else if (D_001DB134_sda == 12) {
        D_L39_00247B94 = 1;
    }
}
/* localdecomp:end func_L39_0067AC48 */
