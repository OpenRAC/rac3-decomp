#include "common.h"
#include "names/levels/data_05.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L05_003C6920 */
extern u16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L05_001DFB9C, 16");
extern s32 moby_group_total;

typedef struct {
    /* 0x000 */ u8 pad_00[0x2F8];
    /* 0x2F8 */ s32 unk_2F8;
} MachineGunEnemyAlertGroupVars;


/* Alerts every moby of the same class in this moby's group by setting the word at pvars +0x2F8. */
void machine_gun_enemy_alert_group(struct Moby *moby) {
    u16 *member;
    struct Moby *other;
    if (moby->group == 0xFF) return;
    member = moby_groups[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_total && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups[moby->group])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        member++;
        if (other->oclass == moby->oclass) {
            ((MachineGunEnemyAlertGroupVars *)other->pvar)->unk_2F8 = 1;
        }
    }
}
/* localdecomp:end func_L05_003C6920 */
