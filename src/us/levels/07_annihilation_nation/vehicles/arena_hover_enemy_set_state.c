#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/vehicles_types.h"

void arena_hover_enemy_set_state_us(s32, s32);

/* localdecomp:start func_L07_003AD248 */
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern void arena_hover_enemy_pick_circle_spot(void *);
extern void moby_set_state(struct Moby *, s32, s32);


/* Puts the hovering enemy into a state: sets its flight tuning, animation and timers to match.
   State 4 also aims it at the controller. */
void arena_hover_enemy_set_state_us(s32 moby, s32 state) {
    struct Moby *obj = (struct Moby *)moby;
    struct ArenaHoverEnemy2Vars *p = obj->pvar;

    switch (state) {
    case 1:
        break;
    case 2:
        if (obj->cur_seq != 0) {
            moby_anim_blend_us(obj, 0, 0, 0);
        }
        break;
    case 3:
        break;
    case 4:
        p->unk_68 |= 0x404;
        p->unk_50 = 0.0033333334f;
        p->unk_54 = 0.0033333334f;
        p->unk_58 = 0.20000002f;
        obj->mode_flags |= 0x5000;
        *(vu0_q *)&p->unk_260 = ((ArenaHoverEnemy2VarsUnk240 *)p->unk_240)->unk_10;
        p->unk_260.z = obj->position.z;
        break;
    case 5:
        break;
    case 6:
        p->unk_68 |= 0x414;
        p->unk_50 = 0.0033333334f;
        p->unk_54 = 0.0033333334f;
        p->unk_58 = 0.20000002f;
        arena_hover_enemy_pick_circle_spot(obj);
        break;
    case 7:
        p->unk_68 = (p->unk_68 | 0x404) & ~0x10;
        p->unk_50 = 0.016666668f;
        p->unk_58 = 0.5f;
        p->unk_54 = 0.016666668f;
        if (obj->cur_seq != 0) {
            moby_anim_blend_us(obj, 0, 0, 3);
        }
        break;
    case 8:
        if (obj->cur_seq != 1) {
            moby_anim_blend_us(obj, 1, 0, 3);
        }
        break;
    case 9:
        if (obj->cur_seq != 3) {
            moby_anim_blend_us(obj, 3, 0, 3);
        }
        p->unk_284 = 50;
        break;
    case 10:
        p->unk_50 = 0.0011111111f;
        p->unk_58 = 0.050000004f;
        p->unk_54 = 0.0011111111f;
        if (obj->cur_seq != 3) {
            moby_anim_blend_us(obj, 3, 0, 3);
        }
        break;
    case 11:
    case 12:
    case 13:
        break;
    case 14:
        p->unk_284 = 30;
        break;
    }
    moby_set_state(obj, state, -1);
}
/* localdecomp:end func_L07_003AD248 */
