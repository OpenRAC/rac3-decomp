#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

extern u8 *D_00244418 __attribute__((section(".data")));
extern u8 *D_0024441C __attribute__((section(".data")));
extern void func_00284B00(void);

/* localdecomp:start func_00284B30 */
/* Takes `size` bytes, rounded up to 16, from the bump arena set up by func_00284B00; 0 when it
 * is full. Its callers (2865F8.c) also pass a flag, a source file name and a line, unused here. */
void *func_00284B30(s32 size, s32 flags, char *file, s32 line) {
    u8 *block;

    if (D_00244418 == 0) {
        func_00284B00();
    }
    if (D_0024441C - D_00244418 < size) {
        return 0;
    }
    size = (size + 15) & 0xFFFFFFF0;
    block = D_00244418;
    D_00244418 += size;
    return block;
}
/* localdecomp:end func_00284B30 */
TEXT_PADDING(2);
LINKER_REMNANT("asm/mp_core/remnants", func_00284BB8);
