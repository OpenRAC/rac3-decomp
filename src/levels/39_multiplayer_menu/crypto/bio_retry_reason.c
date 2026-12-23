#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004DB038 */
/* bio_retry_reason: Return the stored reason for the last special retry on bio. */
s32 bio_retry_reason(void *bio) {
    return (*(s32 *)((u8 *)bio + 0x18));
}
/* localdecomp:end func_L39_004DB038 */
