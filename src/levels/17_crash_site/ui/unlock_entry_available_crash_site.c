#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L17_003F53F8 */
typedef struct { int id; int flag_index; } UnlockFlagRow;
extern int challenge_mode_active(int, int);
extern UnlockFlagRow unlock_flag_rows_crash_site[];
extern unsigned char tyhrranosis_boss_defeated_flag[];
extern unsigned char level_visited[] __attribute__((section(".sdata")));

/* Returns 1 if entry id is available: always in challenge mode; id 0x67 depends on the saved
   byte `tyhrranosis_boss_defeated_flag`; an id listed in the table needs its flag index to equal flag_index or its
   flag byte to be set; other ids are not available. Probably an unlock test. */
int unlock_entry_available_crash_site(int id, int flag_index) {
    int i;

    if (challenge_mode_active(id, flag_index) != 0) return 1;
    if (id == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; unlock_flag_rows_crash_site[i].id != 0; i++) {
        if (id == unlock_flag_rows_crash_site[i].id) {
            if (unlock_flag_rows_crash_site[i].flag_index == flag_index || level_visited[unlock_flag_rows_crash_site[i].flag_index] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L17_003F53F8 */
