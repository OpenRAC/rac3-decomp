#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/level_20.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"


/* declared by functions of L20_003FB630.c, which this file was cut from */
extern void soldier_bot_l20_alert_group(struct Moby *m);

/* declarations `soldier_bot_l20_alert_group`'s C had before it in L20_003FB630.c */
extern struct Moby *moby_array;
extern s32 moby_group_total;
extern s16 *moby_groups[];
/* localdecomp:start func_L20_003FEDF0 */
/* Sets the flag at pvars +0x3D8 on every member of the moby's group that has the same class as
   the moby. */
void soldier_bot_l20_alert_group(struct Moby *moby) {
    u16 *member;

    if (moby->group == 0xFF) {
        return;
    }
    member = (u16 *)moby_groups[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_total && member != 0 &&
           ((s16)member[-1] >= 0 || member == (u16 *)moby_groups[moby->group])) {
        struct Moby *other = &moby_array[*member & 0x7FFF];
        if (other == 0) {
            break;
        }
        member++;
        if (other->oclass == moby->oclass) {
            ((struct SoldierBotL20AlertGroupView **)other)[0x1A]->uh[0x3D8 / 2] = 1;
        }
    }
}
/* localdecomp:end func_L20_003FEDF0 */
