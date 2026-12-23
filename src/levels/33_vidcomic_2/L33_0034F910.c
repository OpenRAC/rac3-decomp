#include "common.h"

/* localdecomp:start func_L33_0034F910 */
void func_L33_0034F998(void *);
void func_L33_00350378(void *);
void func_L33_00350470(void *);
void func_L33_003505D8(void *);

/* Update for the glob projectile (class 0x174B): state 0 bursting, 1 flying, 2 bouncing. Removes
   it once it leaves the screen. */
void func_L33_0034F910(void *moby) {
    u8 state;

    state = *(u8 *)((u8 *)moby + 0x20);
    switch (state) {                              /* irregular */
    case 0:
        func_L33_00350378(moby);
        break;
    case 1:
        func_L33_00350470(moby);
        break;
    case 2:
        func_L33_003505D8(moby);
        break;
    }
    func_L33_0034F998(moby);
}
/* localdecomp:end func_L33_0034F910 */

/* localdecomp:start func_L33_0034F998 */
extern float D_001DD7D8;
extern int func_L30_0034D8D8(void *, float);
extern void func_003C2880(void *);

/* Removes the moby when it is outside the vid-comic camera's view by more than the margin
   D_001DD7D8. */
void func_L33_0034F998(void *moby)
{
    if (func_L30_0034D8D8((char *)moby + 0x10, D_001DD7D8) == 0) {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L33_0034F998 */

/* localdecomp:start func_L33_0034F9D8 */
/* Stores a glob's splitting settings in its pvars: the speed, gravity, count range, class,
   radius, size and sideways spread of the smaller globs it breaks into. */
void func_L33_0034F9D8(u8 *moby, f32 speed_scale, f32 gravity, s32 min_count, s32 max_count, s32 split_class, f32 radius, f32 size, f32 spread) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    *(f32 *)(pvars + 0x2C) = speed_scale;
    *(f32 *)(pvars + 0x30) = gravity;
    *(s32 *)(pvars + 0x34) = max_count;
    *(s32 *)(pvars + 0x38) = min_count;
    *(s32 *)(pvars + 0x3C) = split_class;
    *(f32 *)(pvars + 0x40) = radius;
    *(f32 *)(pvars + 0x44) = size;
    *(f32 *)(pvars + 0x48) = spread;
}
/* localdecomp:end func_L33_0034F9D8 */
