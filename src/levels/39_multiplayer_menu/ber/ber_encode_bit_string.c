#include "common.h"

/* localdecomp:start func_L39_0050DC88 */
typedef struct { unsigned char *data; unsigned int len; unsigned char unused; } S_0050DC88;
extern int func_L39_0050CC00(void *, int, int, unsigned char *, int);

/* Encodes a BIT STRING value: first the unused bit count, then the bytes, with the unused bits
   of the last byte cleared. Parameters: ctx the output, flags and entry_flag the entry type and
   flag, bits the bit string (data, length in bytes, unused bits). Returns 0, 0x804 for a bad
   unused bit count, or an add error. */
int func_L39_0050DC88(void *ctx, int flags, int entry_flag, S_0050DC88 *bits)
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
    status = func_L39_0050CC00(ctx, partial_flags, entry_flag, &unused_bits, 1);
    if (status != 0) return status;
    if (unused_bits != 0) {
        if (bits->len >= 2) {
            status = func_L39_0050CC00(ctx, partial_flags, entry_flag, bits->data, bits->len - 1);
            if (status != 0) return status;
        }
        last_byte = bits->data[bits->len - 1] & (-1 << unused_bits);
        status = func_L39_0050CC00(ctx, flags, entry_flag, &last_byte, 1);
    } else {
        status = func_L39_0050CC00(ctx, flags, entry_flag, bits->data, bits->len);
    }
    return status;
}
/* localdecomp:end func_L39_0050DC88 */

/* localdecomp:start func_L39_0050DDC8 */
typedef struct { unsigned char *data; int len; } S_0050DDC8;
extern int func_L39_0050DEC0(void *, S_0050DDC8 *);

/* ber_decode_u16: Decodes an INTEGER content into an unsigned 16 bit value (big endian) using the fixed width integer decoder.
 * Parameters: a0 the input, out receives the value. Returns 0 or the decoder error. */
int func_L39_0050DDC8(void *input, unsigned short *out)
{
    S_0050DDC8 dest;
    unsigned char bytes[2];
    int status;
    dest.data = bytes;
    dest.len = 2;
    status = func_L39_0050DEC0(input, &dest);
    if (status == 0) {
        *out = (bytes[0] << 8) | bytes[1];
    }
    return status;
}
/* localdecomp:end func_L39_0050DDC8 */

/* localdecomp:start func_L39_0050DE20 */
typedef struct { unsigned char *data; int len; } S_0050DE20;
extern int func_L39_0050DFA0(int, int, int, S_0050DE20 *);

/* ber_encode_u16: Encodes a 16 bit value as an unsigned INTEGER through func_L39_0050DFA0. A null pointer encodes nothing.
 * Parameters: a0, a1 and a2 the output, type and flag, p the value. Returns 0 or the encoder error. */
int func_L39_0050DE20(int out, int type, int flag, unsigned short *p)
{
    S_0050DE20 b;
    unsigned char tmp[2];
    int r = 0;
    if (p != 0) {
        tmp[1] = *(unsigned char *)p;
        tmp[0] = *p >> 8;
        b.data = tmp;
        b.len = 2;
        r = func_L39_0050DFA0(out, type, flag, &b);
    }
    return r;
}
/* localdecomp:end func_L39_0050DE20 */
