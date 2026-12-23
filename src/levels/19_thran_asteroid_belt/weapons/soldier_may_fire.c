#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_003AFA68 */
/* Returns 1 when the moby holds its group's firing turn (byte +0xBC is 0) and its shot cooldown
   (pvar +0x38C) has run out. */
s32 soldier_may_fire(void *moby, void *pvars) {
    s32 ready;

    ready = 0;
    if ((*(u8 *)((u8 *)moby + 0xBC)) == 0) {
        ready = (*(s32 *)((u8 *)pvars + 0x38C)) == 0;
    }
    return ready;
}
/* localdecomp:end func_L19_003AFA68 */

/* localdecomp:start func_L19_003AFA88 */
extern s32 moby_group_total;
extern void *moby_groups[];
extern void alert_group_e81e0(s32, s32);

/* Takes the firing turn for the moby's group: flags every member through `alert_group_e81e0`, then
   clears the moby's own byte +0xBC. */
void soldier_take_fire_turn(u8 *obj) {
    s32 group = obj[0x21];

    if (group < moby_group_total && moby_groups[group] != 0) {
        alert_group_e81e0(group, 1);
        obj[0xBC] = 0;
    }
}
/* localdecomp:end func_L19_003AFA88 */
