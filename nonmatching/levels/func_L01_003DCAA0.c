/* w13c round 2 (2026-12-03, still 3): sched_explain --why: the move to $a1 carries REG_DEAD of the &s40 pseudo (weight 0 vs 1 for la $a0, both priority 3), so sched1 takes it first; retail needs that pseudo live past the call, but cse turns every later s40 read into $sp+0x40. Tried (all 3): static inline accessor for the probe, `if (call)` test, u128 copy into s40, s40 inside pt[2]/struct/one array in retail slot order, q pointer, block-scoped s40/s50. */
/* func_L01_003DCAA0 (1616 B, 34 places): 3 diff at every place (w13c, 2026-12-03; was 193).
 * What closed it: the [!0x1D, source] path written in place with block-scoped x/y pointers (the inline
 * helper hoisted cam + 0xE0 and took a third saved register, pushing m from $s2 to $s3); the whole
 * normalize/cross sequence written into BOTH arms of the 0x1D source test (jump2 cross-jumps them back
 * into retail's single tail; `one` set per arm stays in $f20, cam stays in $s6); a level-row struct
 * (lbu 1 / lwc1 0x4C off the row base); stores in source order b77, b76 / pos0, pos1, pos2, zoff /
 * chained 0.0f as CC = DC = EC; the w16B0 path indexes D_L01_001E29E0 directly (no shared tbl);
 * D_L01_001E29C0 through a per-function .sdata alias (precedent D_L01_001E1C40_00367780 in
 * L01_00363E68.c): gcc then emits one `la` (lui/addiu from the assembler) instead of a split lui that
 * outranked the sqc2 in sched1 (7 -> 3).
 * Left (3 rows, one insn): before the jal func_003D3CB0 in the 0x1D !source arm retail has
 * `la $a0, D_001E29C0` then `move $a1, $s0`; here the move comes first. sched1 ties them on priority
 * (3) and the move wins on reg weight (it carries the REG_DEAD of the &s40 pseudo). Tried: a q = &s40
 * pointer, block-scoped s40/s50, struct copy of D_L01_001EAA20, an inline probe wrapper: same. */
#include "common.h"

/* localdecomp:start func_L01_003DCAA0 */
typedef struct {
    f32 pos[3];
    u8 *owner;
    u128_t trail[4];
    u128_t velocity;
    u8 *source;
    f32 zoff;
    f32 f68, f6C, f70;
    u16 s74;
    u8 b76, b77;
    f32 f78;
    u8 p7C[4];
    u128_t basis;
    u128_t dir;
    s32 mark;
    s32 handle;
    s32 life1, life2;
    u8 pB0[0x0C];
    s32 extra;
} Fx_003DCAA0;

typedef struct {
    u8 p0[0x6E0];
    vu0_v4 v6E0;
    vu0_v4 v6F0;
    u8 p700[0x16B0 - 0x700];
    s32 w16B0;
    u8 p16B4[0x25C0 - 0x16B4];
    u8 *cam;
    s32 state;
    u8 p25C8[0x2874 - 0x25C8];
    s16 h2874;
} Hero_003DCAA0;

typedef struct { u8 b0; u8 b1; u8 p2[0x4A]; f32 f4C; u8 p50[0xA0]; } Lv_003DCAA0;

extern Hero_003DCAA0
 D_001A4BE0_003DCAA0;
extern vu0_v4 D_L01_001E29E0;
extern vu0_v4 D_L01_001E29C0_003DCAA0 __attribute__((section(".sdata")));
extern u128_t D_L01_001EAA20;
extern s16 D_L01_001E0140[] __attribute__((section(".sdata")));
extern Lv_003DCAA0 D_L01_002C5600_003DCAA0[];
extern u8 D_001425C0[];
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_0038CE90(void *, void *, void *);

u8 *func_L01_003DCAA0(u8 *owner, u8 *origin, u8 *source, u8 *dir, u8 *vel, s32 extra, f32 zoff) {
    extern u8 *func_003C24B0(s32, s32);
    extern s32 func_00382498(s32, s32);
    extern f32 func_00382538(void);
    extern f32 func_L01_00443A18(f32, f32);
    extern void func_L01_004CB128(void *, void *, s32);
    extern void func_003C7C38(u8 *);
    extern void func_L01_0044BE50(u8 *, void *, s32);
    extern s32 func_L01_004C85C8(u8 *, s32, f32, f32, f32);
    extern void func_L01_004AA7E8(u8 *, s32);
    vu0_v4 base;
    vu0_v4 t;
    vu0_v4 s20;
    vu0_v4 s30;
    vu0_v4 s40;
    vu0_v4 s50;
    vu0_v4 *tbl;
    vu0_v4 *t1;
    u8 *m;
    Fx_003DCAA0 *v;
    s32 r;
    s32 i;
    f32 *src;
    f32 one;
    u8 *c0;
    u8 *d0;
    u8 *e0;

    m = func_003C24B0(0x1DCE, 0xC0);
    if (m != 0) {
    v = *(Fx_003DCAA0 **)(m + 0x68);
    *(u128_t *)(m + 0x10) = *(u128_t *)origin;
    m[0x30] = 0xFF;
    *(u16 *)(m + 0x32) = 0xFF;
    m[0x31] = 1;
    *(u16 *)(m + 0x34) |= 0x100;
    m[0x20] = 0;
    v->mark = -1;
    r = func_00382498(0, 30);
    v->life1 = (r * 5 + 2) / 6;
    r = func_00382498(10, 60);
    v->extra = extra;
    v->life2 = (r * 5 + 2) / 6;
    if (source != 0) {
        func_L01_004CB128(&base, source, 0);
        v->source = source;
    } else {
        qzero(&base);
    }
    v->velocity = *(u128_t *)vel;
    if (D_001A4BE0_003DCAA0.state == 0x1D) {
        tbl = &D_L01_001E29E0;
        t1 = &tbl[1];
        c0 = m + 0xC0;
        d0 = m + 0xD0;
        e0 = m + 0xE0;
        *(vu0_v4 *)(m + 0xC0) = tbl[0];
        *(vu0_v4 *)(m + 0xD0) = tbl[1];
        *(vu0_v4 *)(m + 0xE0) = tbl[2];
        *(vu0_v4 *)(m + 0x10) = tbl[-2];
        func_0038CE20(&t, &tbl[2], -0.2f);
        vec_add_ba(m + 0x10, m + 0x10, &t);
        func_0038CE20(&s20, t1, -0.25f);
        vec_add_ba(m + 0x10, m + 0x10, &s20);
        func_0038CE20(&s30, tbl, 0.0f);
        vec_add_ab(m + 0x10, m + 0x10, &s30);
        if (source != 0) {
            one = 1.0f;
            vec_sub_ab(c0, &base, m + 0x10);
            func_0038CF68(c0, c0, one);
            func_0038CE90(d0, c0, D_001A4BE0_003DCAA0.cam + 0xE0);
            func_0038CF68(d0, d0, one);
            func_0038CE90(e0, d0, c0);
        } else {
            func_0038CE20(&s40, tbl, 30.0f);
            vec_add_ab(&s40, &tbl[-2], &s40);
            if (func_003D3CB0(&D_L01_001E29C0_003DCAA0, &s40, 0, D_001A4BE0_003DCAA0.cam, 0) != 0) {
                *(u128_t *)&s40 = D_L01_001EAA20;
            }
            one = 1.0f;
            vec_sub_ab(&s50, &s40, m + 0x10);
            func_0038CF68(c0, &s50, one);
            func_0038CE90(d0, c0, D_001A4BE0_003DCAA0.cam + 0xE0);
            func_0038CF68(d0, d0, one);
            func_0038CE90(e0, d0, c0);
        }
    } else if (D_001A4BE0_003DCAA0.h2874 == 1) {
        one = -1.0f;
        func_0038CF68(m + 0xC0, owner + 0xD0, one);
        func_0038CE20(m + 0xD0, owner + 0xC0, one);
        *(u128_t *)(m + 0xE0) = *(u128_t *)(owner + 0xE0);
    } else if (D_001A4BE0_003DCAA0.w16B0 == 1 && source == 0) {
        *(vu0_v4 *)(m + 0xC0) = (&D_L01_001E29E0)[0];
        *(vu0_v4 *)(m + 0xD0) = (&D_L01_001E29E0)[1];
        *(vu0_v4 *)(m + 0xE0) = (&D_L01_001E29E0)[2];
    } else if (source != 0) {
        u8 *x = m + 0xC0;
        u8 *y = m + 0xD0;
        one = 1.0f;
        vec_sub_ab(x, &base, m + 0x10);
        func_0038CF68(x, x, one);
        func_0038CE90(y, x, D_001A4BE0_003DCAA0.cam + 0xE0);
        func_0038CF68(y, y, one);
        func_0038CE90(m + 0xE0, y, x);
    } else {
        *(vu0_v4 *)(m + 0xC0) = D_001A4BE0_003DCAA0.v6F0;
        func_0038CE90(m + 0xD0, m + 0xC0, &D_001A4BE0_003DCAA0.v6E0);
        func_0038CF68(m + 0xD0, m + 0xD0, 1.0f);
        func_0038CE90(m + 0xE0, m + 0xD0, m + 0xC0);
    }
    *(f32 *)(m + 0xCC) = *(f32 *)(m + 0xDC) = *(f32 *)(m + 0xEC) = 0.0f;

    v->owner = owner;
    v->f6C = func_003824E0(4.0f, 10.0f);
    v->s74 = 0xFA;
    if (D_L01_002C5600_003DCAA0[D_001425C0[0x97]].b1 >= 4) {
        v->s74 = 100;
        v->f6C = func_003824E0(50.0f, 70.0f);
    }
    v->f70 = func_L01_00443A18(6.0f, 10.0f);
    v->f68 = D_L01_002C5600_003DCAA0[D_001425C0[0x97]].f4C * 0.020000001f * 0.8f;
    v->f78 = func_00382538();
    v->b77 = 1;
    v->b76 = 1;
    v->basis = *(u128_t *)(m + 0xC0);
    v->dir = *(u128_t *)dir;
    for (i = 0; i < 4; i++) {
        v->trail[i] = *(u128_t *)(m + 0x10);
    }
    if (source != 0) {
        src = (f32 *)(source + 0x10);
        v->pos[0] = src[0];
        v->pos[1] = src[1];
        v->pos[2] = src[2] + zoff;
        v->zoff = zoff;
    }
    *(u128_t *)&t = *(u128_t *)(owner + 0x10);
    t.z = *(f32 *)(origin + 8);
    if (func_003D3CB0(&t, origin, 0, D_001A4BE0_003DCAA0.cam, 0) != 0) {
        m[0xBC] = 1;
        *(u128_t *)(m + 0x10) = D_L01_001EAA20;
    }
    func_003C7C38(m);
    func_L01_0044BE50(m, D_L01_001E0140, 0x1F);
    v->handle = func_L01_004C85C8(m, 0, 1.0f, 1.0f, 1.0f);
    *(f32 *)(m + 0x2C) = *(f32 *)(m + 0x2C) * 2.5f;
    *(s32 *)(m + 0x98) = 0;
    *(u16 *)(m + 0x34) = (*(u16 *)(m + 0x34) | 0x41) & 0xEFFF;
    func_L01_004AA7E8(m, 1);
    }
    return m;
}
/* localdecomp:end func_L01_003DCAA0 */
