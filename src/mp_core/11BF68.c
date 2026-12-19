#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0011BF68(void *, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011BF68 */
typedef struct {
    u8 pad0[0xC];
    s16 flags;
    u8 padE[0x58 - 0xE];
} F_119258;
typedef struct G_119258 {
    struct G_119258 *next;
    s32 niobs;
    F_119258 *iobs;
} G_119258;
typedef struct {
    u8 pad0[0x1D8];
    G_119258 glue;
} R_119258;
s32 func_0011BF68(void *p, void *f) {
    R_119258 *ptr = p;
    s32 (*function)(F_119258 *) = (s32 (*)(F_119258 *))f;
    F_119258 *fp;
    s32 n;
    s32 ret = 0;
    G_119258 *g;
    for (g = &ptr->glue; g != 0; g = g->next) {
        for (fp = g->iobs, n = g->niobs; --n >= 0; fp++) {
            if (fp->flags != 0) {
                ret |= (*function)(fp);
            }
        }
    }
    return ret;
}
/* localdecomp:end func_0011BF68 */
TEXT_FILL(1);
