#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_0049CC70 */
typedef struct { s32 exists; s32 f4,f8; u32 *data; u32 kind; u8 active; u8 pad[3]; } UnlockEntryForced;
extern UnlockEntryForced unlock_entries_forced_annihilation[];
extern u32 popup_seen_bits[];
extern s32 unlock_override_annihilation;
extern u8 D_00142693[];
/* Recomputes the active byte of every row in a level table from saved flag bits (all bits of a
   list for type 1), a global override or a single byte, depending on the row kind. */
void unlock_entries_refresh_forced_annihilation(void) {
    s32 i=0;
    while(unlock_entries_forced_annihilation[i].exists) {
        switch(unlock_entries_forced_annihilation[i].kind) {
        case 1: {
            s32 list_index=0;
            UnlockEntryForced *row=&unlock_entries_forced_annihilation[i];
            row->active=1;
            while(unlock_entries_forced_annihilation[i].data[list_index]) {
                s32 active=0;
                if ((row->active && (popup_seen_bits[unlock_entries_forced_annihilation[i].data[list_index]>>2] & (1 << (unlock_entries_forced_annihilation[i].data[list_index]&31)))) || unlock_override_annihilation) active=1;
                row->active=active;
                list_index++;
            }
            break;
        }
        case 0:
        case 2: {
            u32 bit=(u32)unlock_entries_forced_annihilation[i].data;
            UnlockEntryForced *row=&unlock_entries_forced_annihilation[i];
            s32 active=0;
            if((popup_seen_bits[bit>>2] & (1 << (bit&31))) || unlock_override_annihilation) active=1;
            row->active=active;
            break;
        }
        case 3: {
            UnlockEntryForced *row=&unlock_entries_forced_annihilation[i];
            s32 active=0;
            if(D_00142693[0] || unlock_override_annihilation) active=1;
            row->active=active;
            break;
        }
        case 4:
        default: unlock_entries_forced_annihilation[i].active=1; break;
        }
        i++;
    }
}
/* localdecomp:end func_L07_0049CC70 */
