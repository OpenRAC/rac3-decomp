#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_28.h"
#include "names/levels/level_28.h"
#include "names/levels/shared.h"
#include "names/variants/levels/28_aquatos_sewers/ui/menu_1c3_refresh_rows_aquatos_sewers.h"

typedef struct UnlockListEntry {
    int a0;
    int a4;
    int a8;
    unsigned c;
    int kind;
    unsigned char flag;
} UnlockListEntry;

/* localdecomp:start func_L28_00464BF0 */
/* PAL port of the NTSC-U match src/us/levels/func_L28_00460E90.c */

extern UnlockListEntry menu_1c3_rows[];
__asm__(".extern D_L28_002E9628, 16");
extern unsigned popup_seen_bits[];
__asm__(".extern D_142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Recomputes the flag byte of every entry in the table at `menu_1c3_rows` (probably whether each
   menu entry is unlocked), up to the entry with id 0. By kind it tests one bit of `popup_seen_bits`
   (kinds 0 and 2), any bit of a zero-ended list (kind 1) or the byte D_00142693 (other kinds);
   challenge mode passes all of them. */
void menu_1c3_refresh_rows_aquatos_sewers(void) {
    int index;
    int j;
    int next_index;
    index = 0;
    while (menu_1c3_rows[index].a0) {
        switch (menu_1c3_rows[index].kind) {
        case 0:
            menu_1c3_rows[index].flag = (popup_seen_bits[menu_1c3_rows[index].c >> 2] & (1 << (menu_1c3_rows[index].c & 0x1F))) || challenge_mode_active();
            next_index = index + 1;
            break;
        case 1:
            menu_1c3_rows[index].flag = 0;
            next_index = index + 1;
            for (j = 0; ((unsigned *)menu_1c3_rows[index].c)[j]; j++) {
                menu_1c3_rows[index].flag = menu_1c3_rows[index].flag ||
                    (popup_seen_bits[((unsigned *)menu_1c3_rows[index].c)[j] >> 2] & (1 << (((unsigned *)menu_1c3_rows[index].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            index = next_index;
            continue;
        case 2:
            menu_1c3_rows[index].flag = (popup_seen_bits[menu_1c3_rows[index].c >> 2] & (1 << (menu_1c3_rows[index].c & 0x1F))) || challenge_mode_active();
            next_index = index + 1;
            break;
        case 3:
        case 4:
        default:
            menu_1c3_rows[index].flag = D_00142693[0] || challenge_mode_active();
            next_index = index + 1;
            break;
        }
        index = next_index;
    }
}
/* localdecomp:end func_L28_00464BF0 */
