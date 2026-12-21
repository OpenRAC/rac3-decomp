#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start voice_write_bits */
/* voice_write_bits: Pack count low bits of value into writer, continuing at the start when the
 * byte cursor wraps. */
void voice_write_bits(BitWriter *writer, s16 value, s32 count) {
    u16 *byteIndex = writer->position;
    u8 *bitIndex = writer->bit;
    u8 *dst = writer->bytes + *byteIndex;
    u16 capacity = writer->size;

    if (*bitIndex == 0)
        *dst = value;
    else
        *dst |= (u32)value << *bitIndex;

    *bitIndex += count;
    if (*bitIndex > 8) {
        dst++;
        (*byteIndex)++;
        if (*byteIndex >= capacity) {
            *byteIndex = 0;
            dst = writer->bytes;
        }
        *dst = value >> (8 - (*bitIndex - count));
        *bitIndex -= 8;
    } else if (*bitIndex == 8) {
        *bitIndex = 0;
        (*byteIndex)++;
        if (*byteIndex >= capacity)
            *byteIndex = 0;
    }
}
/* localdecomp:end voice_write_bits */
