#include "common.h"
#include "names/levels/data_28.h"
#include "names/levels/level_28.h"

/* localdecomp:start func_L28_0039F110 */
extern s16 *moby_group_table[];
extern u8 *moby_table_base_aquatos_sewers;
__asm__(".extern D_L28_001DEC9C, 16");
extern s32 moby_group_count_aquatos_sewers;

/* Walks the moby's group list (group number at +0x21) and sets the word at pvars +0x1D0 to 1 on
   every listed moby with the same value at +0xAA (probably the same class), which sends an idle
   medium amoeboid to state 5 (probably alerting the group). */
void amoeboid_medium_alert_group(u8 *moby) {
    s16 *entry;
    u8 *member;

    if (moby[0x21] == 0xFF) {
        return;
    }
    entry = moby_group_table[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_count_aquatos_sewers && entry != 0 && (entry[-1] >= 0 || entry == moby_group_table[moby[0x21]])) {
        member = moby_table_base_aquatos_sewers + ((*(u16 *)entry & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        entry++;
        if (*(s16 *)(member + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(s32 *)(*(u8 **)(member + 0x68) + 0x1D0) = 1;
        }
    }
}
/* localdecomp:end func_L28_0039F110 */
