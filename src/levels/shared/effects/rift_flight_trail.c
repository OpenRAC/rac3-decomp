#include "common.h"

/* localdecomp:start func_L01_003773C0 */
#include "vu0.h"
__asm__(".extern D_L01_001DDAA0, 4");
__asm__(".extern D_L01_001DDAA4, 4");
__asm__(".extern D_L01_001DDAB0, 4");
extern vu0_v4 D_001A4EC0;
__asm__(".extern D_L01_001DDA70, 4");
extern vu0_v4 D_L01_001DDA70[] __attribute__((section(".sdata")));
extern f32 D_L01_001DDAA0;
extern f32 D_L01_001DDAA4;
extern f32 D_L01_001DDAB0;
extern f32 D_L01_001DDAB4;
extern f32 D_L01_001DDAB8;
extern f32 D_L01_001E1D60[] __attribute__((section(".sdata")));
extern u8 *D_L01_00221098[];
extern f32 func_0038CEA8(void *);
extern void func_0038CF68_003773C0(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038D308(void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern s32 func_0013D3E0(void);
extern void func_003C4C18(void *, f32);
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *func_L01_00465738(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
/* Leaves the rift's trail while it flies: embers every 0.1 units between its old and new
   positions, an occasional fire puff in its first 50 frames, and three particles around it from
   points that rotate over time. */
void func_L01_003773C0(u8 *rift, vu0_v4 *new_position, vu0_v4 *old_position) {
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 vel;
    vu0_v4 pos;
    vu0_v4 step;
    vu0_v4 spark_velocity;
    vu0_v4 spin_matrix[3];
    vu0_v4 spark_position;
    u8 *pvars;
    f32 travelled;
    s32 steps;
    s32 i;
    s32 spark = 0;

    from = *new_position;
    pvars = *(u8 **)(rift + 0x68);
    to = *old_position;
    travelled = func_0038CEA8(pvars);
    pos = to;
    vec_sub_ab(&step, &from, &to);
    steps = travelled / 0.1f;
    func_0038CF68_003773C0(&step, &step, travelled / (f32)steps);
    for (i = 0; i < steps; i++) {
        s32 spin = (s32)func_L01_00443A18(1.0f, 3.0f);
        s32 life;
        s32 alpha;
        s32 rgb;
        u8 *p;
        f32 drift_speed = func_003824E0(0.1f, 0.2f);
        func_0038CE20(&vel, &D_001A4EC0, -(drift_speed * 0.020000001f));
        life = func_00382498(3, 6);
        if (func_0013D3E0() & 2) {
            alpha = 0x60;
            rgb = 0xFF7F40;
        } else {
            alpha = 0x7F;
            rgb = 0xFF4040;
        }
        p = func_L01_0046A610(&pos, &vel, (life * 5 + 2) / 6, alpha, rgb, spin, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&pos, &pos, &step);
        if (p != 0) {
            p[2] = *D_L01_00221098[0x5C / 4];
            p[3] = (alpha == 0x40) ? 0x48 : 0x44;
        }
    }
    if (*(s32 *)(pvars + 0x34) < 0x32 && func_00382468(2)) {
        s32 puff_colour;
        u8 *p;
        func_0038CE20(&spark_velocity, pvars, -0.040000003f);
        puff_colour = 0x7F80DFFF;
        func_003C4C18(&spark_velocity, 0.120000005f);
        spark_velocity.z += 0.060000002f;
        if (func_00382468(2)) {
            puff_colour = 0x7F407FFF;
        }
        p = func_L01_00465738(rift + 0x10, &spark_velocity, puff_colour, 0xFF, func_00382498(8, 0x11), 0, -1, -1, 0, 94500.0f);
        if (p != 0) {
            *(f32 *)(p + 0x2C) = 0.0024f;
            p[2] = *D_L01_00221098[0xD4 / 4];
        }
    }
    D_L01_001E1D60[0] = func_0038DAB8(D_L01_001E1D60[0], D_L01_001DDAB0 * 0.017453292f * 0.020000001f);
    D_L01_001E1D60[1] = func_0038DAB8(D_L01_001E1D60[1], D_L01_001DDAB4 * 0.017453292f * 0.020000001f);
    D_L01_001E1D60[2] = func_0038DAB8(D_L01_001E1D60[2], D_L01_001DDAB8 * 0.017453292f * 0.020000001f);
    func_0038D308(spin_matrix, D_L01_001E1D60);
    for (spark = 0; spark < 3; spark++) {
        u8 *p;
        func_0038D000(&spark_position, &D_L01_001DDA70[spark], spin_matrix);
        if (*(s32 *)(pvars + 0x34) >= 6) {
            func_0038CF68_003773C0(&spark_position, &spark_position, D_L01_001DDAA0);
        } else {
            func_0038CF68_003773C0(&spark_position, &spark_position, 0.0f);
        }
        vec_add_ab(&spark_position, &spark_position, rift + 0x10);
        vec_sub_ab(&spark_velocity, &spark_position, rift + 0x10);
        func_0038CF68_003773C0(&spark_velocity, &spark_velocity, D_L01_001DDAA4 * 0.020000001f);
        p = func_L01_004713C8(&spark_position, &spark_velocity, 0xC, 0x801020, (s32)func_L01_00443A18(2.0f, 5.0f), 0x6F,
                              0, 63000.004f, func_003824E0(0.119999997f, 0.180000007f) * 210000.0f, 0.0f, 6);
        if (p != 0) {
            p[3] = func_00382468(4) ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L01_003773C0 */
