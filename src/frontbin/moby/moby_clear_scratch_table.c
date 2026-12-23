#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/moby/moby_clear_scratch_table.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void moby_draw_setup(void);
extern void moby_clear_scratch_table(void);
extern void moby_save_scratch_table(void);
extern void moby_restore_scratch_table(void);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C3638 */
extern void fill_words();
 
/* Fills the 0x3C0-byte scratchpad table at 0x70003A00 with the word 0x40000000. */
void moby_clear_scratch_table(void) {
    fill_words(0x70003A00, 0x40000000, 0x3C0);
}
/* localdecomp:end func_003C3638 */

/* localdecomp:start func_003C3660 */
extern void copy_qwords();
extern u8 moby_scratch_table_backup[];
 
/* Saves the 0x3C0-byte scratchpad table at 0x70003A00 to `moby_scratch_table_backup`. */
void moby_save_scratch_table(void) {
    copy_qwords((s32)moby_scratch_table_backup, 0x70003A00, 0x3C0);
}
/* localdecomp:end func_003C3660 */

/* localdecomp:start func_003C3690 */
extern void copy_qwords();
 extern u8 moby_scratch_table_backup[];

/* Restores the 0x3C0-byte scratchpad table at 0x70003A00 from `moby_scratch_table_backup`. */
void moby_restore_scratch_table(void) {
    copy_qwords(0x70003A00, (s32)moby_scratch_table_backup, 0x3C0);
}
/* localdecomp:end func_003C3690 */

extern void vif0_send_chain(void *);
extern u8 moby_palette_queue[];
extern void packet_add_dma_ref();
extern void packet_set_gs_register(s32, unsigned long);
extern u8 moby_vu1_tables[];
extern u8 moby_vu1_program[];
extern u16 moby_vu1_tables_size[];
extern s32 loaded_vu1_program;
extern s32 front_dma_cursor;
extern s32 packet_early_limit;
extern s32 packet_limit;
extern s32 moby_texture_link_slot;
extern u8 *moby_palette_queue_end;
extern s32 D_001DA054_003C36C0;
extern s32 moby_packet_cursor;
extern s32 moby_shadow_tag_slot;
/* localdecomp:start func_003C36C0 */
__asm__(".extern D_001D9D1C_003C36C0, 16");
__asm__(".extern D_001DA050_003C36C0, 16");
__asm__(".extern D_001D9D38_003C36C0, 16");
__asm__(".extern D_001D9D30_003C36C0, 16");
__asm__(".extern D_001DA490_003C36C0, 16");
__asm__(".extern D_001DA530_003C36C0, 16");
__asm__(".extern D_001DA054_003C36C0, 16");
__asm__(".extern D_001DA498_003C36C0, 16");
__asm__(".extern D_001DA4E4_003C36C0, 16");
__asm__(".extern D_001D4BB4_003C36C0, 16");
__asm__(".extern D_001D4BB0_003C36C0, 16");
extern s32 front_vram_free_start;
extern s32 front_vram_next_free;

/* Sets up moby drawing: loads the VU1 program and GS TEST register, reserves a quadword at the
   current DMA write position, empties the palette upload queue and resets the drawing pointers. */
void moby_draw_setup(void) {
    s32 dma_ptr, b, c, d;
    packet_add_dma_ref(moby_vu1_tables, moby_vu1_tables_size[0]);
    loaded_vu1_program = 6;
    vif0_send_chain(moby_vu1_program);
    packet_set_gs_register(0x47, 0x5360B);
    dma_ptr = front_dma_cursor;
    b = packet_early_limit;
    c = front_vram_free_start;
    moby_texture_link_slot = dma_ptr;
    d = packet_limit;
    front_vram_next_free = c;
    dma_ptr += 0x10;
    front_dma_cursor = dma_ptr;
    moby_palette_queue_end = moby_palette_queue;
    D_001DA054_003C36C0 = b + 0xFFFF0000;
    moby_packet_cursor = d;
    moby_shadow_tag_slot = 0;
}
/* localdecomp:end func_003C36C0 */
