#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F5C28 */
typedef struct S_004F5C28 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 v;
} S_004F5C28;
/*
 * Stores the word at +4 of a in *out and returns 0xB when it is zero, otherwise 0. Same as
 * get_value_or_error_0xB for another record type.
 */
s32 get_value_or_error_0xB_b(S_004F5C28 *rec, s32 *out) {
    s32 value = rec->v;
    *out = value;
    return value == 0 ? 0xB : 0;
}
/* localdecomp:end func_L39_004F5C28 */
