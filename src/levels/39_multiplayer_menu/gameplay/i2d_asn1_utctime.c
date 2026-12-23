#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F9B38 */
s32 i2d_ASN1_bytes(s32, s32, s32, s32);
/* i2d_ASN1_UTCTIME: Encodes a UTCTime as DER: i2d_ASN1_bytes with the tag 0x17.
 * Parameters: arg0 the value, arg1 the in/out write pointer. */
void func_L39_004F9B38(s32 arg0, s32 arg1) {
    i2d_ASN1_bytes(arg0, arg1, 0x17, 0);
}
/* localdecomp:end func_L39_004F9B38 */
