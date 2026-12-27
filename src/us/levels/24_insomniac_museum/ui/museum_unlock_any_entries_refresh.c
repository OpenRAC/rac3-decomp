#include "common.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L24_0047E600 */
extern MenuRowsRefreshUnlockedVidcomic4ForceableView D_L24_002EA238[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 challenge_mode_active();

/* Walks a table of entries ending at a zero first field and sets each entry's flag from the game's
 * bit flags (one bit, any of a list of bits, or a byte), true also when challenge_mode_active
 * returns nonzero. */
void museum_unlock_any_entries_refresh_us(void) {
    s32 i = 0;
    s32 n;
    while (D_L24_002EA238[i].unk_00 != 0) {
        switch (D_L24_002EA238[i].mode) {
        case 0: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &D_L24_002EA238[i];
            u8 v = 0;
            if ((popup_seen_bits_us[D_L24_002EA238[i].c.bit >> 2] & (1 << (D_L24_002EA238[i].c.bit & 31))) || challenge_mode_active()) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 1: {
            s32 k;
            D_L24_002EA238[i].flag = 0;
            n = i + 1;
            for (k = 0; D_L24_002EA238[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if (D_L24_002EA238[i].flag || (popup_seen_bits_us[D_L24_002EA238[i].c.list[k] >> 2] & (1 << (D_L24_002EA238[i].c.list[k] & 31))) || challenge_mode_active()) v = 1;
                D_L24_002EA238[i].flag = v;
            }
            break;
        }
        case 2: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &D_L24_002EA238[i];
            u8 v = 0;
            if ((popup_seen_bits_us[D_L24_002EA238[i].c.bit >> 2] & (1 << (D_L24_002EA238[i].c.bit & 31))) || challenge_mode_active()) v = 1;
            e->flag = v;
            do { n = i + 1; } while (0);
            break;
        }
        case 3:
        case 4:
        default: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &D_L24_002EA238[i];
            u8 v = 0;
            if (D_00142693[0] || challenge_mode_active()) v = 1;
            e->flag = v;
            do { n = i + 1; } while (0);
            break;
        }
        }
        i = n;
    }
}
/* localdecomp:end func_L24_0047E600 */
