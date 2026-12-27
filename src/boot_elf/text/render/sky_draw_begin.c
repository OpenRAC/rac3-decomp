#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/sky_draw_begin.h"
#include "structs/globals_render.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void sky_draw_begin(void);
/* --- end of declarations from other files --- */

/* declarations of 3CE2E8.c's earlier functions (tools/port_from_us.py) */
void sky_draw_shell(s32);

/* localdecomp:start func_003CE608 */

extern int packet_write_ptr;
extern struct SkyData *sky_data;
extern int sky_begin_packet_slot;
extern int vram_alloc_base;
extern int vram_alloc_ptr;
extern int texture_upload_count;
__asm__(".extern D_001D9BFC, 4");

/* Starts that pass: reserves a slot in the DMA chain, switches `vram_alloc_ptr` to `vram_alloc_base` and
   clears the first 8 bytes of each 16-byte record in the buffer of `sky_data`. */
void sky_draw_begin(void) {
    register int value __asm__("$2");
    register int index __asm__("$5");
    register struct SkyData *config __asm__("$6");
    register int address __asm__("$3");
    register int count __asm__("$4");

    value = packet_write_ptr;
    index = 0;
    config = sky_data;
    sky_begin_packet_slot = value;
    address = vram_alloc_base;
    value += 0x10;
    count = config->count;
    packet_write_ptr = value;
    vram_alloc_ptr = address;
    texture_upload_count = 0;
    if (count > 0) {
        do {
            value = (int)config->buffer;
            address = index * 0x10;
            index++;
            address += value;
            __asm__ volatile("" : "+r"(address));
            *(unsigned long *)address = 0;
            value = config->count;
        } while (index < value);
    }
}
/* localdecomp:end func_003CE608 */
