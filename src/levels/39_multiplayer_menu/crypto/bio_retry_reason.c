#include "common.h"
#include "names/levels/level_39.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
} BioRetryReasonBio;


/* localdecomp:start func_L39_004DB038 */
/* Return the stored reason for the last special retry on bio. */
s32 bio_retry_reason(BioRetryReasonBio *bio) {
    return (bio->unk_18);
}
/* localdecomp:end func_L39_004DB038 */
