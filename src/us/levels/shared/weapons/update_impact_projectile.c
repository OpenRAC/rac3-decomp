#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0053E740 (src/levels/shared/L39_0053E740.c) */
extern void func_003BD360(void *);

/* localdecomp:start func_L39_0053DFA0 */
/* Log: matched after 4 rounds. The switch (not an if chain) gives retail's block layout; `zero_vector_mp_us` needs
 * section(".sdata") to be loaded with one la per call; the callee `ball_damage_pushed` is declared with its floats first
 * (same registers as the int-first form, but it reorders the argument set-up the way retail has it). */
#include "vu0.h"

typedef struct {
    vu0_v4 f0;
    s32 f10;
    f32 f14;
    u8 pad18[0xC];
    s32 f24;
} ImpactProjectileVars;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 f10;
    u8 f20;
    u8 pad21[0x47];
    ImpactProjectileVars *f68;
    u8 pad6C[0x3E];
    u16 fAA;
    u8 padAC[0x14];
    vu0_v4 fC0;
    vu0_v4 fD0;
    vu0_v4 fE0;
} ImpactProjectileMoby;

typedef struct {
    u8 pad0[0x1A];
    u16 f1A;
    u8 pad1C[0x14];
} ImpactDamageRecord;

extern s32 coll_hit_moby_mp_us __attribute__((section(".data")));
extern f32 zero_vector_mp_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AF30_0053DFA0, 4");
__asm__(".extern D_L39_0024AF50_0053DFA0, 4");
__asm__(".extern D_L39_0024AF54_0053DFA0, 4");
extern f32 D_L39_0024AF30_0053DFA0;
extern s32 D_L39_0024AF50_0053DFA0;
extern s32 D_L39_0024AF54_0053DFA0;

extern void ball_damage_pushed(f32, f32, f32, void *, void *, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 func_003CE740(void *, void *, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void func_003886E8(void *, void *, f32);
extern f32 rand_range_mp_us(f32, f32);
extern void particle_spawn_sparkle(void *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32);
extern void func_003BD360(void *);
extern void func_00389158(void *, void *, void *, f32);
extern void draw_callback_add(void *, void *);
extern void func_L39_0053E268(void);

void func_L39_0053DFA0(ImpactProjectileMoby *a0) {
    ImpactProjectileVars *s = a0->f68;
    vu0_v4 v0;
    ImpactDamageRecord c;
    vu0_v4 v40;
    vu0_v4 v50;
    f32 r;

    s->f24 = s->f24 + 1;
    if (s->f24 > 240) {
        ball_damage_pushed(0.6f, s->f14, 0.0f, a0, &a0->f10, 0x10001, 0, 1, 0);
        moby_set_state(a0, 1, -1);
    }
    switch (a0->f20) {
    case 0:
        vec_add_ba(&v0, &a0->f10, &s->f0);
        damage_info_fill(&c, a0, 1, s->f14, s);
        c.f1A = a0->fAA;
        if (func_003CE740(&a0->f10, &v0, 0, a0, &c) != 0 || coll_sphere_push(&a0->f10, 0, a0, 0.3f) != 0) {
            if (coll_hit_moby_mp_us == 0 || coll_hit_moby_mp_us != s->f10) {
                ball_damage_pushed(0.6f, s->f14, 0.0f, a0, &a0->f10, 0x10001, 0, 1, 0);
                moby_set_state(a0, 1, -1);
                return;
            }
        }
        a0->f10 = v0;
        func_003886E8(&v40, s, -0.5f);
        qzero(&v50);
        break;
    case 1:
        r = rand_range_mp_us(8.0f, 10.0f);
        particle_spawn_sparkle(&a0->f10, 15, D_L39_0024AF50_0053DFA0, 0, 10, zero_vector_mp_us, r * 0.3f, r, 0.0f, 0);
        particle_spawn_sparkle(&a0->f10, 15, D_L39_0024AF54_0053DFA0, 1, -10, zero_vector_mp_us, r * 0.04f, r * 0.4f, 0.0f, 0);
        func_003BD360(a0);
        return;
    }
    func_00389158(&a0->fE0, &a0->fE0, &a0->fD0, D_L39_0024AF30_0053DFA0 * 0.017453292f);
    func_00389158(&a0->fC0, &a0->fC0, &a0->fD0, D_L39_0024AF30_0053DFA0 * 0.017453292f);
    draw_callback_add(func_L39_0053E268, a0);
}
/* localdecomp:end func_L39_0053DFA0 */
