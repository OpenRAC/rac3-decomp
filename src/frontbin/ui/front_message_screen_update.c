#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/front_message_screen_update.h"
#include "structs/vehicles_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern ShipMobyDrawTimedMessageScreen timed_message_screen[];
extern void screen_fade_set(f32);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */


extern s32 timer_tick();
extern s32 level_load_past_step_2();
extern void screen_sound_banks_unload();
/* localdecomp:start func_003C0AD0 */
/* Per-frame update of the text message screen: waits while black, fades the message in over 12
   frames, holds it for at least 75 frames and until asked to leave, then fades out. Returns 1
   when the fade out is finished. */
s32 front_message_screen_update(s32 leave_requested) {
    ShipMobyDrawTimedMessageScreen *screen = timed_message_screen;
    s32 done = 0;
    s32 k;
    switch (screen->state) {
    case 0:
        if (timer_tick(&screen->timer) == 1) {
            screen->timer = 0xC;
            screen->state = screen->state + 1;
        }
        break;
    case 1:
        if (timer_tick(&screen->timer) == 1) {
            screen->timer = 0x4B;
            screen->state = screen->state + 1;
        }
        screen_fade_set((f32)screen->timer / 12.0f);
        break;
    case 2:
        if (level_load_past_step_2()) screen_sound_banks_unload();
        if (timer_tick(&screen->timer) == 1 && leave_requested != 0) {
            screen->timer = 0xC;
            screen->state = screen->state + 1;
        }
        break;
    case 3:
        if (timer_tick(&screen->timer) == 1) done = 1;
        screen_fade_set(1.0f - (f32)screen->timer / 12.0f);
        break;
    }
    return done;
}
/* localdecomp:end func_003C0AD0 */

/* localdecomp:start func_003C0C40 */
extern s32 front_screen_width;
extern u8 timed_message_screen_003C0C40_003C0C40[];
extern void begin_dma_section();
extern void font_draw_centered_scaled(s32, s32, unsigned long, u8 *, s32, f32);
extern void dma_close_draw_section();
/* Draws the message of the text screen centered horizontally, in white at 1.2 times size. */
void front_message_screen_draw(void) {
    begin_dma_section(1);
    font_draw_centered_scaled(front_screen_width >> 1, 0xA0, 0x80FFFFFF, timed_message_screen_003C0C40_003C0C40, -1, 1.2f);
    dma_close_draw_section();
}
/* localdecomp:end func_003C0C40 */
