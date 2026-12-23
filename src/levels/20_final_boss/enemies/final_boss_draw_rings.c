#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L20_003D8248 */
#include "vu0.h"

typedef struct { u8 b[0xA0]; } FinalBossLoopStrip;
extern FinalBossLoopStrip final_boss_loop_strips[];
extern s16 final_boss_loop_strip_active[] __attribute__((section(".sdata")));
extern s16 final_boss_loop_strip_alpha[] __attribute__((section(".sdata")));
extern f32 final_boss_loop_strip_alpha_scale;
extern vu0_v4 hero_gravity_down;
extern void fx_loop_strip(void *, s32, s32, s32, f32, f32, f32, long, long, s32);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void fx_ring_fan(void *, s32, s32, s32, s32, f32);

/* Draw callback for the boss's effects: draws up to five fading loop strips from the table at
   `final_boss_loop_strips`, advances a 0..7 scroll value in the pvars and draws a ring fan around the
   point above the boss. */
void final_boss_draw_rings(u8 *moby) {
    vu0_v4 rotation;
    vu0_v4 side;
    vu0_v4 cross;
    vu0_v4 position;
    vu0_v4 up;
    vu0_v4 *pc = &cross;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i;
    for (i = 0; i < 5; i++) {
        if (final_boss_loop_strip_active[i] != 0) {
            s32 color = 0x7F7F7F | ((s32)((f32)final_boss_loop_strip_alpha[i] * final_boss_loop_strip_alpha_scale) << 24);
            fx_loop_strip(&final_boss_loop_strips[i], 15, 14, 10, 0.0f, 4.0f, 0.0f, color, color, 1);
        }
    }
    *(f32 *)(pvars + 0x64C) += 0.1f;
    if (*(f32 *)(pvars + 0x64C) >= 7.0f) {
        *(f32 *)(pvars + 0x64C) -= 7.0f;
    }
    position = *(vu0_v4 *)(moby + 0x10);
    position.z += 2.0f;
    position.w = 1.0f;
    rotation = *(vu0_v4 *)(moby + 0xC0);
    vec_scale(&up, &hero_gravity_down, -1.0f);
    vec3_cross(&side, &rotation, &up);
    vec_set_length(&side, &side, 2.5f);
    vec3_cross(pc, &side, &rotation);
    fx_ring_fan(&rotation, 0x17, 0x1FA06565, 10, 1, *(f32 *)(pvars + 0x64C));
}
/* localdecomp:end func_L20_003D8248 */
