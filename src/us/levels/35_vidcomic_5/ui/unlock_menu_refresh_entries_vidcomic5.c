#include "common.h"
#include "names/us/levels/level_35.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L35_00466C68 */
typedef struct S_00466C68 {
    int unk_00;
    int unk_04;
    int unk_08;
    unsigned c;
    int kind;
    unsigned char flag;
} S_00466C68;
extern S_00466C68 D_L35_002EC428[];
__asm__(".extern D_L35_002EC428, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks a table until a zero first field and sets each entry's flag from its kind: a bit test in
 * the global flag words, an AND over a list of bits, or the result of challenge_mode_active. */
void unlock_menu_refresh_entries_vidcomic5_us(void) {
    int i;
    int j;
    for (i = 0; D_L35_002EC428[i].unk_00; i++) {
        switch (D_L35_002EC428[i].kind) {
        case 0:
            D_L35_002EC428[i].flag = challenge_mode_active() ||
                (popup_seen_bits_us[D_L35_002EC428[i].c >> 2] & (1 << (D_L35_002EC428[i].c & 0x1F)));
            break;
        case 1:
            D_L35_002EC428[i].flag = 1;
            for (j = 0; ((unsigned *)D_L35_002EC428[i].c)[j]; j++) {
                D_L35_002EC428[i].flag = challenge_mode_active() ||
                    (D_L35_002EC428[i].flag &&
                     (popup_seen_bits_us[((unsigned *)D_L35_002EC428[i].c)[j] >> 2] & (1 << (((unsigned *)D_L35_002EC428[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            D_L35_002EC428[i].flag = (popup_seen_bits_us[D_L35_002EC428[i].c >> 2] & (1 << (D_L35_002EC428[i].c & 0x1F))) != 0;
            break;
        case 3:
            D_L35_002EC428[i].flag = D_00142693[0] != 0;
            D_L35_002EC428[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (D_L35_002EC428[i].unk_00 == 0x1C3) D_L35_002EC428[i].flag = 1;
            else {
                D_L35_002EC428[i].flag = D_00142693[0] != 0;
                D_L35_002EC428[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L35_00466C68 */
