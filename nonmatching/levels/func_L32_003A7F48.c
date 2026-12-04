/* w16c (2026-12-03, nobetter): 6, re-measured; the 6 does NOT depend on a steering form: this copy drops the named-constant locals `one` and `k` and the block-scoped u16 color (L30_003502D0 tail wording), still 6. sched2 trace: andi (293) ready at t5 (lhu t2, srl anti t4) and issues with cvt hi (309); retail needs andi not ready before t6 (t6 mul+andi, t7 cvt lo+lh a0). Only dependence shape that reproduces retail exactly (hand-simulated): a scheduling barrier whose first insn is cvt hi with lui 1/256 and D/life loads before it and the D*life mul after it, i.e. no plain C (loop-note barrier = banned steering). Tried: single store after the clamp (17, sched1 interblock hoists loads; 17 with -fno-sched-interblock), sibling ternary clamp (1<f)?1:f as func_L32_003B43F8 (54-63), the whole tail in a static inline helper per arm (67, arms schedule differently, no cross-jump), -fno-sched-interblock line (6). */
/* w2 (2026-12-02): 6 diff; same insn run and cause as func_L24_003A9C10. */
/* w3c (2026-11-30), 6: 8 tail wordings (scale s = D*life*hi/256 precomputed, D*life first in its own local, s32 color/int lo, age read into a local before the call, (f32)life local, (f32)hi*(D*life), 1/256 first): 6 diff at best (others 7-20); the andi/mul.s and lh age order is sched1 priority, untouched by statement order. */
/* PAL near miss (k6-a3, 2026-11-26): 6 raw / 5 aligned rows with the file's flags (was 55 raw).
 * Found: v = o->vars read before the o null test (as the matched L30 particle callbacks do), the alpha
 * clamp as an if/else whose arms each store al |= ...; a0->color = al (cross-jumped tail, and it ends
 * sched1's region so the life/colour loads start the next block).
 * Left: in the alpha interpolation tail retail issues mul.s D*life before the `andi 0xff` of the colour's low
 * byte and loads a0->age after cvt.s.w of lo; ours does andi first and loads age early (scheduling only).
 */
#include "common.h"

extern f32 D_L32_001DE8C0;
extern f32 D_L32_001DE8D4;
extern f32 D_L32_001DE8C8;
extern f32 D_L32_001DE8C4;
extern s32 D_L32_001DE8A8;
extern s32 D_L32_001DE8AC;
extern f32 D_L32_001DE8B0;
extern f32 D_L32_001DE8D0;
extern f32 D_L32_001DE8D8;
extern u8 D_L32_002A2E40[];
__asm__(".extern D_L32_001DE8C0, 4");
__asm__(".extern D_L32_001DE8D4, 4");
__asm__(".extern D_L32_001DE8C8, 4");
__asm__(".extern D_L32_001DE8C4, 4");
__asm__(".extern D_L32_001DE8A8, 4");
__asm__(".extern D_L32_001DE8AC, 4");
__asm__(".extern D_L32_001DE8B0, 4");
__asm__(".extern D_L32_001DE8D0, 4");
__asm__(".extern D_L32_001DE8D8, 4");
extern void func_L02_003BAFA0(void *, void *, void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_0038DBD8(f32, s32, s32);
extern s32 func_00382498(s32, s32);
extern f32 func_L03_0034B440(f32, f32, f32, s32, s32, s32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern f32 func_003C4088(f32, f32, f32);

typedef struct { u8 pad00[0x68]; u8 *vars; } Owner_003A7F48;
typedef struct {
    Owner_003A7F48 *owner;
    void *system;
    s16 life;
    u16 flags;
    s16 threshold;
    u16 color;
    f32 speedY, speedX, speedX2, speedZ;
} Params_003A7F48;
typedef struct {
    u8 pad00[4];
    u32 color;
    u8 alpha;
    u8 pad09;
    s16 age;
    f32 size, x, y, z;
} Particle_003A7F48;

void func_L32_003A7F48(Particle_003A7F48 *a0, Params_003A7F48 *a1) {
    Owner_003A7F48 *o;
    u8 *v;
    void *t;
    f32 y;
    f32 r, f1, lo, x;
    s32 al;
    s32 hi;
    if (a1 != 0) {
        o = a1->owner;
        v = o->vars;
        t = a1->system;
        if (o != 0) {
            if (v != 0 && t != 0) {
                if (a1->flags & 1) {
                    func_L02_003BAFA0(o, D_L32_002A2E40, &a0->x, &a1->speedX, 0.0f);
                    a0->y = a0->y + D_L32_001DE8C0;
                    a1->speedY = 0.0f;
                    a1->speedX2 = D_L32_001DE8D4 * *(f32 *)(v + 0x90);
                    a1->speedZ = D_L32_001DE8D4 * *(f32 *)(v + 0x98);
                    a0->color = func_0038DBD8(func_003824E0(0.0f, 1.0f), D_L32_001DE8A8, D_L32_001DE8AC);
                    y = func_003824E0(D_L32_001DE8C8, D_L32_001DE8C4);
                    a0->size = y;
                    a1->threshold = func_00382498(0, a1->life);
                }
                r = func_L03_0034B440((f32)a0->age, (f32)a1->life, 1.0f, 1, 0, 0);
                if (a0->age < a1->threshold) {
                    a1->speedY = a1->speedY + D_L32_001DE8B0;
                    a0->z = a0->z + a1->speedY;
                    a0->x = a0->x + a1->speedX2;
                    a0->z = a0->z + a1->speedZ;
                }
                f1 = (1.0f - r) / D_L32_001DE8D0;
                al = a0->color & 0xFFFFFF;
                if (1.0f < f1) {
                    al |= 128 << 24;
                    a0->color = al;
                } else {
                    al |= (s32)(f1 * 128.0f) << 24;
                    a0->color = al;
                }
                lo = a1->color & 0xFF;
                x = lo + (lo + D_L32_001DE8D8 * a1->life * (a1->color >> 8) * 0.00390625f);
                a0->alpha = func_003C4088(lo, x, func_L03_0034B148(a0->age, a1->life, 0.0f));
            }
        }
    }
}
