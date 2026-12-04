/* w16i (2026-12-03, nobetter count, cleaner form): 10 diff, same sched2 slot of lwc1 D_L32_001DF198 as before, but now with
 * NO const globals (all D_ declared plain f32/s32 like the L30 siblings) and no `amplitude` reuse. Typed structs for a0/a1
 * do it: gcc 2.95 alias.c fixed_scalar_and_varying_struct_p says a scalar global at a fixed address cannot alias a struct
 * field at a varying address, so D_1AC/1C4/18C/188 loads move above the a1/a0 field stores exactly as the old `const`
 * did; the u128 copy uses the `*(u128_t *)&a0->pos = ...` idiom (L30_003427F8.c:70) so it is not in-struct and still blocks
 * the D_1A8/1A4 loads. Measured: the old draft's 10 depends on the mixed const set (all non-const raw: 39, all const: 120,
 * flipping single globals 12-125); this form drops that.
 * Remaining 10: retail's sched2 has lwc1 D_198 not ready before t=7, i.e. dependent on the a1->f14 store (it must stay
 * after swc1 0x14), while the register result needs sched1 to load D_198 early (chain qty born early so local-alloc gives
 * the D_198*h8*hi/256 chain $f21 and (v & 0xFF) $f20: chain pri 3*12/len vs f20 2*4/len; and 0.00390625 must be born after
 * the a0->pos.x add, else its $f3 overlaps t2 and t2/f4 swap $f3/$f4). Any form making D_198 depend on the store (raw f14
 * store, k = D_198 after the store, D_198 as array) puts the 1/256 const at sched1 t4 (only ready memory insn): 27-52.
 * Tried (all worse or 10): 224 scripted orders of alpha/store/k/w4/x with D_1B0 and D_198 const/non-const/k, single add
 * after the if/else (18-37), ternary (62), no d variable (62), store in each arm (cross-jumped tail stays its own sched2
 * block: 57), w4 read split into c = a0->w4 & mask at several points (10-19), do{}while(0) around f20 or the tail (43-65). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L32_003BE5E0 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 b8;
    u8 pad9;
    s16 hA;
    f32 fC;
    vu0_v4 pos;
} P_003BE5E0;
typedef struct {
    u8 *moby;
    void *v4;
    s16 h8;
    u16 hA;
    u16 hC;
    u16 hE;
    f32 f10;
    f32 f14;
} Q_003BE5E0;
extern f32 D_L32_001DF1A8; __asm__(".extern D_L32_001DF1A8, 4");
extern f32 D_L32_001DF1A4; __asm__(".extern D_L32_001DF1A4, 4");
extern f32 D_L32_001DF1AC; __asm__(".extern D_L32_001DF1AC, 4");
extern f32 D_L32_001DF1C4; __asm__(".extern D_L32_001DF1C4, 4");
extern f32 D_L32_001DF18C; __asm__(".extern D_L32_001DF18C, 4");
extern f32 D_L32_001DF188; __asm__(".extern D_L32_001DF188, 4");
extern s32 D_L32_001DF178; __asm__(".extern D_L32_001DF178, 4");
extern s32 D_L32_001DF17C; __asm__(".extern D_L32_001DF17C, 4");
extern f32 D_L32_001DF1A0; __asm__(".extern D_L32_001DF1A0, 4");
extern f32 D_L32_001DF19C; __asm__(".extern D_L32_001DF19C, 4");
extern f32 D_L32_001DF1B0; __asm__(".extern D_L32_001DF1B0, 4");
extern f32 D_L32_001DF198; __asm__(".extern D_L32_001DF198, 4");
extern f32 func_003824E0(f32, f32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern f32 func_L03_0034B440(f32, f32, f32, s32, s32, s32);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);

void func_L32_003BE5E0(P_003BE5E0 *a0, Q_003BE5E0 *a1) {
    u8 *p;
    void *q;
    f32 f21, f20, d, t, t2, f4, alpha;
    u16 v;
    if (a1 == 0) return;
    p = a1->moby;
    q = a1->v4;
    if (p == 0 || q == 0) return;
    if (a1->hA & 1) {
        *(u128_t *)&a0->pos = *(u128_t *)(p + 0x10);
        a1->f10 = func_003824E0(D_L32_001DF1A8, D_L32_001DF1A4);
        a1->f14 = func_003824E0(-D_L32_001DF1AC, D_L32_001DF1AC);
        a0->pos.x += func_003824E0(-D_L32_001DF1C4, D_L32_001DF1C4);
        a0->fC = func_003824E0(D_L32_001DF18C, D_L32_001DF188);
        a0->w4 = func_0038DBD8(D_L32_001DF178, D_L32_001DF17C, func_003824E0(0.0f, 1.0f));
    }
    f4 = func_L03_0034B440((f32)a0->hA, (f32)a1->h8, 1.0f, 1, 0, 0);
    if (*(f32 *)(p + 0x18) < a0->pos.z || a1->f10 > 0.0f) {
        a1->f10 -= D_L32_001DF1A0;
        a0->pos.z += a1->f10;
    }
    t = a1->f14;
    if (t < 0.0f) {
        d = D_L32_001DF19C;
        t2 = t + d;
    } else {
        d = -D_L32_001DF19C;
        t2 = t + d;
    }
    alpha = D_L32_001DF1B0 * (1.0f - f4);
    a1->f14 = t2;
    a0->w4 = (a0->w4 & 0xFFFFFF) | ((s32)alpha << 24);
    a0->pos.x += t2;
    v = a1->hE;
    f21 = D_L32_001DF198 * (f32)a1->h8 * (f32)(v >> 8) * 0.00390625f;
    f20 = (f32)(v & 0xFF);
    a0->b8 = (s32)func_003C4088(f20, f20 + (f20 + f21), func_L03_0034B148(a0->hA, a1->h8, 0.0f));
}
/* localdecomp:end func_L32_003BE5E0 */
