#include "common.h"
#include "names/levels/data_28.h"
#include "names/levels/level_28.h"
#include "structs/moby.h"

/* localdecomp:start func_L28_0039F110 */
extern s16 *moby_group_table[];
extern u8 *moby_table_base_aquatos_sewers;
__asm__(".extern D_L28_001DEC9C, 16");
extern s32 moby_group_count_aquatos_sewers;

typedef struct {
    /* 0x000 */ u8 pad_00[0x1D0];
    /* 0x1D0 */ s32 unk_1D0;
} AmoeboidMediumAlertGroupVars;


/*
 * Walks the moby's group list (group number) and sets the word at pvars +0x1D0 to 1 on every
 * listed moby with the same value (probably the same class), which sends an idle medium amoeboid
 * to state 5 (probably alerting the group).
 */
void amoeboid_medium_alert_group(struct Moby *moby) {
    s16 *entry;
    struct Moby *member;

    if (moby->group == 0xFF) {
        return;
    }
    entry = moby_group_table[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_count_aquatos_sewers && entry != 0 && (entry[-1] >= 0 || entry == moby_group_table[moby->group])) {
        member = moby_table_base_aquatos_sewers + ((*(u16 *)entry & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        entry++;
        if (member->oclass == moby->oclass) {
            ((AmoeboidMediumAlertGroupVars *)member->pvar)->unk_1D0 = 1;
        }
    }
}
/* localdecomp:end func_L28_0039F110 */
