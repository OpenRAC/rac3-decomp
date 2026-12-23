/* NTSC-U counterpart of func_L01_004BD618 (src/levels/shared/L01_004BD618.c). */
#include "common.h"
typedef struct {
    s32 id;
    u8 pad4[12];
    u8 b16;
    u8 b17;
    u8 pad18[2];
} Slot_004B6C98;
typedef struct {
    u8 pad0[128];
    s32 cur;
    u8 pad84[188];
    Slot_004B6C98 slots[79];
    u8 pad76C[16];
    s32 unk77C;
} S_00244740;
typedef struct {
    u8 pad0[124];
    s32 value;
    u8 pad80[112];
} S_002C5640;
extern S_00244740 D_L01_00244740[];
extern u8 D_001425C0[];
extern S_002C5640 D_L01_002C5640[];
extern char *D_001D52FC;
extern s32 D_L01_001E1010;
extern void func_L01_004B95D8(void);
/* localdecomp:start func_L01_004B9A80 */
typedef struct { s32 id; u8 b4; u8 p5[13]; u8 b18; u8 b19; } E_4BD618;
typedef struct { s32 a; s32 b; s32 id; s32 d; } I_4BD618;
typedef struct {
    u8 p0[0x28]; s32 f28; u8 p2C[0x24]; s32 f50; u8 p54[8]; s32 f5C; u8 p60[0xC]; s32 f6C; u8 p70[8];
    s32 f78; u8 p7C[4]; s32 cur; s32 f84; u8 f88; u8 p89[3]; s32 f8C; u8 p90[0xB0];
    union { E_4BD618 e[1]; I_4BD618 i[1]; } u;
    u8 p154[0x5EC]; s32 count; u8 p744[0x10]; s32 cost; u8 f758; u8 p759[3]; s32 f75C; s32 f760;
} M_4BD618;
typedef struct { u8 b0; u8 p1[0x37]; u16 h38; u8 p3A[0x4A]; u16 h84; u8 p86[4]; u16 h8A; u8 p8C[0x64]; } G_4BD618;
__asm__(".extern D_L01_001DABE0_004B9A80, 4");
__asm__(".extern D_L01_001DAC1C, 1");
extern u32 D_L01_001E0FE0_004B9A80;
extern s32 D_L01_001E100C;
extern s32 D_L01_001E1008_004B9A80;
extern s32 D_L01_001DABE0_004B9A80;
extern s32 D_001D545C;
extern s32 D_00142660[];
extern s32 D_001427F0[];
extern u8 D_00142CA0[];
extern s32 D_L01_001DAC18;
extern u8 D_L01_001DAC1C;
extern s32 func_L01_004B6C98(void);
extern void func_0039FE80(s32, s32, s32);
extern void func_0038ED78(s32, s32);
extern void func_L01_00477F48(s32, s32);
extern void func_L01_00477FD0(s32, s32);
extern void func_L01_00478168(s32);

void func_L01_004B9A80(void) {
    s32 changed;
    s32 changed2;
    s32 r;
    s32 id;
    s32 buy;
    E_4BD618 *e;

    if (((M_4BD618 *)D_L01_00244740)->f84 == 0 && D_L01_001E0FE0_004B9A80 < 2) {
        if ((*(s32 *)(D_001D52FC + 0x1C4) & 0x2000) ||
            ((r = D_L01_001E100C) >= 16 && r % 10 == 1)) {
            if (((M_4BD618 *)D_L01_00244740)->f6C < 57) {
                changed = 0;
                if (((M_4BD618 *)D_L01_00244740)->cur < ((M_4BD618 *)D_L01_00244740)->count - 1) {
                    ((M_4BD618 *)D_L01_00244740)->cur++;
                    changed = 1;
                }
                if (changed) {
                    if (((M_4BD618 *)D_L01_00244740)->f88) {
                        ((M_4BD618 *)D_L01_00244740)->f8C = 1;
                        D_L01_001DABE0_004B9A80 = 5;
                    }
                    ((M_4BD618 *)D_L01_00244740)->f6C += 56;
                    func_0039FE80(1, 0x11, ((M_4BD618 *)D_L01_00244740)->f28);
                    if (((M_4BD618 *)D_L01_00244740)->f78 != -1 && ((M_4BD618 *)D_L01_00244740)->f50 == 0) {
                        func_0038ED78(((M_4BD618 *)D_L01_00244740)->f78, 0);
                    }
                    ((M_4BD618 *)D_L01_00244740)->f78 = -1;
                }
            }
        }
        if ((*(s32 *)(D_001D52FC + 0x1C4) & 0x8000) ||
            ((r = D_L01_001E1008_004B9A80) >= 16 && r % 10 == 1)) {
            if (((M_4BD618 *)D_L01_00244740)->f6C >= -56) {
                changed2 = 0;
                if (((M_4BD618 *)D_L01_00244740)->cur > 0) {
                    ((M_4BD618 *)D_L01_00244740)->cur--;
                    changed2 = 1;
                }
                if (changed2) {
                    if (((M_4BD618 *)D_L01_00244740)->f88) {
                        ((M_4BD618 *)D_L01_00244740)->f8C = 1;
                    }
                    ((M_4BD618 *)D_L01_00244740)->f6C -= 56;
                    func_0039FE80(1, 0x11, ((M_4BD618 *)D_L01_00244740)->f28);
                    if (((M_4BD618 *)D_L01_00244740)->f78 != -1 && ((M_4BD618 *)D_L01_00244740)->f50 == 0) {
                        func_0038ED78(((M_4BD618 *)D_L01_00244740)->f78, 0);
                    }
                    ((M_4BD618 *)D_L01_00244740)->f78 = -1;
                }
            }
        }
        if (*(s32 *)(D_001D52FC + 0x1C4) & 0x40) {
            if ((!(D_L01_001E1010 & 0x40) && ((M_4BD618 *)D_L01_00244740)->f50 != 3 && ((M_4BD618 *)D_L01_00244740)->f50 != 5) ||
                ((*(s32 *)(D_001D52FC + 0x1C4) & 0x40) && !(D_L01_001E1010 & 0x40) &&
                 (((M_4BD618 *)D_L01_00244740)->f50 == 3 || ((M_4BD618 *)D_L01_00244740)->f50 == 5) &&
                 ((M_4BD618 *)D_L01_00244740)->u.i[((M_4BD618 *)D_L01_00244740)->cur].b != 0)) {
                if (((M_4BD618 *)D_L01_00244740)->f50 != 0) {
                    goto accept;
                }
                if (!((M_4BD618 *)D_L01_00244740)->u.e[((M_4BD618 *)D_L01_00244740)->cur].b18) {
                    if (((M_4BD618 *)D_L01_00244740)->u.e[((M_4BD618 *)D_L01_00244740)->cur].b4 == 0 &&
                        D_00142660[0] >= func_L01_004B6C98()) {
                        goto accept;
                    }
                    if (((M_4BD618 *)D_L01_00244740)->u.e[((M_4BD618 *)D_L01_00244740)->cur].b4 == 1) {
                        buy = ((M_4BD618 *)D_L01_00244740)->u.e[((M_4BD618 *)D_L01_00244740)->cur].id;
                        if (D_001427F0[buy] < ((G_4BD618 *)D_L01_002C5640)[D_001425C0[buy]].h8A &&
                            D_00142660[0] >= ((G_4BD618 *)D_L01_002C5640)[D_001425C0[buy]].h84) {
                            goto accept;
                        }
                    }
                }
                if (((M_4BD618 *)D_L01_00244740)->u.e[((M_4BD618 *)D_L01_00244740)->cur].b18 == 1 &&
                    ((M_4BD618 *)D_L01_00244740)->cost != 0 &&
                    D_00142660[0] >= ((M_4BD618 *)D_L01_00244740)->cost) {
                accept:
                    ((M_4BD618 *)D_L01_00244740)->f84 = 1;
                    if (((M_4BD618 *)D_L01_00244740)->f50 == 3 || ((M_4BD618 *)D_L01_00244740)->f50 == 5) {
                        func_0039FE80(0, 0x11, ((M_4BD618 *)D_L01_00244740)->f28);
                    }
                } else {
                    func_0039FE80(2, 0x11, ((M_4BD618 *)D_L01_00244740)->f28);
                }
            }
        }
        if (D_001D545C == 3 && ((M_4BD618 *)D_L01_00244740)->f5C == 0 &&
            !((M_4BD618 *)D_L01_00244740)->u.e[((M_4BD618 *)D_L01_00244740)->cur].b18 &&
            !((M_4BD618 *)D_L01_00244740)->u.e[((M_4BD618 *)D_L01_00244740)->cur].b19) {
            e = &((M_4BD618 *)D_L01_00244740)->u.e[((M_4BD618 *)D_L01_00244740)->cur];
            if (e->id != 0x67 && e->id != 0x16 && ((M_4BD618 *)D_L01_00244740)->f50 == 0 &&
                (*(s32 *)(D_001D52FC + 0x1C4) & 0x80)) {
                ((M_4BD618 *)D_L01_00244740)->f758 = 1;
                ((M_4BD618 *)D_L01_00244740)->f760 = e->id;
                ((M_4BD618 *)D_L01_00244740)->f75C = e->id;
                if (D_L01_001DAC18) {
                    D_L01_001DAC1C = 1;
                }
                D_L01_001DAC18 = 0;
                func_L01_004B95D8();
            }
        }
        if (*(s32 *)(D_001D52FC + 0x1C4) & 0x10) {
            func_L01_004B95D8();
        }
    }
    if (((M_4BD618 *)D_L01_00244740)->u.e[((M_4BD618 *)D_L01_00244740)->cur].b4 == 1) {
        id = ((M_4BD618 *)D_L01_00244740)->u.e[((M_4BD618 *)D_L01_00244740)->cur].id;
        if (((G_4BD618 *)D_L01_002C5640)[D_001425C0[id]].b0 && D_00142CA0[id]) {
            func_L01_00477F48(((G_4BD618 *)D_L01_002C5640)[D_001425C0[id]].h38, 0);
            func_L01_00477FD0(D_001427F0[id], ((G_4BD618 *)D_L01_002C5640)[D_001425C0[id]].h8A);
            func_L01_00478168(id);
        }
    }
}
/* localdecomp:end func_L01_004B9A80 */
