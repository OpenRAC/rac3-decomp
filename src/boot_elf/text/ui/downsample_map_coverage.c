#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/downsample_map_coverage.h"
#include "structs/hero.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_save.h"
#include "structs/globals_ui.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/save_types.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void map_coverage_downsample();
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
extern void fill_words(void *, s32, s32);
extern union { s32 i; SaveScreenSearchFlagBits b; } D_001D4CEC_0039B708;
extern struct MemoryCardState memory_card_state[];
#define P D_142430_0039BEB8[0]
extern union { s32 i; SaveCardAnswerBits b; } D_001D4CEC_0039BF40;
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_path[], save_card_padding_path[];
extern char save_card_net_path[], save_card_slot_path_format[];
extern s32 D_001D4B60_0039C6E0, save_screen_flags_0039C6E0, wrench_current_look, clank_texture_state;
extern char save_card_dir_name[], save_card_dir_pattern[], save_card_icon_sys_path[], save_card_icon_sys_name[], save_card_icon_path[], save_card_icon_name[], save_card_padding_path[];
extern char save_card_padding_name[], save_card_net_path[], save_card_net_name[], save_card_slot_path_format[];
extern char memcard_save_file_prefix[], memcard_save_file_extension[], save_card_delete_path_format[], rac1_save_path_us[], rac1_save_path_eu[], rac1_save_path_jp[];
extern char rac2_save_path_us[], rac2_save_path_eu[], rac2_save_path_jp[], rac2_save_path_kr[];
extern u8 save_global_image[], save_global_image_chunks[], save_level_image[];
s32 save_checksum(void *, s32);

/* localdecomp:start func_0039FF28 */
extern NibbleWeightTable map_nibble_weights;
extern u8 *map_coverage_image[];
/* Builds the 0x800-byte, one-bit map coverage mask in out from the 4-bit coverage image behind
   `map_coverage_image`: each output bit is set when four source rows add up to at least 8 at that column.
   The first bit is always left clear. */
void map_coverage_downsample(u8 *out) {
    s32 column_sums[0x80];
    s32 nibble_weights[16];
    u8 *coverage;
    u8 *mask;
    s32 i, j, k, m;
    coverage = map_coverage_image[0];
    mask = out;
    *(NibbleWeightTable *)nibble_weights = map_nibble_weights;
    for (i = 0; i < 0x200; i++) {
        if (i % 4 == 0) fill_words(column_sums, 0, 0x200);
        for (k = 0; k < 0x80; k += 2) {
            u8 pixels = *coverage++;
            column_sums[k] += nibble_weights[pixels & 0xF];
            column_sums[k + 1] += nibble_weights[pixels >> 4];
        }
        if (i % 4 == 3) {
            for (j = 0; j < 0x80; j++) {
                if (column_sums[j] < 8) column_sums[j] = 0;
                else column_sums[j] = 1 << (j % 8);
            }
            for (m = 0; m < 0x80; m += 8) {
                *mask++ = column_sums[m] | column_sums[m + 1] | column_sums[m + 2] | column_sums[m + 3] | column_sums[m + 4] | column_sums[m + 5] | column_sums[m + 6] | column_sums[m + 7];
            }
        }
    }
    out[0] &= 0xFE;
}
/* localdecomp:end func_0039FF28 */
TEXT_PADDING(2);
