#include "common.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
extern void func_L39_005FE358(u8 *, u8 *, void *, s32, f32);
extern u8 *D_L39_0024BF5C;
extern void func_0038CF68(void *, void *, f32);

/* localdecomp:start func_L39_0053C2A0 */
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_L39_0053C1E8(void *, void *, f32);

/* Removes from the shot's velocity its component along the shot's up direction. */
void func_L39_0053C2A0(u8 *moby) {
    f32 up[4];
    u8 *velocity = *(u8 **)(moby + 104);
    func_0038CF68(up, velocity + 32, 1.0f);
    func_L39_0053C1E8(moby, velocity, -func_0038CE68(velocity, up));
}
/* localdecomp:end func_L39_0053C2A0 */
