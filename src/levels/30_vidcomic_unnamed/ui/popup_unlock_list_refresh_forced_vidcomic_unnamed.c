#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/level_02.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_0046BCB8 */
/* same code as func_L31 (level 31) / `florana_unlock_list_refresh_override` */
typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } bits; s32 mode; u8 unlocked; u8 pad[3]; } E_46BCB8;
extern E_46BCB8 popup_unlock_list_forced[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 D_001D9358_sda;
__asm__(".extern D_001D9358_sda, 4");

/* Refreshes the unlocked flag of each entry of a table ended by a zero first word. By mode: one
   progress bit (0 and 2), every bit of a list (1), the byte D_00142693 (3), or always set;
   D_001D9358 nonzero sets it regardless. */
void popup_unlock_list_refresh_forced_vidcomic_unnamed(void) {
    s32 i = 0;
    s32 next;
    while (popup_unlock_list_forced[i].key != 0) {
        switch (popup_unlock_list_forced[i].mode) {
        case 1: {
            s32 j;
            popup_unlock_list_forced[i].unlocked = 1;
            next = i + 1;
            for (j = 0; popup_unlock_list_forced[i].bits.list[j] != 0; j++) {
                u8 unlocked = 0;
                if ((popup_unlock_list_forced[i].unlocked && (popup_seen_bits[popup_unlock_list_forced[i].bits.list[j] >> 2] & (1 << (popup_unlock_list_forced[i].bits.list[j] & 31)))) || D_001D9358_sda) unlocked = 1;
                popup_unlock_list_forced[i].unlocked = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_46BCB8 *entry = &popup_unlock_list_forced[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[popup_unlock_list_forced[i].bits.bit >> 2] & (1 << (popup_unlock_list_forced[i].bits.bit & 31))) || D_001D9358_sda) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            E_46BCB8 *entry = &popup_unlock_list_forced[i];
            u8 unlocked = 0;
            if (D_00142693[0] || D_001D9358_sda) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            popup_unlock_list_forced[i].unlocked = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L30_0046BCB8 */
