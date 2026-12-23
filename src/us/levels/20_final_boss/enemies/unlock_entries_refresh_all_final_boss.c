#include "common.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L20_004BDEE0 (src/levels/20_final_boss/L20_004BDEE0.c) */
/* localdecomp:start func_L20_004BA080 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_471F18;
extern E_471F18 unlock_entries_all_final_boss_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 D_001D9508_sda;
__asm__(".extern D_001D9508_sda, 4");

/* Walks the table at `unlock_entries_all_final_boss_us` until an entry with id 0 and sets each entry's flag by its mode
 * from the bit set at `popup_seen_bits_us` (single bit or all of a list), or from D_00142693, forced on by
 * `unlock_override_final_boss_us`. */
void unlock_entries_refresh_all_final_boss_us(void) {
    s32 i = 0;
    s32 n;
    while (unlock_entries_all_final_boss_us[i].f0 != 0) {
        switch (unlock_entries_all_final_boss_us[i].mode) {
        case 1: {
            s32 k;
            unlock_entries_all_final_boss_us[i].flag = 1;
            n = i + 1;
            for (k = 0; unlock_entries_all_final_boss_us[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((unlock_entries_all_final_boss_us[i].flag && (popup_seen_bits_us[unlock_entries_all_final_boss_us[i].c.list[k] >> 2] & (1 << (unlock_entries_all_final_boss_us[i].c.list[k] & 31)))) || D_001D9508_sda) v = 1;
                unlock_entries_all_final_boss_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            E_471F18 *e = &unlock_entries_all_final_boss_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[unlock_entries_all_final_boss_us[i].c.bit >> 2] & (1 << (unlock_entries_all_final_boss_us[i].c.bit & 31))) || D_001D9508_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            E_471F18 *e = &unlock_entries_all_final_boss_us[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D9508_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            unlock_entries_all_final_boss_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L20_004BA080 */
