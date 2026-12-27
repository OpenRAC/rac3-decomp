#include "common.h"
#include "names/levels/data_28.h"
#include "names/levels/level_28.h"
#include "structs/moby.h"

/* localdecomp:start func_L28_00391E48 */
__asm__(".extern D_L28_001DEC9C, 16");
extern u8 *moby_table_base_aquatos_sewers;
__asm__(".extern D_L28_001DECD8, 4");
extern s32 moby_group_count_aquatos_sewers;
extern u16 *moby_group_table[];

typedef struct {
    /* 0x000 */ u8 pad_00[0x314];
    /* 0x314 */ s32 unk_314;
} MobyGroupAlertSameClassVars;


/*
 * Walks the moby's group (index) and sets the word at pvars +0x314 to 1 in every member of the
 * same class; probably an alert passed round the group.
 */
void moby_group_alert_same_class(struct Moby *moby) {
    u16 *entry;
    struct Moby *member;

    if (moby->group == 0xFF) {
        return;
    }
    entry = moby_group_table[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_count_aquatos_sewers && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == moby_group_table[moby->group])) {
        member = moby_table_base_aquatos_sewers + ((*entry & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        if (member->oclass == moby->oclass) {
            ((MobyGroupAlertSameClassVars *)member->pvar)->unk_314 = 1;
        }
        entry++;
    }
}
/* localdecomp:end func_L28_00391E48 */
