#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* ADDA.S and MADDA.S accumulate in ACC and MADD.S $f5,$f5,$f5 reads it back with $f5 = 0;
 * a nop follows the 3-operand MULT, the only one in mp_core. */
ASM_FUNC("asm/mp_core/handwritten", func_00185320);
/* The dot product uses MULA.S, MADDA.S and a final MADD.S in the return delay slot. */
ASM_FUNC("asm/mp_core/handwritten", func_00185480);
