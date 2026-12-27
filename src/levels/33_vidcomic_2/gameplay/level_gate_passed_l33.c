#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_17.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L33_003F26C8 */
typedef struct {
    /* 0x00 */ int key;
    /* 0x04 */ int off;
} LevelGateEntry;
extern int challenge_mode_active(int, int);
extern LevelGateEntry level_gate_table_l33[];
extern unsigned char tyhrranosis_boss_defeated_flag[];
extern unsigned char level_visited[] __attribute__((section(".sdata")));

/* from `unlock_entry_available_crash_site` */
int level_gate_passed_l33(int a, int b) {
    int i;

    if (challenge_mode_active(a, b) != 0) return 1;
    if (a == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; level_gate_table_l33[i].key != 0; i++) {
        if (a == level_gate_table_l33[i].key) {
            if (level_gate_table_l33[i].off == b || level_visited[level_gate_table_l33[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L33_003F26C8 */
