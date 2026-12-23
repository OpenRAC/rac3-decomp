#include "common.h"
#include "names/levels/level_02.h"
#include "names/levels/level_04.h"
#include "names/levels/qualified.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l02_001de9d8.h"
#include "names/levels/single/d_l02_0021b460.h"
#include "names/levels/single/d_l04_001dfdd8.h"
#include "names/levels/single/d_l04_0021c9a0.h"

/* localdecomp:start func_L02_0034FD58 */
extern u16 *moby_groups[];
extern u8 *moby_array_florana;
__asm__(".extern D_L02_001DE99C, 16");
extern s32 moby_group_total;

/* Walks the moby's group list and sets the word at pvars +0x2D8 to 1 on every member of the same
   class as the moby. */
void enemy_group_alert_same_class(u8 *moby) {
    u16 *entry;
    u8 *member;
    if (moby[0x21] == 0xFF)
        return;
    entry = moby_groups[moby[0x21]];
    /* An entry with the top bit set is the last one of the list. */
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_total && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == moby_groups[moby[0x21]])) {
        member = moby_array_florana + ((*entry & 0x7FFF) << 8);
        if (member == 0)
            break;
        if (*(s16 *)(member + 0xAA) == *(s16 *)(moby + 0xAA))
            *(s32 *)(*(u8 **)(member + 0x68) + 0x2D8) = 1;
        entry++;
    }
}
/* localdecomp:end func_L02_0034FD58 */

/* localdecomp:start func_L04_003CE6A8 */
extern s16 *moby_group_table[];
extern u8 *moby_array_marcadia;
__asm__(".extern D_L04_001DFD9C, 16");
extern s32 moby_group_last_index;

/* Walks the moby's group list and sets the word at pvars +0x2F8 to 1 on every member of the same
   class as the moby. */
void func_L04_003CE6A8(u8 *moby) {
    s16 *entry;
    u8 *member;

    if (moby[0x21] == 0xFF) {
        return;
    }
    entry = moby_group_table[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_last_index && entry != 0 && (entry[-1] >= 0 || entry == moby_group_table[moby[0x21]])) {
        member = moby_array_marcadia + ((*(u16 *)entry & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        entry++;
        if (*(s16 *)(member + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(s32 *)(*(u8 **)(member + 0x68) + 0x2F8) = 1;
        }
    }
}
/* localdecomp:end func_L04_003CE6A8 */
