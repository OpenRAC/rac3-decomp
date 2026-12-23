#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/level_08.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
typedef struct UnlockEntryAny {
    s32 a0;
    s32 a4;
    s32 a8;
    u32 c;
    s32 kind;
    u8 flag;
} UnlockEntryAny;

/* localdecomp:start func_L23_0047E620 */
extern UnlockEntryAny unlock_entries_any[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
s32 challenge_mode_active(void);

/* same source as `menu_rows_refresh_unlocked_aquatos` */
void unlock_entries_refresh_any_holostar(void) {
    s32 i;
    s32 j;
    for (i = 0; unlock_entries_any[i].a0 != 0; i++) {
        switch (unlock_entries_any[i].kind) {
        case 0:
            unlock_entries_any[i].flag = (popup_seen_bits[unlock_entries_any[i].c >> 2] & (1 << (unlock_entries_any[i].c & 0x1F))) || challenge_mode_active();
            break;
        case 1:
            unlock_entries_any[i].flag = 0;
            for (j = 0; ((u32 *)unlock_entries_any[i].c)[j] != 0; j++) {
                unlock_entries_any[i].flag = unlock_entries_any[i].flag ||
                    (popup_seen_bits[((u32 *)unlock_entries_any[i].c)[j] >> 2] & (1 << (((u32 *)unlock_entries_any[i].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            break;
        case 2:
            unlock_entries_any[i].flag = (popup_seen_bits[unlock_entries_any[i].c >> 2] & (1 << (unlock_entries_any[i].c & 0x1F))) || challenge_mode_active();
            break;
        case 3:
            unlock_entries_any[i].flag = D_00142693[0] || challenge_mode_active();
            break;
        case 4:
        default:
            unlock_entries_any[i].flag = D_00142693[0] || challenge_mode_active();
            break;
        }
    }
}
/* localdecomp:end func_L23_0047E620 */
