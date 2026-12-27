#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_08.h"
#include "names/levels/level_24.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_00481EE0 */
typedef struct MuseumUnlockAnyEntry {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    u32 c;
    s32 kind;
    u8 flag;
} MuseumUnlockAnyEntry;
extern MuseumUnlockAnyEntry museum_unlock_any_entries[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
s32 challenge_mode_active(void);

/* same shape as `menu_rows_refresh_unlocked_aquatos` and `menu_rows_refresh_unlocked_vidcomic4` */
void museum_unlock_any_entries_refresh(void) {
    s32 i;
    s32 j;
    for (i = 0; museum_unlock_any_entries[i].unk_00 != 0; i++) {
        switch (museum_unlock_any_entries[i].kind) {
        case 0:
            museum_unlock_any_entries[i].flag = (popup_seen_bits[museum_unlock_any_entries[i].c >> 2] & (1 << (museum_unlock_any_entries[i].c & 0x1F))) || challenge_mode_active();
            break;
        case 1:
            museum_unlock_any_entries[i].flag = 0;
            for (j = 0; ((u32 *)museum_unlock_any_entries[i].c)[j] != 0; j++) {
                museum_unlock_any_entries[i].flag = museum_unlock_any_entries[i].flag ||
                    (popup_seen_bits[((u32 *)museum_unlock_any_entries[i].c)[j] >> 2] & (1 << (((u32 *)museum_unlock_any_entries[i].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            break;
        case 2:
            museum_unlock_any_entries[i].flag = (popup_seen_bits[museum_unlock_any_entries[i].c >> 2] & (1 << (museum_unlock_any_entries[i].c & 0x1F))) || challenge_mode_active();
            break;
        case 3:
            museum_unlock_any_entries[i].flag = D_00142693[0] || challenge_mode_active();
            break;
        case 4:
        default:
            museum_unlock_any_entries[i].flag = D_00142693[0] || challenge_mode_active();
            break;
        }
    }
}
/* localdecomp:end func_L24_00481EE0 */
