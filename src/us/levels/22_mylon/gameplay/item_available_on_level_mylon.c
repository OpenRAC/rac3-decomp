#include "common.h"
#include "names/us/levels/level_22.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L22_0041F3B8 (src/levels/22_mylon/L22_0041F3B8.c) */
/* localdecomp:start func_L22_0041CBB8 */
typedef struct { int key; int off; } LevelGatedEntryMylon;
extern LevelGatedEntryMylon level_gated_entries_mylon_us[];
__asm__(".extern D_L22_002D2FC0, 16");
extern unsigned char level_visited_us[8];
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 when challenge_mode_active is nonzero, when key 0x67 has its flag byte set, or when the
 * key's table entry matches a1 or its flag byte in `level_visited_us` is set; else 0. */
int level_gated_entry_available_mylon_us(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; level_gated_entries_mylon_us[i].key != 0; i++) {
        if (a0 == level_gated_entries_mylon_us[i].key) {
            if (level_gated_entries_mylon_us[i].off == a1 || level_visited_us[level_gated_entries_mylon_us[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L22_0041CBB8 */
