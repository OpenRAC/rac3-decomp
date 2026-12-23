#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_0049AA38 */
typedef struct {
    s32 id, word4, word8;
    u32 value;
    s32 type;
    u8 enabled, pad[3];
} UnlockEntryAll;
extern UnlockEntryAll unlock_entries_all_annihilation[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
__asm__(".extern D_00142693, 16");
/* Recomputes the enabled byte of every entry in a level table from the saved flag bits: by one
   bit, by all bits of a list, or by challenge mode, according to the entry type. */
void unlock_entries_refresh_all_annihilation(void) {
    extern s32 challenge_mode_active(void);
    s32 i=0, j;
    u32 bit;
    while (unlock_entries_all_annihilation[i].id) {
        switch (unlock_entries_all_annihilation[i].type) {
        case 0: {
            UnlockEntryAll *entry=&unlock_entries_all_annihilation[i];
            s32 result=0;
            if (challenge_mode_active() || (popup_seen_bits[unlock_entries_all_annihilation[i].value>>2] & (1 << (unlock_entries_all_annihilation[i].value & 31)))) result=1;
            entry->enabled=result;
            break;
        }
        case 1: {
            unlock_entries_all_annihilation[i].enabled=1;
            for (j=0; ((u32 *)unlock_entries_all_annihilation[i].value)[j];j++) {
                UnlockEntryAll *entry=&unlock_entries_all_annihilation[i];
                u32 **list=(u32 **)&unlock_entries_all_annihilation[i].value;
                s32 result=0;
                if (challenge_mode_active() || (entry->enabled && (popup_seen_bits[(*list)[j]>>2] & (1 << ((*list)[j] & 31))))) result=1;
                entry->enabled=result;
            }
            break;
        }
        case 2:
            bit=unlock_entries_all_annihilation[i].value;
            unlock_entries_all_annihilation[i].enabled=(popup_seen_bits[bit>>2] & (1 << (bit & 31)))!=0;
            break;
        case 3:
            unlock_entries_all_annihilation[i].enabled=D_00142693[0]!=0;
            /* This overwrites the line above, so only challenge mode counts here. */
            unlock_entries_all_annihilation[i].enabled=challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_entries_all_annihilation[i].id==0x1c3) unlock_entries_all_annihilation[i].enabled=1;
            else {
                unlock_entries_all_annihilation[i].enabled=D_00142693[0]!=0;
                unlock_entries_all_annihilation[i].enabled=challenge_mode_active();
            }
            break;
        }
        i++;
    }
}
/* localdecomp:end func_L07_0049AA38 */
