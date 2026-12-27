#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_24.h"
#include "names/levels/level_24.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L24_00482FE8 */
extern struct UnlockStateRows unlock_state_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 D_001D9358_sda;
__asm__(".extern D_001D9358_sda, 4");

/* Recomputes the unlocked flag of every row of a menu table from its mode: a game bit, a list of
   game bits that must all be set, the byte at D_00142693, or always. A non-zero D_001D9358
   passes every test. */
void unlock_state_rows_refresh_museum(void) {
    s32 i = 0;
    s32 next;
    while (unlock_state_rows[i].unk_00 != 0) {
        switch (unlock_state_rows[i].type) {
        case 1: {
            s32 k;
            unlock_state_rows[i].flag = 1;
            next = i + 1;
            for (k = 0; ((u32 *)unlock_state_rows[i].list)[k] != 0; k++) {
                u8 v = 0;
                if ((unlock_state_rows[i].flag && (popup_seen_bits[((u32 *)unlock_state_rows[i].list)[k] >> 2] & (1 << (((u32 *)unlock_state_rows[i].list)[k] & 31)))) || D_001D9358_sda) v = 1;
                unlock_state_rows[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            struct UnlockStateRows *e = &unlock_state_rows[i];
            u8 v = 0;
            if ((popup_seen_bits[(u32)unlock_state_rows[i].list >> 2] & (1 << ((u32)unlock_state_rows[i].list & 31))) || D_001D9358_sda) v = 1;
            e->flag = v;
            next = i + 1;
            break;
        }
        case 3: {
            struct UnlockStateRows *e = &unlock_state_rows[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D9358_sda) v = 1;
            e->flag = v;
            next = i + 1;
            break;
        }
        case 4:
        default:
            unlock_state_rows[i].flag = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L24_00482FE8 */
