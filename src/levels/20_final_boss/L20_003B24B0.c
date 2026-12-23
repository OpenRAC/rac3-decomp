#include "common.h"

/* localdecomp:start func_L20_003B24B0 */
void func_L01_004443E8(s32, s32, s32);
void func_L01_00451F60(s32, s32, s32);

/* Calls message_show with no text (probably to clear the message) and then moby_killed for the
   moby. */
void func_L20_003B24B0(s32 moby) {
    func_L01_00451F60(-1, -1, 0);
    func_L01_004443E8(moby, 0, 3);
}
/* localdecomp:end func_L20_003B24B0 */

/* declarations func_L20_003B24F0's C had before it in L20_003AF880.c */
extern void func_L20_003B24F0(u8 *);
/* localdecomp:start func_L20_003B24F0 */
/* donor: rac2 func_L06_00443E18 (matched there), renamed and adapted to rac3 */
extern s32 func_0038CAD0(void *);
extern s32 func_0038CB00(void *);
extern void func_L01_00451DF8(u8 *, void *, s32, s32, f32);

/* Per-frame bookkeeping for the boss: ticks its two countdown timers, advances the frame counter
   at +0x96 (stopping at 0xFFFF) and updates the scale of a joint, 2.5 while a global flag is set
   (probably a cheat). */
void func_L20_003B24F0(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    u32 frame_count;

    func_0038CAD0(pvars + 0x2D0);
    func_0038CB00(pvars + 0x2D4);
    frame_count = *(u16 *)(moby + 0x96);
    if (frame_count <= 0xFFFE)
        *(u16 *)(moby + 0x96) = frame_count + 1;
    func_L01_00451DF8(moby, pvars + 0x240, 0, 1, 2.5f);
}
/* localdecomp:end func_L20_003B24F0 */
