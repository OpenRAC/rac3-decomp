#include "common.h"
#include "names/boot_elf.h"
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
extern void vif1_dma_irq_handler();
extern void dmac_bus_error_handler();

ASM_FUNC("asm/boot_elf/handwritten", func_003A9EF8);

ASM_FUNC("asm/boot_elf/handwritten", func_003A9FF8);
