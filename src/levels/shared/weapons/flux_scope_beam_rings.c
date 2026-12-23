#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0037E2E8 */
#include "vu0.h"
__asm__(".extern D_L01_001DDB74, 4");
__asm__(".extern D_L01_001DDB68, 4");
__asm__(".extern D_L01_001DDB6C, 4");
__asm__(".extern D_L01_001DDB70, 4");

extern f32 D_L01_001DDB74 __attribute__((section(".sdata")));
extern f32 D_L01_001E1DBC __attribute__((section(".data")));
extern f32 D_L01_001E1DB8 __attribute__((section(".data")));
extern f32 D_L01_001E1DA4;
extern f32 D_L01_001E1DA8;
extern f32 D_L01_001E1DAC;
extern s32 D_L01_001E1DA0 __attribute__((section(".data")));
extern s32 D_L01_001DDB68 __attribute__((section(".sdata")));
extern s32 D_L01_001DDB6C __attribute__((section(".sdata")));
extern s32 D_L01_001DDB70 __attribute__((section(".sdata")));
/* Draw callback for the Flux Rifle beam from V4: draws scrolling rings from the beam's start
   point, turned towards where the beam is now, with their alpha taken from the ring timer. */
void func_L01_0037E2E8(u8 *beam) {
    extern void func_0038CF68(void *, void *, f32);
    extern f32 func_0038CED8(void *);
    extern f32 func_0038D160(f32, f32);
    extern void func_0038D328(void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038D890(void *, void *, void *, f32);
    extern void func_003D9740(void *, s32, u32, s32, s32, f32);
    vu0_v4 frame[4];
    vu0_v4 base;
    vu0_v4 direction;
    vu0_v4 angles;
    vu0_v4 offset;
    u8 *pvars = *(u8 **)(beam + 0x68);
    u32 ring_color, outer_color, dim_color;
    *(vu0_q *)&base = *(vu0_q *)(pvars + 0x20);
    vec_sub_ab(&direction, beam + 0x10, pvars + 0x20);
    func_0038CF68(&direction, &direction, 1.0f);
    angles.x = 0.0f;
    angles.y = -func_0038D160(func_0038CED8(&direction), direction.z) + -1.5707963705f;
    angles.z = func_0038D160(direction.x, direction.y);
    angles.w = 1.0f;
    func_0038D328(frame, &angles);
    *(vu0_q *)&offset = *(vu0_q *)&direction;
    func_0038CE20(&offset, &offset, D_L01_001DDB74);
    vec_add_ab(&base, &base, &offset);
    *(vu0_q *)&frame[3] = *(vu0_q *)&base;
    func_0038CE20(&frame[0], &frame[0], D_L01_001E1DBC);
    func_0038CE20(&frame[1], &frame[1], D_L01_001E1DB8);
    func_0038CE20(&frame[2], &frame[2], D_L01_001DDB74);
    D_L01_001E1DA4 += 0.15f;
    if (D_L01_001E1DA4 >= 7.0f) D_L01_001E1DA4 -= 7.0f;
    D_L01_001E1DA8 += 0.1f;
    if (D_L01_001E1DA8 >= 7.0f) D_L01_001E1DA8 -= 7.0f;
    D_L01_001E1DAC += 0.05f;
    if (D_L01_001E1DAC >= 7.0f) D_L01_001E1DAC -= 7.0f;
    ring_color = (D_L01_001E1DA0 << 24) | 0x204080;
    dim_color = (D_L01_001E1DA0 << 24) | 0x104080;
    outer_color = (D_L01_001E1DA0 << 24) | 0x80C4FF;
    func_0038D890(&frame[0], &frame[0], &frame[2], 0.7853981853f);
    func_0038D890(&frame[1], &frame[1], &frame[2], 0.7853981853f);
    func_003D9740(frame, D_L01_001DDB68, ring_color, 8, 1, D_L01_001E1DA4);
    func_0038D890(&frame[0], &frame[0], &frame[2], -1.5707963705f);
    func_0038D890(&frame[1], &frame[1], &frame[2], -1.5707963705f);
    func_003D9740(frame, D_L01_001DDB6C, dim_color, 8, 1, D_L01_001E1DA8);
    func_003D9740(frame, D_L01_001DDB70, ring_color, 8, 1, D_L01_001E1DAC);
    func_0038CE20(&frame[0], &frame[0], 1.1f);
    func_0038CE20(&frame[1], &frame[1], 1.1f);
    func_003D9740(frame, 10, outer_color, 6, 1, D_L01_001E1DA4);
}
/* localdecomp:end func_L01_0037E2E8 */
