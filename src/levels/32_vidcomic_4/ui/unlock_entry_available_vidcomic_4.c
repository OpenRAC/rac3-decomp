#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_17.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L32_003FA310 */
typedef struct {
    /* 0x00 */ int key;
    /* 0x04 */ int off;
} S_003FA310;
extern int challenge_mode_active(int, int);
extern S_003FA310 D_L32_002D1DC0[];
extern unsigned char tyhrranosis_boss_defeated_flag[];
extern unsigned char level_visited[] __attribute__((section(".sdata")));

/* from `unlock_entry_available_crash_site` */
int unlock_entry_available_vidcomic_4(int a, int b) {
    int i;

    if (challenge_mode_active(a, b) != 0) return 1;
    if (a == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; D_L32_002D1DC0[i].key != 0; i++) {
        if (a == D_L32_002D1DC0[i].key) {
            if (D_L32_002D1DC0[i].off == b || level_visited[D_L32_002D1DC0[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L32_003FA310 */
