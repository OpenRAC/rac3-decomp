#include "common.h"
#include "names/levels/shared.h"
#include "structs/shared_effects_records.h"

/* localdecomp:start func_L39_0053EA08 */
extern int D_L39_0024AE38 __attribute__((section(".sdata")));
extern int D_L39_0024AE3C __attribute__((section(".sdata")));
extern int D_L39_0024AE40 __attribute__((section(".sdata")));
extern int D_L39_0024AE44 __attribute__((section(".sdata")));
extern s32 rand_int_mp(s32, s32);
extern f32 rand_angle_mp(void);
extern void impact_projectile_streak_draw(u8 *, int, f32, int, int, f32, f32, int, u8 *);

/* from rac2-decomp's func_L16_003E70E0 */
void gfx_draw_two_layered_sprites(struct ImpactProjectileStreakObject *a0) {
    impact_projectile_streak_draw(&a0->unk_00[16], D_L39_0024AE40, a0->unk_2C,
                      rand_int_mp(0x5F, 0x6F), D_L39_0024AE38, rand_angle_mp(),
                      1.0f, 2, a0);
    {
        f32 half = a0->unk_2C * 0.5f;
        impact_projectile_streak_draw(&a0->unk_00[16], D_L39_0024AE44, half,
                          rand_int_mp(0x6F, 0x7F), D_L39_0024AE3C,
                          rand_angle_mp(), 1.0f, 2, a0);
    }
}
/* localdecomp:end func_L39_0053EA08 */
