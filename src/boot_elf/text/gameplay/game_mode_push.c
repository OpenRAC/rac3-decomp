#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/gameplay/game_mode_push.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3A0EC0.c's earlier functions (tools/port_from_us.py) */
extern s32 game_mode_003A1148;
extern s32 game_mode_pending_003A1148;
extern s32 game_mode_previous;
extern s32 game_mode_change_delay;
extern s32 game_mode_arg_003A1148;
extern s32 game_mode_arg_second_003A1148;
extern u8 *game_mode_done_flag_003A1148;
extern f32 render_view_fov_tangent[];
extern void finish_movie_playback(void);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);
extern void view_projection_setup();
extern void queue_movie();
extern void card_screen_open();
extern s32 game_mode_change_delay;
extern s32 game_mode_pending[];

extern s32 game_mode_pending[];
extern s32 game_mode[];
extern s32 save_screen_flags[];
extern u8  game_mode_blocked_table[];
extern s32 game_mode_stack[];
extern s32 hero_health[];
extern s32 game_mode_stack_depth[];
extern s32 game_mode_arg[];
extern s32 game_mode_arg_second[];
extern s32 game_mode_done_flag[];

extern s32 game_mode_pending[];
extern s32 game_mode[];
extern s32 save_screen_flags[];
extern u8  game_mode_blocked_table[];
extern s32 game_mode_stack[];
extern s32 hero_health[];
extern s32 game_mode_stack_depth[];
extern s32 game_mode_arg[];
extern s32 game_mode_arg_second[];
extern s32 game_mode_done_flag[];

/* localdecomp:start func_003A12C0 */
extern u8 game_mode_blocked_table[];
extern s32 hero_health[];
extern s32 game_mode_stack_003A12C0[1];
__asm__(".extern D_001D6DA4_003A12C0, 4");
__asm__(".extern D_001D6D9C_003A12C0, 4");
__asm__(".extern D_001D6DA0_003A12C0, 4");
__asm__(".extern D_001D6DA8_003A12C0, 4");
extern s32 game_mode_pending_003A12C0;
extern s32 game_mode_003A12C0;
extern s32 save_screen_flags_003A12C0;
extern s32 game_mode_stack_depth_003A12C0;
extern s32 game_mode_arg_003A12C0;
extern s32 game_mode_arg_second_003A12C0;
extern s32 game_mode_done_flag_003A12C0;

/* Requests a change to game mode new_mode with two arguments for it; push 1 keeps the current
   mode on a stack to return to. Returns 0 if accepted, -1 if a change is already pending or the
   hero is dead (with one exception in mode 0), -2 if the stack is full, and -3 if the mode is
   flagged in `game_mode_blocked_table`. done_flag, if not 0, is cleared now and set when the change is applied. */
s32 game_mode_push(s32 new_mode, s32 push, s32 mode_arg, s32 mode_arg2, u8 *done_flag) {
    s32 result;
    s32 blocked;

    if (done_flag != 0) {
        *done_flag = 0;
    }
    result = (game_mode_pending_003A12C0 == -2) ? 0 : -1;
    if (push == 1) {
        result = (game_mode_stack_depth_003A12C0 < 8) ? result : -2;
    }
    do {
        blocked = 0;
    } while (0);
    if (new_mode >= 0) blocked = game_mode_blocked_table[new_mode];
    if (blocked) {
        result = -3;
    }
    if (hero_health[0] == 0) {
        if ((game_mode_003A12C0 != 0) || ((save_screen_flags_003A12C0 & 1) == 0)) {
            result = -1;
        }
    }
    if (result == 0) {
        game_mode_pending_003A12C0 = new_mode;
        game_mode_arg_003A12C0 = mode_arg;
        game_mode_arg_second_003A12C0 = mode_arg2;
        game_mode_done_flag_003A12C0 = (s32)done_flag;
        if (push == 1) {
            game_mode_stack_003A12C0[game_mode_stack_depth_003A12C0++] = game_mode_003A12C0;
        }
    }
    return result;
}
/* localdecomp:end func_003A12C0 */

/* localdecomp:start func_003A1398 */
__asm__(".extern D_001D6DA4_003A1398, 4");
__asm__(".extern D_001D6D9C_003A1398, 4");
__asm__(".extern D_001D6DA0_003A1398, 4");
__asm__(".extern D_001D6DA8_003A1398, 4");
extern s32 game_mode_pending_003A1398;
extern s32 game_mode_003A1398;
extern s32 hero_health_003A1398[];
extern s32 game_mode_stack_003A1398[1];
extern s32 game_mode_stack_depth_003A1398;
extern s32 game_mode_arg_003A1398;
extern s32 game_mode_arg_second_003A1398;
extern s32 game_mode_done_flag_003A1398;
/* Requests a return to the game mode on top of the stack, with two arguments for it. Returns 0
   if accepted, 1 if a change is already pending or the stack is empty, and -1 if the hero is
   dead outside mode 4. */
s32 game_mode_pop(s32 mode_arg, s32 mode_arg2) {
    s32 result;
    if (game_mode_pending_003A1398 != -2) result = 1; else result = 0;
    if (game_mode_stack_depth_003A1398 == 0) result = 1;
    if (game_mode_003A1398 != 4) {
        if (hero_health_003A1398[0] == 0) result = -1;
    }
    if (result == 0) {
        s32 depth = game_mode_stack_depth_003A1398 - 1;
        game_mode_arg_003A1398 = mode_arg;
        game_mode_arg_second_003A1398 = mode_arg2;
        game_mode_stack_depth_003A1398 = depth;
        game_mode_pending_003A1398 = game_mode_stack_003A1398[depth];
        game_mode_done_flag_003A1398 = 0;
    }
    return result;
}
/* localdecomp:end func_003A1398 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A1420);

/* US draft of `frame_dma_chain_build` (rac3-uya-decomp func_003A12E8, commit 13cf5c5), names moved to PAL addresses
   where known. PAL rename: the US func_0038A8A0 is `draw_subtitles` in PAL. */


/* localdecomp:start func_003A1428 */
extern u32 gfx_draw_buffers_003A1428_lui;
__asm__(".extern D_001DA050_0039C02A, 4");
extern u32 *packet_write_ptr_003A1428;
extern u32 *packet_write_ptr_0039C02A;
extern s32 boot_movie_queue[];
extern s32 moby_display_holder[];
extern u32 gfx_draw_buffers_003A1428;
extern u8 gfx_frame_blit_packet[];
extern void front_pulsing_top_message_draw();
extern void draw_subtitles();
/* Writes the start of the frame's DMA chain at packet: two referenced data blocks sent to VIF1,
   then whatever `front_pulsing_top_message_draw` or `draw_subtitles` appends (chosen by `boot_movie_queue`), then the end tag. */
void frame_dma_chain_build(u32 *packet) {
    packet_write_ptr_003A1428 = packet;
    packet[0] = 0x30000009;
    packet_write_ptr_003A1428[1] = (gfx_draw_buffers_003A1428_lui + 0xC0) & 0x0FFFFFFF;
    packet_write_ptr_003A1428[2] = 0;
    packet_write_ptr_003A1428[3] = 0x50000009;
    packet_write_ptr_003A1428[4] = 0x30000025;
    packet_write_ptr_003A1428[5] = (u32)gfx_frame_blit_packet;
    packet_write_ptr_003A1428[6] = 0;
    packet_write_ptr_003A1428[7] = 0x50000025;
    packet_write_ptr_003A1428 += 8;
    moby_display_holder[13] += 1;
    if (boot_movie_queue[0] != 0) {
        front_pulsing_top_message_draw();
        packet = packet_write_ptr_0039C02A;
    } else {
        draw_subtitles();
        packet = packet_write_ptr_003A1428;
    }
    packet[0] = 0x70000000;
    packet_write_ptr_003A1428[1] = 0;
    packet_write_ptr_003A1428 += 4;
}
/* localdecomp:end func_003A1428 */
