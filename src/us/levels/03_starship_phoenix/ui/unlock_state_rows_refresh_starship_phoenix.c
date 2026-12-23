#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_0048B918 (src/levels/03_starship_phoenix/L03_0048B918.c) */
/* localdecomp:start func_L03_00487CD0 */
typedef struct {
    s32 p0;
    s32 pad4;
    s32 pad8;
    u32 *list;
    u32 type;
    u8 flag;
    u8 pad15[3];
} UnlockListEntry;
extern UnlockListEntry unlock_list_entries_override_phoenix_us[];
extern s32 popup_seen_bits_us[];
extern u8 D_00142693 __attribute__((section(".data")));
extern s32 unlock_override_phoenix_us;
__asm__(".extern D_L03_001D9548, 4");

/* Recomputes the flag byte of every entry in a table (until a zero entry): by type, it is set from
 * one or a list of bits in a global bit array, from a global byte, or always 1, and is forced on
 * when a global override is set. */
void phoenix_unlock_list_refresh_override_us(void) {
    s32 i = 0;
    s32 n;
    s32 j;
    s32 g;
    s32 m;
    u32 id;
    u32 x;
    s32 k;
    UnlockListEntry *e;
    while (unlock_list_entries_override_phoenix_us[i].p0 != 0) {
        switch (unlock_list_entries_override_phoenix_us[i].type) {
        case 1:
            e = &unlock_list_entries_override_phoenix_us[i];
            e->flag = 1;
            n = i + 1;
            j = 0;
            if (unlock_list_entries_override_phoenix_us[i].list[0] != 0) {
                g = unlock_override_phoenix_us;
                do {
                    e->flag = (e->flag != 0 && (x = unlock_list_entries_override_phoenix_us[i].list[j], k = 1 << (x & 0x1F), popup_seen_bits_us[x >> 2] & k)) || g != 0;
                    j++;
                } while (unlock_list_entries_override_phoenix_us[i].list[j] != 0);
            }
            break;
        case 0:
        case 2:
            id = (u32)unlock_list_entries_override_phoenix_us[i].list;
            m = 1 << (id & 0x1F);
            unlock_list_entries_override_phoenix_us[i].flag = (popup_seen_bits_us[id >> 2] & m) || unlock_override_phoenix_us != 0;
            n = i + 1;
            break;
        case 3:
            unlock_list_entries_override_phoenix_us[i].flag = D_00142693 != 0 || unlock_override_phoenix_us != 0;
            n = i + 1;
            break;
        case 4:
        default:
            unlock_list_entries_override_phoenix_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L03_00487CD0 */
