#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_widgets_update.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3963D0.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);

typedef struct HudWidgetTick {
    s32 f0;
    s32 f4;
    u8 p8[0xC];
    void (*f14)(struct HudWidgetTick *);
    u8 p18[0x50];
    s32 f68;
    s32 f6C;
    u8 p70[0xC];
    s32 f7C;
    u8 p80[0x10];
} HudWidgetTick;
extern HudWidgetTick front_hud_widget_slots[];
extern s32 D_001D9E8C_00396568;
extern void hud_gauge_show();
/* localdecomp:start func_00396568 */
extern int D_001D9E8C_00396568 __attribute__((section(".sdata")));
extern void hud_widget_start(char *);
extern void hud_gauge_show(void);
/* Ticks the 13 HUD widget slots: counts down each hold timer, moves the slide level up (to 30)
   while it runs and down (to -6) after, and applies pending contents once a slot is fully
   hidden. Runs the update callbacks when run_update is nonzero and returns the number of slots
   still held. */
int hud_widgets_update(int run_update)
{
    char *widget;
    char *widgets_end;
    int shown_count = 0;
    hud_gauge_show();
    widget = (char *)front_hud_widget_slots;
    widgets_end = (char *)front_hud_widget_slots + 0x750;
    do {
        int hold_timer;
        if ((*(int *)(widget + 4) & 0x10) || D_001D9E8C_00396568) {
            hold_timer = *(int *)(widget + 0x7C);
            if (hold_timer < 8) {
                *(int *)(widget + 0x7C) = 8;
            }
            hold_timer = *(int *)(widget + 0x7C);
        } else {
            hold_timer = *(int *)(widget + 0x7C);
        }
        if (hold_timer > 0) {
            hold_timer = hold_timer - 1;
            *(int *)(widget + 0x7C) = hold_timer;
            if (hold_timer > 0) {
                shown_count++;
                if (*(int *)(widget + 0x6C) < 30) {
                    *(int *)(widget + 0x6C) = *(int *)(widget + 0x6C) + 1;
                }
            } else if (*(int *)(widget + 0x6C) >= -5) {
                *(int *)(widget + 0x6C) = *(int *)(widget + 0x6C) - 1;
            }
        } else if (*(int *)(widget + 0x6C) >= -5) {
            *(int *)(widget + 0x6C) = *(int *)(widget + 0x6C) - 1;
        }
        if (*(int *)(widget + 0x68) != 0) {
            if (*(int *)(widget + 0x6C) == -6) {
                hud_widget_start(widget);
            }
        }
        if (run_update != 0) {
            void (*update)(char *) = *(void (**)(char *))(widget + 0x14);
            if (update) {
                update(widget);
            }
        }
        widget += 0x90;
    } while ((int)widget < (int)widgets_end);
    return shown_count;
}
/* localdecomp:end func_00396568 */
