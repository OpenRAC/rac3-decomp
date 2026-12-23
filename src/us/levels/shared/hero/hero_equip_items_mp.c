/* NTSC-U counterpart of func_L39_0063FDA8 (src/levels/shared/L39_0063EE68.c). */
#include "common.h"
extern u8 D_L39_004998A0[];
extern void func_L39_0063D538(u8 *);
#include "vu0.h"
extern u8 D_L39_004998A0[];
#define DEC_0063F0C8(q) ({ \
        u8 *p_ = (q); \
        s32 x_; \
        if (*p_ == 0) { \
            x_ = 0; \
        } else { \
            u8 *b_; \
            s32 i_, n_, m_, k_; \
            n_ = *p_; \
            m_ = n_ + 1; \
            k_ = ((s32)p_ - n_) & 7; \
            b_ = (u8 *)t0.w; \
            for (i_ = 0; i_ < 40; i_ += 5) { \
                *b_++ = D_L39_004998A0[m_ + ((k_ + i_) & 7) * 255]; \
            } \
            t0.w[0] ^= (u32)p_; \
            t0.w[1] ^= t0.w[0]; \
            x_ = t0.w[1]; \
        } \
        x_; \
    })
#define HERO_0063F0C8 (*(u8 **)(g + 0x2524))
#undef HERO_0063F0C8
#undef DEC_0063F0C8
extern u8 D_L39_004998A0[];

/* localdecomp:start func_L39_0063D538 */
typedef union { u8 b[8]; u16 h[4]; u32 w[2]; } Buf_0063FDA8;
typedef struct {
    u8 p0[4];
    s16 primary;
    s16 secondary;
    u8 p8[3];
    u8 tag;
    u8 pc[0x12];
    s16 enabled;
    u8 p20;
    s8 alternate;
    u8 p22[6];
    f32 rate;
    u8 p2c[0x54];
} Item_0063FDA8;
extern u32 D_L39_0024BAC8;
extern s32 D_L39_002412AC;
extern u8 D_L39_00480820[];
extern u8 D_L39_00483AC0[];
extern u8 D_L39_0049AB80[];
extern u8 D_L39_004998A0[];
extern u8 D_L39_004998A1[];
extern Item_0063FDA8 D_L39_0049C950[];
extern s32 func_L39_00646268(void *, s32);

static __inline__ Item_0063FDA8 *Item_0063FDA8f(u8 *g, s32 n) {
    if (func_L39_00646268(g, n)) {
        Item_0063FDA8 *t = &D_L39_0049C950[n];
        return &D_L39_0049C950[t->alternate];
    }
    return &D_L39_0049C950[n];
}

static __inline__ u32 GetA_0063FDA8(u8 *q) {
    Buf_0063FDA8 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;
    u32 r;

    if (*q == 0) {
        r = 0;
    } else {
        n = *q;
        k = ((u32)q - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 24; i += 3) {
            *d++ = D_L39_00480820[((k + i) & 7) * 0xC1 + m];
        }
        a = buf.w[0] ^ (u32)q;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
        r = buf.w[1];
    }
    return r;
}

static __inline__ s32 EqA_0063FDA8(u8 *q, u32 v) {
    return GetA_0063FDA8(q) == v;
}

static __inline__ u32 GetT_0063FDA8(u8 *p) {
    u8 *q = p;
    Buf_0063FDA8 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = D_L39_0049AB80[((k + i) & 7) * 0xC1 + m];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

static __inline__ s16 GetC_0063FDA8(u8 *q) {
    Buf_0063FDA8 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = D_L39_00483AC0[((k + i) & 7) * 0xD1 + m];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

static __inline__ void SetB_0063FDA8(u8 *h, u8 v) {
    u8 *hk = h;
    Buf_0063FDA8 buf;
    u32 k;
    s32 o;
    s32 id;
    s32 i;
    u8 *p;

    if (*h == 0) {
        *h = ++D_L39_004998A0[0];
    } else {
        u8 t = *h;
        *h = D_L39_004998A1[0];
        D_L39_004998A1[0] = t;
    }
    k = ((u32 *)D_L39_004998A0)[((u32)hk * D_L39_0024BAC8) % 0x1FE];
    o = ((u32)h - *h) & 7;
    buf.b[4] = v;
    buf.w[0] = (u32)h ^ k;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ k;
    id = *h + 1;
    p = buf.b;
    for (i = 0; i < 24; i += 3) {
        D_L39_004998A0[id + ((o + i) & 7) * 0xFF] = *p++;
    }
}

void func_L39_0063D538(u8 *g) {
    extern u8 *func_003BCFB0(s32, s32);
    extern void func_003BD360(void *);
    extern void func_003BE4F0(void *, s32, s32, s32);
    u8 *o;
    s32 elapsed;
    u8 *gn;

    if (*(void **)(g + 0x450) == 0 && (s32)D_L39_0024BAC8 > *(s32 *)(g + 0x464) &&
        (GetA_0063FDA8(g + 0x1A19) == 0 || EqA_0063FDA8(g + 0x1A19, GetA_0063FDA8(g + 0x1A1F)))) {
        s32 n = GetA_0063FDA8(g + 0x1A1F);
        if (n == 0) {
            n = 10;
            if (*(s32 *)(g + 0x18D0) != 0) {
                n = *(s32 *)(g + 0x18D0);
            }
        }
        *(s32 *)(g + 0x478) = n;
        o = func_003BCFB0(Item_0063FDA8f(g, n)->primary, 128);
        if (o != 0) {
            *(s16 *)(o + 0x32) = 255;
            o[0x31] = 1;
            *(long *)(o + 0x38) = *(long *)(*(u8 **)(g + 0x2524) + 0x38);
            *(void **)(o + 0xB8) = *(void **)(g + 0x2524);
            if (g[0x1A14] == 0) {
                o[0x62] = 0;
            }
            if (*(u8 **)(o + 0x24) != 0 && (*(u8 **)(o + 0x24))[6] != 0) {
                o[0x63] = 16;
            }
            *(void **)(g + 0x450) = o;
            *(s32 *)(g + 0x474) = 2;
            g[0x468] = 0;
            elapsed = D_L39_002412AC - GetT_0063FDA8(&g[n + 0x1A42]);
            gn = g + n;
            if (elapsed >= 0) {
                if ((s32)(1.0f / Item_0063FDA8f(g, n)->rate * 60.0f) < elapsed) {
                    *(f32 *)(g + 0x328) = 0.0f;
                } else {
                    *(f32 *)(g + 0x328) = ((s32)(1.0f / Item_0063FDA8f(g, n)->rate * 60.0f) - elapsed) * 0.0166666675f;
                }
            }
            g[0x1A0D] = 0;
            g[0x458] = 0;
            if (g[0x1A14] != 0) {
                *(s16 *)(g + 0x1DAC) = 0;
            }
            if (Item_0063FDA8f(g, n)->enabled != 0 && GetC_0063FDA8(gn + 0x1A52) == 0) {
                g[0x468] = 0xFF;
            }
            if (n == 10) {
                *(void **)(o + 0x90) = *(void **)g;
                *(s32 *)(g + 0x460) = 128;
                *(s32 *)(g + 0x474) = 2;
                func_003BE4F0(o, 1, 0, 1);
            } else {
                *(s32 *)(g + 0x460) = 32;
            }
            n = *(s32 *)(g + 0x478);
            SetB_0063FDA8(g + 0x1A17, Item_0063FDA8f(g, n)->tag);
        }
    }
    if (*(void **)(g + 0x4F0) != 0) {
        func_003BD360(*(void **)(g + 0x4F0));
        *(void **)(g + 0x4F0) = 0;
    }
    if (*(void **)(g + 0x4A0) == 0) {
        s32 n = *(s32 *)(g + 0x18D4);
        u8 *o;
        *(s32 *)(g + 0x4C8) = n;
        if (n != 0) {
            o = func_003BCFB0(Item_0063FDA8f(g, n)->primary, 128);
            if (o != 0) {
                *(s16 *)(o + 0x32) = 128;
                o[0x31] = 1;
                *(long *)(o + 0x38) = *(long *)(*(u8 **)(g + 0x2524) + 0x38);
                *(s32 *)(o + 0x64) = 0;
                if (*(u8 **)(o + 0x24) != 0 && (*(u8 **)(o + 0x24))[6] != 0) {
                    o[0x63] = 16;
                }
                *(void **)(g + 0x4A0) = o;
                *(s32 *)(g + 0x4C4) = 2;
            }
            n = *(s32 *)(g + 0x4C8);
            o = func_003BCFB0(Item_0063FDA8f(g, n)->secondary, 128);
            if (o != 0) {
                *(s16 *)(o + 0x32) = 128;
                o[0x31] = 1;
                *(long *)(o + 0x38) = *(long *)(*(u8 **)(g + 0x2524) + 0x38);
                *(s32 *)(o + 0x64) = 0;
                if (*(u8 **)(o + 0x24) != 0 && (*(u8 **)(o + 0x24))[6] != 0) {
                    o[0x63] = 16;
                }
                *(void **)(g + 0x4A4) = o;
                *(s32 *)(g + 0x4C4) = 2;
            }
        }
    }
}
/* localdecomp:end func_L39_0063D538 */
