#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0050DC88 */
typedef struct { unsigned char *data; unsigned int len; unsigned char unused; } BitStringValue;
extern int cert_list_add_checked(void *, int, int, unsigned char *, int);

/* Encodes a BIT STRING value: first the unused bit count, then the bytes, with the unused bits
   of the last byte cleared. Parameters: ctx the output, flags and entry_flag the entry type and
   flag, bits the bit string (data, length in bytes, unused bits). Returns 0, 0x804 for a bad
   unused bit count, or an add error. */
int ber_encode_bit_string(void *ctx, int flags, int entry_flag, BitStringValue *bits)
{
    unsigned char unused_bits;
    unsigned char last_byte;
    int unused;
    int partial_flags;
    int status;

    unused = bits->unused;
    unused_bits = unused;
    if (unused != 0 && (unused_bits >= 8 || bits->len == 0)) return 0x804;
    partial_flags = flags | 0x800;
    status = cert_list_add_checked(ctx, partial_flags, entry_flag, &unused_bits, 1);
    if (status != 0) return status;
    if (unused_bits != 0) {
        if (bits->len >= 2) {
            status = cert_list_add_checked(ctx, partial_flags, entry_flag, bits->data, bits->len - 1);
            if (status != 0) return status;
        }
        last_byte = bits->data[bits->len - 1] & (-1 << unused_bits);
        status = cert_list_add_checked(ctx, flags, entry_flag, &last_byte, 1);
    } else {
        status = cert_list_add_checked(ctx, flags, entry_flag, bits->data, bits->len);
    }
    return status;
}
/* localdecomp:end func_L39_0050DC88 */

/* localdecomp:start func_L39_0050DDC8 */
typedef struct { unsigned char *data; int len; } BerIntegerDest;
extern int ber_decode_integer_fixed(void *, BerIntegerDest *);

/* ber_decode_u16: Decodes an INTEGER content into an unsigned 16 bit value (big endian) using the fixed width integer decoder.
 * Parameters: a0 the input, out receives the value. Returns 0 or the decoder error. */
int ber_decode_u16(void *input, unsigned short *out)
{
    BerIntegerDest dest;
    unsigned char bytes[2];
    int status;
    dest.data = bytes;
    dest.len = 2;
    status = ber_decode_integer_fixed(input, &dest);
    if (status == 0) {
        *out = (bytes[0] << 8) | bytes[1];
    }
    return status;
}
/* localdecomp:end func_L39_0050DDC8 */

/* localdecomp:start func_L39_0050DE20 */
typedef struct { unsigned char *data; int len; } BerIntegerBytes;
extern int ber_encode_unsigned_integer(int, int, int, BerIntegerBytes *);

/* ber_encode_u16: Encodes a 16 bit value as an unsigned INTEGER through `ber_encode_unsigned_integer`. A null pointer encodes nothing.
 * Parameters: a0, a1 and a2 the output, type and flag, p the value. Returns 0 or the encoder error. */
int ber_encode_u16(int out, int type, int flag, unsigned short *p)
{
    BerIntegerBytes b;
    unsigned char tmp[2];
    int r = 0;
    if (p != 0) {
        tmp[1] = *(unsigned char *)p;
        tmp[0] = *p >> 8;
        b.data = tmp;
        b.len = 2;
        r = ber_encode_unsigned_integer(out, type, flag, &b);
    }
    return r;
}
/* localdecomp:end func_L39_0050DE20 */
