#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_0039FA88();
/* --- end of declarations from other files --- */

/* declarations of 39E5E0.c's earlier functions */
extern void func_0038CB78(void *, s32, s32);
extern u32 D_001D545C;
extern s32 func_0039F978(s32 bit);

typedef struct { u8 p0[0xC]; s32 fC; s32 f10; s32 f14; u8 p1[0x10]; s32 f28; } S_39AAF0;
extern S_39AAF0 D_0022CF80_0039FA88;
extern u32 D_001D545C;
extern s32 D_00143140[];
extern void func_0039FB48();
/* localdecomp:start func_0039FA88 */
extern s32 func_0038DD20(void *, s32, s32, s32);
/* Packs the current level's map data into the 0x800-byte buffer out when it is in use, falling
   back to a 1-bit bitmap if the packed form does not fit, and records the largest packed size
   per level. It is probably the map's explored-area mask. */
void func_0039FA88(void *out) {
    S_39AAF0 *map = &D_0022CF80_0039FA88;
    s32 packed_size;
    if (map->f10 != 0) {
        if (map->f28 == 0) {
            func_0038CB78(out, 0, 0x800);
            return;
        }
        func_0039F978(D_001D545C);
        packed_size = func_0038DD20(out, 0x800, map->f14, map->fC);
        if (packed_size == -1) func_0039FB48(out);
        if (D_00143140[D_001D545C] < packed_size) D_00143140[D_001D545C] = packed_size;
    }
}
/* localdecomp:end func_0039FA88 */

LINKER_REMNANT("asm/remnants", func_0039FB38);

/* PAL candidate for func_0039FB48 (US draft rac3-uya-decomp func_0039ABB0).
   The packing loop builds the byte with each new element on the LEFT of the
   OR, like retail: acc[m] | acc[m+1], then acc[m+2] | that, acc[m+3] | that,
   ...  Written as a right-nested expression so gcc keeps the accumulator in
   the right-hand operand (retail: "or $2, $2, $5"). */


/* localdecomp:start func_0039FB48 */
typedef struct { u8 b[0x40]; } T_39ABB0;
extern T_39ABB0 D_001D6CF8;
extern u8 *D_0022CF8C[];
/* Builds a 128x128 one-bit image in out from a 128x512 four-bit source: each group of four rows
   is summed through a 16-entry weight table and a pixel is set when the total reaches 8. The
   first bit is always cleared. */
void func_0039FB48(u8 *out) {
    s32 column_sums[0x80];
    s32 weights[16];
    u8 *src;
    u8 *dest;
    s32 row, j, k, m;
    src = D_0022CF8C[0];
    dest = out;
    *(T_39ABB0 *)weights = D_001D6CF8;
    for (row = 0; row < 0x200; row++) {
        if (row % 4 == 0) func_0038CB78(column_sums, 0, 0x200);
        for (k = 0; k < 0x80; k += 2) {
            u8 b = *src++;
            column_sums[k] += weights[b & 0xF];
            column_sums[k + 1] += weights[b >> 4];
        }
        if (row % 4 == 3) {
            for (j = 0; j < 0x80; j++) {
                if (column_sums[j] < 8) column_sums[j] = 0;
                else column_sums[j] = 1 << (j % 8);
            }
            for (m = 0; m < 0x80; m += 8) {
                *dest++ = (u8)((u8)column_sums[m + 7] | ((u8)column_sums[m + 6] | ((u8)column_sums[m + 5] | ((u8)column_sums[m + 4] | ((u8)column_sums[m + 3] | ((u8)column_sums[m + 2] | ((u8)column_sums[m] | (u8)column_sums[m + 1])))))));
            }
        }
    }
    out[0] &= 0xFE;
}
/* localdecomp:end func_0039FB48 */
TEXT_PADDING(2);
