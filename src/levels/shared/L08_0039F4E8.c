#include "common.h"

/* localdecomp:start func_L08_0039F4E8 */
#include "vu0.h"
extern void func_003C2F58(u8 *a0, s32 a1, u8 *a2);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038D028(void *, void *, void *);
extern void func_003C5458(void *, s32, f32, f32);
__asm__(".extern D_L08_001DE168, 8");
extern s32 D_L08_001DE168[2];
__asm__(".extern D_L08_001DE140, 8");
extern u8 D_L08_001DE140[8];
__asm__(".extern D_L08_001DE160, 8");
extern s32 D_L08_001DE160[2];
__asm__(".extern D_L08_001DE130, 8");
extern f32 D_L08_001DE130[2];
__asm__(".extern D_L08_001DE128, 8");
extern f32 D_L08_001DE128[2];

/* For two of the moby's points, offsets the point in the joint's frame and passes it to
   func_003C5458 with that point's settings. */
void func_L08_0039F4E8(s32 moby)
{
    s32 i;
    vu0_v4 point;
    u8 joint_matrix[0x40];
    vu0_v4 offset;

    for (i = 0; i < 2; i++) {
        func_003C2F58((u8 *)moby, D_L08_001DE168[i], (u8 *)&point);
        func_003C2EC0((void *)moby, D_L08_001DE168[i], joint_matrix);
        func_0038D028(&offset, D_L08_001DE140 + i * 0x10, joint_matrix);
        vec_add_ab(&point, &point, &offset);
        func_003C5458(&point, D_L08_001DE160[i], D_L08_001DE130[i], D_L08_001DE128[i]);
    }
}
/* localdecomp:end func_L08_0039F4E8 */
