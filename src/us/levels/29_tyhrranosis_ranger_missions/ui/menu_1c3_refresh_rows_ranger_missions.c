#include "common.h"
#include "names/us/levels/level_29.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L29_004A46E8 */
extern struct Menu1c3RowsRangerMissions menu_1c3_rows_ranger_missions_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 challenge_mode_active();

/* Walks a table of entries and sets each entry's flag from its mode: one flag bit, a list of bits
 * where any is set, or a global condition, each also true when challenge mode is active. */
void menu_1c3_refresh_rows_ranger_missions_us(void) {
    s32 i = 0;
    s32 n;
    while (menu_1c3_rows_ranger_missions_us[i].unk_00 != 0) {
        switch (menu_1c3_rows_ranger_missions_us[i].state) {
        case 0: {
            struct Menu1c3RowsRangerMissions *e = &menu_1c3_rows_ranger_missions_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[(u32)menu_1c3_rows_ranger_missions_us[i].bit >> 2] & (1 << ((u32)menu_1c3_rows_ranger_missions_us[i].bit & 31))) || challenge_mode_active()) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 1: {
            s32 k;
            menu_1c3_rows_ranger_missions_us[i].flag = 0;
            n = i + 1;
            for (k = 0; ((u32 *)menu_1c3_rows_ranger_missions_us[i].bit)[k] != 0; k++) {
                u8 v = 0;
                if (menu_1c3_rows_ranger_missions_us[i].flag || (popup_seen_bits_us[((u32 *)menu_1c3_rows_ranger_missions_us[i].bit)[k] >> 2] & (1 << (((u32 *)menu_1c3_rows_ranger_missions_us[i].bit)[k] & 31))) || challenge_mode_active()) v = 1;
                menu_1c3_rows_ranger_missions_us[i].flag = v;
            }
            break;
        }
        case 2: {
            struct Menu1c3RowsRangerMissions *e = &menu_1c3_rows_ranger_missions_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[(u32)menu_1c3_rows_ranger_missions_us[i].bit >> 2] & (1 << ((u32)menu_1c3_rows_ranger_missions_us[i].bit & 31))) || challenge_mode_active()) v = 1;
            e->flag = v;
            do { n = i + 1; } while (0);
            break;
        }
        case 3:
        case 4:
        default: {
            struct Menu1c3RowsRangerMissions *e = &menu_1c3_rows_ranger_missions_us[i];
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
/* localdecomp:end func_L29_004A46E8 */
