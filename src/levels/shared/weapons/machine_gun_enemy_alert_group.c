#include "common.h"
#include "names/levels/qualified.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l02_001de9d8.h"
#include "names/levels/single/d_l02_0021b460.h"
#include "names/levels/single/d_l04_001dfdd8.h"
#include "names/levels/single/d_l04_0021c9a0.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"

/* localdecomp:start func_L02_0034FD58 */
extern u16 *moby_groups[];
extern u8 *moby_array_florana;
__asm__(".extern D_L02_001DE99C, 16");
extern s32 moby_group_total;

/* Walks the moby's group list and sets the word at pvars +0x2D8 to 1 on every member of the same
   class as the moby. */
void enemy_group_alert_same_class(struct Moby *moby) {
    u16 *entry;
    struct Moby *member;
    if (moby->group == 0xFF)
        return;
    entry = moby_groups[moby->group];
    /* An entry with the top bit set is the last one of the list. */
    while (moby->group != 0xFF && moby->group <= moby_group_total && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == moby_groups[moby->group])) {
        member = moby_array_florana + ((*entry & 0x7FFF) << 8);
        if (member == 0)
            break;
        if (member->oclass == moby->oclass)
            ((struct EnemyGroupAlertSameClassVars *)member->pvar)->unk_2D8 = 1;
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
void machine_gun_enemy_alert_group_l04(struct Moby *moby) {
    s16 *entry;
    struct Moby *member;

    if (moby->group == 0xFF) {
        return;
    }
    entry = moby_group_table[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_last_index && entry != 0 && (entry[-1] >= 0 || entry == moby_group_table[moby->group])) {
        member = moby_array_marcadia + ((*(u16 *)entry & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        entry++;
        if (member->oclass == moby->oclass) {
            ((struct EnemyGroupAlertSameClassVars *)member->pvar)->unk_2F8 = 1;
        }
    }
}
/* localdecomp:end func_L04_003CE6A8 */
