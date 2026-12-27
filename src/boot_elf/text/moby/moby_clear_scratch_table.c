#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_clear_scratch_table.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/globals_moby.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void moby_draw_setup();
extern void moby_clear_scratch_table();
extern void moby_save_scratch_table(void);
extern void moby_restore_scratch_table(void);
/* --- end of declarations from other files --- */

/* declarations of 3C3280.c's earlier functions (tools/port_from_us.py) */
extern void copy_qwords();
extern void copy_qwords(u32 *, s32, s32);

/* localdecomp:start func_003C39F0 */
extern void fill_words();
 
/* Fills 0x3C0 bytes of scratchpad memory at 0x70003A00 with the word 0x40000000 (2.0f). */
void moby_clear_scratch_table(void) {
    fill_words(0x70003A00, 0x40000000, 0x3C0);
}
/* localdecomp:end func_003C39F0 */

/* localdecomp:start func_003C3A18 */
extern u8 moby_scratch_table_save[];
 
/* Saves the 0x3C0 bytes of scratchpad memory at 0x70003A00 to `moby_scratch_table_save`. */
void moby_save_scratch_table(void) {
    copy_qwords(moby_scratch_table_save, 0x70003A00, 0x3C0);
}
/* localdecomp:end func_003C3A18 */

/* localdecomp:start func_003C3A48 */
 extern u8 moby_scratch_table_save[];

/* Restores the 0x3C0 bytes of scratchpad memory at 0x70003A00 from `moby_scratch_table_save`. */
void moby_restore_scratch_table(void) {
    copy_qwords(0x70003A00, (s32)moby_scratch_table_save, 0x3C0);
}
/* localdecomp:end func_003C3A48 */

/* localdecomp:start func_003C3A78 */
extern void vif0_send_chain(void *);
extern u8 anim_texture_queue[];
extern void packet_add_dma_ref();
extern void packet_set_gs_register(s32, unsigned long);
extern u8 D_00110790_003C3A78[];
extern u8 D_00100080_003C3A78[];
extern u16 D_00110780_003C3A78[];
extern s32 vu1_loaded_program;
extern s32 packet_write_ptr;
extern s32 packet_early_limit;
extern s32 packet_soft_limit;
extern s32 moby_dma_reserved_tag;
extern u8 *anim_texture_queue_end;
extern s32 D_001DA054_003C3A78_003C3A78;
extern s32 moby_packet_write_ptr;
extern s32 moby_dma_setup_slot;
__asm__(".extern D_001D9D1C_003C3A78_003C3A78, 16");
__asm__(".extern D_001DA050_003C3A78_003C3A78, 16");
__asm__(".extern D_001D9D38_003C3A78_003C3A78, 16");
__asm__(".extern D_001D9D30_003C3A78_003C3A78, 16");
__asm__(".extern D_001DA490_003C3A78_003C3A78, 16");
__asm__(".extern D_001DA530_003C3A78_003C3A78, 16");
__asm__(".extern D_001DA054_003C3A78_003C3A78, 16");
__asm__(".extern D_001DA498_003C3A78_003C3A78, 16");
__asm__(".extern D_001DA4E4_003C3A78_003C3A78, 16");
__asm__(".extern D_001D4BB4_003C3A78, 16");
__asm__(".extern D_001D4BB0_003C3A78, 16");
extern s32 vram_alloc_base;
extern s32 vram_alloc_ptr;

/* Starts a frame of moby drawing: sets the GS test register, reserves a slot in the DMA chain,
   empties the animated texture queue and resets the related buffer pointers. */
void moby_draw_setup(void) {
    s32 dma_cursor, buffer_end, texture_state, buffer_start;
    packet_add_dma_ref(D_00110790_003C3A78, D_00110780_003C3A78[0]);
    vu1_loaded_program = 6;
    vif0_send_chain(D_00100080_003C3A78);
    packet_set_gs_register(0x47, 0x5360B);
    dma_cursor = packet_write_ptr;
    buffer_end = packet_early_limit;
    texture_state = vram_alloc_base;
    moby_dma_reserved_tag = dma_cursor;
    buffer_start = packet_soft_limit;
    vram_alloc_ptr = texture_state;
    dma_cursor += 0x10;
    packet_write_ptr = dma_cursor;
    anim_texture_queue_end = anim_texture_queue;
    D_001DA054_003C3A78_003C3A78 = buffer_end + 0xFFFF0000;
    moby_packet_write_ptr = buffer_start;
    moby_dma_setup_slot = 0;
}
/* localdecomp:end func_003C3A78 */
