#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/moby/moby_draw_list.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void moby_draw_finish(void);
extern void moby_draw_all(void);
extern void moby_draw_list(s32, s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void moby_draw_all();
extern int moby_array_last_class();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C3780 */
/* `moby_draw_list`: from the US C of func_003BE260 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags. */
extern void *moby_packet_cursor_003C3780;
extern void *moby_packet_cursor_003C3780_x;
__asm__(".extern D_001DA498_003C3780_x, 16");
extern void packet_set_gs_register(s32, unsigned long);
extern void flush_cache_syscall(s32);
extern void moby_restore_scratch_table(void);
extern void *moby_draw_submit(s32, void *, s32, s32);
extern void moby_save_scratch_table(void);
/* Draws count mobys starting at mobys: restores the scratchpad table, calls `moby_draw_submit` to
   extend the packet buffer at `moby_packet_cursor`, saves the table and steps the buffer pointer back one
   quadword. */
void moby_draw_list(s32 mobys, s32 count) {
    packet_set_gs_register(0x47, 0x5360B);
    flush_cache_syscall(0);
    moby_restore_scratch_table();
    moby_packet_cursor_003C3780 = moby_draw_submit(mobys, moby_packet_cursor_003C3780_x, count, 0);
    moby_save_scratch_table();
    moby_packet_cursor_003C3780_x = (u8 *)moby_packet_cursor_003C3780_x - 0x10;
}
/* localdecomp:end func_003C3780 */

/* `moby_draw_finish`: retail reaches the word at 0x001DA4E4 and the word at 0x001DA530
   through lui/lw in the destination register, not $gp: the assembler's expansion
   (see `moby_anim_proc_run` in this file).
   The pointer compared against &`moby_palette_queue` is read from the global `moby_palette_queue_end`
   (through $gp) before the test and re-read after the call in the taken path. */

/* localdecomp:start func_003C3800 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 moby_shadow_tag_slot_003C3800;
extern u32 moby_palette_queue_end_003C3800;
__asm__(".extern D_001DA4E4_003C3800, 16");
__asm__(".extern D_001DA530_003C3800, 16");
extern void dma_link_texture_side_chain(void);
extern void moby_anim_proc_run(void);
extern void configure_graphics_setup_dma_chain(void);
extern void moby_upload_palettes(void);
extern s32 moby_shadow_tag_slot[];
extern u8 *moby_palette_queue_end;
extern u8 moby_palette_queue[];
/* Finishes moby drawing: uploads the moby textures, runs the animation processor, builds the
   graphics setup chain if `moby_shadow_tag_slot` is set, and builds any queued palette uploads. */
void moby_draw_finish(void) {
    u8 *palette_queue_end;
    dma_link_texture_side_chain();
    moby_anim_proc_run();
    palette_queue_end = moby_palette_queue_end;
    if (moby_shadow_tag_slot_003C3800 != 0) {
        configure_graphics_setup_dma_chain();
        palette_queue_end = (u8 *)moby_palette_queue_end_003C3800;
    }
    if (palette_queue_end > moby_palette_queue) {
        moby_upload_palettes();
    }
}
/* localdecomp:end func_003C3800 */

extern void moby_draw_setup();
extern void moby_draw_finish();
s32 moby_draw_submit_003C3860(s32, s32, s32, s32);
extern s32 moby_packet_cursor;
extern s32 moby_array_begin;
extern s32 moby_draw_flags_request;
/* localdecomp:start func_003C3860 */
extern void moby_draw_setup();
extern void moby_clear_scratch_table();
extern void moby_draw_finish();
s32 moby_draw_submit_003C3860(s32, s32, s32, s32);
extern s32 moby_packet_cursor;
extern s32 moby_array_begin_003C3860;
__asm__(".extern D_001DA49C_003C3860, 16");
extern s32 moby_draw_flags_request_003C3860;
__asm__(".extern D_001DA4D4_003C3860, 16");

/* Draws all mobys for the frame: setup, clearing of the scratchpad table, drawing from the moby
   array at `moby_array_begin`, then the finishing pass. A set `moby_draw_flags_request` is cleared and changes the draw
   flags from 1 to 3 for this frame. */
void moby_draw_all(void) {
    s32 draw_flags;

    moby_draw_setup();
    moby_clear_scratch_table();
    draw_flags = 1;
    if (moby_draw_flags_request_003C3860 != 0) {
        moby_draw_flags_request_003C3860 = 0;
        draw_flags = 3;
    }
    moby_packet_cursor = moby_draw_submit_003C3860(moby_array_begin_003C3860, moby_packet_cursor, -1, draw_flags);
    moby_draw_finish();
}
/* localdecomp:end func_003C3860 */

LINKER_REMNANT("asm/remnants", func_003C38C0);

extern int moby_array_begin;
extern int D_001DA4A4;
/* localdecomp:start func_003C38E0 */
extern int moby_array_begin;
extern int D_001DA4A4;
/* Walks the moby array from `moby_array_begin` to D_001DA4A4 and returns the word at +0x24 (the class)
   of the last moby, or D_001DA4A4 itself if the array is empty. From rac4-decomp's
   func_0046D5C0. */
int moby_array_last_class(void) {
    int moby = moby_array_begin;
    int last_class;
    for (last_class = D_001DA4A4; moby != D_001DA4A4; moby += 0x100) {
        last_class = *(int *)(moby + 0x24);
    }
    return last_class;
}
/* localdecomp:end func_003C38E0 */
