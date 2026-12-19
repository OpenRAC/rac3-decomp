#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00123540 */
extern void *D_0019D880[];
typedef struct Reent_00118720 {
    u8 pad0[0x38];
    void *cleanup;
} Reent_00118720;
extern void func_0011ACE8(void *);
typedef struct { u8 *p; s32 r; s32 w; s16 flags; s16 file; u8 *base; s32 size; s32 lbfsize; void *cookie; void *read; void *write; void *seek; void *close; u8 pad[0x24]; void *data; } F_118838;
typedef __builtin_va_list va_list_00123540;
extern s32 func_001235B8_00123540(void *, F_118838 *, const char *, va_list_00123540);

s32 func_00123540(F_118838 *fp, const char *fmt, va_list_00123540 ap)
{
    do {
        if (fp->data == 0) {
            fp->data = D_0019D880[0];
        }
        if (((Reent_00118720 *)fp->data)->cleanup == 0) {
            func_0011ACE8(fp->data);
        }
    } while (0);
    return func_001235B8_00123540(fp->data, fp, fmt, ap);
}
/* localdecomp:end func_00123540 */
