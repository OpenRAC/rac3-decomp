#include "common.h"

/* localdecomp:start func_L20_003FB120 */
void func_003C2880(s32);
void func_L01_004443E8(void *, s32, s32);
s32 func_L01_004AAC98(s32, s32, s32, s32);

/* Death of the two-moby enemy: plays a sound of class 0x1E00, removes the partner moby and
   awards the kill. */
void func_L20_003FB120(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    func_L01_004AAC98(0, 0, moby, 0x1E00);
    func_003C2880((*(s32 *)((u8 *)pvars + 0x2EC)));
    *(s32 *)((u8 *)pvars + 0x240) = 0;
    func_L01_004443E8(moby, 0, 3);
}
/* localdecomp:end func_L20_003FB120 */

/* localdecomp:start func_L20_003FB180 */
extern void func_0038CAD0(void *);
extern void func_0038CB00(void *);
extern void func_L01_00451DF8(u8 *, void *, s32, s32, f32);

/* Ticks the enemy's two timers and frame counter and updates one of its joint layers. */
void func_L20_003FB180(u8 *moby) {
    u8 *pvars;
    u32 frames;

    pvars = *(u8 **)(moby + 0x68);
    func_0038CAD0(pvars + 0x2E0);
    func_0038CB00(pvars + 0x2E4);
    frames = *(u16 *)(moby + 0x96);
    if (frames <= 0xFFFE) {
        *(u16 *)(moby + 0x96) = frames + 1;
    }
    func_L01_00451DF8(moby, pvars + 0x250, 0, 1, 2.5f);
}
/* localdecomp:end func_L20_003FB180 */
