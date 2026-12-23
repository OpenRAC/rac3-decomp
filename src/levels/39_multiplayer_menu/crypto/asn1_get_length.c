#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F9F38 */
/* asn1_get_length: Reads a DER length: 0x80 means indefinite (the flag in indefinite is set), a
   value below 0x80 is the length itself, otherwise up to 8 following bytes hold it. pp is the
   in/out read pointer, length_out receives the length and bytes_left is the number of bytes
   available. Returns 1 on success and 0 when the data is too short or the length is negative or
   too wide. */
s32 asn1_get_length(u8 **pp, s32 *indefinite, long *length_out, s32 bytes_left) {
    u8 *cursor;
    long value;
    s32 byte_count;
    s32 first_byte;
    s32 length_byte;
    long next_byte;

    cursor = *pp;
    value = 0;
    if (bytes_left-- <= 0) {
        return 0;
    }
    first_byte = *cursor;
    if (first_byte == 0x80) {
        *indefinite = 1;
        cursor++;
        goto done;
    }
    *indefinite = 0;
    length_byte = *cursor++;
    byte_count = length_byte & 0x7F;
    if (length_byte & 0x80) {
        if ((u32)byte_count >= 9) {
            return 0;
        }
        bytes_left--;
        if (bytes_left == -1) {
            return 0;
        }
        if (byte_count-- > 0) {
            do {
                value <<= 8;
                next_byte = *cursor++;
                value |= next_byte;
                bytes_left--;
                if (bytes_left == -1) {
                    return 0;
                }
            } while (byte_count-- > 0);
        }
    } else {
        value = byte_count;
    }
done:
    if (value >= 0) {
        *pp = cursor;
        *length_out = value;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_004F9F38 */
