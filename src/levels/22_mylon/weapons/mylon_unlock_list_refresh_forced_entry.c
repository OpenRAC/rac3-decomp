#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L22_004A21A0 */
extern MylonUnlockListRefreshUnlockListEntry mylon_unlock_list_forced_entry[];
__asm__(".extern D_L22_002ED938, 16");
extern unsigned popup_seen_bits[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Recomputes the flag byte of every entry in the table at `mylon_unlock_list_forced_entry` (probably whether each
   menu entry is unlocked). Depending on the entry's kind it tests one bit of `popup_seen_bits`, all
   bits of a zero-terminated list, or a fixed byte; challenge mode also passes kinds 0 and 1. For
   kinds 3 and up the flag ends up as the challenge-mode result, except id 0x1C3 (kind 4 and up),
   which is always set. */
void mylon_unlock_list_refresh_forced_entry(void) {
    int i;
    int j;
    for (i = 0; mylon_unlock_list_forced_entry[i].id; i++) {
        switch (mylon_unlock_list_forced_entry[i].kind) {
        case 0:
            mylon_unlock_list_forced_entry[i].flag = challenge_mode_active() ||
                (popup_seen_bits[mylon_unlock_list_forced_entry[i].bit_or_list >> 2] & (1 << (mylon_unlock_list_forced_entry[i].bit_or_list & 0x1F)));
            break;
        case 1:
            mylon_unlock_list_forced_entry[i].flag = 1;
            for (j = 0; ((unsigned *)mylon_unlock_list_forced_entry[i].bit_or_list)[j]; j++) {
                mylon_unlock_list_forced_entry[i].flag = challenge_mode_active() ||
                    (mylon_unlock_list_forced_entry[i].flag &&
                     (popup_seen_bits[((unsigned *)mylon_unlock_list_forced_entry[i].bit_or_list)[j] >> 2] & (1 << (((unsigned *)mylon_unlock_list_forced_entry[i].bit_or_list)[j] & 0x1F))));
            }
            break;
        case 2:
            mylon_unlock_list_forced_entry[i].flag = (popup_seen_bits[mylon_unlock_list_forced_entry[i].bit_or_list >> 2] & (1 << (mylon_unlock_list_forced_entry[i].bit_or_list & 0x1F))) != 0;
            break;
        case 3:
            /* BUG: the next line writes over this, so the byte has no effect, here and below. */
            mylon_unlock_list_forced_entry[i].flag = D_00142693[0] != 0;
            mylon_unlock_list_forced_entry[i].flag = challenge_mode_active();
            break;
        case 4:
        default:
            if (mylon_unlock_list_forced_entry[i].id == 0x1C3) mylon_unlock_list_forced_entry[i].flag = 1;
            else {
                mylon_unlock_list_forced_entry[i].flag = D_00142693[0] != 0;
                mylon_unlock_list_forced_entry[i].flag = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L22_004A21A0 */
