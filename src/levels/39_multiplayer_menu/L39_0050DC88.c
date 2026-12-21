#include "common.h"

/* localdecomp:start func_L39_0050DC88 */
typedef struct { unsigned char *data; unsigned int len; unsigned char unused; } S_0050DC88;
extern int func_L39_0050CC00(void *, int, int, unsigned char *, int);

/* ber_encode_bit_string: Encodes a BIT STRING value: first the unused bit count, then the bytes, with the unused bits of the last byte cleared.
 * Parameters: ctx the output, flags and a2 the entry type and flag, p the bit string (data, length in bytes, unused bits). Returns 0, 0x804 for a bad unused bit count, or an add error. */
int func_L39_0050DC88(void *ctx, int flags, int a2, S_0050DC88 *p)
{
    unsigned char c;
    unsigned char last;
    int t;
    int fl;
    int r;

    t = p->unused;
    c = t;
    if (t != 0 && (c >= 8 || p->len == 0)) return 0x804;
    fl = flags | 0x800;
    r = func_L39_0050CC00(ctx, fl, a2, &c, 1);
    if (r != 0) return r;
    if (c != 0) {
        if (p->len >= 2) {
            r = func_L39_0050CC00(ctx, fl, a2, p->data, p->len - 1);
            if (r != 0) return r;
        }
        last = p->data[p->len - 1] & (-1 << c);
        r = func_L39_0050CC00(ctx, flags, a2, &last, 1);
    } else {
        r = func_L39_0050CC00(ctx, flags, a2, p->data, p->len);
    }
    return r;
}
/* localdecomp:end func_L39_0050DC88 */

/* localdecomp:start func_L39_0050DDC8 */
typedef struct { unsigned char *data; int len; } S_0050DDC8;
extern int func_L39_0050DEC0(void *, S_0050DDC8 *);

/* ber_decode_u16: Decodes an INTEGER content into an unsigned 16 bit value (big endian) using the fixed width integer decoder.
 * Parameters: a0 the input, out receives the value. Returns 0 or the decoder error. */
int func_L39_0050DDC8(void *input, unsigned short *out)
{
    S_0050DDC8 b;
    unsigned char tmp[2];
    int r;
    b.data = tmp;
    b.len = 2;
    r = func_L39_0050DEC0(input, &b);
    if (r == 0) {
        *out = (tmp[0] << 8) | tmp[1];
    }
    return r;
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
