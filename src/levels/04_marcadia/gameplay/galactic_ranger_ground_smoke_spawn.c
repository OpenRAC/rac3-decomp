#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_003E1B88 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003E1B88;
typedef struct { u8 pad[0x5C]; u8 *p5C; } S_003E1B88;

extern S_003E1B88 D_L04_0021FC18;
__asm__(".extern D_L04_0021FC18, 16");
extern f32 func_003C3D30(void *, s32, void *, f32);
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_00382468(s32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* If the ground is less than 12 units below the position, spawns count smoke particles on it,
   fainter from 6 up: probably dust kicked up by a jet. */
void func_L04_003E1B88(s32 unused_moby, s32 unused_vars, V4_003E1B88 *position, s32 count) {
    V4_003E1B88 probe;
    V4_003E1B88 ground_point;
    V4_003E1B88 velocity;
    V4_003E1B88 *pp;
    V4_003E1B88 *qq;
    f32 height;
    f32 fade;
    f32 ground_z;
    s32 strength;
    u8 *particle;

    probe = *position;
    ground_point = *position;
    ground_z = func_003C3D30(&probe, 0, 0, 0.5f);
    height = probe.z - ground_z;
    ground_point.z = ground_z;
    if (height > 0.0f && height < 12.0f) {
        fade = (height - 6.0f) / 6.0f;
        if (fade > 1.0f) {
            fade = 1.0f;
        } else if (fade < 0.0f) {
            fade = 0.0f;
        }
        strength = 127 - (s32)(fade * 127.0f);
        if (strength >= 15 && count > 0) {
            pp = &ground_point;
            qq = &velocity;
            do {
                velocity.x = func_0038D098(func_00382538()) * 0.040000003f;
                velocity.y = func_0038D0B0(func_00382538()) * 0.040000003f;
                velocity.z = 0.0060000005f;
                particle = func_L01_0046FB40(pp, qq, 0x32, 0x303234, func_00382468(3), strength, 7, 0, 63000.004f, 105000.0f, 0.0f);
                if (particle != 0) {
                    particle[2] = *D_L04_0021FC18.p5C;
                    particle[3] = 0x48;
                }
                count--;
            } while (count != 0);
        }
    }
}
/* localdecomp:end func_L04_003E1B88 */

/* localdecomp:start func_L04_003E1D80 */
extern s32 D_L04_001DF940;
extern void func_0038CE20(f32 *, void *, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_L04_003E1B88(s32, s32, V4_003E1B88 *, s32);

/* Every other frame (staggered by the moby's id), spawns ground smoke below each of the moby's
   two jet points. */
void func_L04_003E1D80(u8 *moby, s32 pvars) {
    vu0_v4 nozzle;
    vu0_v4 offset;
    s32 i;

    if (((*(s16 *)(moby + 0xB2) + D_L04_001DF940) & 1) == 0) {
        func_0038CE20(&offset.x, moby + 0xC0, -0.1f);
        offset.z -= 0.15f;
        for (i = 0; i < 2; i++) {
            func_003C2F58(moby, i + 1, &nozzle);
            vec_add_ab(&nozzle, &nozzle, &offset);
            func_L04_003E1B88((s32)moby, pvars, (V4_003E1B88 *)&nozzle, 1);
        }
    }
}
/* localdecomp:end func_L04_003E1D80 */
