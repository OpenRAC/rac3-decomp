#include "common.h"

/* localdecomp:start func_L17_00431AB0 */
extern u8 *D_L17_001DF180_a;
__asm__(".extern D_L17_001DF180_a, 16");
extern void func_L05_00451228(s32, s32, s32, s32, u8 *, u8 *);
/* Writes a pose blended from the given position and angles toward those of cuboid i, by the
   fraction the caller passes in the float register. Does nothing when i is -1. */
void func_L17_00431AB0(s32 out_position, s32 out_angles, s32 from_position, s32 from_angles, s32 cuboid) {
    u8 *record;
    if (cuboid != -1) {
        record = D_L17_001DF180_a + (cuboid << 7);
        func_L05_00451228(out_position, out_angles, from_position, from_angles, record + 0x30, record + 0x70);
    }
}
/* localdecomp:end func_L17_00431AB0 */
