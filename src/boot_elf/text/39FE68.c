#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 39F890.c's earlier functions */
extern void func_0038CF58(void *, s32, s32);
extern void func_0039FE68();
extern u32 D_001D545C;
extern s32 func_0039FD58(s32 bit);

typedef struct { u8 p0[0xC]; s32 fC; s32 f10; s32 f14; u8 p1[0x10]; s32 f28; } S_39AAF0;
extern S_39AAF0 D_0022CF80_0039FE68;
extern u32 D_001D545C;
extern s32 D_00143140[];
extern s32 func_0038E100();
extern void func_0039FF28();
/* localdecomp:start func_0039FE68 */
/* Writes the current level's 2 KB map record (probably the explored map) to out, when the map
   object is active: zeroes if it has no data, otherwise a compressed copy, or a 128x128 bit mask
   if compressing returns -1. Also marks the level visited and keeps the largest compressed size
   per level in D_00143140. */
void func_0039FE68(void *out) {
    S_39AAF0 *map = &D_0022CF80_0039FE68;
    s32 size;
    if (map->f10 != 0) {
        if (map->f28 == 0) {
            func_0038CF58(out, 0, 0x800);
            return;
        }
        func_0039FD58(D_001D545C);
        size = func_0038E100(out, 0x800, map->f14, map->fC);
        if (size == -1) {
            func_0039FF28(out);
        }
        if (D_00143140[D_001D545C] < size) D_00143140[D_001D545C] = size;
    }
}
/* localdecomp:end func_0039FE68 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039FF18);
