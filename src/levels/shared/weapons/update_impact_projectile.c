#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_0053DA40.c, which this file was cut from */
extern void moby_remove(void *);

/* localdecomp:start func_L39_0053E740 */
/* Log: matched after 4 rounds. The switch (not an if chain) gives retail's block layout; `zero_vector` needs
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

extern s32 coll_hit_moby __attribute__((section(".data")));
extern f32 zero_vector[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AE20, 4");
__asm__(".extern D_L39_0024AE40, 4");
__asm__(".extern D_L39_0024AE44, 4");
extern f32 impact_projectile_spin_degrees;
extern s32 D_L39_0024AE40;
extern s32 D_L39_0024AE44;

extern void ball_damage_pushed(f32, f32, f32, void *, void *, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range_mp(f32, f32);
extern void particle_spawn_sparkle(void *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32);
extern void moby_remove(void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void draw_callback_add(void *, void *);
extern void func_L39_0053EA08(void);

/* Update of a projectile: flies it by its velocity, explodes it with area damage when it hits
   something or after 240 frames, spins it, and in state 1 leaves sparkles and removes it. */
void func_L39_0053E740(ImpactProjectileMoby *moby) {
    ImpactProjectileVars *pvars = moby->f68;
    vu0_v4 next_pos;
    ImpactDamageRecord damage_record;
    vu0_v4 v40;
    vu0_v4 v50;
    f32 size;

    pvars->f24 = pvars->f24 + 1;
    if (pvars->f24 > 240) {
        ball_damage_pushed(0.6f, pvars->f14, 0.0f, moby, &moby->f10, 0x10001, 0, 1, 0);
        moby_set_state(moby, 1, -1);
    }
    switch (moby->f20) {
    case 0:
        vec_add_ba(&next_pos, &moby->f10, &pvars->f0);
        damage_info_fill(&damage_record, moby, 1, pvars->f14, pvars);
        damage_record.f1A = moby->fAA;
        if (coll_line(&moby->f10, &next_pos, 0, moby, &damage_record) != 0 || coll_sphere_push(&moby->f10, 0, moby, 0.3f) != 0) {
            if (coll_hit_moby == 0 || coll_hit_moby != pvars->f10) {
                ball_damage_pushed(0.6f, pvars->f14, 0.0f, moby, &moby->f10, 0x10001, 0, 1, 0);
                moby_set_state(moby, 1, -1);
                return;
            }
        }
        moby->f10 = next_pos;
        vec_scale(&v40, pvars, -0.5f);
        qzero(&v50);
        break;
    case 1:
        size = rand_range_mp(8.0f, 10.0f);
        particle_spawn_sparkle(&moby->f10, 12, D_L39_0024AE40, 0, 10, zero_vector, size * 0.3f, size, 0.0f, 0);
        particle_spawn_sparkle(&moby->f10, 12, D_L39_0024AE44, 1, -10, zero_vector, size * 0.04f, size * 0.4f, 0.0f, 0);
        moby_remove(moby);
        return;
    }
    vec_rotate_axis(&moby->fE0, &moby->fE0, &moby->fD0, impact_projectile_spin_degrees * 0.017453292f);
    vec_rotate_axis(&moby->fC0, &moby->fC0, &moby->fD0, impact_projectile_spin_degrees * 0.017453292f);
    draw_callback_add(func_L39_0053EA08, moby);
}
/* localdecomp:end func_L39_0053E740 */
