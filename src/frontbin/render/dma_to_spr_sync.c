#include "common.h"
#include "names/frontbin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void wad_decompress(u8 *, u32);
extern void texture_upload_queue_flush();
void wad_decompress(u8 *, u32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/handwritten", func_003A0180);

ASM_FUNC("asm/handwritten", func_003A01C0);

ASM_FUNC("asm/handwritten", func_003A0258);

/* 0x39B2DC is 4 bytes past an 8-byte boundary: GCC pads every C function to 8,
   so this can't be a C function (it's likely leftover bytes after the previous one). */
ASM_FUNC("asm/handwritten", func_003A02DC);  /* 4-byte aligned: cannot be a compiled C function (gcc aligns to 8) */

ASM_FUNC("asm/handwritten", func_003A02E8);

ASM_FUNC("asm/handwritten", func_003A04E8);

ASM_FUNC("asm/handwritten", func_003A0628);

ASM_FUNC("asm/handwritten", func_003A0760);

ASM_FUNC("asm/handwritten", func_003A0A30);

ASM_FUNC("asm/handwritten", func_003A0A50);

ASM_FUNC("asm/handwritten", func_003A0BC8);
