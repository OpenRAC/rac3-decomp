#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "structs/starship_phoenix_records.h"
#include "vu0.h"
#include "structs/moby.h"
void lobber_enemy_set_state(void *, s32);


/* localdecomp:start func_L03_003A1158 */
void moby_anim_blend();
void enemy_group_attack_order_release(void *);
void enemy_group_spread_angle(void *);
s32 rand_below();
void moby_set_state();

/* Enters a lobber state: sets its animation and movement speeds (state 10 also starts a random
   50-99 frame timer), then stores the state. */
void lobber_enemy_set_state(void *moby_ptr, s32 state) {
    struct Moby *moby = moby_ptr;
    struct LobberEnemyVars2 *pvars;
    pvars = moby->pvar;
    switch (state) {
    case 1:
    case 2:
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        break;
    case 3:
        moby->mode_flags |= 0x5000;
        break;
    case 4:
        break;
    case 5:
        enemy_group_attack_order_release(moby);
        pvars->walker_flags &= ~0x10;
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 2);
        }
        break;
    case 6:
        { struct LobberEnemyRecord *q = &pvars->unk_00[336];
        q->unk_20 = 0.020000001f;
        q->unk_28 = 0.20000002f;
        q->unk_24 = 0.020000001f;
        }
        if (moby->cur_seq != 2) {
            moby_anim_blend(moby, 2, 0, 2);
        }
        break;
    case 7:
        enemy_group_spread_angle(moby);
        if (moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, 2);
        }
        break;
    case 8:
        if (moby->cur_seq != 4) {
            moby_anim_blend(moby, 4, 0, 2);
        }
        break;
    case 9:
        { struct LobberEnemyRecord *q = &pvars->unk_00[336];
        q->unk_20 = 0.0012000001f;
        q->unk_38 |= 0x10;
        q->unk_28 = 0.060000002f;
        q->unk_24 = 0.0012000001f;
        }
        enemy_group_spread_angle(moby);
        if (moby->cur_seq != 1) {
            moby_anim_blend(moby, 1, 0, 7);
        }
        break;
    case 10:
        moby->class_byte = 0xFF;
        pvars->unk_310 = rand_below(0x32) + 0x32;
        pvars->unk_304 = 0;
        break;
    case 11:
        if (moby->cur_seq != 5) {
            moby_anim_blend(moby, 5, 0, 2);
        }
        break;
    case 12:
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 2);
        }
        break;
    case 13:
        if (moby->cur_seq != 6) {
            moby_anim_blend(moby, 6, 5, 2);
        }
        break;
    case 14:
        { struct LobberEnemyRecord *q = &pvars->unk_00[336];
        q->unk_20 = 0.00080000004f;
        q->unk_38 |= 0x10;
        q->unk_28 = 0.040000003f;
        q->unk_24 = 0.00080000004f;
        }
        if (moby->cur_seq != 1) {
            moby_anim_blend(moby, 1, 0, 2);
        }
        break;
    }
    moby_set_state(moby, state, -1);
}
/* localdecomp:end func_L03_003A1158 */
