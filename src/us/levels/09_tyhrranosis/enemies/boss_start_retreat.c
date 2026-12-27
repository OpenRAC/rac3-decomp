#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "structs/tyhrranosis_records.h"

#include "vu0.h"
#include "structs/moby.h"
extern u8 *moby_array_base_tyhrranosis_us;
extern u8 camera_transform_tyhrranosis_us[];
extern void boss_plan_route(u8 *, s32, s32, s32, s32);
extern s32 rand_int_us(s32, s32);

/* localdecomp:start func_L09_003BD3A0 */
__asm__(".extern D_L09_001E011C, 16");
__asm__(".extern D_L09_001E2C00, 16");

/* Starts a move with the given route mode, marks the boss as retreating, sets random timers and,
   if no moby holds the camera focus, gives it to the weapon. Always returns 1. */
s32 boss_start_retreat_us(struct Moby *a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    struct BossStartRetreatVars *p = a0->pvar;
    u8 *e = moby_array_base_tyhrranosis_us + (p->moby_index << 8);
    struct CameraTransformTyhrranosi *g;
    p->unk_D42 &= ~1;
    boss_plan_route(a0, a1, a2, a3, a4);
    p->unk_D38 = (f32)rand_int_us(5, 10) * 60.0f;
    p->unk_D30 = (f32)rand_int_us(15, 25) * 60.0f;
    p->unk_D34 = 0;
    p->unk_D40 = 1;
    g = camera_transform_tyhrranosis_us;
    if (g->boss == a0)
        g->boss = 0;
    if (g->boss == 0) {
        g->boss = e;
        g->unk_148 = 0;
    }
    return 1;
}
/* localdecomp:end func_L09_003BD3A0 */
