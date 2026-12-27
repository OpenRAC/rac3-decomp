#include "common.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L24_0047D4D0 */
extern MuseumUnlockEntryUs D_L24_002E9DA8[];
__asm__(".extern D_L24_002E9DA8, 16");
extern unsigned popup_seen_bits_us[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Walks the D_L24_002E9DA8 table and sets each row's flag from a bit (or a list of bits) in
 * `popup_seen_bits_us`, from D_00142693 or challenge_mode_active, depending on the row's kind. */
void museum_unlock_entries_refresh_us(void) {
    int i;
    int j;
    for (i = 0; D_L24_002E9DA8[i].unk_00; i++) {
        switch (D_L24_002E9DA8[i].kind) {
        case 0:
            D_L24_002E9DA8[i].flag = challenge_mode_active() ||
                (popup_seen_bits_us[D_L24_002E9DA8[i].c >> 2] & (1 << (D_L24_002E9DA8[i].c & 0x1F)));
            break;
        case 1:
            D_L24_002E9DA8[i].flag = 1;
            for (j = 0; ((unsigned *)D_L24_002E9DA8[i].c)[j]; j++) {
                D_L24_002E9DA8[i].flag = challenge_mode_active() ||
                    (D_L24_002E9DA8[i].flag &&
                     (popup_seen_bits_us[((unsigned *)D_L24_002E9DA8[i].c)[j] >> 2] & (1 << (((unsigned *)D_L24_002E9DA8[i].c)[j] & 0x1F))));
            }
            break;
        case 2:
            D_L24_002E9DA8[i].flag = (popup_seen_bits_us[D_L24_002E9DA8[i].c >> 2] & (1 << (D_L24_002E9DA8[i].c & 0x1F))) != 0;
            break;
        case 3:
            D_L24_002E9DA8[i].flag = D_00142693[0] != 0;
            D_L24_002E9DA8[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (D_L24_002E9DA8[i].unk_00 == 0x1C3) D_L24_002E9DA8[i].flag = 1;
            else {
                D_L24_002E9DA8[i].flag = D_00142693[0] != 0;
                D_L24_002E9DA8[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L24_0047D4D0 */
