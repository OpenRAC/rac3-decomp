#include "common.h"
#include "names/levels/shared.h"
#include "structs/shared_render_records.h"

/* localdecomp:start func_L39_005DBEE8 */
/* If the image unpacker is in state 1 or 2, stores data and arg in its words +0xC and +0x10 and
   returns 1; otherwise returns 0. */
s32 image_unpacker_set_source_mp(struct ImageUnpackerSetRecord *unpacker, s32 data, s32 arg) {
    s32 stored = 0;
    s32 state = unpacker->state;
    if ((state ^ 2) == 0) goto set;
    if ((state ^ 1) != 0) goto out;
set:
    unpacker->unk_0C = data;
    stored = 1;
    unpacker->unk_10 = arg;
out:
    return stored;
}
/* localdecomp:end func_L39_005DBEE8 */
