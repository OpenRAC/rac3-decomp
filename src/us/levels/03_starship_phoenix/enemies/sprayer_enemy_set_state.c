#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"
#include "structs/starship_phoenix_records.h"

void sprayer_enemy_set_state_us(void *, s32);
void sprayer_enemy_set_state_us(void *, s32);

/* localdecomp:start func_L03_0039D4C8 */
void moby_anim_blend_us(void *, s32, s32, s32);
void enemy_group_spread_angle(void *);
void moby_set_state(void *, s32, s32);

/* Handles a state change for a moby: per new state it switches the animation with moby_anim_blend
 * or adjusts the moby's speed parameters, then calls moby_set_state. */
void sprayer_enemy_set_state_us(void *moby, s32 state) {
    struct Moby *p = moby;
    struct SprayerEnemySlowValues *r;
    struct SprayerEnemySlowValues *r2;
    struct SprayerEnemyL03Vars *q = p->pvar;
    switch (state) {
    case 1:
    case 2:
        if (p->cur_seq != 4) {
            moby_anim_blend_us(moby, 4, 0, 0);
            break;
        }
        break;
    case 3:
        p->mode_flags |= 0x5000;
        break;
    case 4:
        break;
    case 5:
        if (p->cur_seq != 0) {
            moby_anim_blend_us(moby, 0, 0, 3);
            break;
        }
        break;
    case 6:
        r = (struct SprayerEnemySlowValues *)&q->unk_00[336];
        r->unk_20 = 0.00083333335f;
        r->unk_28 = 0.050000004f;
        r->unk_24 = 0.00083333335f;
        q->unk_310 = 0;
        q->unk_309 = 0;
        enemy_group_spread_angle(moby);
        if (p->cur_seq != 1) {
            moby_anim_blend_us(moby, 1, 0, 3);
            break;
        }
        break;
    case 7:
        if (p->cur_seq != 2) {
            moby_anim_blend_us(moby, 2, 0, 3);
            break;
        }
        break;
    case 8:
        r2 = (struct SprayerEnemySlowValues *)&q->unk_00[336];
        r2->unk_20 = 0.00055555557f;
        r2->unk_28 = 0.033333335f;
        r2->unk_24 = 0.00055555557f;
        if (p->cur_seq != 0) {
            moby_anim_blend_us(moby, 0, 0, 4);
        }
        break;
    }
    moby_set_state(moby, state, -1);
}
/* localdecomp:end func_L03_0039D4C8 */
