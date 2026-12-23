#include "common.h"
#include "vu0.h"

typedef int Q_463218 __attribute__((mode(TI)));

/* localdecomp:start func_L01_00463378 */
extern u8 *D_L01_002210F4[];
extern u8 *D_L01_00221098[];
/* Spawns a type 2 particle that fades in at its start velocity and size, blends velocity, size
   and color to the end values, then fades out. Texture -1 means the default; bit 0x10000 of the
   texture selects additive drawing. */
u8 *func_L01_00463378(Q_463218 *pos, f32 *start_velocity, f32 *end_velocity, s32 start_color, s32 end_color, s32 fade_in_frames, s32 blend_frames, s32 fade_out_frames, s32 texture) {
    extern u8 *func_L01_004618E0(s32);
    extern f32 func_003824E0(f32 low, f32 high);
    extern void func_003C4E80(void *, void *);
    extern void func_L01_0044E130(void *, void *);
    f32 v0[4], v1[4];
    u8 *particle = func_L01_004618E0(2);
    u8 *vars;
    if (particle) {
        *(Q_463218 *)(particle+0x10) = *pos;
        *(f32 *)(particle+0xC) = 0.0f;
        *(s32 *)(particle+4) = start_color;
        particle[1] = 0;
        particle[9] = 0x44;
        particle[3] = 0x44;
        particle[8] = (s32)func_003824E0(*(f32 *)(particle+0xC),255.0f);
        if (texture == -1) {
            particle[2] = D_L01_002210F4[0][0];
        } else {
            particle[2] = D_L01_00221098[texture & 0xFFFF][0];
            if (texture & 0x10000) particle[3] = 0x48;
        }
        *(s16 *)(particle+0xA) = fade_in_frames;
        vars = particle+0x20;
        *(s16 *)(vars+0x16) = (s32)(start_velocity[3] * 210000.0f / 1000.0f);
        *(s16 *)(vars+0x18) = (s32)(end_velocity[3] * 210000.0f / 1000.0f);
        func_003C4E80(start_velocity, vars);
        func_003C4E80(end_velocity, vars+4);
        func_L01_0044E130(v0, vars);
        func_L01_0044E130(v1, vars+4);
        *(s32 *)(vars+8) = start_color;
        *(s32 *)(vars+0xC) = end_color;
        *(s16 *)(vars+0x10) = fade_in_frames;
        *(s16 *)(vars+0x12) = blend_frames;
        *(s16 *)(vars+0x14) = fade_out_frames;
    }
    return particle;
}
/* localdecomp:end func_L01_00463378 */
