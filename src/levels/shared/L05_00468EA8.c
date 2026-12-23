#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_00468EA8 */
extern u8 *func_L01_004618E0(s32);
extern s32 func_0013D3E0(void);
extern f32 func_003824E0(f32, f32);
extern s32 func_L01_00447470_00468EA8(s32, s32, f32);
extern void func_0038CE20(void *, void *, f32);
extern u8 *D_L05_002208B0[];

typedef struct {
    s32 *col;
    s16 *size;
    s16 *life;
    s32 pad0C;
    s32 w10;
    f32 f14;
} Spec_468EA8;

/* Spawns a type 0x56 particle described by a spec: random color and size from its ranges, a
   random head start along the direction and a velocity scaled by that. flag picks blend 0x48
   over 0x44. Returns the particle, or 0. */
u8 *func_L05_00468EA8(void *position, void *direction, Spec_468EA8 *spec, s32 blend_flag, s32 user_value) {
    u8 *particle;
    u8 *motion;
    vu0_v4 offset;
    f32 fraction;
    f32 mix;
    s32 lifetime;
    particle = func_L01_004618E0(0x56);
    if (particle != 0) {
        particle[9] = 0xA0;
        particle[3] = blend_flag != 0 ? 0x48 : 0x44;
        particle[1] = 0;
        particle[2] = **D_L05_002208B0;
        particle[8] = func_0013D3E0();
        fraction = func_003824E0(0.0f, 1.0f);
        mix = fraction / (f32)(spec->life[1] - spec->life[0]);
        *(s32 *)(particle + 4) = func_L01_00447470_00468EA8(spec->col[0], spec->col[1], mix);
        *(f32 *)(particle + 0xC) = ((f32)spec->size[0] + mix * (f32)(spec->size[1] - spec->size[0])) * 1000.0f;
        func_0038CE20(&offset, direction, fraction);
        vec_add_ab(particle + 0x10, position, &offset);
        lifetime = spec->w10 - (fraction > 0.5f);
        *(s16 *)(particle + 0xA) = lifetime;
        motion = particle + 0x20;
        func_0038CE20(motion, direction, fraction * spec->f14);
        *(s32 *)(motion + 0x18) = user_value;
        *(Spec_468EA8 **)(motion + 0x10) = spec;
        *(s16 *)(motion + 0x14) = 0;
    }
    return particle;
}
/* localdecomp:end func_L05_00468EA8 */
