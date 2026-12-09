#include "common.h"

/* localdecomp:start func_L32_003B6618 */
extern s32 func_00382498(s32, s32);

s32 func_L32_003B6618(void *arg0) {
    s32 i;
    s32 idx;
    f32 *p;
    f32 thr;

    idx = -1;
    thr = *(f32 *)((u8 *)arg0 + 0x10);
    p = (f32 *)(*(u8 **)((u8 *)arg0 + 0x68) + 0xB0);
    for (i = 0; i < 16; i++, p++) {
        if (*p <= thr) {
            if (*p > 1.0f) {
                idx = i;
            }
        }
    }
    if (idx == -1) {
        return -2;
    }
    return func_00382498(-1, idx);
}
/* localdecomp:end func_L32_003B6618 */

/* localdecomp:start func_L32_003B66A0 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
extern f32 D_L32_001DEF44; __asm__(".extern D_L32_001DEF44, 4");
extern f32 D_L32_001DEF4C; __asm__(".extern D_L32_001DEF4C, 4");
extern f32 D_L32_001DEF48; __asm__(".extern D_L32_001DEF48, 4");
extern f32 D_L32_001DEF1C; __asm__(".extern D_L32_001DEF1C, 4");
extern f32 D_L32_001DEF64; __asm__(".extern D_L32_001DEF64, 4");
extern f32 D_L32_001DEF60; __asm__(".extern D_L32_001DEF60, 4");
extern f32 D_L32_001DEF58; __asm__(".extern D_L32_001DEF58, 4");
extern f32 D_L32_001DEF68; __asm__(".extern D_L32_001DEF68, 4");
extern s32 D_L32_001DEF30; __asm__(".extern D_L32_001DEF30, 4");
extern s32 D_L32_001DEF2C; __asm__(".extern D_L32_001DEF2C, 4");
extern s32 D_L32_001DEF28; __asm__(".extern D_L32_001DEF28, 4");
extern s32 D_L32_001DEF24; __asm__(".extern D_L32_001DEF24, 4");
extern f32 D_L32_001DEF20; __asm__(".extern D_L32_001DEF20, 4");
extern f32 D_L32_001DEF50; __asm__(".extern D_L32_001DEF50, 4");
extern f32 D_L32_001DEF18; __asm__(".extern D_L32_001DEF18, 4");
extern u8 D_L32_001E9980[];
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003C4088(f32, f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_L03_0034B148(s32, s32, f32);
extern s32 func_0038DBD8(f32, s32, s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);

void func_L32_003B66A0(u8 *a0, u8 *a1) {
    u8 *p;
    u8 *q;
    f32 f20, f21, f22, f23, f24, f25, f26, f27;
    f32 fs, fz;
    u16 v;
    f32 vC[4];
    f32 vA[4];
    f32 vB[4];
    if (a1 != 0) {
        p = *(u8 **)a1;
        q = *(u8 **)(a1 + 4);
        if (p != 0) if (q != 0) {
            v = *(u16 *)(a1 + 0xE);
            f25 = (f32)(v & 0xFF);
            f26 = D_L32_001DEF44 * (f32)*(s16 *)(a1 + 8) * (f32)(v >> 8) * 0.00390625f;
            f27 = func_003C4088(D_L32_001DEF4C, D_L32_001DEF48, (f32)*(u8 *)(a1 + 0xC) * 0.00390625f);
            if (*(u16 *)(a1 + 0xA) & 1) {
                f21 = 0.0f;
                f24 = 1.0f;
                f23 = func_0038DAB8(func_0038DB48(func_003824E0(-D_L32_001DEF1C, D_L32_001DEF1C)), 3.1415927f);
                f22 = func_003824E0(D_L32_001DEF64, D_L32_001DEF60);
                f20 = func_0038DB48(func_003824E0(f21, 6.2831855f));
                func_003C2F58(p, 0, a0 + 0x10);
                vA[0] = func_0038D098(f20) * D_L32_001DEF58;
                vA[2] = func_0038D0B0(f20) * D_L32_001DEF58;
                vA[1] = f21;
                vec_add_ab(a0 + 0x10, a0 + 0x10, vA);
                *(f32 *)(a0 + 0x14) += D_L32_001DEF68;
                vB[0] = func_0038D098(f23) * f22;
                vB[2] = func_0038D0B0(f23) * f22;
                *(f32 *)(a1 + 0x10) = vB[0];
                vB[1] = f21;
                *(f32 *)(a1 + 0x14) = vB[2];
                *(s32 *)(a1 + 0x18) = func_0038DBD8(func_003824E0(f21, f24), D_L32_001DEF30, D_L32_001DEF2C);
                *(s32 *)(a1 + 0x1C) = func_0038DBD8(func_003824E0(f21, f24), D_L32_001DEF28, D_L32_001DEF24);
            }
            *(f32 *)(a1 + 0x14) += D_L32_001DEF20;
            *(u128_t *)vC = *(u128_t *)(a0 + 0x10);
            vC[0] += *(f32 *)(a1 + 0x10);
            vC[2] += *(f32 *)(a1 + 0x14);
            if (func_003D3CB0(a0 + 0x10, vC, 1, p, 0) != 0) {
                u8 *g = D_L32_001E9980;
                if (*(s32 *)(g + 0x18) != 0) {
                    f32 z = vC[2];
                    f32 d = *(f32 *)(a1 + 0x10) * 0.74f;
                    vC[0] = *(f32 *)(a0 + 0x10) + d;
                    vC[2] = (*(f32 *)(a0 + 0x14) <= *(f32 *)(g + 0x24)) ? z - d : z + d;
                }
            }
            *(u128_t *)(a0 + 0x10) = *(u128_t *)vC;
            fs = f25 + f26;
            fz = 0.0f;
            *(f32 *)(a0 + 0xC) = func_003C4088(D_L32_001DEF50, f27, func_L03_0034B148(*(s16 *)(a0 + 0xA), *(s16 *)(a1 + 8), fz));
            *(s32 *)(a0 + 4) = func_0038DBD8(func_L03_0034B148(*(s16 *)(a0 + 0xA), *(s16 *)(a1 + 8), fz), *(s32 *)(a1 + 0x18), *(s32 *)(a1 + 0x1C));
            *(s32 *)(a0 + 4) = (*(s32 *)(a0 + 4) & 0xFFFFFF) + ((s32)(func_L03_0034B148(*(s16 *)(a1 + 8) - *(s16 *)(a0 + 0xA), *(s16 *)(a1 + 8), D_L32_001DEF18) * 128.0f) << 24);
            *(u8 *)(a0 + 8) = (s32)func_003C4088(f25, fs, func_L03_0034B148(*(s16 *)(a0 + 0xA), *(s16 *)(a1 + 8), fz)) % 256;
        }
    }
}
/* localdecomp:end func_L32_003B66A0 */

/* localdecomp:start func_L32_003B6A58 */
extern s32 D_L32_001DF9C0;
extern s32 D_L32_001DEE70;
__asm__(".extern D_L32_001DEE70, 4");
extern s32 D_L32_001DEE70_sdata[] __attribute__((section(".sdata")));
typedef int u128_003B6A58 __attribute__((mode(TI)));
typedef struct Q_003B6A58 {
    u8 pad00[0x80];
    u8 f80[0x210 - 0x80];
} Q_003B6A58;
typedef struct R_003B6A58 {
    u8 pad00[0x68];
    Q_003B6A58 *f68;
    u8 pad6C[0x100 - 0x6C];
} R_003B6A58;
extern R_003B6A58 *D_L32_001DFE1C[] __attribute__((section(".sdata")));

typedef struct {
    u8 pad00[0x68];
    f32 *geometry;
} Spawned_003B6A58;
typedef struct {
    u8 pad00[0x130];
    f32 anchorX;
    u8 pad134[0x1C];
    struct SpawnTable_003B6A58 { Spawned_003B6A58 *items[48]; } slots;
    u8 pad210[0x14];
    f32 band0, band1, maxX;
    s32 tile;
    u8 pad234[4];
    f32 minX;
    u8 pad23C[0x14];
    f32 anchorZ;
} SpawnerState_003B6A58;
typedef struct {
    u8 pad00[0x10];
    f32 x, y, z;
    u8 pad1C[0x4C];
    SpawnerState_003B6A58 *state;
} Spawner_003B6A58;
void func_L32_003B6A58(Spawner_003B6A58 *obj)
{
    extern void func_003C2F58(void *, s32, void *);
    extern s32 func_00382498(s32, s32);
    extern Spawned_003B6A58 *func_L32_0039FE78(u128_003B6A58 *, s32, s32, f32 *, f32 *);
    SpawnerState_003B6A58 *st;
    struct SpawnTable_003B6A58 *tbl;
    Spawned_003B6A58 **q, **slot;
    s32 i, flag, found, n, j, lo, hi, off, size;
    u128_003B6A58 vec;
    f32 y;
    f32 *p;
    Spawned_003B6A58 *res;

    flag = 0;
    st = obj->state;
    tbl = &st->slots;
    q = tbl->items;
    i = 0x2F;
loop1:
    if (*q != 0) {
        if (!(((u8 *)*q)[0x20] < 0xFD)) {
            *q = 0;
        }
    }
    i--;
    q++;
    if (i >= 0) goto loop1;
    y = obj->x;
    if (!(st->maxX < y)) {
        if (st->band1 < y) {
            flag = (D_L32_001DF9C0 % D_L32_001DEE70_sdata[2]) == 0;
        } else if (st->band0 < y) {
            flag = (D_L32_001DF9C0 % D_L32_001DEE70_sdata[1]) == 0;
        } else if (st->minX < y) {
            flag = (D_L32_001DF9C0 % D_L32_001DEE70) == 0;
        }
    }
    if (flag) {
        found = 0;
        i = 0;
        size = 0x210;
        for (; i < 0x30 && !found; i++) {
            slot = &tbl->items[i];
            if (*slot == 0) {
                found = 1;
                func_003C2F58(obj, 1, &vec);
                if (obj->x > st->band1) {
                    hi = 3;
                    lo = 2;
                } else {
                    hi = 1;
                    lo = 0;
                }
                n = func_00382498(lo, hi);
                off = n * size + 0x80;
                res = func_L32_0039FE78(&vec, (s32)D_L32_001DFE1C[0][st->tile].f68 + off, 1, 0, 0);
                do {
                    *slot = res;
                } while (0);
                if (tbl->items[i] != 0) {
                    p = tbl->items[i]->geometry + 64;
                    for (j = 0x1F; j >= 0; j--, p++) {
                        p[-0x20] += obj->x - st->anchorX;
                        p[0] += obj->z - st->anchorZ;
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L32_003B6A58 */
