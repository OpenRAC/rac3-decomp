#include "common.h"

/* localdecomp:start func_L39_004E48A8 */
extern s32 func_L39_004E4970(s32, s32 *, s32);

/* crypto_attrs_set: Pack group, id, kind, data and length as a temporary record for attrs. Clear
 * ownership transfer in flags and return insertion status. */
s32 func_L39_004E48A8(s32 attrs, s32 group, s32 id, s32 kind, s32 data, s32 length, s32 flags) {
    s32 record[6];

    record[0] = group;
    record[1] = id;
    record[4] = length;
    record[3] = data;
    record[2] = kind;
    record[5] = flags & ~8;
    return func_L39_004E4970(attrs, record, flags & ~8);
}
/* localdecomp:end func_L39_004E48A8 */
