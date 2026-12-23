#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_003BF838 (src/levels/07_annihilation_nation/L07_003BEAC0.c): 0.036 -> 0.03; 0.18 -> 0.15 */
/* localdecomp:start func_L07_003BDEE8 */
typedef struct {
    u8 pad0[0x10];
    f32 f10;
} HomingShotVars;

extern void draw_callback2_add(void (*)(void *), void *);
void arena_homing_shot_draw(void *);

/* Advances a counter in the moby's vars by 0.03 each call, wrapping by 0.15 when it exceeds 1.0,
 * then registers `arena_homing_shot_draw` with draw_callback2_add. */
void arena_homing_shot_animate(u8 *arg0) {
    HomingShotVars *p = *(HomingShotVars **)(arg0 + 0x68);
    f32 t = p->f10 + 0.0299999993f;

    p->f10 = t;
    if (t > 1.0f) {
        p->f10 = t - 0.150000006f;
    }
    draw_callback2_add(arena_homing_shot_draw, arg0);
}
/* localdecomp:end func_L07_003BDEE8 */
