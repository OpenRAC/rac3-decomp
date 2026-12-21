#include "common.h"

/* declared by functions of L39_004F9B38.c, which this file was cut from */
void func_L39_0050A098(s32, s32, s32, s32);

/* localdecomp:start func_L39_004FAC48 */
void func_L39_0050A098(s32, s32, s32, s32);
/* i2d_ASN1_OCTET_STRING: Encodes an OCTET STRING as DER: i2d_ASN1_bytes with the tag 4.
 * Parameters: arg0 the string, arg1 the in/out write pointer. */
void func_L39_004FAC48(s32 arg0, s32 arg1) {
    func_L39_0050A098(arg0, arg1, 4, 0);
}
/* localdecomp:end func_L39_004FAC48 */

/* localdecomp:start func_L39_004FAC68 */
extern int func_L39_0050A178(int, int, int, int, int);
extern void func_L39_004BC6C8(int, int, int, int, int);
/* d2i_ASN1_OCTET_STRING: Decodes a DER OCTET STRING: d2i_ASN1_bytes with the tag 4 (reason 0x82 on failure).
 * Parameters: a0 the optional in/out string, a1 the in/out read pointer, a2 the bytes available. */
int func_L39_004FAC68(int a, int pp, int length)
{
    if (func_L39_0050A178(a, pp, length, 4, 0) == 0) {
        func_L39_004BC6C8(0xD, 0x82, 4, 0, 0);
        return 0;
    }
}
/* localdecomp:end func_L39_004FAC68 */
