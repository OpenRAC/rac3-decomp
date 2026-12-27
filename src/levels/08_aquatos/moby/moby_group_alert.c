#include "common.h"
#include "names/levels/data_08.h"
#include "names/levels/level_08.h"
#include "structs/moby.h"

/* localdecomp:start func_L08_0039ECB8 */
extern u16 *moby_group_member_lists[];
extern u8 *moby_array;
__asm__(".extern D_L08_001DF21C, 16");
extern s32 moby_group_last_index;

typedef struct {
    /* 0x000 */ u8 pad_00[0x198];
    /* 0x198 */ s32 unk_198;
} MobyGroupAlertVars;


/* Alerts the moby's group: sets the flag at pvars +0x198 on every member of the same class. */
void moby_group_alert(struct Moby *moby) {
    u16 *member;
    struct Moby *other;
    if (moby->group == 0xFF) return;
    member = moby_group_member_lists[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_last_index && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_group_member_lists[moby->group])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        member++;
        if (other->oclass == moby->oclass) {
            ((MobyGroupAlertVars *)other->pvar)->unk_198 = 1;
        }
    }
}
/* localdecomp:end func_L08_0039ECB8 */
