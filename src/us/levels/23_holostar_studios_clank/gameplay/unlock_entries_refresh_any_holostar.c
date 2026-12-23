#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L23_0047E620 (src/levels/23_holostar_studios_clank/L23_0047E620.c) */
typedef struct UnlockEntryAny {
    s32 a0;
    s32 a4;
    s32 a8;
    u32 c;
    s32 kind;
    u8 flag;
} UnlockEntryAny;

/* localdecomp:start func_L23_0047ADF0 */
extern UnlockEntryAny unlock_entries_any_holostar_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
s32 challenge_mode_active(void);

/* same source as func_L08_0047F170 */
void unlock_entries_refresh_any_holostar_us(void) {
    s32 i;
    s32 j;
    for (i = 0; unlock_entries_any_holostar_us[i].a0 != 0; i++) {
        switch (unlock_entries_any_holostar_us[i].kind) {
        case 0:
            unlock_entries_any_holostar_us[i].flag = (popup_seen_bits_us[unlock_entries_any_holostar_us[i].c >> 2] & (1 << (unlock_entries_any_holostar_us[i].c & 0x1F))) || challenge_mode_active();
            break;
        case 1:
            unlock_entries_any_holostar_us[i].flag = 0;
            for (j = 0; ((u32 *)unlock_entries_any_holostar_us[i].c)[j] != 0; j++) {
                unlock_entries_any_holostar_us[i].flag = unlock_entries_any_holostar_us[i].flag ||
                    (popup_seen_bits_us[((u32 *)unlock_entries_any_holostar_us[i].c)[j] >> 2] & (1 << (((u32 *)unlock_entries_any_holostar_us[i].c)[j] & 0x1F))) ||
                    challenge_mode_active();
            }
            break;
        case 2:
            unlock_entries_any_holostar_us[i].flag = (popup_seen_bits_us[unlock_entries_any_holostar_us[i].c >> 2] & (1 << (unlock_entries_any_holostar_us[i].c & 0x1F))) || challenge_mode_active();
            break;
        case 3:
            unlock_entries_any_holostar_us[i].flag = D_00142693[0] || challenge_mode_active();
            break;
        case 4:
        default:
            unlock_entries_any_holostar_us[i].flag = D_00142693[0] || challenge_mode_active();
            break;
        }
    }
}
/* localdecomp:end func_L23_0047ADF0 */
