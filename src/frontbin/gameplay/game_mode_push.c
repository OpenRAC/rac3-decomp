#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/gameplay/game_mode_push.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);


extern s32 game_mode_pending[];
extern s32 game_mode[];
extern s32 overlay_message_flags[];
extern u8  game_mode_blocked_table[];
extern s32 game_mode_stack[];
extern s32 hero_health[];
extern s32 game_mode_stack_depth[];
extern s32 game_mode_arg[];
extern s32 game_mode_arg_second[];
extern s32 game_mode_done_flag[];
extern s32 game_mode_pending[];
extern s32 game_mode[];
extern s32 overlay_message_flags[];
extern u8  game_mode_blocked_table[];
extern s32 game_mode_stack[];
extern s32 hero_health[];
extern s32 game_mode_stack_depth[];
extern s32 game_mode_arg[];
extern s32 game_mode_arg_second[];
extern s32 game_mode_done_flag[];
extern u8 game_mode_blocked_table[];
extern s32 hero_health[];
extern s32 game_mode_stack_003A0EC0[1];
extern s32 game_mode_pending_003A0EC0;
extern s32 game_mode_003A0EC0;
extern s32 overlay_message_flags_003A0EC0;
extern s32 game_mode_stack_depth_003A0EC0;
extern s32 game_mode_arg_003A0EC0;
extern s32 game_mode_arg_second_003A0EC0;
extern s32 game_mode_done_flag_003A0EC0;
/* localdecomp:start func_003A0EC0 */
/* declarations of 3A0EC0.c's earlier functions (tools/port_from_us.py) */
extern s32 game_mode_003A1148;
extern s32 game_mode_pending_003A1148;
extern s32 front_game_mode_previous;
extern s32 front_screen_change_delay;
extern s32 game_mode_arg_003A1148;
extern s32 game_mode_arg_second_003A1148;
extern u8 *game_mode_done_flag_003A1148;
extern f32 render_view_fov_tangent[];
extern void func_003A8E10(void);
extern void func_00382BF0(s32, s32, s32, f32, f32, f32, f32);
extern void func_003877A0();
extern void func_003A8C70();
extern void func_003B35D0();
extern s32 front_screen_change_delay;
extern s32 game_mode_pending_003A0EC0b[];

extern s32 game_mode_pending_003A0EC0b[];
extern s32 game_mode_003A0EC0b[];
extern s32 overlay_message_flags_003A0EC0b[];
extern u8  game_mode_blocked_table_003A0EC0[];
extern s32 game_mode_stack_003A0EC0b[];
extern s32 hero_health_003A0EC0[];
extern s32 game_mode_stack_depth_003A0EC0b[];
extern s32 game_mode_arg_003A0EC0b[];
extern s32 game_mode_arg_second_003A0EC0b[];
extern s32 game_mode_done_flag_003A0EC0b[];

extern s32 game_mode_pending_003A0EC0b[];
extern s32 game_mode_003A0EC0b[];
extern s32 overlay_message_flags_003A0EC0b[];
extern u8  game_mode_blocked_table_003A0EC0[];
extern s32 game_mode_stack_003A0EC0b[];
extern s32 hero_health_003A0EC0[];
extern s32 game_mode_stack_depth_003A0EC0b[];
extern s32 game_mode_arg_003A0EC0b[];
extern s32 game_mode_arg_second_003A0EC0b[];
extern s32 game_mode_done_flag_003A0EC0b[];

extern u8 game_mode_blocked_table_003A0EC0[];
extern s32 hero_health_003A0EC0[];
extern s32 game_mode_stack_003A0EC0_003A0EC0[1];
__asm__(".extern D_001D6DA4_003A0EC0_003A0EC0, 4");
__asm__(".extern D_001D6D9C_003A0EC0_003A0EC0, 4");
__asm__(".extern D_001D6DA0_003A0EC0_003A0EC0, 4");
__asm__(".extern D_001D6DA8_003A0EC0_003A0EC0, 4");
extern s32 game_mode_pending_003A0EC0_003A0EC0;
extern s32 game_mode_003A0EC0_003A0EC0;
extern s32 overlay_message_flags_003A0EC0_003A0EC0;
extern s32 game_mode_stack_depth_003A0EC0_003A0EC0;
extern s32 game_mode_arg_003A0EC0_003A0EC0;
extern s32 game_mode_arg_second_003A0EC0_003A0EC0;
extern s32 game_mode_done_flag_003A0EC0_003A0EC0;

/* Requests a change to screen screenId, keeping arg2 and arg3 for it; mode 1 also remembers the
   current screen so it can be returned to. done_flag is cleared now and set when the change
   happens. Returns 0 on success, -1 if busy or not allowed, -2 if eight screens are already
   remembered, -3 if the screen is disabled. */
s32 game_mode_push(s32 screenId, s32 mode, s32 arg2, s32 arg3, u8 *done_flag) {
    s32 result;
    s32 flag;

    if (done_flag != 0) {
        *done_flag = 0;
    }
    result = (game_mode_pending_003A0EC0_003A0EC0 == -2) ? 0 : -1;
    if (mode == 1) {
        result = (game_mode_stack_depth_003A0EC0_003A0EC0 < 8) ? result : -2;
    }
    do {
        flag = 0;
    } while (0);
    if (screenId >= 0) flag = game_mode_blocked_table_003A0EC0[screenId];
    if (flag) {
        result = -3;
    }
    if (hero_health_003A0EC0[0] == 0) {
        if ((game_mode_003A0EC0_003A0EC0 != 0) || ((overlay_message_flags_003A0EC0_003A0EC0 & 1) == 0)) {
            result = -1;
        }
    }
    if (result == 0) {
        game_mode_pending_003A0EC0_003A0EC0 = screenId;
        game_mode_arg_003A0EC0_003A0EC0 = arg2;
        game_mode_arg_second_003A0EC0_003A0EC0 = arg3;
        game_mode_done_flag_003A0EC0_003A0EC0 = (s32)done_flag;
        if (mode == 1) {
            game_mode_stack_003A0EC0_003A0EC0[game_mode_stack_depth_003A0EC0_003A0EC0++] = game_mode_003A0EC0_003A0EC0;
        }
    }
    return result;
}
/* localdecomp:end func_003A0EC0 */

extern s32 game_mode_pending_003A0F98;
extern s32 game_mode_003A0F98;
extern s32 hero_health_003A0F98[];
extern s32 game_mode_stack_003A0F98[1];
extern s32 game_mode_stack_depth_003A0F98;
extern s32 game_mode_arg_003A0F98;
extern s32 game_mode_arg_second_003A0F98;
extern s32 game_mode_done_flag_003A0F98;
/* localdecomp:start func_003A0F98 */
__asm__(".extern D_001D6DA4_003A0F98_003A0F98, 4");
__asm__(".extern D_001D6D9C_003A0F98_003A0F98, 4");
__asm__(".extern D_001D6DA0_003A0F98_003A0F98, 4");
__asm__(".extern D_001D6DA8_003A0F98_003A0F98, 4");
extern s32 game_mode_pending_003A0F98_003A0F98;
extern s32 game_mode_003A0F98_003A0F98;
extern s32 hero_health_003A0F98_003A0F98[];
extern s32 game_mode_stack_003A0F98_003A0F98[1];
extern s32 game_mode_stack_depth_003A0F98_003A0F98;
extern s32 game_mode_arg_003A0F98_003A0F98;
extern s32 game_mode_arg_second_003A0F98_003A0F98;
extern s32 game_mode_done_flag_003A0F98_003A0F98;
/* Requests a return to the last remembered screen, passing the two values on to it. Returns 0 on
   success, 1 if a change is already pending or nothing is remembered, -1 if not allowed now. */
s32 game_mode_pop(s32 arg2, s32 arg3) {
    s32 result;
    if (game_mode_pending_003A0F98_003A0F98 != -2) result = 1; else result = 0;
    if (game_mode_stack_depth_003A0F98_003A0F98 == 0) result = 1;
    if (game_mode_003A0F98_003A0F98 != 4) {
        if (hero_health_003A0F98_003A0F98[0] == 0) result = -1;
    }
    if (result == 0) {
        s32 depth = game_mode_stack_depth_003A0F98_003A0F98 - 1;
        game_mode_arg_003A0F98_003A0F98 = arg2;
        game_mode_arg_second_003A0F98_003A0F98 = arg3;
        game_mode_stack_depth_003A0F98_003A0F98 = depth;
        game_mode_pending_003A0F98_003A0F98 = game_mode_stack_003A0F98_003A0F98[depth];
        game_mode_done_flag_003A0F98_003A0F98 = 0;
    }
    return result;
}
/* localdecomp:end func_003A0F98 */

LINKER_REMNANT("asm/remnants", func_003A1020);

extern u32 *front_dma_cursor_003A1028;
extern u32 *front_dma_cursor_0039C02A;
extern s32 popup_queue_003A1028[];
extern s32 moby_display_holder_003A1028[];
extern u32 gfx_draw_buffers;
extern u8 gfx_frame_blit_packet[];
extern void front_pulsing_top_message_draw();
/* localdecomp:start func_003A1028 */
extern u32 *front_dma_cursor;
extern u32 *front_dma_cursor_003A1028;
__asm__(".extern D_001DA050_003A1028, 16");
extern s32 popup_queue[];
extern s32 moby_display_holder[];
extern u32 gfx_draw_buffers;
__asm__(".extern D_001D4CF8_003A1028, 16");
extern u8 gfx_frame_blit_packet[];
extern void front_pulsing_top_message_draw();
extern void draw_subtitles();

/* Writes the frame's DMA chain tags into the buffer at chain: references to the data at
   `gfx_draw_buffers` and `gfx_frame_blit_packet`, then the chain built by one of two routines chosen by `popup_queue`,
   then an end tag. */
void frame_dma_chain_build(u32 *chain) {
    front_dma_cursor_003A1028 = chain;
    chain[0] = 0x30000009;
    front_dma_cursor_003A1028[1] = (gfx_draw_buffers + 0xC0) & 0x0FFFFFFF;
    front_dma_cursor_003A1028[2] = 0;
    front_dma_cursor_003A1028[3] = 0x50000009;
    front_dma_cursor_003A1028[4] = 0x30000025;
    front_dma_cursor_003A1028[5] = (u32)gfx_frame_blit_packet;
    front_dma_cursor_003A1028[6] = 0;
    front_dma_cursor_003A1028[7] = 0x50000025;
    front_dma_cursor_003A1028 += 8;
    moby_display_holder[13] += 1;
    if (popup_queue[0] != 0) {
        front_pulsing_top_message_draw();
        chain = front_dma_cursor;
    } else {
        draw_subtitles();
        chain = front_dma_cursor_003A1028;
    }
    chain[0] = 0x70000000;
    front_dma_cursor_003A1028[1] = 0;
    front_dma_cursor_003A1028 += 4;
}
/* localdecomp:end func_003A1028 */
