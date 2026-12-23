#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00318E68 (src/levels/shared/L01_00314158.c). */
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
extern void level_up_effect_draw(u8 *);
#include "vu0.h"
#include "vu0.h"


/* localdecomp:start func_L01_00318A10 */
extern unsigned long D_L01_001E17F0;
typedef struct { u8 pad[0x150]; s16 height, width; } ScreenSizeView;
extern ScreenSizeView screen_state_us;
extern unsigned long func_00384EC0(s32);
extern f32 float_squared(f32);
extern f32 quad_ease_out(f32);
extern void func_003867F8(s32, s32, s32, s32, unsigned long);
extern void level_up_arcs_draw(void *);
extern void level_up_sparks_draw(u8 *);

void level_up_effect_draw(u8 *object) {
    u8 *state = *(u8 **)(object + 0x68);
    if (*(s32 *)(state + 0x18) == 0) {
        D_L01_001E17F0 = func_00384EC0(-1);
        if (object[0x20] == 2) {
            f32 fade = float_squared(1.0f - (f32)*(s32 *)(state + 4) / 60.0f);
            s32 color = fade * 128.0f;
            color = (color << 24) | 0xFFFFFF;
            func_003867F8(0, screen_state_us.width, 0, screen_state_us.height, color);
            level_up_arcs_draw(object);
        } else if (*(s32 *)(state + 4) >= 106) {
            f32 fade = quad_ease_out((f32)(*(s32 *)(state + 4) - 105) / 15.0f);
            s32 color = fade * 128.0f;
            color = (color << 24) | 0xFFFFFF;
            func_003867F8(0, screen_state_us.width, 0, screen_state_us.height, color);
        }
    }
    level_up_sparks_draw(object);
}
/* localdecomp:end func_L01_00318A10 */
