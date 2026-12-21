#include "common.h"

/* localdecomp:start func_L39_004FA538 */
extern char D_L39_00478E58[];
extern char D_L39_00478E60[];
extern char D_L39_00478E68[];
extern char D_L39_00478E78[];
extern void func_00120048(char *, char *, ...);
extern void func_L39_004DE348(int, char *, char *, char *, char *);

/* asn1_add_error: Adds two numbers to the error queue as text: the offset of the failure in the buffer (a1) and the byte in question (a0), through func_L39_004DE348 with four strings.
 * Parameters: a0 and a1 are the two numbers. */
void func_L39_004FA538(int bad_byte, int offset)
{
    char text_byte[16];
    char text_offset[16];
    func_00120048(text_byte, D_L39_00478E58, bad_byte);
    func_00120048(text_offset, D_L39_00478E60, offset);
    func_L39_004DE348(4, D_L39_00478E68, text_byte, D_L39_00478E78, text_offset);
}
/* localdecomp:end func_L39_004FA538 */

/* localdecomp:start func_L39_004FA5B0 */
typedef struct { s32 len; void *data; } S_004FA5B0b;
typedef struct { s32 pad0; s32 pad4; s32 flag; S_004FA5B0b *buf; } S_004FA5B0;
s32 func_L39_004FA638(S_004FA5B0 *);
extern void *func_0011D380(void *, const void *, unsigned int);
/* i2d_X509_NAME: Encodes an X509_NAME as DER, using its cached encoding (rebuilt by func_L39_004FA638 when the name was modified).
 * Parameters: p is the name, out the in/out write pointer (0 asks only for the size). Returns the encoded length, or an error below zero. */
s32 func_L39_004FA5B0(S_004FA5B0 *a, u8 **out) {
    s32 ret_len;
    S_004FA5B0b *cache;
    if (a == 0) {
        return 0;
    }
    if (a->flag != 0) {
        ret_len = func_L39_004FA638(a);
        if (ret_len < 0) {
            return ret_len;
        }
    }
    cache = a->buf;
    ret_len = cache->len;
    if (out != 0) {
        func_0011D380(*out, cache->data, ret_len);
        *out += ret_len;
    }
    return ret_len;
}
/* localdecomp:end func_L39_004FA5B0 */
