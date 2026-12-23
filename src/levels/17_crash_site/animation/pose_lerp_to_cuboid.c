#include "common.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"
#include "names/variants/levels/17_crash_site/animation/pose_lerp_to_cuboid.h"

/* localdecomp:start func_L17_00431AB0 */
extern u8 *cuboids_crash_site;
__asm__(".extern D_L17_001DF180_a, 16");
extern void pose_lerp(s32, s32, s32, s32, u8 *, u8 *);
/* Writes a pose blended from the given position and angles toward those of cuboid i, by the
   fraction the caller passes in the float register. Does nothing when i is -1. */
void pose_lerp_to_cuboid(s32 out_position, s32 out_angles, s32 from_position, s32 from_angles, s32 cuboid) {
    u8 *record;
    if (cuboid != -1) {
        record = cuboids_crash_site + (cuboid << 7);
        pose_lerp(out_position, out_angles, from_position, from_angles, record + 0x30, record + 0x70);
    }
}
/* localdecomp:end func_L17_00431AB0 */
