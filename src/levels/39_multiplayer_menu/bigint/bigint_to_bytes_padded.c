#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00511750 */
extern s32 bigint_to_bytes(void *, u32, u32 *, u8 *);

/* bigint_to_bytes_padded: Writes a big number as exactly len big endian bytes, with leading zero bytes. It fails with 0x10C when len is larger than size or too small for the number.
 * Parameters: arg0 the number, len the wanted length, size the buffer size, outLen receives the length, buf the output. */
s32 bigint_to_bytes_padded(void *num, u32 len, u32 size, u32 *outLen, u8 *buf) {
    u32 k;
    s32 i;

    if (len > size) {
        return 0x10C;
    }
    k = (bigint_bit_length(num) + 7) / 8;
    if (len < k) {
        return 0x10C;
    }
    if (k < len) {
        for (i = 0; i < (s32)(len - k); i++) {
            buf[i] = 0;
        }
        *outLen = len;
        return bigint_to_bytes(num, size, &k, buf + i);
    }
    return bigint_to_bytes(num, size, outLen, buf);
}
/* localdecomp:end func_L39_00511750 */
