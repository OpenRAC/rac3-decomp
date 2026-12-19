#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001200E0 */
typedef struct {
    u8 *p;
    s32 r;
    s32 w;
    s16 flags;
    s16 file;
    u8 *base;
    s32 size;
    s32 lbfsize;
    void *cookie;
    void *read;
    void *write;
    void *seek;
    void *close;
    u8 *ubBase;
    s32 ubSize;
    u8 pad38[0x44 - 0x38];
    u8 *lbBase;
    u8 pad48[0x54 - 0x48];
    void *data;
} F_001200E0;
typedef char *va_list_001200E0;
extern void *D_0019D880[];
extern s32 func_00120884();
extern s32 func_001200D8();
extern s32 func_00124EC8_001200E0(F_001200E0 *, const char *, va_list_001200E0);

s32 func_001200E0(const char *str, const char *fmt, ...) {
    s32 ret;
    va_list_001200E0 ap;
    F_001200E0 f;

    f.flags = 4;
    f.base = f.p = (u8 *)str;
    f.size = f.r = func_00120884(str);
    f.read = func_001200D8;
    f.ubBase = 0;
    f.lbBase = 0;
    f.data = D_0019D880[0];
    ap = (char *)__builtin_next_arg(fmt)
         - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    ret = func_00124EC8_001200E0(&f, fmt, ap);
    return ret;
}
/* localdecomp:end func_001200E0 */
