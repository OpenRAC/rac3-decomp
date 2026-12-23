#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_00473410 */
typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } bits; s32 mode; u8 unlocked; u8 pad[3]; } E_00473410;
extern E_00473410 unlock_list_entries_any[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
int challenge_mode_active(void);

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By mode: one
   progress bit, any bit of a list, or the byte D_00142693; challenge mode always sets it. */
void florana_unlock_list_refresh_any(void) {
    s32 i;

    i = 0;
    while (unlock_list_entries_any[i].key != 0) {
        switch (unlock_list_entries_any[i].mode) {
        case 0:
            unlock_list_entries_any[i].unlocked = (popup_seen_bits[unlock_list_entries_any[i].bits.bit >> 2] & (1 << (unlock_list_entries_any[i].bits.bit & 31))) || challenge_mode_active();
            break;
        case 1: {
            s32 j;
            unlock_list_entries_any[i].unlocked = 0;
            for (j = 0; unlock_list_entries_any[i].bits.list[j] != 0; j++)
                unlock_list_entries_any[i].unlocked = unlock_list_entries_any[i].unlocked || (popup_seen_bits[unlock_list_entries_any[i].bits.list[j] >> 2] & (1 << (unlock_list_entries_any[i].bits.list[j] & 31))) || challenge_mode_active();
            break;
        }
        case 2:
            unlock_list_entries_any[i].unlocked = (popup_seen_bits[unlock_list_entries_any[i].bits.bit >> 2] & (1 << (unlock_list_entries_any[i].bits.bit & 31))) || challenge_mode_active();
            break;
        case 3:
            /* Written out apart from the default (cross-jumping merges the two bodies): one more path
               into the shared `i++`, which gives gcse's `i + 1` temporary the weight that keeps it
               in i's register, as in retail. */
            unlock_list_entries_any[i].unlocked = D_00142693[0] || challenge_mode_active();
            break;
        case 4:
        default:
            unlock_list_entries_any[i].unlocked = D_00142693[0] || challenge_mode_active();
            break;
        }
        i++;
    }
}
/* localdecomp:end func_L02_00473410 */
