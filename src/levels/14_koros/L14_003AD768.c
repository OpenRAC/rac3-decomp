#include "common.h"

/* localdecomp:start func_L14_003AD768 */
typedef struct {
    f32 f0;
    u8 *points;
    f32 *sizes;
    s32 count;
    f32 *p10;
    f32 *p14;
    s32 f18;
    s32 f1C;
    s32 f20;
} S_3AD768;
extern void *func_L01_00470150(void *, s32, s32, s32, s32, s32, f32, f32, s32, s32, f32, s32, s32);
extern void func_L01_00404A10(void *, void *);
extern void func_L14_003AD850(u8 *);
/* If the moby has flags set and byte +0x31 is non-zero, spawns a sprite at each of its emitter
   points and queues the quad draw. */
void func_L14_003AD768(u8 *moby) {
    S_3AD768 *pvars = *(S_3AD768 **)(moby + 0x68);
    s32 i;
    if (*(u16 *)(moby + 0x34) != 0) {
        if (moby[0x31] != 0) {
            for (i = 0; i < pvars->count; i++) {
                func_L01_00470150(pvars->points + i * 16, (s32)moby, pvars->f20, -1, 0, 2, pvars->sizes[i] * 210000.0f, 0.2f, 0, -1, 1.0f, 0, 0);
            }
            func_L01_00404A10(func_L14_003AD850, moby);
        }
    }
}
/* localdecomp:end func_L14_003AD768 */

/* localdecomp:start func_L14_003AD850 */
typedef struct {
    f32 phase;
    u8 *points;
    u8 *p8;
    s32 count;
    f32 *p10;
    f32 *p14;
    s32 f18;
    s32 f1C;
} S_3AD850;
extern void func_L01_0040A4A0(void *, void *, s32, s32, s32, s32, f32, f32, f32);
/* Draw callback: scrolls the texture phase down, wrapping by 8, and draws an effect quad on the
   moby at each emitter point. */
void func_L14_003AD850(u8 *moby) {
    S_3AD850 *pvars = *(S_3AD850 **)(moby + 0x68);
    s32 i;
    f32 phase = pvars->phase - 0.1f;
    pvars->phase = phase;
    if (phase <= -8.0f) {
        pvars->phase = phase + 8.0f;
    }
    for (i = 0; i < pvars->count; i++) {
        func_L01_0040A4A0(moby, pvars->points + i * 16, 1, pvars->f18, pvars->f1C, 0x17, pvars->p14[i], pvars->p10[i], pvars->phase);
    }
}
/* localdecomp:end func_L14_003AD850 */
