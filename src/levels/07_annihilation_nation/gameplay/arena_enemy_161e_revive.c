#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003510B8 */
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* If byte arg1 of the flags at pvars+0x280 is set, brings the moby back: shows it, restores its
   collision, returns it to animation 0 and puts it in state 1. */
void arena_enemy_161e_revive(struct Moby *moby, s32 index) {
    struct MobyClass *moby_class;
    struct ArenaL07Vars *pvars;
    s32 old_flags;
    s32 flags;
    s32 collision;
    u8 sequence;

    pvars = moby->pvar;
    pvars = (u8 *)pvars + index;
    if (pvars->unk_280 != 0) {
        old_flags = moby->mode_flags;
        moby_class = moby->pclass;
        flags = old_flags & 0xFFBE;
        sequence = moby->cur_seq;
        moby->mode_flags = flags;
        flags = flags | (moby_class->mode_flags & 0x1000);
        moby->mode_flags = flags;
        flags = flags & 0xFFFD;
        collision = moby_class->collision;
        moby->mode_flags = flags;
        moby->collision = collision;
        if (sequence != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        moby_set_state(moby, 1, 0);
    }
}
/* localdecomp:end func_L07_003510B8 */
