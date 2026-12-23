#include "common.h"

/* localdecomp:start func_L07_003510B8 */
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* If byte arg1 of the flags at pvars+0x280 is set, brings the moby back: shows it, restores its
   collision, returns it to animation 0 and puts it in state 1. */
void func_L07_003510B8(u8 *moby, s32 index) {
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
            func_003C3A10(moby, 0, 0, 0);
        }
        func_L01_004450F0(moby, 1, 0);
    }
}
/* localdecomp:end func_L07_003510B8 */
