#include "common.h"
#include "names/levels/data_13.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_moby_records.h"

/* localdecomp:start func_L13_003AF9E0 */
/* Clears the word at pvars +0x3D8. */
void func_L13_003AF9E0(struct Moby *moby) {
    ((struct MobyL13GroupAlertVars *)moby->pvar)->unk_3D8 = 0;
}
/* localdecomp:end func_L13_003AF9E0 */

/* localdecomp:start func_L13_003AF9F0 */
extern u16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L13_001DF59C, 16");
extern s32 moby_group_last_index;
extern void alert_group_e81e0(s32 a, s32 b);

/* Alerts the moby's group: sets the alert word in the pvars of every member of its own class, of
   class 0x16BD and of class 0x1B39. */
void moby_l13_group_alert(struct Moby *moby) {
    u16 *member;
    struct Moby *other;
    if (moby->group == 0xFF) {
        return;
    }
    alert_group_e81e0(moby->group, 0);
    member = moby_groups[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_last_index && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups[moby->group])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0) {
            break;
        }
        if (other->oclass == moby->oclass) {
            ((struct MobyL13GroupAlertVars *)other->pvar)->unk_2F8 = 1;
        } else if (other->oclass == 0x16BD) {
            ((struct MobyL13GroupAlertVars *)other->pvar)->unk_2E8 = 1;
        } else if (other->oclass == 0x1B39) {
            ((struct MobyL13GroupAlertVars *)other->pvar)->unk_3E4 = 1;
        }
        member++;
    }
}
/* localdecomp:end func_L13_003AF9F0 */
