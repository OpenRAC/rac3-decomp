#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00144CA0 */
typedef struct {
    u64 buf;
    u64 pos;
    u32 x10;
    u8 *ptr;
    s32 bits;
    u8 *start;
    u8 *end;
} BS_137620;

typedef struct {
    u32 ext;
    u32 scr;
    u32 scr_hi;
    u32 sys;
} PH_137620;

extern s32 func_00144AD0_00144CA0(BS_137620 *, PH_137620 *);

static __inline__ void skip_137620(BS_137620 *bs, s32 n) {
    bs->buf <<= n;
    bs->bits -= n;
    while (bs->bits <= 56) {
        bs->buf |= (u64)*bs->ptr++ << (56 - bs->bits);
        if (bs->ptr >= bs->end) bs->ptr = bs->start;
        bs->bits += 8;
    }
    bs->pos += n;
}

static __inline__ u32 getbits_137620(BS_137620 *bs, s32 n) {
    u32 v = bs->buf >> (64 - n);
    skip_137620(bs, n);
    return v;
}

s32 func_00144CA0(BS_137620 *bs, PH_137620 *ph) {
    u32 a, b, c, n, i;

    skip_137620(bs, 34);
    a = getbits_137620(bs, 3);
    skip_137620(bs, 1);
    b = getbits_137620(bs, 15);
    skip_137620(bs, 1);
    c = getbits_137620(bs, 15);
    skip_137620(bs, 1);
    ph->ext = getbits_137620(bs, 9);
    skip_137620(bs, 30);
    n = getbits_137620(bs, 3);
    ph->scr = (a << 30) | (b << 15) | c;
    ph->scr_hi = a >> 2;
    for (i = 0; i < n; i++) {
        skip_137620(bs, 8);
    }
    if ((s32)(bs->buf >> 32) == 0x1BB) {
        ph->sys = 1;
        func_00144AD0_00144CA0(bs, ph);
    } else {
        ph->sys = 0;
    }
    return 1;
}
/* localdecomp:end func_00144CA0 */
