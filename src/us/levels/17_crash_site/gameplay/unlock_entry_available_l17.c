#include "common.h"
#include "names/us/levels/level_17.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L17_003F53F8 (src/levels/17_crash_site/L17_003F53F8.c) */
/* localdecomp:start func_L17_003F2EB8 */
typedef struct { int key; int off; } UnlockFlagRow;
extern int challenge_mode_active(int, int);
extern UnlockFlagRow unlock_flag_rows_l17_us[];
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
extern unsigned char level_visited_us[] __attribute__((section(".sdata")));

/* Returns 1 when challenge_mode_active says so, or when a lookup in `unlock_flag_rows_l17_us` for the key a
 * finds a row whose offset is b or whose entry in `level_visited_us` is set; key 0x67 reads `tyhrranosis_boss_defeated_flag_us`
 * instead. Else 0. */
int unlock_entry_available_l17_us(int a, int b) {
    int i;

    if (challenge_mode_active(a, b) != 0) return 1;
    if (a == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; unlock_flag_rows_l17_us[i].key != 0; i++) {
        if (a == unlock_flag_rows_l17_us[i].key) {
            if (unlock_flag_rows_l17_us[i].off == b || level_visited_us[unlock_flag_rows_l17_us[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L17_003F2EB8 */
