#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern f32 float_squared(f32);
extern void level_up_effect_draw_us(struct Moby *);
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_render.h"


/* localdecomp:start func_L01_00318A10 */
extern unsigned long D_L01_001E17F0;
extern struct ScreenState screen_state_us;
extern unsigned long fx_tex0_us(s32);
extern f32 quad_ease_out(f32);
extern void fx_screen_rect_us(s32, s32, s32, s32, unsigned long);
extern void level_up_arcs_draw(void *);
extern void level_up_sparks_draw(struct Moby *);

/* Draw callback of the level-up burst. For a milestone increase it fades in a white screen flash
   and draws the arcs while charging, then fades the flash out; in all cases it draws the sparks.
   */
void level_up_effect_draw_us(struct Moby *object) {
    struct LevelUpEffectVars *state = object->pvar;
    if (state->unk_18 == 0) {
        D_L01_001E17F0 = fx_tex0_us(-1);
        if (object->state == 2) {
            f32 fade = float_squared(1.0f - (f32)state->unk_04 / 60.0f);
            s32 color = fade * 128.0f;
            color = (color << 24) | 0xFFFFFF;
            fx_screen_rect_us(0, screen_state_us.height, 0, screen_state_us.width, color);
            level_up_arcs_draw(object);
        } else if (state->unk_04 >= 106) {
            f32 fade = quad_ease_out((f32)(state->unk_04 - 105) / 15.0f);
            s32 color = fade * 128.0f;
            color = (color << 24) | 0xFFFFFF;
            fx_screen_rect_us(0, screen_state_us.height, 0, screen_state_us.width, color);
        }
    }
    level_up_sparks_draw(object);
}
/* localdecomp:end func_L01_00318A10 */
