#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/map_record_pack.h"
#include "structs/globals_gameplay.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 39F890.c's earlier functions */
extern void fill_words(void *, s32, s32);
extern void map_mask_store();
extern u32 level_current;
extern s32 game_bit_set(s32 bit);

extern struct MapScreenState map_screen_state;
extern s32 map_record_max_sizes[];
extern s32 compress_map_coverage();
extern void map_coverage_downsample();
/* localdecomp:start func_0039FE68 */
/* Writes the current level's 2 KB map record (probably the explored map) to out, when the map
   object is active: zeroes if it has no data, otherwise a compressed copy, or a 128x128 bit mask
   if compressing returns -1. Also marks the level visited and keeps the largest compressed size
   per level in `map_record_max_sizes`. */
extern u8 D_001D5BDD;
void map_mask_store(void *out) {
    struct MapScreenState *map = &map_screen_state;
    s32 size;
    if (map->unk_10 != 0) {
        if (map->unk_28 == 0) {
            fill_words(out, 0, 0x800);
            return;
        }
#ifdef VERSION_ASIA
        if (D_001D5BDD != 0) return;
#endif
        game_bit_set(level_current);
        size = compress_map_coverage(out, 0x800, map->unk_14, map->unk_0C);
        if (size == -1) {
            map_coverage_downsample(out);
        }
        if (map_record_max_sizes[level_current] < size) map_record_max_sizes[level_current] = size;
    }
}
/* localdecomp:end func_0039FE68 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039FF18);
