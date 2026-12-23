#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/gif_reference_prepared_packet.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern int packet_write_ptr[];

/* localdecomp:start func_003AA328 */
extern int packet_write_ptr[];
extern u32 *packet_write_ptr_g;
extern u8 gs_preset_gif_packet_3qw_boot;
/* Appends a reference to the prepared 3-quadword GIF packet `gs_preset_gif_packet_3qw_boot` at the write pointer
   (probably a preset of GS register state). */
void gif_reference_prepared_packet(void) {
    ((u32 *)packet_write_ptr[0])[0] = 0x30000003;
    ((u32 *)packet_write_ptr[0])[1] = (u32)&gs_preset_gif_packet_3qw_boot;
    ((u32 *)packet_write_ptr[0])[2] = 0;
    ((u32 *)packet_write_ptr[0])[3] = 0x50000003;
    packet_write_ptr_g = (u32 *)packet_write_ptr[0] + 4;
}
/* localdecomp:end func_003AA328 */
