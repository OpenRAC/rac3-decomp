#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad[0x10C];
    char text[256];
} TextEntry;
extern const char D_001B5938[];
extern s32 func_00120B70(const char *, const char *, u32);
extern s32 func_0011FFA8(char *, s32, const char *, void *);

/* localdecomp:start func_00137A50 */
s32 func_00137A50(char *dst, s32 size, const char *format, s32 unused, TextEntry *entry) {
    char *text = entry->text;

    return func_0011FFA8(dst, size, format,
        func_00120B70(text, D_001B5938, 5) ? text : entry->text + 6);
}
/* localdecomp:end func_00137A50 */
