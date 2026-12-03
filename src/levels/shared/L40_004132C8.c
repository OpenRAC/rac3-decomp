#include "common.h"

/* localdecomp:start func_L40_004132C8 */
extern void func_L39_00662B18(u8 *, void *, s32);
extern void func_L40_005164F0(u8 *g, void *pos, s32 a2, s32 a3, f32 f);
extern u8 *D_L40_00249330[8] __attribute__((section(".sdata")));
extern u8 *D_L40_0024845C;
__asm__(".extern D_L40_0024845C, 16");

void func_L40_004132C8(u8 *self, u8 *buf) {
    s32 *vars = *(s32 **)(self + 0x68);
    s32 pos[4];
    s32 idx;
    f32 f;
    s32 b;

    if ((*(u32 *)buf & 0xF) < 8) {
        func_L39_00662B18(buf, &idx, 4);
        func_L39_00662B18(buf, pos, 16);
        func_L39_00662B18(buf, &f, 4);
        func_L39_00662B18(buf, &b, 4);
        if (D_L40_00249330[idx] != 0) {
            func_L40_005164F0(D_L40_00249330[idx], pos, (s32)(D_L40_0024845C + (vars[0] << 8)), 0x32, f);
            D_L40_00249330[idx][0x1A15] = b;
        }
    }
}
/* localdecomp:end func_L40_004132C8 */

/* localdecomp:start func_L40_004133A8 */
typedef int Q_004133A8 __attribute__((mode(TI)));

typedef union Buf_004133A8 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[4];
    Q_004133A8 q;
} Buf_004133A8;

typedef struct Rec_004133A8 {
    s32 w0;
    s32 w4;
    s32 w8;
    u8 padC[0x10];
} Rec_004133A8;

typedef struct Sub_004133A8 {
    u8 pad0[0x1C];
    s32 w1C;
    u8 pad20[0x20];
    s32 w40;
} Sub_004133A8;

typedef struct Ent_004133A8 {
    u8 pad0[0x68];
    Sub_004133A8 *p68;
} Ent_004133A8;

typedef struct Own_004133A8 {
    s32 w0;
    u8 pad4[0x18];
    s32 w1C;
    u8 pad20[0x20];
    s16 h40[4];
    s32 w48[2];
    s32 w50[4];
    s32 w60[4];
} Own_004133A8;

extern u8 *D_L40_00241640;
extern s32 *D_L40_00241120;
typedef struct Tab_004133A8 { u8 pad0[0x88]; s32 w88[1]; } Tab_004133A8;
extern Tab_004133A8 *D_L40_0035746C[];
extern Rec_004133A8 D_L40_003AA6E0[];
extern u8 D_L40_003BFE20[];
__asm__(".extern D_L40_00241640, 16");
__asm__(".extern D_L40_00241120, 16");
__asm__(".extern D_L40_0024845C, 16");

static __inline__ u32 Decode_004133A8(u8 *q) {
    Buf_004133A8 buf;
    s32 n, k, m, i;
    u32 r;
    u8 *d;

    if (*q == 0) {
        r = 0;
    } else {
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = D_L40_003BFE20[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)q;
    buf.w[1] ^= buf.w[0];
        r = buf.w[1];
    }
    return r;
}

static __inline__ s32 IsState_004133A8(u8 *o, u32 st) {
    u8 r;

    if (*(u8 **)(o + 0x2530) != 0) {
        r = 0;
        if ((*(u8 **)(o + 0x2530))[0x27B] != 0 && (Decode_004133A8(o + 0x19E4) ^ st) == 0) {
            r |= 1;
        }
    } else {
        r = 0;
    }
    return r;
}

void func_L40_004133A8(u8 *self) {
    extern void func_003C2880(void *);
    extern void func_L39_0066C828(void *, s32, s32);
    extern void func_L01_004450F0(void *, s32, s32);
    extern u8 *func_L39_0061BF38(s32);
    extern void func_0038CB00(void *);
    extern s32 func_L39_006626C8(void *, s32);
    extern void func_L40_00413200(void *, s32, void *, s32, f32);
    extern s32 func_L01_00436620(s32);
    extern void func_L01_00451F60(s32, s32, s32);
    Own_004133A8 *s3;
    u8 *s0;
    s32 fp;
    s32 s7;
    s32 s5;
    s32 a1;
    u8 *ent;
    s32 j;

    s3 = *(Own_004133A8 **)(self + 0x68);
    if (*(u16 *)(self + 0x96) < 0x7FFD) {
        *(u16 *)(self + 0x96) = *(u16 *)(self + 0x96) + 1;
    }
    switch (self[0x20]) {
    case 0:
        if (*(s8 *)(D_L40_00241640 + 0x195) == 0) {
            func_003C2880(self);
            return;
        }
        func_L39_0066C828(self, -1, 1);
        for (j = 3; j >= 0; j--) {
            s3->h40[j] = 0;
        }
        func_L01_004450F0(self, 1, -1);
        return;
    case 1:
        break;
    default:
        return;
    }
    if (s3->w0 == -1) {
        return;
    }
    fp = -1;
    ent = 0;
    s7 = 1;
    if (s3->w1C >= 0) {
        Sub_004133A8 *sb;

        ent = D_L40_0024845C + s3->w1C * 256;
        sb = ((Ent_004133A8 *)ent)->p68;
        s7 = sb->w40;
        fp = D_L40_0035746C[0]->w88[sb->w1C];
        if (*(s32 *)(D_L40_00241640 + 0x180) == 2) {
            s7 = 1;
        } else if (*(s32 *)(D_L40_00241640 + 0x180) == 1) {
            s7 = 0;
        }
    }
    for (s5 = 0; s5 < *D_L40_00241120; s5++) {
        s0 = func_L39_0061BF38(s5);
        func_0038CB00((u8 *)s3 + 0x40 + s0[0x24C9] * 2);
        if (s0 != 0) {
            s3->w50[s0[0x24C9]] = 0;
            if (*(s32 *)(s0 + 0x2CC) == (s32)self) {
                if ((Decode_004133A8(s0 + 0x19E6) ^ 0x14) != 0) {
                    if ((u8)IsState_004133A8(s0, 0x31)) {
                        continue;
                    }
                    if (*(s16 *)(s0 + 0x2DE) < 0xC && D_L40_003AA6E0[*(s32 *)(s0 + 0x2544)].w0 != 5) {
                        a1 = *(s32 *)(s0 + 0x251C) != 0;
                        s3->w50[s0[0x24C9]] = (s32)s0;
                        if ((s7 != 0 || fp == *(s32 *)(s0 + 0x2548)) && a1 == 0) {
                            D_L40_003AA6E0[*(s32 *)(s0 + 0x2544)].w0 = 4;
                            D_L40_003AA6E0[*(s32 *)(s0 + 0x2544)].w8 = 10;
                            if (ent != 0) {
                                s3->w60[s0[0x24C9]] = 0xA40;
                            } else {
                                s3->w60[s0[0x24C9]] = 0xA41;
                            }
                            if ((*(s32 *)(*(u8 **)(s0 + 0x2534) + 0x1A4) & 0x10) != 0) {
                                if (func_L39_006626C8(self, *(s32 *)(s0 + 0x2544)) != 0) {
                                    return;
                                }
                                if ((Decode_004133A8(s0 + 0x19E4) ^ 0x66) == 0) {
                                    return;
                                }
                                {
                                    Buf_004133A8 pos;

                                    pos.q = *(Q_004133A8 *)(self + 0x10);
                                    pos.f[2] = pos.f[2] + 0.2f;
                                    func_L40_00413200(self, *(s32 *)(s0 + 0x2544), &pos, ent != 0, *(f32 *)(*(u8 **)(s0 + 0x2524) + 0xF8));
                                }
                                return;
                            }
                        } else {
                            s3->w60[s0[0x24C9]] = -1;
                            if (a1 != 0) {
                                if (*(s32 *)(s0 + 0x2548) == fp) {
                                    s3->w60[s0[0x24C9]] = 0x1701;
                                } else if (*(s32 *)(D_L40_00241640 + 0x180) == 0) {
                                    s3->w60[s0[0x24C9]] = 0xA3F;
                                }
                            } else if (*(s32 *)(D_L40_00241640 + 0x180) == 0) {
                                s3->w60[s0[0x24C9]] = 0xA3F;
                            }
                        }
                        a1 = func_L01_00436620(s0[0x24C9]);
                        if (a1 == 0) {
                            if (s3->h40[s0[0x24C9]] == 0 && s3->w60[s0[0x24C9]] != -1) {
                                func_L01_00451F60(s3->w60[s0[0x24C9]], -1, s0[0x24C9]);
                                s3->h40[s0[0x24C9]] = 0x15E;
                                continue;
                            }
                        }
                        if (a1 != 0) {
                            if (s3->h40[s0[0x24C9]] < 100) {
                                s3->h40[s0[0x24C9]] = 100;
                            }
                        }
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L40_004133A8 */

LINKER_REMNANT("asm/levels", func_L40_00413968);
