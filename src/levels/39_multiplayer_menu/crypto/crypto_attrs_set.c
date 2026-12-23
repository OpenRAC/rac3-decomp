#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004E48A8 */
extern s32 crypto_attrs_insert(s32, s32 *, s32);

/* crypto_attrs_set: Pack group, id, kind, data and length as a temporary record for attrs. Clear
 * ownership transfer in flags and return insertion status. */
s32 crypto_attrs_set(s32 attrs, s32 group, s32 id, s32 kind, s32 data, s32 length, s32 flags) {
    s32 record[6];

    record[0] = group;
    record[1] = id;
    record[4] = length;
    record[3] = data;
    record[2] = kind;
    record[5] = flags & ~8;
    return crypto_attrs_insert(attrs, record, flags & ~8);
}
/* localdecomp:end func_L39_004E48A8 */
