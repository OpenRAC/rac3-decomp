#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/enemies/two_post_enemy_common_update.h"
#include "structs/enemy.h"
#include "vu0.h"
#include "structs/moby.h"

typedef struct {
    /* 0x000 */ u8  unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0xF0];
    /* 0x160 */ u8  unk_160[0x304 - 0x160];
    /* 0x304 */ s32  zone;
    /* 0x308 */ f32  scale;
} S_Vars3A1638;

/* localdecomp:start func_L08_003A3380 */


extern s32 two_post_enemy_init(struct Moby *);
extern s32 enemy_take_hit(struct Moby *, void *, s32, s32, s32);
extern void moby_group_flag_same_class(struct Moby *);
extern s32 enemy_infection_update(struct Moby *, void *, s32);
extern void enemy_death_8c4(struct Moby *);
extern void enemy_roster_add(struct Moby *, s32);
extern void enemy_find_target(struct Moby *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame update of an enemy moby: sets it up in state 0, handles hits and infection, runs the
   death routine when its damage record says so, and picks its team and target. Returns 1 when
   the moby was killed or is not wanted, else 0. */
s32 two_post_enemy_common_update(struct Moby *moby) {
    S_Vars3A1638 *pvars = moby->pvar;

    if (moby->state == 0) {
        if (two_post_enemy_init(moby) != 0) {
            return 1;
        }
    }
    if (pvars->damage.life_state == 2) goto special;
    if (enemy_take_hit(moby, pvars->unk_160, 0, 0, 0) != 0) {
        moby_group_flag_same_class(moby);
    }
    enemy_infection_update(moby, &pvars->damage.health, 0);
    if (pvars->damage.swallowed != 0) {
special:
        enemy_death_8c4(moby);
        return 1;
    }
    /* The byte at +0x5F is probably the infected flag: it moves the enemy to another team and
       changes which teams it targets. */
    if (pvars->damage.infected != 0) {
        enemy_roster_add(moby, 5);
        enemy_find_target(moby, pvars->zone, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale, 10.0f, 1.0f);
    } else {
        enemy_roster_add(moby, 3);
        enemy_find_target(moby, pvars->zone, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale, 10.0f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L08_003A3380 */
