#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

ASM_FUNC("asm/mp_core/handwritten", func_00126A80);
/* sync_data_cache: Synchronize data cache lines between the supplied addresses before a
 * device transfer. */
ASM_FUNC("asm/mp_core/handwritten", func_00126B28);
LINKER_REMNANT("asm/mp_core/remnants", func_00126BA8);
/* cache_range_lines: Process the range between two aligned cache line addresses for the pad
 * reader. */
ASM_FUNC("asm/mp_core/handwritten", func_00126BB0);
/* invalidate_data_cache: Invalidate the data cache range specified by the caller. */
ASM_FUNC("asm/mp_core/handwritten", func_00126C58);
