#include "common.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L05_00413A00 (src/levels/05_daxx/L05_00413A00.c) */
/* localdecomp:start func_L05_00410D00 */
typedef struct { int key; int off; } UnlockFlagLink;
extern UnlockFlagLink daxx_unlock_flag_links[];
__asm__(".extern D_L05_002D3F40, 16");
extern unsigned char level_visited_us[8];
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 when challenge mode is active or when the flag keyed by a0 is set (a0 0x67 reads a
 * fixed flag, others look up a key table); else 0. */
int daxx_unlock_test(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; daxx_unlock_flag_links[i].key != 0; i++) {
        if (a0 == daxx_unlock_flag_links[i].key) {
            if (daxx_unlock_flag_links[i].off == a1 || level_visited_us[daxx_unlock_flag_links[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L05_00410D00 */
