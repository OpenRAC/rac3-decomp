#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/level_20.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_003FB1F0 */
__asm__(".extern D_L20_001E029C, 16");
extern u8 *moby_array;
__asm__(".extern D_L20_001E02D8, 4");
extern s32 moby_group_total;
extern u16 *moby_groups[];

typedef struct {
    /* 0x000 */ u8 pad_00[0x2E8];
    /* 0x2E8 */ s32 unk_2E8;
} GroupAlertSameClassVars;


/* Alerts the moby's group: sets the flag at pvar 0x2E8 on every group member of the same class.
   Does nothing when the moby has no group. */
void group_alert_same_class(struct Moby *moby) {
    u16 *member;
    struct Moby *other;

    if (moby->group == 0xFF) {
        return;
    }
    member = moby_groups[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_total && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups[moby->group])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0) {
            break;
        }
        if (other->oclass == moby->oclass) {
            ((GroupAlertSameClassVars *)other->pvar)->unk_2E8 = 1;
        }
        member++;
    }
}
/* localdecomp:end func_L20_003FB1F0 */
