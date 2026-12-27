#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_003AEC58 */
extern s32 PulseColor(s32, s32, f32);
extern void fill_screen_rgba(s32, s32, s32, s32);
extern void packet_set_gs_register(s32, unsigned long);
__asm__(".extern D_L03_001DE7E8, 4");
extern s32 ring_game_fail_tint_colour_a;
extern s32 ring_game_fail_tint_colour_b;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
} RingGameDrawFailTintVars;


/* Draw callback for the failed state: passes a pulsing color to `fill_screen_rgba`, probably to tint
   the screen, then sets the GS test register. */
void ring_game_draw_fail_tint(struct Moby *moby) {
    s32 color = PulseColor(ring_game_fail_tint_colour_a, ring_game_fail_tint_colour_b, ((RingGameDrawFailTintVars *)moby->pvar)->unk_10);
    s32 blue = (color >> 16) & 0xFF;
    s32 green = (color >> 8) & 0xFF;
    fill_screen_rgba(color & 0xFF, green, blue, (u32)color >> 24);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L03_003AEC58 */

/* localdecomp:start func_L03_003AECB0 */
typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 w;
    /* 0x0C */ f32 height;
} GaugeRect;

extern void gui_l01_container_create(s32);
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_container_add_two(s32, s32, s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern void *mem_set(void *, s32, s32);
__asm__(".extern D_L03_001DE7F0, 4");
extern f32 segment_gauge_x;
__asm__(".extern D_L03_001DE7F4, 4");
extern f32 segment_gauge_y;
__asm__(".extern D_L03_001DE7F8, 4");
extern f32 segment_gauge_gap_width;
__asm__(".extern D_L03_001DE7FC, 4");
extern f32 segment_gauge_height_trim;

/* Creates HUD group 0x150001: two models, two text rows, a row of eight segments and a thin bar,
   laid out from the position in `segment_gauge_x`/F4. */
void segment_gauge_create(void) {
    s32 i;
    gui_l01_container_create(0x150001);
    gui_model_create(0x150002, 0x39, 0x331465B7, segment_gauge_x, segment_gauge_y, 1.0f, 1.0f, 0.0f);
    gui_model_create(0x150004, 0x38, 0x332299DE, segment_gauge_x, segment_gauge_y, 1.0f, 1.0f, 0.0f);
    gui_container_add_two(0x150001, 0x150002, 0x150004);
    {
        GaugeRect text_rect;
        {
            GaugeRect t;
            {
                mem_set(&t, 0, sizeof(t));
                t.x = segment_gauge_x - 0.02f;
                t.y = segment_gauge_y - 0.001f;
                t.w = 0.23f;
                t.height = 0.1f;
                text_rect = t;
            }
        }
        gui_text_create(0x150006, 0, 0x8066CCFF, text_rect.x, text_rect.y - text_rect.height * 0.25f, 1.0f, 1.0f);
        gui_element_set_flags(0x150006, 0x40, 1);
        gui_text_create(0x150007, 0, 0x8066CCFF, text_rect.x, text_rect.y + text_rect.height * 0.25f, 1.0f, 1.0f);
        gui_element_set_flags(0x150007, 0x40, 1);
        gui_container_add_two(0x150001, 0x150006, 0x150007);
        {
            GaugeRect segment_rect;
            {
                GaugeRect t;
                {
                    mem_set(&t, 0, sizeof(t));
                    t.x = segment_gauge_x + 0.14f;
                    t.y = segment_gauge_y;
                    t.w = 0.06f;
                    t.height = 0.075f;
                    segment_rect = t;
                }
            }
            for (i = 0; i < 8; i++) {
                gui_sprite_create(0x150008 + i, 0x8066CCFF, 0, segment_rect.x + (f32)i * segment_rect.w, segment_rect.y,
                              segment_rect.w - segment_gauge_gap_width / 512.0f, segment_rect.height - segment_gauge_height_trim / 416.0f);
                gui_element_set_flags(0x150008 + i, 0x40, 1);
                gui_container_add(0x150001, 0x150008 + i);
            }
            {
                GaugeRect bar_rect;
                {
                    GaugeRect t;
                    {
                        mem_set(&t, 0, sizeof(t));
                        t.x = segment_gauge_x - 0.016f;
                        t.y = segment_gauge_y;
                        t.w = 0.2f;
                        t.height = 0.002f;
                        bar_rect = t;
                    }
                }
                gui_sprite_create(0x150005, 0x8066CCFF, 0, bar_rect.x, bar_rect.y, bar_rect.w, bar_rect.height);
                gui_container_add(0x150001, 0x150005);
            }
        }
    }
    gui_slot_assign(1, 0x150001);
}
/* localdecomp:end func_L03_003AECB0 */

/* localdecomp:start func_L03_003AF098 */
extern s32 gui_model_set_frame(s32, f32);

/* Sets the eight-segment gauge to n: shows the first n segments and sets the frame of its two
   models from n, clamped to 1..8. */
void segment_gauge_set(s32 level) {
    s32 step = level - 1;
    s32 i;
    f32 frame;
    if (step > 7) {
        step = 7;
    } else if (step < 0) {
        step = 0;
    }
    frame = (f32)step / 7.0f * 0.61f;
    gui_model_set_frame(0x150002, frame);
    gui_model_set_frame(0x150004, frame);
    for (i = 0; i < 8; i++) {
        gui_element_set_flags(0x150008 + i, 1, i < level);
    }
}
/* localdecomp:end func_L03_003AF098 */
