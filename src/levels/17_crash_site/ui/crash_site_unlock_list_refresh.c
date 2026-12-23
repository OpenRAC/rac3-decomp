#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_17.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L17_00474F70 */
typedef struct UnlockListEntry {
    int id;
    int a4;
    int a8;
    unsigned bits;
    int kind;
    unsigned char available;
} UnlockListEntry;
extern UnlockListEntry unlock_list_entries[];
__asm__(".extern D_L17_002F3858, 16");
extern unsigned popup_seen_bits[];
__asm__(".extern D_00142BA0, 16");
extern unsigned char D_00142693[];
__asm__(".extern D_00142693, 16");
int challenge_mode_active(void);

/* Refreshes the available flag of each row of a table that ends at a zero id (probably the rows
   of a menu). By mode: 0 is set by its progress bit or challenge mode; 1 needs every bit of its
   zero-ended list, or challenge mode; 2 is its progress bit alone; 3 and any other mode follow
   challenge mode, except that id 0x1C3 is always available. */
void crash_site_unlock_list_refresh(void) {
    int index;
    int j;
    for (index = 0; unlock_list_entries[index].id; index++) {
        switch (unlock_list_entries[index].kind) {
        case 0:
            unlock_list_entries[index].available = challenge_mode_active() ||
                (popup_seen_bits[unlock_list_entries[index].bits >> 2] & (1 << (unlock_list_entries[index].bits & 0x1F)));
            break;
        case 1:
            unlock_list_entries[index].available = 1;
            for (j = 0; ((unsigned *)unlock_list_entries[index].bits)[j]; j++) {
                unlock_list_entries[index].available = challenge_mode_active() ||
                    (unlock_list_entries[index].available &&
                     (popup_seen_bits[((unsigned *)unlock_list_entries[index].bits)[j] >> 2] & (1 << (((unsigned *)unlock_list_entries[index].bits)[j] & 0x1F))));
            }
            break;
        case 2:
            unlock_list_entries[index].available = (popup_seen_bits[unlock_list_entries[index].bits >> 2] & (1 << (unlock_list_entries[index].bits & 0x1F))) != 0;
            break;
        case 3:
            /* Overwritten by the next line, so this byte has no effect here. */
            unlock_list_entries[index].available = D_00142693[0] != 0;
            unlock_list_entries[index].available = challenge_mode_active();
            break;
        case 4:
        default:
            if (unlock_list_entries[index].id == 0x1C3) unlock_list_entries[index].available = 1;
            else {
                unlock_list_entries[index].available = D_00142693[0] != 0;
                unlock_list_entries[index].available = challenge_mode_active();
            }
            break;
        }
    }
}
/* localdecomp:end func_L17_00474F70 */
