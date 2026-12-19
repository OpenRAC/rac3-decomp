#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00143588 */
typedef struct {
    u8 pad[0x28];
    s32 x28;
} Pic_135F08;

typedef struct {
    u8 pad[0x130];
    s32 x130;
    u8 pad134[0x50];
    s32 x184;
    u8 pad188[0x48];
    Pic_135F08 *x1D0;
    u8 pad1D4[0xC];
    Pic_135F08 *x1E0;
    u8 pad1E4[0xC];
    Pic_135F08 *x1F0;
} Dec_135F08;

extern char D_001B6908[];
extern char D_001B6928[];
extern s32 func_00147778();
extern s32 func_0013EA18(Dec_135F08 *);

s32 func_00143588(Dec_135F08 *d) {
    Pic_135F08 *p;
    s32 r;

    if (d->x184 == 3 && d->x130 != 0) {
        func_00147778(d, D_001B6908);
        d->x130 = 0;
    }
    switch (d->x184) {
    case 3:
        p = d->x1D0;
        break;
    case 1:
        p = d->x1E0;
        break;
    case 2:
        p = d->x1F0;
        break;
    default:
        p = d->x1D0;
        func_00147778(d, D_001B6928);
        break;
    }
    r = func_0013EA18(d);
    if (r != 0) {
        p->x28 = 1;
    }
    return r;
}
/* localdecomp:end func_00143588 */
TEXT_FILL(1);
