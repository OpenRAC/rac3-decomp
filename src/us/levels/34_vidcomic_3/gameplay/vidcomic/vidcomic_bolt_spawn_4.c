#include "common.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L34_00351D48 (src/levels/34_vidcomic_3/L34_003515A0.c) */
/* localdecomp:start func_L34_00351028 */
extern f32 func_003BEC60(void *, void *, f32, f32, f32, f32);
extern f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern void vidcomic_gunship_spin_joints_us(void *);

/* Moves a moby sideways: eases its speed toward a target scaled by a direction value, turns its
 * heading toward 0 or pi, adds the speed to its x position, updates two animation rate values, then
 * calls `vidcomic_gunship_spin_joints_us`. */
void vidcomic_gunship_strafe_us(u8 *a0) {
    u8 *d;
    f32 c;

    d = *(u8 **)(a0 + 0x68);
    func_003BEC60(d + 0x148, d + 0x164, (f32)*(s32 *)(d + 0x144) * *(f32 *)(d + 0x178), 0.013888889f, 0.013888889f, 0.0019444445f);
    c = 0.0f;
    if ((f32)*(s32 *)(d + 0x144) < 0.0f) {
        c = 3.1415927f;
    }
    angle_approach(a0 + 0xF8, d + 0x168, 0, c, 0.004848137f, 0.0024240685f, 0.14544411f);
    *(f32 *)(a0 + 0x10) = *(f32 *)(a0 + 0x10) + *(f32 *)(d + 0x148);
    moby_bob(a0, d + 0x14C, d + 0x150, 0.25f, 0.058177646f, *(f32 *)(d + 0x154));
    *(f32 *)(d + 0x64) = fabs_asm(*(f32 *)(d + 0x148)) * 0.47123888f / *(f32 *)(d + 0x178);
    *(f32 *)(d + 0x60) = -(*(f32 *)(d + 0x168) * 0.5235988f) / 0.14544411f;
    vidcomic_gunship_spin_joints_us(a0);
}
/* localdecomp:end func_L34_00351028 */
