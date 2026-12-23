#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"

/* localdecomp:start func_L20_00443630 */
typedef int u128_t_00443630 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00443630;
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);

/* Draws one large billboard glow at a fixed world position. */
void final_boss_scene_glow_draw(void) {
    V4_00443630 position;

    *(u128_t_00443630 *)&position = 0;
    position.x = 271.0f;
    position.y = 649.0f;
    position.z = 334.0f;
    fx_billboard(&position, 0xB, 0x20404080, 1, 35.0f, 0.08f, 0.0f);
}
/* localdecomp:end func_L20_00443630 */
