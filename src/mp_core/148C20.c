#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00148C20 */
extern s32 func_00192790();

s32 func_00148C20(void *channel, s32 size, s32 arg2, s32 arg3) {
    s32 i;
    s32 end;

    if (size < 0x100) {
        return -0x21F;
    }
    if (size != ((size + 0x3F) & ~0x3F)) {
        return -0x21F;
    }
    while (1) {
        if (func_00192790(channel, 0x80001201, 0, size, arg2, arg3) < 0) {
            return -0x21C;
        }
        if (*(s32 *)((u8 *)channel + 0x24) != 0) {
            break;
        }
        end = -1;
        i = 0xFFFF;
        do {
            i -= 4;
        } while (i != end);
    }
    return 0;
}
/* localdecomp:end func_00148C20 */
