#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/network/message_box_tick.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3A6790.c's earlier functions (tools/port_from_us.py) */
extern void kprintf();
extern void *widget3d_fix_up();
extern char widget3d_parse_begin_text[];
extern char widget3d_parse_count_format[];
extern char widget3d_parse_end_text[];
extern s32 widget3d_archive_model_count;
typedef struct { s32 k, v; } WidgetArchiveEntry;
void assert_fail(void *, s32, void *);
extern u8 gui_memory_management_source_path[];
extern u8 pool_block_size_assert_text[];
typedef struct { s32 f0; s32 f4; u32 f8; s32 fC; s32 f10; s32 f14; } S_003A6888;
void assert_fail(void *, s32, void *);
extern u8 gui_memory_management_source_path[];
extern u8 pool_full_assert_text[];
typedef struct { u8 *base; u32 size; s32 elem; u32 used; s32 count; void **free; } WidgetBlockPool;
extern u8 *widget3d_construct_front(u8 *);
typedef struct {
    s32 *p0; s32 *p4; s32 *p8; s32 *pC;
    u8 sub10[0x3C]; u8 sub4C[0x3C]; u8 b88; u8 pad89[0x188 - 0x89];
    s32 f188, f18C, f190; u8 pad194[4]; s32 f198; u8 pad19C[8];
    s32 f1A4, f1A8, f1AC; u8 pad1B0[4]; s32 f1B4; u8 f1B8[0x78];
} GuiMessageBox;
extern s32 gui_memory_map;
extern u8 message_box_bracket_name[], message_box_top_name[];
extern s32 func_0011A264(s32, s32, s32);
extern s32 operator_new_placement(s32, s32);
extern void widget3d_init();
extern void widget3d_set_model(u8 *, u8 *, s32);
extern void widget3d_set_anim_time(void *, f32);
extern void widget_set_visible(void *, s32);
extern s32 widget_get_color(void *);
typedef struct {
    s16 h0, h2, h4, h6, h8, hA, hC, hE, h10;
    u16 h12;
    s16 h14, h16, h18, h1A;
} TextPrintArea;
extern char framed_message_format_split_icons_1_break[], framed_message_format_split_icons_2_breaks[], framed_message_format_joined_icons_1_break[], framed_message_format_joined_icons_2_breaks[], framed_message_format_icon_1_break[], framed_message_format_icon_2_breaks[], framed_message_format_text_only[];
extern s32 libc_sprintf();
extern void font1_text_box_draw();
extern void text_box_draw_shadowed_2();
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern void draw_box_frame(s32, s32, s32, f32, f32, f32, f32);
typedef struct { u8 p0[0xB0]; f32 fB0; } S_225980_3A7090;
extern S_225980_3A7090 front_render_view;
extern s32 gui_memory_map;
extern s32 front_view_index;
extern s32 widget3d_get_aspect_correction();
extern void widget3d_set_aspect_correction(s32);
extern s32 gui_get_aspect_mode();
extern void view_projection_setup();
extern void widget3d_draw_scaled(s32, f32, f32, s32, f32, f32, f32);
typedef struct { s32 *p0; s32 *p4; u8 *p8; s32 *pC; u8 sub10[0x178]; s32 f188, f18C, f190; u8 p194[4]; s32 f198, f19C, f1A0, f1A4; f32 f1A8; u8 p1AC[4]; f32 f1B0; s32 f1B4; } GuiMessageBoxFade;
extern f32 D_001D8434_003AC948;
extern f32 D_001D8438_003AC948;
extern void widget3d_set_anim_time(void *, f32);

/* localdecomp:start func_003ACBB8 */
/* Does nothing (the update for message boxes of kind 2). */
s32 message_box_update_kind2() {
}
/* localdecomp:end func_003ACBB8 */

/* localdecomp:start func_003ACBC0 */
extern s32 message_box_update(void *);

/* Updates a visible message box according to its kind (+0x1A8). */
void message_box_tick(void *box) {
    s32 kind;

    if (*(*(f32 **)((u8 *)(box) + 4)) != 0.0f) {
        kind = (*(s32 *)((u8 *)(box) + 0x1A8));
        switch (kind) {                          /* irregular */
        case 0:
            message_box_update(box);
            break;
        case 2:
            message_box_update_kind2(box);
            break;
        }
        message_box_post_update(box);
    }
}
/* localdecomp:end func_003ACBC0 */
