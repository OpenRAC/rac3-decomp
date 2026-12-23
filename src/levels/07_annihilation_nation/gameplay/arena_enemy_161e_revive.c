#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_003510B8 */
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* If byte arg1 of the flags at pvars+0x280 is set, brings the moby back: shows it, restores its
   collision, returns it to animation 0 and puts it in state 1. */
void arena_enemy_161e_revive(u8 *moby, s32 index) {
    u8 *moby_class;
    u8 *pvars;
    s32 old_flags;
    s32 flags;
    s32 collision;
    u8 sequence;

    pvars = *(u8 **)(moby + 0x68);
    pvars = pvars + index;
    if (pvars[0x280] != 0) {
        old_flags = *(u16 *)(moby + 0x34);
        moby_class = *(u8 **)(moby + 0x24);
        flags = old_flags & 0xFFBE;
        sequence = *(u8 *)(moby + 0x43);
        *(u16 *)(moby + 0x34) = flags;
        flags = flags | (*(u16 *)(moby_class + 0x44) & 0x1000);
        *(u16 *)(moby + 0x34) = flags;
        flags = flags & 0xFFFD;
        collision = *(s32 *)(moby_class + 0x10);
        *(u16 *)(moby + 0x34) = flags;
        *(s32 *)(moby + 0x98) = collision;
        if (sequence != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        moby_set_state(moby, 1, 0);
    }
}
/* localdecomp:end func_L07_003510B8 */
