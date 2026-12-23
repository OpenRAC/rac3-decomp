#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"
#include "names/variants/levels/22_mylon/weapons/mylon_unlock_list_refresh_override.h"

/* localdecomp:start func_L22_004A43D8 */
typedef struct { s32 id; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_4A43D8;
extern E_4A43D8 mylon_unlock_list_override[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 unlock_override_mylon;
__asm__(".extern D_001D9398_sda, 4");

/* Recomputes the flag byte of every entry in the table at `mylon_unlock_list_override` (probably whether each
   menu entry is unlocked). It tests one bit of `popup_seen_bits` (kinds 0 and 2), all bits of a
   zero-terminated list (kind 1) or the byte D_00142693 (kind 3); `unlock_override_mylon` forces a pass, and
   other kinds are always set. */
void mylon_unlock_list_refresh_override(void) {
    s32 i = 0;
    s32 next_index;
    while (mylon_unlock_list_override[i].id != 0) {
        switch (mylon_unlock_list_override[i].mode) {
        case 1: {
            s32 j;
            mylon_unlock_list_override[i].flag = 1;
            next_index = i + 1;
            for (j = 0; mylon_unlock_list_override[i].c.list[j] != 0; j++) {
                u8 unlocked = 0;
                if ((mylon_unlock_list_override[i].flag && (popup_seen_bits[mylon_unlock_list_override[i].c.list[j] >> 2] & (1 << (mylon_unlock_list_override[i].c.list[j] & 31)))) || unlock_override_mylon) unlocked = 1;
                mylon_unlock_list_override[i].flag = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_4A43D8 *entry = &mylon_unlock_list_override[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[mylon_unlock_list_override[i].c.bit >> 2] & (1 << (mylon_unlock_list_override[i].c.bit & 31))) || unlock_override_mylon) unlocked = 1;
            entry->flag = unlocked;
            next_index = i + 1;
            break;
        }
        case 3: {
            E_4A43D8 *entry = &mylon_unlock_list_override[i];
            u8 unlocked = 0;
            if (D_00142693[0] || unlock_override_mylon) unlocked = 1;
            entry->flag = unlocked;
            next_index = i + 1;
            break;
        }
        case 4:
        default:
            mylon_unlock_list_override[i].flag = 1;
            next_index = i + 1;
            break;
        }
        i = next_index;
    }
}
/* localdecomp:end func_L22_004A43D8 */
