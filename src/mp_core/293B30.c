#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00293B30 */
typedef struct {
    u8 pad0[8];
    s32 f8;
    s32 fC;
    u8 pad10[9];
    u8 f19;
} S_005F1130;
extern s32 func_00285820(void);

s32 func_00293B30(S_005F1130 *obj, s32 flag, f32 x, f32 lo, f32 hi) {
    s32 base = obj->f8;
    s32 r;
    if (func_00285820()) {
        base = 0;
    }
    if ((obj->f19 & 1) || flag) {
        if (x <= lo) {
            r = obj->fC;
        } else if (hi <= x) {
            r = base;
        } else {
            r = base + (s32)((hi - x) * (hi - x) * (f32)(obj->fC - base) / ((hi - lo) * (hi - lo)));
        }
    } else {
        if (x <= lo) {
            r = obj->fC;
        } else if (hi <= x) {
            r = base;
        } else {
            r = base + (s32)((hi - x) * (f32)(obj->fC - base) / (hi - lo));
        }
    }
    return r;
}
/* localdecomp:end func_00293B30 */
