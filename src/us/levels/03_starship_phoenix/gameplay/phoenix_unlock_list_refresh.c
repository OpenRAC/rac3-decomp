#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_004896E0 (src/levels/03_starship_phoenix/L03_004896E0.c) */
/* localdecomp:start func_L03_00485A98 */
typedef struct {
    s32 id;
    s32 pad4;
    s32 pad8;
    u32 *list;
    u32 type;
    u8 flag;
    u8 pad15[3];
} UnlockListEntry;
extern UnlockListEntry unlock_list_entries_phoenix_us[];
extern s32 popup_seen_bits_us[];
extern u8 D_00142693 __attribute__((section(".data")));
extern s32 challenge_mode_active(void);

/* Walks the table at `unlock_list_entries_phoenix_us` until an id of 0 and sets each entry's flag by its type, from
 * the bit set at `popup_seen_bits_us` (any or all of its listed bits) or from challenge_mode_active. */
void phoenix_unlock_list_refresh_us(void) {
    s32 i = 0;
    s32 n;
    s32 j;
    s32 m;
    u32 id;
    u32 x;
    s32 k;
    UnlockListEntry *e;
    u32 y;
    s32 q;
    while (unlock_list_entries_phoenix_us[i].id != 0) {
        switch (unlock_list_entries_phoenix_us[i].type) {
        case 0:
            unlock_list_entries_phoenix_us[i].flag = challenge_mode_active() != 0
                || (y = (u32)unlock_list_entries_phoenix_us[i].list, q = 1 << (y & 0x1F), popup_seen_bits_us[y >> 2] & q);
            n = i + 1;
            break;
        case 1:
            unlock_list_entries_phoenix_us[i].flag = 1;
            n = i + 1;
            j = 0;
            if (unlock_list_entries_phoenix_us[i].list[0] != 0) {
                do {
                    unlock_list_entries_phoenix_us[i].flag = challenge_mode_active() != 0
                        || (unlock_list_entries_phoenix_us[i].flag != 0 && (x = unlock_list_entries_phoenix_us[i].list[j], k = 1 << (x & 0x1F), popup_seen_bits_us[x >> 2] & k));
                    j++;
                } while (unlock_list_entries_phoenix_us[i].list[j] != 0);
            }
            break;
        case 2:
            id = (u32)unlock_list_entries_phoenix_us[i].list;
            m = 1 << (id & 0x1F);
            unlock_list_entries_phoenix_us[i].flag = (popup_seen_bits_us[id >> 2] & m) != 0;
            n = i + 1;
            break;
        case 3:
            n = i + 1;
            unlock_list_entries_phoenix_us[i].flag = D_00142693 != 0;
            unlock_list_entries_phoenix_us[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            e = &unlock_list_entries_phoenix_us[i];
            if (e->id == 0x1C3) {
                e->flag = 1;
                n = i + 1;
            } else {
                n = i + 1;
                e->flag = D_00142693 != 0;
                e->flag = challenge_mode_active();
            }
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L03_00485A98 */
