#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/hero/clank_ring_update.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 394F48.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 quick_select_page;
extern s32 front_ring_closed_timer;
extern s32 ring_closed_selection;
extern s32 ring_closed_frame;
extern void quick_select_pause_start_countdown_front(void);
extern void quick_select_pause_close(void);
extern s32 level_sound_play(s32, s32, s32);
extern f32 fast_atan2(f32, f32);
extern s32 remove_hud_item(s32);

typedef struct { u8 p0[0x64]; s32 f64; u8 p68[4]; s32 f6C; u8 b70[4]; s32 f74; s32 f78; s32 f7C; } QuickSelectRing;
typedef struct { u8 p0[0x148]; f32 f148; f32 f14C; u8 p150[0x70]; s32 f1C0; s32 f1C4; s32 f1C8; s32 f1CC; } ClankRingPad;
typedef struct { u8 p0[8]; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; } QuickSelectSlot;
typedef struct { u8 p0[0x286C]; s32 f286C; } ClankRingHeroView;
extern ClankRingPad *pad_player;
extern s16 clank_ring_bot_count;
extern s16 clank_ring_choice_6_available;
extern s16 clank_ring_choice_5_available;
extern s16 clank_ring_choice_7_available;
extern s32 front_ring_slot_count;
extern s32 ring_slot_tables;
extern s32 frame_counter;
extern volatile s32 front_clank_ring_start_slot_left;
extern volatile s32 front_clank_ring_start_slot_right;
extern volatile s32 front_clank_ring_start_slot_up;
extern volatile s32 front_clank_ring_start_slot_down;
extern s32 ring_closed_frame;
extern s32 front_ring_closed_timer;
extern s32 ring_closed_selection;
extern u8 quick_select_pause[];
extern ClankRingHeroView hero;
extern void quick_select_pause_start_countdown_front(void);
extern f32 fast_atan2(f32, f32);
extern s32 level_sound_play(s32, s32, s32);
extern void quick_select_pause_close(void);
extern s32 remove_hud_item(s32);
/* localdecomp:start func_00394F90 */
#include "vu0.h"
/* nav defaults: `quick_select_default_left`..0C (`quick_select_ring_update`'s menu) and `front_clank_ring_start_slot_left`..2C (this one) */
extern s32 quick_select_default_left[12] __attribute__((section(".sdata")));
extern s32 color_pulse_blend(s32, s32, s32, s32, s32, s32);
/* Updates Clank's four-slot ring: picks a slot with the stick or d-pad, stores the choice in the
   hero data when the button is released (dropping options that are not available) and then
   closes the widget. */
void clank_ring_update(QuickSelectRing *ring) {
    u8 *fade = ring->b70;
    f32 stick_x, stick_y, stick_length, stick_angle;
    s32 old_selection;
    quick_select_pause_start_countdown_front();
    ring->f7C = 150;
    ring->f6C = 24;
    {
        ClankRingPad *pad = pad_player;
        pad->f1CC = 2;
        stick_x = pad->f148;
        stick_y = pad->f14C;
    }
    stick_length = sqrt_asm(stick_x * stick_x + stick_y * stick_y);
    if (stick_length != 0.0f) {
        stick_x = stick_x / stick_length;
        stick_y = stick_y / stick_length;
    }
    stick_angle = fast_atan2(stick_x, stick_y);
    if ((ring->f78 >> 24) == 0 && clank_ring_bot_count != 0) {
        if ((pad_player->f1C4 & 0xF000) || stick_length < 0.5f || (ring->f78 = ring->f78 - 1) == -1) {
            ring->f74 = -1;
            ring->f78 = 0x10000FF;
        }
    }
    old_selection = ring->f74;
    if (((s8 *)&ring->f78)[3] == 1) {
        if (0.0f < stick_length) {
            if (0.9f < stick_length) {
                s32 slot_count;
                f32 angle;
                angle = stick_angle + 3.1415927f;
                slot_count = front_ring_slot_count;
                angle = angle + 3.1415927f;
                ring->f74 = (s32)((angle + 1.5707964f + 3.1415927f / (f32)slot_count) * ((f32)slot_count / 6.2831855f)) % slot_count;
            }
        } else {
            if (pad_player->f1C4 & 0xF000) {
                s32 wanted = old_selection;
                s32 t;
                if (pad_player->f1C4 & 0x1000) {
                    if (wanted == -1) t = quick_select_default_left[10]; else t = ((QuickSelectSlot *)(((s32 *)ring_slot_tables)[quick_select_page] + wanted * 0x1C))->f10; wanted = t;
                }
                if (pad_player->f1C4 & 0x4000) {
                    if (wanted == -1) t = quick_select_default_left[11]; else t = ((QuickSelectSlot *)(((s32 *)ring_slot_tables)[quick_select_page] + wanted * 0x1C))->f14; wanted = t;
                }
                if (pad_player->f1C4 & 0x8000) {
                    if (wanted == -1) t = quick_select_default_left[8]; else t = ((QuickSelectSlot *)(((s32 *)ring_slot_tables)[quick_select_page] + wanted * 0x1C))->f8; wanted = t;
                }
                if (pad_player->f1C4 & 0x2000) {
                    if (wanted == -1) t = quick_select_default_left[9]; else t = ((QuickSelectSlot *)(((s32 *)ring_slot_tables)[quick_select_page] + wanted * 0x1C))->fC; wanted = t;
                }
                ring->f74 = wanted;
            }
        }
    }
    if (ring->f74 != old_selection) {
        color_pulse_blend(0, 0, 1, 0, 1, 0);
        fade[1] = 0;
        level_sound_play(3, 0, 0);
    } else {
        if (fade[1] < 8) fade[1]++;
    }
    if (!(pad_player->f1C0 & 0x10)) {
        if (pad_player->f1C8 & 0x10) {
            if (ring->f74 == -1) hero.f286C = 0;
            else hero.f286C = ((QuickSelectSlot *)(((s32 *)ring_slot_tables)[quick_select_page] + ring->f74 * 0x1C))->f18;
        }
        if (quick_select_pause[0] != 0) quick_select_pause_close();
        if (fade[0]) fade[0]--;
    } else {
        if (fade[0] < 8) fade[0]++;
    }
    if (hero.f286C == 6 && clank_ring_choice_6_available == 0) hero.f286C = 0;
    if (hero.f286C == 7 && clank_ring_choice_7_available == 0) hero.f286C = 0;
    if (hero.f286C == 5 && clank_ring_choice_5_available == 0) hero.f286C = 0;
    if (fade[0] == 0) {
        ring_closed_selection = ring->f74;
        front_ring_closed_timer = ring->f78;
        remove_hud_item(ring->f64);
        ring->f6C = -6;
        ring_closed_frame = frame_counter;
    }
}
/* localdecomp:end func_00394F90 */
