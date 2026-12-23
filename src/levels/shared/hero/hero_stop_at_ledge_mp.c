#include "common.h"

/* localdecomp:start func_L39_006384C0 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_006384C0;
typedef union {
    u8 b[16];
    u32 w[2];
} Buf_006384C0;
typedef struct {
    u8 pad0[0xA0];
    V4_006384C0 fA0;
    u8 padB0[0x120 - 0xB0];
    V4_006384C0 f120;
    u8 pad130[0x2DE - 0x130];
    s16 h2DE;
    u8 pad2E0[0x33A - 0x2E0];
    s16 h33A;
    u8 pad33C[0x377 - 0x33C];
    u8 b377;
    u8 pad378[0x19E4 - 0x378];
    u8 b19E4;
    u8 pad19E5;
    u8 b19E6;
    u8 pad19E7[0x2468 - 0x19E7];
    f32 f2468;
    u8 pad246C[0x2524 - 0x246C];
    s32 f2524;
} G_006384C0;
typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    u8 pad20[0x20];
    u8 f40[0x10];
} D_0025F740_006384C0;

extern u8 D_L39_004997E0[];
extern D_0025F740_006384C0 D_L39_0025F740;
extern f32 func_L39_006325D8(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L39_00632298(void *, void *, void *, f32);
extern void func_L39_00632888(void *, void *, void *, f32);
extern void func_L39_00632558(void *, void *, void *, f32);
extern void func_L39_00632988(void *, void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
extern f32 func_L39_00632100(void *, void *);
void func_L39_006387D0(u8 *a0, f32 s);

/* Ledge guard: probes downward a little ahead of the moving hero (at least min_distance away)
   and, when there is no walkable ground there, stops him and returns 1. Returns 0 when he is not
   moving, when ground is found, or when the checks at the top rule it out. */
s32 func_L39_006384C0(G_006384C0 *hero, f32 lookahead, f32 min_distance) {

    if (func_L39_006325D8(hero, &hero->f120) == 0.0f) {
        return 0;
    }
    if (hero->f2468 > 0.5f) {
        u8 *q = &hero->b19E6;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            Buf_006384C0 buf;
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 mm = n + 1;
            u8 *d = buf.b;
            s32 i;
            u32 x, y;
            for (i = 0; i < 40; i += 5) {
                *d++ = D_L39_004997E0[mm + ((k + i) & 7) * 255];
            }
            x = buf.w[0] ^ (u32)q;
            y = buf.w[1] ^ x;
            buf.w[0] = x;
            buf.w[1] = y;
            r = y;
        }
        if ((r ^ 6) != 0 && hero->h33A == 0 && hero->b377 == 0) {
            return 0;
        }
    }
    if (hero->h2DE != 0) {
        return 0;
    }
    {
    V4_006384C0 probe_top;
    V4_006384C0 probe_bottom;
    s32 should_stop;
    {
        u8 *q = &hero->b19E4;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            Buf_006384C0 buf;
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 mm = n + 1;
            u8 *d = buf.b;
            s32 i;
            u32 x, y;
            for (i = 0; i < 40; i += 5) {
                *d++ = D_L39_004997E0[mm + ((k + i) & 7) * 255];
            }
            x = buf.w[0] ^ (u32)q;
            y = buf.w[1] ^ x;
            buf.w[0] = x;
            buf.w[1] = y;
            r = y;
        }
        if ((r ^ 0x1F) == 0) {
            lookahead = 2.0f;
        }
    }
    func_0038CE20(&probe_top, &hero->f120, lookahead);
    if (0.0f < min_distance && func_L39_006325D8(hero, &probe_top) < min_distance) {
        func_L39_00632298(hero, &probe_top, &probe_top, 0.0f);
        func_L39_00632888(hero, &probe_top, &probe_top, min_distance);
    }
    func_L39_00632558(hero, &probe_top, &probe_top, 0.0f);
    should_stop = 1;
    vec_add_ab(&probe_top, &probe_top, &hero->fA0);
    probe_bottom = probe_top;
    func_L39_00632988(hero, &probe_top, &probe_top, 0.3f);
    func_L39_00632988(hero, &probe_bottom, &probe_bottom, -0.35f);
    if (func_003D3CB0(&probe_top, &probe_bottom, 4, hero->f2524, 0) != 0) {
        D_0025F740_006384C0 *p = &D_L39_0025F740;
        if (p->f1C > 0 && func_L39_00632100(hero, p->f40) <= 0.87266463f) {
            should_stop = 0;
        }
    }
    if (should_stop == 0) {
        return 0;
    }
    func_L39_006387D0((u8 *)hero, 0.0f);
    return 1;
    }
}
/* localdecomp:end func_L39_006384C0 */
