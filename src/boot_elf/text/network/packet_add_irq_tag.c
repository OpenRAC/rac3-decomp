#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/network/packet_add_irq_tag.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_movie.h"
#include "structs/globals_render.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/audio_types.h"
#include "structs/movie_types.h"
#include "structs/network_types.h"
#include "structs/stream.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


/* declarations of 3A56A8.c's earlier functions (tools/port_from_us.py) */
#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))

/* localdecomp:start func_003AA028 */
extern DmaTag *packet_write_ptr;
/* Appends an empty DMA cnt tag with the interrupt bit set, for `qwords` quadwords of following
   data. */
void packet_add_irq_tag(u32 qwords) {
    DmaTag *tag = packet_write_ptr++;
    tag->a = qwords + 0x90000000;
    tag->b = 0; tag->c = 0; tag->d = 0;
}
/* localdecomp:end func_003AA028 */
