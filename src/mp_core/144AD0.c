#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00144AD0 */
/* libmpeg: skip a PS system header (then its stream entries); 2.9-ee-991111 */
typedef struct {
    u64 buf;
    u64 pos;
    u32 x10;
    u8 *ptr;
    s32 bits;
    u8 *start;
    u8 *end;
} BS_137450;

static __inline__ void skip_137450(BS_137450 *bs, s32 n) {
    bs->buf <<= n;
    bs->bits -= n;
    while (bs->bits <= 56) {
        bs->buf |= (u64)*bs->ptr++ << (56 - bs->bits);
        if (bs->ptr >= bs->end) bs->ptr = bs->start;
        bs->bits += 8;
    }
    bs->pos += n;
}

static __inline__ u32 show_137450(BS_137450 *bs, s32 n) {
    return bs->buf >> (64 - n);
}

s32 func_00144AD0(BS_137450 *bs) {
    skip_137450(bs, 56);
    skip_137450(bs, 40);
    while (show_137450(bs, 1) == 1) {
        skip_137450(bs, 24);
    }
    return 1;
}
/* localdecomp:end func_00144AD0 */
