#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "vu0.h"

/* localdecomp:start func_L20_00443630 */
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);

/* Draws one large billboard glow at a fixed world position. */
void final_boss_scene_glow_draw(void) {
    vu0_v4 position;

    *(vu0_q *)&position = 0;
    position.x = 271.0f;
    position.y = 649.0f;
    position.z = 334.0f;
    fx_billboard(&position, 0xB, 0x20404080, 1, 35.0f, 0.08f, 0.0f);
}
/* localdecomp:end func_L20_00443630 */
