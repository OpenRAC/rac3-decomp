#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */
int DIntr(void);
int EIntr(void);

LINKER_REMNANT("asm/boot_elf/remnants", func_00125288);
