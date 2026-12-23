#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

typedef struct { unsigned long a, b; s32 c, d; } S_3AD0A0;
extern u8 *D_001DA0B4[];
/* localdecomp:start func_003B2A00 */
extern u8 *D_001DA0B4[];
extern s32 func_003B2590(u8 *, S_3AD0A0 *);
/* Records the timestamps of `length` bytes just written at `write_ptr` in the video input buffer
   of the global decoder (D_001DA0B4). */
void func_003B2A00(u8 *dec, unsigned long pts, unsigned long dts, s32 write_ptr, s32 length) {
    S_3AD0A0 stamp;
    stamp.a = pts;
    stamp.b = dts;
    stamp.c = write_ptr - *(s32 *)(dec + 0x48);
    stamp.d = length;
    func_003B2590(D_001DA0B4[0] + 0x48, &stamp);
}
/* localdecomp:end func_003B2A00 */
