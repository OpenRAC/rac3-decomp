#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004F9B38.c, which this file was cut from */
void i2d_ASN1_bytes(s32, s32, s32, s32);

/* localdecomp:start func_L39_004FAC48 */
void i2d_ASN1_bytes(s32, s32, s32, s32);
/* i2d_ASN1_OCTET_STRING: Encodes an OCTET STRING as DER: i2d_ASN1_bytes with the tag 4.
 * Parameters: arg0 the string, arg1 the in/out write pointer. */
void i2d_asn1_octet_string(s32 octets, s32 cursor) {
    i2d_ASN1_bytes(octets, cursor, 4, 0);
}
/* localdecomp:end func_L39_004FAC48 */

/* localdecomp:start func_L39_004FAC68 */
extern int d2i_ASN1_bytes(int, int, int, int, int);
extern void ERR_put_error(int, int, int, int, int);
/* d2i_ASN1_OCTET_STRING: Decodes a DER OCTET STRING: d2i_ASN1_bytes with the tag 4 (reason 0x82 on failure).
 * Parameters: a0 the optional in/out string, a1 the in/out read pointer, a2 the bytes available. */
int d2i_asn1_octet_string(int a, int pp, int length)
{
    if (d2i_ASN1_bytes(a, pp, length, 4, 0) == 0) {
        ERR_put_error(0xD, 0x82, 4, 0, 0);
        return 0;
    }
}
/* localdecomp:end func_L39_004FAC68 */
