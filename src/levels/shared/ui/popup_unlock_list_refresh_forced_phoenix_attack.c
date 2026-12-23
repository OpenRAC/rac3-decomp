#include "common.h"
#include "names/levels/level_06.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/popup_unlock_list_refresh_forced_phoenix_attack.h"

typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_471F18;

/* localdecomp:start func_L06_00480FA8 */
/* PAL port of the NTSC-U match src/us/levels/func_L06_0047D968.c */

extern E_471F18 popup_unlock_entries_forced_phoenix_attack[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 popup_unlock_force_all_phoenix_attack;
__asm__(".extern D_L06_001D9358, 4");

/* Recomputes the flag of every entry in the table `popup_unlock_entries_forced_phoenix_attack`: a bit of `popup_seen_bits` (kinds 0 and
   2), all bits of a zero-ended list (kind 1), D_00142693 (kind 3) or always (others).
   `popup_unlock_force_all_phoenix_attack`, when nonzero, also sets it. */
void popup_unlock_list_refresh_forced_phoenix_attack(void) {
    s32 i = 0;
    s32 n;
    while (popup_unlock_entries_forced_phoenix_attack[i].f0 != 0) {
        switch (popup_unlock_entries_forced_phoenix_attack[i].mode) {
        case 1: {
            s32 k;
            popup_unlock_entries_forced_phoenix_attack[i].flag = 1;
            n = i + 1;
            for (k = 0; popup_unlock_entries_forced_phoenix_attack[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((popup_unlock_entries_forced_phoenix_attack[i].flag && (popup_seen_bits[popup_unlock_entries_forced_phoenix_attack[i].c.list[k] >> 2] & (1 << (popup_unlock_entries_forced_phoenix_attack[i].c.list[k] & 31)))) || popup_unlock_force_all_phoenix_attack) v = 1;
                popup_unlock_entries_forced_phoenix_attack[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            E_471F18 *e = &popup_unlock_entries_forced_phoenix_attack[i];
            u8 v = 0;
            if ((popup_seen_bits[popup_unlock_entries_forced_phoenix_attack[i].c.bit >> 2] & (1 << (popup_unlock_entries_forced_phoenix_attack[i].c.bit & 31))) || popup_unlock_force_all_phoenix_attack) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            E_471F18 *e = &popup_unlock_entries_forced_phoenix_attack[i];
            u8 v = 0;
            if (D_00142693[0] || popup_unlock_force_all_phoenix_attack) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            popup_unlock_entries_forced_phoenix_attack[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L06_00480FA8 */
