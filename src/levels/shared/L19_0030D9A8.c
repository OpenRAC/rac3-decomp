#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L19_0030D9A8 */
extern void func_L19_0030D928(u8 *, void *, void *);
extern s32 func_L19_00356008(u32, void *, void *);
extern s32 func_L19_00356088(u32, void *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern char D_001A4C60[];

/* Picks which of the moby's two end points to use: one that the route check joins to the hero,
   else one that lies on a route node, else the one nearer the hero. The result is raised and
   snapped to the ground. */
void func_L19_0030D9A8(u8 *moby, void *unused, f32 *point_out) {
    u128_t front;
    u128_t back;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 node;
    f32 distance;
    func_L19_0030D928(moby, &front, &back);
    if (func_L19_00356008(*(u32 *)(pvars + 0x74), &front, D_001A4C60) != 0) {
        *(u128_t *)point_out = front;
    } else if (func_L19_00356008(*(u32 *)(pvars + 0x74), &back, D_001A4C60) != 0) {
        *(u128_t *)point_out = back;
    } else {
        node = func_L19_00356088(*(u32 *)(pvars + 0x74), &front);
        if (node != -1) {
            *(u128_t *)point_out = front;
        } else if (func_L19_00356088(*(u32 *)(pvars + 0x74), &back) != node) {
            *(u128_t *)point_out = back;
        } else {
            distance = func_0038CF38(D_001A4C60, &front);
            if (distance < func_0038CF38(D_001A4C60, &back))
                *(u128_t *)point_out = front;
            else
                *(u128_t *)point_out = back;
        }
    }
    point_out[2] += 0.5f;
    point_out[2] = func_003C3D30(point_out, 0, 0, 0.5f);
}
/* localdecomp:end func_L19_0030D9A8 */
