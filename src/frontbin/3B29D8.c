#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003B29D8();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B29D8 */
extern s32 func_11AF48(void *, s32);
extern u8 D_001D8878[];
 
/* MPEG decoder error callback: prints the error message. Returns 1. */
s32 func_003B29D8(s32 mpeg, void *error_data) {
    func_11AF48(D_001D8878, *(s32 *)((u8 *)error_data + 0x4));
    return 1;
}
/* localdecomp:end func_003B29D8 */
