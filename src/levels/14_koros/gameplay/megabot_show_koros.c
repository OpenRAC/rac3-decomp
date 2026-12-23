#include "common.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L14_00355FE0 */
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_with_part(void *, void *, s32, s32, s32);

/* Shows the moby and its part moby (pvar +0x260): clears flag bits 0x41 and restores bit 0x1000
   and the collision from their classes, then sets state 1 and starts the animation on both. */
void megabot_show_koros(u8 *moby) {
    u8 *pvars;
    u16 flags;

    pvars = *(u8 **)(moby + 0x68);
    {
        u8 *z = *(u8 **)(moby + 0x24);
        flags = *(u16 *)(moby + 0x34) & 0xFFBE;
        *(u16 *)(moby + 0x34) = flags;
        flags |= *(u16 *)(z + 0x44) & 0x1000;
        *(u16 *)(moby + 0x34) = flags;
        *(s32 *)(moby + 0x98) = *(s32 *)(z + 0x10);
    }

    {
        u8 *y = *(u8 **)(pvars + 0x260);
        *(u16 *)(y + 0x34) = *(u16 *)(y + 0x34) & 0xFFBE;
    }

    {
        u8 *y = *(u8 **)(pvars + 0x260);
        u8 *z = *(u8 **)(y + 0x24);
        flags = *(u16 *)(y + 0x34);
        flags |= *(u16 *)(z + 0x44) & 0x1000;
        *(u16 *)(y + 0x34) = flags;
    }

    {
        u8 *y = *(u8 **)(pvars + 0x260);
        *(s32 *)(y + 0x98) = *(s32 *)(*(u8 **)(y + 0x24) + 0x10);
    }

    moby_set_state(moby, 1, 7);
    moby_anim_blend_with_part(moby, pvars, 0, 0, 0);
}
/* localdecomp:end func_L14_00355FE0 */

/* localdecomp:start func_L14_00356098 */
/* Writes 2 to the word at pvar +0x26C. The carrier's dismiss routine calls it on its class
   0x1699 passengers, probably as a signal to leave. */
void megabot_dismiss_signal_koros(void *moby) {
    *(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x26C) = 2;
}
/* localdecomp:end func_L14_00356098 */
