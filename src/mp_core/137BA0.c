#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
typedef struct { u8 data[0x38]; } Record;
extern void func_00137BA0(void *, Record *, void *);
/* --- end of declarations from other files --- */

INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00137BA0);
TEXT_FILL(1);
