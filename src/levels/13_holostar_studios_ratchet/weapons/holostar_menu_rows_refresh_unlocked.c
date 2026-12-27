#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L13_0047BC90 */
typedef struct HolostarMenuRow {
    int unk_00;
    int unk_04;
    int unk_08;
    unsigned c;
    int kind;
    unsigned char flag;
} HolostarMenuRow;
extern HolostarMenuRow holostar_menu_rows_a[];
__asm__(".extern D_L13_002EA7B8, 16");
extern unsigned popup_seen_bits[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Recomputes the unlocked flag of every row of a menu table from the row's kind: a game bit, a
   list of game bits that must all be set, or D_00142693; challenge mode unlocks most rows. The
   row with text 0x1C3 is always unlocked. */
void holostar_menu_rows_refresh_unlocked(void) {
    int i;
    int j;
    for (i = 0; holostar_menu_rows_a[i].unk_00; i++) {
        switch (holostar_menu_rows_a[i].kind) {
        case 0:
            holostar_menu_rows_a[i].flag = challenge_mode_active() ||
                (popup_seen_bits[holostar_menu_rows_a[i].c >> 2] & (1 << (holostar_menu_rows_a[i].c & 0x1F)));
            break;
        case 1:
            holostar_menu_rows_a[i].flag = 1;
            for (j = 0; ((unsigned *)holostar_menu_rows_a[i].c)[j]; j++) {
                holostar_menu_rows_a[i].flag = challenge_mode_active() ||
                    (holostar_menu_rows_a[i].flag &&
                     (popup_seen_bits[((unsigned *)holostar_menu_rows_a[i].c)[j] >> 2] & (1 << (((unsigned *)holostar_menu_rows_a[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            holostar_menu_rows_a[i].flag = (popup_seen_bits[holostar_menu_rows_a[i].c >> 2] & (1 << (holostar_menu_rows_a[i].c & 0x1F))) != 0;
            break;
        case 3:
            holostar_menu_rows_a[i].flag = D_00142693[0] != 0;
            holostar_menu_rows_a[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (holostar_menu_rows_a[i].unk_00 == 0x1C3) holostar_menu_rows_a[i].flag = 1;
            else {
                holostar_menu_rows_a[i].flag = D_00142693[0] != 0;
                holostar_menu_rows_a[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L13_0047BC90 */
