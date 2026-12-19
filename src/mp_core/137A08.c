#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad00[0x28];
    s32 kind;
} FormatSource;
extern s32 func_0011FFA8(char *, s32, const char *, void *);

/* localdecomp:start func_00137A08 */
void func_00137A08(char *dst, s32 size, const char *format, FormatSource *source, u8 *data) {
    if (source->kind == 3) {
        func_0011FFA8(dst, size, format, data + 0x17C);
    } else if (source->kind == 4) {
        func_0011FFA8(dst, size, format, data + 8);
    }
}
/* localdecomp:end func_00137A08 */
