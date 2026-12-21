#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_draw_sky_layers */
extern s32 mp_rotate_sky_layer(s32, s32);
void mp_draw_sky_layer_00292EE0(s32);                         /* extern */
extern s32 mp_frame_count;
extern void *mp_sky_header_00292EE0;
extern s32 mp_sky_last_tick;

/* mp_draw_sky_layers: Advance and draw every sky layer in order. Limit the rotation update to
   two elapsed ticks per frame. */
void mp_draw_sky_layers(void) {
    s32 elapsed;
    s32 ticks;
    s32 layer;

    layer = 0;
    elapsed = mp_frame_count - mp_sky_last_tick;
    ticks = (elapsed >= 3) ? 2 : elapsed;
    if ((*(s16 *)((u8 *)(mp_sky_header_00292EE0) + 6)) > 0) {
        do {
            mp_rotate_sky_layer(layer, ticks);
            mp_draw_sky_layer_00292EE0(layer);
            layer += 1;
        } while (layer < (*(s16 *)((u8 *)(mp_sky_header_00292EE0) + 6)));
    }
    mp_sky_last_tick = mp_frame_count;
}
/* localdecomp:end mp_draw_sky_layers */

LINKER_REMNANT("asm/mp_core/remnants", func_00292F78);
