/* c8 (2026-12-07, nobetter): 9 stays. The -dG dump confirms the mechanism: PRE numbers its reaching registers in
 * hash-bucket order, (13258 + regno + offset) % 141: i+1 (reg 117) at 122 before pool+0x500 (reg 118) at 133; retail
 * needs the reverse, i.e. N = 147 (about 12 more RTL insns at gcse time, max_cuid 292-295 against 280-283) or pool's
 * register at least 9 above i's. Measured (tools/check.py, the file's line, table size): the 16 combinations of
 * `dst->` / `pool->dst[j].` for the header, colour, uv and func_0038CE20 groups give 135-149 but 147 only with 285
 * or 322 diff; all 24 declaration orders of i/pool/j/alpha, pool/alpha/j declared in the loop body (pool gets
 * reg 119-121): 9 at 141; a static inline helper for the four func_0038CE20 calls: 234; 15 small rewrites (ternary
 * alpha, `+` for `|`, no continue, typed pool index, (j % 2 + 1) * 4, ...): the same RTL count after cse1. */
/* w13o (2026-12-03): 9 diff (was 318): plain for loop, no colour var, chained colour stores, func_L01_00305F00 row helper, late pos; left: i+1 / pool+0x500 spill slots swapped (gcse table 141 vs 147 buckets). Mixing dst and pool->dst[j] accesses gives 147 and MATCH, rejected by the maintainer as steering. */
/* func_L01_00306A98, w13o: clean all-dst form, 9 diff (i+1 / pool->u spill slots 0x74/0x78 swapped: gcse table 141 buckets vs retail 147). */
#include "common.h"
/* localdecomp:start func_L01_00306A98 */
#include "vu0.h"
typedef struct { u8 pad0; u8 level; u8 pad2[0xEE]; } Row_00306A98;
typedef struct {
    f32 vertex[4][4];
    s32 color[4];
    f32 uv[4][2];
    long tag, texture, mode, clamp;
} Packet_00306A98;
__asm__(".extern D_L01_001DC5C8, 4");
extern Pool_003068B8 *D_L01_001DC5C8;
extern u8 D_001425C0[];
extern Row_00306A98 D_L01_002C5600_00306A98[];
static inline Row_00306A98 *weapon_row_00306A98(s32 item) {
    return D_L01_002C5600_00306A98 + D_001425C0[item];
}
extern vu0_v4 D_L01_001E29C0;
typedef struct {
    u8 pad0[0x20];
    s128_003068B8 flame_pos[2]; /* 0x20 */
    u8 pad40[0x60 - 0x40];
    Packet_00306A98 src[2];     /* 0x60: the quads' model vertices */
    u8 pad180[0x2A0 - 0x180];
    Packet_00306A98 dst[2];     /* 0x2A0: the quads drawn */
    u8 pad3C0[0x4E0 - 0x3C0];
    s32 flip[4];                /* 0x4E0 */
    f32 u_speed[4];             /* 0x4F0 */
    f32 u[4];                   /* 0x500 */
    f32 strength;               /* 0x510 */
    s32 active;                 /* 0x514 */
    s32 phase;                  /* 0x518 */
    u8 pad51C[0x530 - 0x51C];
} Pool_00306A98;
void func_L01_00306A98(s32 arg)
{
    extern void func_L01_00307058(s32, f32 *, f32 *, s32, f32);
    extern long func_00389598(s32);
    extern void func_003C5180(void *, void *, s32);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_003D2DA0();
    f32 matrix[4][4];
    vu0_v4 delta;
    vu0_v4 direction;
    s32 i;
    Pool_00306A98 *pool;
    s32 j;
    s32 alpha;
    for (i = 0; i < 10; i++) {
        pool = (Pool_00306A98 *)(i * sizeof(Pool_00306A98) + (u32)D_L01_001DC5C8);
        if (pool->active != 1) continue;
        if (pool->phase == 1) alpha = (s32)(pool->strength * 64.0f * 2.0f);
        else alpha = 64;
        if (weapon_row_00306A98(0x11)->level >= 4) {
            func_L01_00307058(arg, (f32 *)&pool->flame_pos[0], (f32 *)pool, (alpha << 24) | 0x802020, 0.35f);
            func_L01_00307058(arg, (f32 *)&pool->flame_pos[0], (f32 *)pool, (alpha << 24) | 0xFFFFFF, 0.075f);
            continue;
        }
        func_L01_00307058(arg, (f32 *)&pool->flame_pos[0], (f32 *)pool, (alpha << 24) | 0x103080, 0.35f);
        func_L01_00307058(arg, (f32 *)&pool->flame_pos[0], (f32 *)pool, (alpha << 24) | 0xFFFFFF, 0.075f);
        for (j = 0; j < 2; j++) {
            Packet_00306A98 *dst = &pool->dst[j];
            f32 *pos;
            dst->texture = func_00389598(23);
            dst->mode = 0xFF9000000260L;
            dst->tag = 0;
            dst->clamp = ((long)(j % 2 + 1) << 2) | 0x8000000040L;
            if (weapon_row_00306A98(0x11)->level >= 4) {
                dst->color[0] = dst->color[2] = (alpha << 24) + 0x803010;
                dst->color[1] = dst->color[3] = 0x803010;
            } else {
                dst->color[0] = dst->color[2] = (alpha << 24) + 0x103080;
                dst->color[1] = dst->color[3] = 0x103080;
            }
            if (pool->flip[j] != 0) {
                dst->uv[0][0] = pool->u[j] + 0.0f;
                dst->uv[0][1] = 0.0f;
                dst->uv[1][0] = pool->u[j] + 1.0f;
                dst->uv[1][1] = 0.0f;
                dst->uv[2][0] = pool->u[j] + 0.0f;
                dst->uv[2][1] = 1.0f;
                dst->uv[3][0] = pool->u[j] + 1.0f;
                dst->uv[3][1] = 1.0f;
            } else {
                dst->uv[0][0] = pool->u[j] + 0.0f;
                dst->uv[0][1] = 1.0f;
                dst->uv[1][0] = pool->u[j] + 1.0f;
                dst->uv[1][1] = 1.0f;
                dst->uv[2][0] = pool->u[j] + 0.0f;
                dst->uv[2][1] = 0.0f;
                dst->uv[3][0] = pool->u[j] + 1.0f;
                dst->uv[3][1] = 0.0f;
            }
            pos = (f32 *)&pool->flame_pos[j];
            vec_sub_ba(&delta, &D_L01_001E29C0, pos);
            func_003C5180(pos, &direction, 1);
            func_0038CF68(matrix[0], (f32 *)&delta, 1.0f);
            func_0038CE90(matrix[1], matrix[0], &direction);
            func_0038CF68(matrix[1], matrix[1], 1.0f);
            func_0038CE90(matrix[2], matrix[1], matrix[0]);
            matrix[3][0] = pos[0];
            matrix[3][1] = pos[1];
            matrix[3][2] = pos[2];
            matrix[3][3] = 1.0f;
            if (pool->phase == 1) {
                func_0038CE20(pool->dst[j].vertex[0], pool->src[j].vertex[0], 0.5f);
                func_0038CE20(pool->dst[j].vertex[1], pool->src[j].vertex[1], 0.5f);
                func_0038CE20(pool->dst[j].vertex[2], pool->src[j].vertex[2], 0.5f);
                func_0038CE20(pool->dst[j].vertex[3], pool->src[j].vertex[3], 0.5f);
            } else {
                func_0038CE20(pool->dst[j].vertex[0], pool->src[j].vertex[0], pool->strength);
                func_0038CE20(pool->dst[j].vertex[1], pool->src[j].vertex[1], pool->strength);
                func_0038CE20(pool->dst[j].vertex[2], pool->src[j].vertex[2], pool->strength);
                func_0038CE20(pool->dst[j].vertex[3], pool->src[j].vertex[3], pool->strength);
            }
            func_003D2DA0(dst, matrix[0], 0);
        }
    }
}
/* localdecomp:end func_L01_00306A98 */
