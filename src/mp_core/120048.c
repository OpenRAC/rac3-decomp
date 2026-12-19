#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00120048 */
typedef struct {
    u8 *p;
    s32 r;
    s32 w;
    s16 flags;
    s16 file;
    u8 *base;
    s32 size;
    u8 pad18[0x54 - 0x18];
    void *data;
} F_11B2E8;
extern void *D_0019D880[];
extern s32 func_00123540_00120048();
s32 func_00120048(char *str, const char *fmt, ...) {
    F_11B2E8 f;
    s32 ret;
    char *ap;
    f.flags = 0x208;
    f.base = f.p = (u8 *)str;
    f.size = f.w = 0x7FFFFFFF;
    f.data = D_0019D880[0];
    ap = (char *)__builtin_next_arg(fmt) - 0x30;
    ret = func_00123540_00120048(&f, fmt, ap);
    *f.p = 0;
    return ret;
}
/* localdecomp:end func_00120048 */
