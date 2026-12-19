#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00140158();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00140158 */
typedef struct {
    u8 pad[0x1C];
    s32 x1C;
    u8 pad20[0x120];
} Pic_132AD8;

typedef struct {
    u8 pad[0x160];
    s32 x160;
    u8 pad164[0x20];
    s32 x184;
    u8 pad188[0x38];
    s32 x1C0;
    u8 pad1C4[0x4FC];
    Pic_132AD8 pics[1];
} Dec_132AD8;

typedef struct {
    s32 x0;
    s32 x4;
    u8 pad8[8];
    s32 x10;
    s32 x14;
} Rect_132AD8;

extern char D_001B6540[];
extern s32 func_00147778();

s32 func_00140158(Dec_132AD8 *d, Rect_132AD8 *r, s32 *a, s32 *b, s32 *flags) {
    s32 ret;
    s32 t;

    ret = 1;
    d->pics[*(s32 *)((u8 *)d + 0x820)].x1C = 1;
    d->x1C0 = 1;
    if (d->x160 == 2) {
        r->x14 = 0;
        r->x10 = 0;
        r->x4 = 0;
        r->x0 = 0;
    }
    if (d->x184 == 3) {
        *a = 2;
    } else {
        *a = 1;
        t = d->x184 == 2;
        b[1] = t;
        b[0] = t;
    }
    if (d->x160 == 1) {
        func_00147778(d, D_001B6540);
        ret = 0;
    }
    *flags &= ~1;
    return ret;
}
/* localdecomp:end func_00140158 */
