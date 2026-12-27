#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/do_gif_paging.h"
#include "structs/globals_render.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void do_gif_paging(void);
/* --- end of declarations from other files --- */

/* declarations of 3CE2E8.c's earlier functions (tools/port_from_us.py) */
s32 sky_draw_shell(s32);

/* localdecomp:start func_003CE678 */
extern u32 *packet_write_ptr;
extern u32 *sky_begin_packet_slot;
extern u32 *D_001DA604_003CE678;
extern s32 vram_alloc_ptr;
extern s32 vram_alloc_base;
__asm__(".extern D_001DA600_003CE678, 16");
__asm__(".extern D_001DA050_003CE678, 16");
__asm__(".extern D_001DA604_003CE678, 16");
__asm__(".extern D_001D4BB0_003CE678, 16");
__asm__(".extern D_001D4BB4_003CE678, 16");
extern void texture_upload_queue_flush();
extern s32 packet_add_texflush_tex0();
/* Ends that pass: fills the slot reserved at `sky_begin_packet_slot` with a side segment from `texture_upload_queue_flush`
   and `packet_add_texflush_tex0`, links it into the DMA chain and restores `vram_alloc_ptr`. */
void do_gif_paging(void) {
    D_001DA604_003CE678 = packet_write_ptr;
    packet_write_ptr += 4;
    sky_begin_packet_slot[0] = 0x20000000;
    { u32 *reserved = sky_begin_packet_slot; reserved[1] = (u32)packet_write_ptr; sky_begin_packet_slot[2] = 0; sky_begin_packet_slot[3] = 0; texture_upload_queue_flush(reserved); }
    packet_add_texflush_tex0();
    packet_write_ptr[0] = 0x20000000;
    packet_write_ptr[1] = (u32)(sky_begin_packet_slot + 4);
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0;
    packet_write_ptr += 4;
    D_001DA604_003CE678[0] = 0x20000000;
    D_001DA604_003CE678[1] = (u32)packet_write_ptr;
    D_001DA604_003CE678[2] = 0;
    D_001DA604_003CE678[3] = 0;
    vram_alloc_ptr = vram_alloc_base;
}
/* localdecomp:end func_003CE678 */
