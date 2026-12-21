#include "structs/mp_dme_item.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s16 voice_code_widths[17];
extern void voice_write_bits(BitWriter *, s16, s32);

/* localdecomp:start voice_pack_frame */
/* voice_pack_frame: Pack 17 codes including mode into size bytes at the circular position and bit
 * cursors. Advance both cursors. */
void voice_pack_frame(s32 *codes, u8 *bytes, u16 *position, u8 *bit, s32 size, u16 mode)
{
    BitWriter writer;
    s16 *width = voice_code_widths;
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
        voice_write_bits(&writer, (u8)*code++, *width++);
    }
}
/* localdecomp:end voice_pack_frame */

LINKER_REMNANT("asm/mp_core/remnants", func_00188670);
