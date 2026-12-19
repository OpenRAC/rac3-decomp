#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00125C58 */
typedef struct { u8 *p; s32 r; s32 w; s16 flags; s16 file; u8 *base; s32 size; s32 lbfsize; void *cookie; void *read; void *write; void *seek; void *close; u8 pad[0x24]; void *data; } F_118838;
typedef char *va_list_00125C58;
extern s32 func_00123540_00125C58(F_118838 *, const char *, va_list_00125C58);
extern s32 func_00123540_00125C58();
extern void *D_0019D880[];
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
} F_11E800;

s32 func_00125C58(u8 *str, s32 fmt, s32 ap)
{
    extern s32 func_00123540_00125C58();
    F_11E800 f;
    s32 r;

    f.flags = 0x208;
    f.base = f.p = str;
    f.size = f.w = 0x7FFFFFFF;
    f.data = D_0019D880[0];
    r = func_00123540_00125C58(&f, fmt, ap);
    *f.p = 0;
    return r;
}
/* localdecomp:end func_00125C58 */
