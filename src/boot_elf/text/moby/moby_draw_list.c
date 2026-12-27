#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_draw_list.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_moby.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void moby_draw_finish();
extern void moby_draw_all(void);
extern void moby_draw_list(s32, s32);
extern void moby_draw_all();
extern int moby_array_last_class();
/* --- end of declarations from other files --- */

extern u8 *anim_texture_queue_end;
extern u8 anim_texture_queue[];
extern void flush_cache_syscall(s32);
extern void packet_set_gs_register(s32, unsigned long);

/* localdecomp:start func_003C3B38 */
extern void *moby_packet_write_ptr_003C3B38;
extern void moby_restore_scratch_table(void);
extern void *moby_draw_submit(s32, void *, s32, s32);
extern void moby_save_scratch_table(void);
/* Draws count mobys starting at the given one through `moby_draw_submit`, restoring the scratchpad
   block before the call and saving it again afterwards. */
void moby_draw_list(s32 mobys, s32 count) {
    packet_set_gs_register(0x47, 0x5360B);
    flush_cache_syscall(0);
    moby_restore_scratch_table();
    moby_packet_write_ptr_003C3B38 = moby_draw_submit(mobys, moby_packet_write_ptr_003C3B38, count, 0);
    moby_save_scratch_table();
    moby_packet_write_ptr_003C3B38 = (u8 *)moby_packet_write_ptr_003C3B38 - 0x10;
}
/* localdecomp:end func_003C3B38 */

extern void dma_link_texture_side_chain(void);
extern void moby_anim_proc_run(void);
extern void configure_graphics_setup_dma_chain(void);
extern void moby_upload_palettes(void);
extern s32 moby_dma_setup_slot[];
/* localdecomp:start func_003C3BB8 */
/* Finishes a frame of moby drawing: links in the deferred DMA segments and, if any were queued,
   the animated texture uploads. */
void moby_draw_finish(void) {
    s32 pending;
    dma_link_texture_side_chain();
    moby_anim_proc_run();
    pending = moby_dma_setup_slot[0];
    if (pending != 0) {
        configure_graphics_setup_dma_chain();
    }
    pending = anim_texture_queue_end > anim_texture_queue;
    if (pending) {
        moby_upload_palettes();
    }
}
/* localdecomp:end func_003C3BB8 */

/* localdecomp:start func_003C3C18 */
extern void moby_clear_scratch_table();
extern void moby_draw_setup();
s32 moby_draw_submit_003C3C18(s32, s32, s32, s32);      /* extern */
extern s32 moby_packet_write_ptr;
extern s32 moby_table_start;
extern s32 moby_draw_mode_request;

/* Draws the whole moby table for this frame: sets up, passes every moby to `moby_draw_submit` and
   finishes. A request flag in `moby_draw_mode_request` changes the draw mode from 1 to 3 for one frame. */
void moby_draw_all(void) {
    s32 mode;

    moby_draw_setup();
    moby_clear_scratch_table();
    mode = 1;
    if (moby_draw_mode_request != 0) {
        moby_draw_mode_request = 0;
        mode = 3;
    }
    moby_packet_write_ptr = moby_draw_submit_003C3C18(moby_table_start, moby_packet_write_ptr, -1, mode);
    moby_draw_finish();
}
/* localdecomp:end func_003C3C18 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C3C78);

/* localdecomp:start func_003C3C98 */
extern int moby_table_start;
extern int D_001DA4A4;
/* Walks the moby table reading each moby's class pointer and has no other effect; probably what
   is left of a debug report. Returns the last value read, or the table end address when the
   table is empty. */
int moby_array_last_class(void) {
    struct Moby *moby = (struct Moby *)(*(volatile int *)&moby_table_start);
    unsigned char *end = (unsigned char *)(*(volatile int *)&D_001DA4A4);
    int last_class = (int)end;

    if ((u8 *)moby != end) {
        do {
            last_class = moby->pclass;
            moby++;
        } while ((u8 *)moby != end);
    }
    return last_class;
}
/* localdecomp:end func_003C3C98 */
