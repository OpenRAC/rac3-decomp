#include "common.h"
#include "names/levels/data_28.h"
#include "names/levels/level_28.h"

/* localdecomp:start func_L28_00391E48 */
__asm__(".extern D_L28_001DEC9C, 16");
extern u8 *moby_table_base_aquatos_sewers;
__asm__(".extern D_L28_001DECD8, 4");
extern s32 moby_group_count_aquatos_sewers;
extern u16 *moby_group_table[];

/* Walks the moby's group (index at +0x21) and sets the word at pvars +0x314 to 1 in every member
   of the same class; probably an alert passed round the group. */
void moby_group_alert_same_class(u8 *moby) {
    u16 *entry;
    u8 *member;

    if (moby[0x21] == 0xFF) {
        return;
    }
    entry = moby_group_table[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_count_aquatos_sewers && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == moby_group_table[moby[0x21]])) {
        member = moby_table_base_aquatos_sewers + ((*entry & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        if (*(s16 *)(member + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(s32 *)(*(u8 **)(member + 0x68) + 0x314) = 1;
        }
        entry++;
    }
}
/* localdecomp:end func_L28_00391E48 */
