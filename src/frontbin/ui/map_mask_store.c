#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/map_mask_store.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void map_mask_store();
/* --- end of declarations from other files --- */

/* declarations of 39E5E0.c's earlier functions */
extern void fill_words(void *, s32, s32);
extern u32 level_current;
extern s32 game_bit_set(s32 bit);

typedef struct { u8 p0[0xC]; s32 fC; s32 f10; s32 f14; u8 p1[0x10]; s32 f28; } MapRecordState;
extern MapRecordState D_0022CF80_0039FA88;
extern u32 level_current;
extern s32 map_record_max_sizes[];
extern void map_coverage_downsample();
/* localdecomp:start func_0039FA88 */
extern s32 compress_map_coverage(void *, s32, s32, s32);
/* Packs the current level's map data into the 0x800-byte buffer out when it is in use, falling
   back to a 1-bit bitmap if the packed form does not fit, and records the largest packed size
   per level. It is probably the map's explored-area mask. */
void map_mask_store(void *out) {
    MapRecordState *map = &D_0022CF80_0039FA88;
    s32 packed_size;
    if (map->f10 != 0) {
        if (map->f28 == 0) {
            fill_words(out, 0, 0x800);
            return;
        }
        game_bit_set(level_current);
        packed_size = compress_map_coverage(out, 0x800, map->f14, map->fC);
        if (packed_size == -1) map_coverage_downsample(out);
        if (map_record_max_sizes[level_current] < packed_size) map_record_max_sizes[level_current] = packed_size;
    }
}
/* localdecomp:end func_0039FA88 */

LINKER_REMNANT("asm/remnants", func_0039FB38);

/* PAL candidate for `map_coverage_downsample` (US draft rac3-uya-decomp func_0039ABB0).
   The packing loop builds the byte with each new element on the LEFT of the
   OR, like retail: acc[m] | acc[m+1], then acc[m+2] | that, acc[m+3] | that,
   ...  Written as a right-nested expression so gcc keeps the accumulator in
   the right-hand operand (retail: "or $2, $2, $5"). */


/* localdecomp:start func_0039FB48 */
typedef struct { u8 b[0x40]; } NibbleWeightTable;
extern NibbleWeightTable map_nibble_weights;
extern u8 *map_coverage_image[];
/* Builds a 128x128 one-bit image in out from a 128x512 four-bit source: each group of four rows
   is summed through a 16-entry weight table and a pixel is set when the total reaches 8. The
   first bit is always cleared. */
void map_coverage_downsample(u8 *out) {
    s32 column_sums[0x80];
    s32 weights[16];
    u8 *src;
    u8 *dest;
    s32 row, j, k, m;
    src = map_coverage_image[0];
    dest = out;
    *(NibbleWeightTable *)weights = map_nibble_weights;
    for (row = 0; row < 0x200; row++) {
        if (row % 4 == 0) fill_words(column_sums, 0, 0x200);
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
