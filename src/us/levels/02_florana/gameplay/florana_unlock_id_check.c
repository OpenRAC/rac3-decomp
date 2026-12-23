#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_003F2870 (src/levels/02_florana/L02_003F2870.c) */
/* localdecomp:start func_L02_003EFD30 */
typedef struct { int key; int off; } UnlockIdRequirement;
extern int challenge_mode_active(int, int);
extern UnlockIdRequirement unlock_id_requirements_florana_us[];
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
extern unsigned char level_visited_us[] __attribute__((section(".sdata")));

/* Returns 1 when challenge_mode_active says so, or when the key a is found in a table and its
 * offset matches b or its flag byte is set; key 0x67 tests a fixed flag byte. */
int florana_unlock_id_check_us(int a, int b) {
    int i;

    if (challenge_mode_active(a, b) != 0) return 1;
    if (a == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; unlock_id_requirements_florana_us[i].key != 0; i++) {
        if (a == unlock_id_requirements_florana_us[i].key) {
            if (unlock_id_requirements_florana_us[i].off == b || level_visited_us[unlock_id_requirements_florana_us[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L02_003EFD30 */
