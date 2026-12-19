#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00144180 */
typedef struct {
    u8 pad0[4];
    int f4;
    int f8;
    int fC;
    int f10;
    u8 pad14[4];
    long f18;
    long f20;
    int f28;
    int f2C;
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    int f44;
    int f48;
    int f4C;
    int f50;
    int f54;
    int f58;
    int f5C;
    int f60;
} In_136620;
typedef struct {
    long a;
    long b;
    long c;
} TS_136620;
typedef struct {
    u8 pad0[0x10];
    TS_136620 ts[2];
} Out_136620;
typedef struct {
    u8 pad0[8];
    int f8;
    u8 padC[0x8C - 0xC];
    int f8C;
    long f90;
    int f98;
    int f9C;
    long fA0;
    u8 padA8[0xC0 - 0xA8];
    int fC0;
    int fC4;
    int fC8;
    int fCC;
    int fD0;
    int fD4;
    int fD8;
    u8 padDC[0xE0 - 0xDC];
    int fE0;
    int fE4;
    u8 padE8[0xF0 - 0xE8];
    int fF0;
    int fF4;
    int fF8;
    u8 padFC[0x100 - 0xFC];
    long f100;
    int f108;
    u8 pad10C[0x128 - 0x10C];
    int f128;
    u8 pad12C[0x184 - 0x12C];
    int f184;
    u8 pad188[0x834 - 0x188];
    int f834;
    u8 pad838[0x868 - 0x838];
    Out_136620 *f868;
} S_136620;
typedef struct {
    u8 pad0[4];
    int f4;
    int f8;
    u8 padC[0xC0 - 0xC];
    int fC0;
    u8 padC4[0x128 - 0xC4];
    int f128;
    u8 pad12C[0x130 - 0x12C];
    int f130;
    u8 pad134[0x184 - 0x134];
    int f184;
    u8 pad188[0x1CC - 0x188];
    int f1CC;
    u8 pad1D0[0x1DC - 0x1D0];
    In_136620 *f1DC;
    u8 pad1E0[0x1EC - 0x1E0];
    In_136620 *f1EC;
} S_136A40;
extern void func_001439E0(S_136A40 *s, int a, int b);
void func_00143CA0(S_136620 *s, In_136620 *a1, In_136620 *a2, int n);
typedef struct {
    u8 pad0[0x108];
    s32 f108;
    u8 pad10C[0x160 - 0x10C];
    s32 f160;
    u8 pad164[0x184 - 0x164];
    s32 f184;
    u8 pad188[0x1C8 - 0x188];
    s32 f1C8;
    u8 pad1CC[0x1D4 - 0x1CC];
    s32 f1D4;
    u8 pad1D8[0x1D8 - 0x1D8];
    s32 f1D8;
    u8 pad1DC[0x1E4 - 0x1DC];
    s32 f1E4;
    u8 pad1E8[0x1E8 - 0x1E8];
    s32 f1E8;
    u8 pad1EC[0x1F4 - 0x1EC];
    s32 f1F4;
} S_136B00;

void func_00144180(S_136B00 *p, s32 a, s32 n) {
    s32 s1;
    s32 s2;

    if (n != 0) {
        if (p->f184 == 3) {
            if (p->f160 == 3) {
                s1 = p->f1D4;
            } else {
                s1 = p->f1C8;
            }
            func_001439E0((S_136A40 *)p, s1, a - 1);
        } else {
            if (p->f160 == 3) {
                s1 = p->f1E4;
                s2 = p->f1F4;
            } else {
                s1 = p->f1D8;
                s2 = p->f1E8;
            }
            func_00143CA0((S_136620 *)p, (In_136620 *)s1, (In_136620 *)s2, a - 1);
        }
    }
    if (p->f108 == 1) {
        p->f108 = 2;
    }
}
/* localdecomp:end func_00144180 */
