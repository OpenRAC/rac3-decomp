#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_00469A80 */
typedef struct PopupUnlockEntry {
    int key;
    int a4;
    int a8;
    unsigned bits;
    int kind;
    unsigned char unlocked;
} PopupUnlockEntry;
extern PopupUnlockEntry popup_unlock_list[];
__asm__(".extern D_L30_002EA698, 16");
extern unsigned popup_seen_bits[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Refreshes the unlocked flag of each entry of a table ended by a zero first word. By kind: one
   progress bit (0), every bit of a list (1), one bit whatever the mode (2), otherwise the byte
   D_00142693 test, which is then overwritten by the challenge mode test; in kinds 0 and 1
   challenge mode unlocks too, and entry 0x1C3 is always unlocked in kind 4. */
void popup_unlock_list_refresh_vidcomic_unnamed(void) {
    int i;
    int j;
    for (i = 0; popup_unlock_list[i].key; i++) {
        switch (popup_unlock_list[i].kind) {
        case 0:
            popup_unlock_list[i].unlocked = challenge_mode_active() ||
                (popup_seen_bits[popup_unlock_list[i].bits >> 2] & (1 << (popup_unlock_list[i].bits & 0x1F)));
            break;
        case 1:
            popup_unlock_list[i].unlocked = 1;
            for (j = 0; ((unsigned *)popup_unlock_list[i].bits)[j]; j++) {
                popup_unlock_list[i].unlocked = challenge_mode_active() ||
                    (popup_unlock_list[i].unlocked &&
                     (popup_seen_bits[((unsigned *)popup_unlock_list[i].bits)[j] >> 2] & (1 << (((unsigned *)popup_unlock_list[i].bits)[j] & 0x1F))));
            }
            break;
        case 2:
            popup_unlock_list[i].unlocked = (popup_seen_bits[popup_unlock_list[i].bits >> 2] & (1 << (popup_unlock_list[i].bits & 0x1F))) != 0;
            break;
        case 3:
            popup_unlock_list[i].unlocked = D_00142693[0] != 0;
            popup_unlock_list[i].unlocked = challenge_mode_active();
            break;
        case 4:
        default:
            if (popup_unlock_list[i].key == 0x1C3) popup_unlock_list[i].unlocked = 1;
            else {
                popup_unlock_list[i].unlocked = D_00142693[0] != 0;
                popup_unlock_list[i].unlocked = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L30_00469A80 */
