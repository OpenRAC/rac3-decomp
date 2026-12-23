#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/map_record_pack.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 39F890.c's earlier functions */
extern void fill_words(void *, s32, s32);
extern void map_mask_store();
extern u32 level_current;
extern s32 game_bit_set(s32 bit);

typedef struct { u8 p0[0xC]; s32 fC; s32 f10; s32 f14; u8 p1[0x10]; s32 f28; } MapRecordState;
extern MapRecordState map_screen_state;
extern u32 level_current;
extern s32 map_record_max_sizes[];
extern s32 compress_map_coverage();
extern void map_coverage_downsample();
/* localdecomp:start func_0039FE68 */
/* Writes the current level's 2 KB map record (probably the explored map) to out, when the map
   object is active: zeroes if it has no data, otherwise a compressed copy, or a 128x128 bit mask
   if compressing returns -1. Also marks the level visited and keeps the largest compressed size
   per level in `map_record_max_sizes`. */
void map_mask_store(void *out) {
    MapRecordState *map = &map_screen_state;
    s32 size;
    if (map->f10 != 0) {
        if (map->f28 == 0) {
            fill_words(out, 0, 0x800);
            return;
        }
        game_bit_set(level_current);
        size = compress_map_coverage(out, 0x800, map->f14, map->fC);
        if (size == -1) {
            map_coverage_downsample(out);
        }
        if (map_record_max_sizes[level_current] < size) map_record_max_sizes[level_current] = size;
    }
}
/* localdecomp:end func_0039FE68 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039FF18);
