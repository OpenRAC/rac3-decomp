#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *func_0011CAB0(void *, u32);
extern void *func_0011F240(void *, void *, u32);
extern void *func_0011D380(void *, const void *, u32);

/* localdecomp:start func_00122460 */
s32 func_00122460(StdioFile *fp) {
    u8 *p;
    s32 i;
    u32 n;

    if (fp->ungetBuffer == fp->ungetStorage) {
        p = func_0011CAB0(fp->context, 1024);
        if (p == 0) {
            return -1;
        }
        fp->ungetBuffer = p;
        fp->ungetSize = 1024;
        p += 1021;
        for (i = 3; --i >= 0;)
            p[i] = fp->ungetStorage[i];
        fp->current = p;
        return 0;
    }

    i = fp->ungetSize;
    n = (u32)i << 1;
    p = func_0011F240(fp->context, fp->ungetBuffer, n);
    if (p == 0) {
        return -1;
    }
    func_0011D380(p + i, p, i);
    fp->current = p + i;
    fp->ungetBuffer = p;
    fp->ungetSize = n;
    return 0;
}
/* localdecomp:end func_00122460 */
