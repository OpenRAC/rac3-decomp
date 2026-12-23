#include "common.h"

/* localdecomp:start func_L07_003CDE48 */
extern s32 func_L01_004468C8(u8 *, s32, f32, s32, f32, f32, s32, s32, s32);
extern int func_L07_003CE2B8(int n);

/* Applies the damage spheres at joints 4 and 5 and counts a hit if either reaches the hero. */
void func_L07_003CDE48(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 flags = vars[0x5F] ? 0x10001 : 1;

    if (func_L07_003CE2B8(func_L01_004468C8(moby, 4, 0.3f, flags, (f32)vars[0x44], 2.0f, 0, 1, 0)) != 0) {
        vars[0x406]++;
    } else if (func_L07_003CE2B8(func_L01_004468C8(moby, 5, 0.5f, flags, (f32)vars[0x44], 2.0f, 0, 1, 0)) != 0) {
        vars[0x406]++;
    }
}
/* localdecomp:end func_L07_003CDE48 */

/* localdecomp:start func_L07_003CDF40 */
extern s32 func_L01_004468C8_003CDF40(u8 *, s32, f32, s32, f32, f32, s32, s32, s32);
extern int func_L07_003CE2B8(int n);

/* Applies the damage spheres at joints 8, 7 and 6 and counts a hit if one reaches the hero. */
void func_L07_003CDF40(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 flags = vars[0x5F] ? 0x10001 : 1;

    if (func_L07_003CE2B8(func_L01_004468C8_003CDF40(moby, 8, 0.75f, flags, (f32)vars[0x44], 2.5f, 0, 1, 0)) != 0 ||
        func_L07_003CE2B8(func_L01_004468C8_003CDF40(moby, 7, 0.45f, flags, (f32)vars[0x44], 2.5f, 0, 1, 0)) != 0 ||
        func_L07_003CE2B8(func_L01_004468C8_003CDF40(moby, 6, 0.25f, flags, (f32)vars[0x44], 2.5f, 0, 1, 0)) != 0) {
        vars[0x406]++;
    }
}
/* localdecomp:end func_L07_003CDF40 */
