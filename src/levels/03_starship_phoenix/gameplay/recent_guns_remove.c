#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x10];
    s32 x10[8];
} RecentGunsBlock;

/* localdecomp:start func_L03_004F54E0 */
extern RecentGunsBlock player_bolts;
extern s32 equipped_gun;

/* Removes an item from the eight recently chosen weapons, moving the later ones up, and clears
   the equipped gun if it is that item. */
void recent_guns_remove(s32 item) {
    s32 i;
    s32 j;
    for (i = 0; i < 8; i++) {
        if (player_bolts.x10[i] == item) {
            for (j = i; j < 8; j++) {
                if (j == 7) {
                    player_bolts.x10[7] = 0;
                } else {
                    player_bolts.x10[j] = player_bolts.x10[j + 1];
                }
            }
        }
    }
    if (equipped_gun == item) {
        equipped_gun = 0;
    }
}
/* localdecomp:end func_L03_004F54E0 */
