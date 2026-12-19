#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


extern s16 D_00240978[17];
extern void func_00185240(BitWriter *, s16, s32);

/* localdecomp:start func_001885F8 */
void func_001885F8(s32 *codes, u8 *bytes, u16 *position, u8 *bit, s32 size, u16 mode)
{
    BitWriter writer;
    s16 *width = D_00240978;
    s32 i;
    s32 *code;

    writer.size = size;
    writer.position = position;
    writer.bit = bit;
    writer.bytes = bytes;
    codes[16] = mode;
    codes[15] = 0;
    code = codes;
    for (i = 16; i >= 0; i--) {
        func_00185240(&writer, (u8)*code++, *width++);
    }
}
/* localdecomp:end func_001885F8 */
