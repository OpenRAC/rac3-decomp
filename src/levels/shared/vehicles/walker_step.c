#include "common.h"

/* localdecomp:start func_L01_0045A898 */
#include "vu0.h"
extern s32 D_L01_001DFB40;
extern u8 *func_L01_0045B958(u8 *);
extern void func_L01_0045B908(u8 *, u8 *);
extern void func_L01_0045B6C8(u8 *, u8 *, f32);
extern void func_L01_0045B8D8(u8 *, u8 *);
extern void func_L01_0045AAD8(u8 *, u8 *, u8 *, void *, void *, f32);
extern void func_L01_0045AF28(u8 *, u8 *);
extern void func_L01_0045B110(u8 *, u8 *, u8 *);
extern void func_L01_0045BB60(u8 *, u8 *, f32);
extern void func_L01_0045C240(void);

/* Moves a walking moby one frame towards goal, turning to yaw: steering, collision, ground
   checks and animation. Runs once per game frame and returns the walker's status flags, or 8 for
   a moby without a walker. */
s32 func_L01_0045A898(f32 *moby, f32 *goal, f32 yaw) {
    u8 *moby_bytes = (u8 *)moby;
    u8 *goal_bytes = (u8 *)goal;
    u8 *walker;
    f32 v1[4] __attribute__((aligned(16)));
    f32 v2[4] __attribute__((aligned(16)));
    f32 zero;

    walker = func_L01_0045B958(moby_bytes);
    if (walker == 0) {
        return 8;
    }
    if (D_L01_001DFB40 != *(s32 *)(walker + 0xBC)) {
        *(s32 *)(walker + 0x98) = *(s32 *)(walker + 0x94);
        *(s32 *)(walker + 0x94) = 0;
        if (!(*(s32 *)(walker + 0x38) & 0x100)) {
            func_L01_0045B908(moby_bytes, walker);
        }
        if (D_L01_001DFB40 - *(s32 *)(walker + 0xBC) >= 2 || *(s32 *)(walker + 0xBC) == 0) {
            zero = 0.0f;
            func_L01_0045B6C8(moby_bytes, walker, zero);
            *(s32 *)(walker + 0x9C) &= ~2;
            *(u8 *)(walker + 0xEA) = 0xFF;
            *(f32 *)(walker + 0xB4) = zero;
            qzero(walker + 0xA0);
            *(s32 *)(walker + 0x80) = 0;
        }
        *(s32 *)(walker + 0xBC) = D_L01_001DFB40;
        func_L01_0045B8D8(moby_bytes, walker);
        func_L01_0045AAD8(moby_bytes, walker, goal_bytes, v1, v2, yaw);
        func_L01_0045AF28(moby_bytes, walker);
        func_L01_0045B110(moby_bytes, walker, goal_bytes);
        func_L01_0045BB60(moby_bytes, walker, yaw);
        func_L01_0045C240();
    }
    return *(s32 *)(walker + 0x94);
}
/* localdecomp:end func_L01_0045A898 */
