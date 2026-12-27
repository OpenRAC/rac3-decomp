#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_004FA538 */
extern char asn1_error_address_format[];
extern char asn1_error_offset_format[];
extern char asn1_error_address_label[];
extern char asn1_error_offset_label[];
extern void mp_sprintf(char *, char *, ...);
extern void ERR_add_error_data(int, char *, char *, char *, char *);

/*
 * Adds two numbers to the error queue as text: the offset of the failure in the buffer (a1) and
 * the byte in question (a0), through `ERR_add_error_data` with four strings. Parameters: a0 and a1
 * are the two numbers.
 */
void asn1_add_error(int bad_byte, int offset)
{
    char text_byte[16];
    char text_offset[16];
    mp_sprintf(text_byte, asn1_error_address_format, bad_byte);
    mp_sprintf(text_offset, asn1_error_offset_format, offset);
    ERR_add_error_data(4, asn1_error_address_label, text_byte, asn1_error_offset_label, text_offset);
}
/* localdecomp:end func_L39_004FA538 */

/* localdecomp:start func_L39_004FA5B0 */
typedef struct {
    /* 0x00 */ s32 len;
    /* 0x04 */ void *data;
} BufMem;
typedef struct {
    /* 0x00 */ s32 pad0;
    /* 0x04 */ s32 pad4;
    /* 0x08 */ s32 flag;
    /* 0x0C */ BufMem *buf;
} X509Name;
s32 i2d_X509_NAME_entries(X509Name *);
extern void *mp_memcpy(void *, const void *, unsigned int);
/*
 * Encodes an X509_NAME as DER, using its cached encoding (rebuilt by `i2d_X509_NAME_entries` when
 * the name was modified). Parameters: p is the name, out the in/out write pointer (0 asks only for
 * the size). Returns the encoded length, or an error below zero.
 */
s32 i2d_X509_NAME(X509Name *a, u8 **out) {
    s32 ret_len;
    BufMem *cache;
    if (a == 0) {
        return 0;
    }
    if (a->flag != 0) {
        ret_len = i2d_X509_NAME_entries(a);
        if (ret_len < 0) {
            return ret_len;
        }
    }
    cache = a->buf;
    ret_len = cache->len;
    if (out != 0) {
        mp_memcpy(*out, cache->data, ret_len);
        *out += ret_len;
    }
    return ret_len;
}
/* localdecomp:end func_L39_004FA5B0 */
