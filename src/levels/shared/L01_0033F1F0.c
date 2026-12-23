#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0033F1F0 */
typedef int s128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[2];
    u8 bA;
    u8 bB;
} __attribute__((aligned(16))) Inner_0033F1F0;

typedef struct {
    u8 pad0[0xA];
    s16 hA;
    u8 padC[0x14];
    Inner_0033F1F0 in;
} __attribute__((aligned(16))) Part_0033F1F0;

extern vu0_v4 D_L01_001E29C0[];
extern u8 *func_L01_004669B0(f32, f32, f32, f32, void *, s32, void *, u32, s32);
extern f32 D_L01_001DD068;
extern s32 D_L01_001DD078;
extern u16 D_L01_001DD07C;
extern f32 D_L01_001DD080;
extern f32 D_L01_001DD084;
extern s32 D_L01_001DD088;
extern u8 D_L01_001DD08C;
extern f32 D_L01_001DD090;
__asm__(".extern D_L01_001DD068, 4");
__asm__(".extern D_L01_001DD078, 4");
__asm__(".extern D_L01_001DD07C, 2");
__asm__(".extern D_L01_001DD080, 4");
__asm__(".extern D_L01_001DD084, 4");
__asm__(".extern D_L01_001DD088, 4");
__asm__(".extern D_L01_001DD08C, 1");
__asm__(".extern D_L01_001DD090, 4");
extern void func_0038D890(void *, void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382468(s32);

/* Spawns a ring of smoke particles around the moby, in the plane facing the camera, all moving
   outward. */
void func_L01_0033F1F0(u8 *moby) {
    f32 radius_vec[4] __attribute__((aligned(16)));
    f32 to_camera[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    f32 angle_step;
    s32 i;
    s32 spin;
    s32 flip;
    u32 color;
    Part_0033F1F0 *particle;
    Inner_0033F1F0 *particle_vars;

    *(s128 *)radius_vec = 0;
    radius_vec[2] = D_L01_001DD068;
    vec_sub_ab(to_camera, D_L01_001E29C0, moby + 0x10);
    angle_step = 6.2831855f / (f32)D_L01_001DD078;
    for (i = 0; i < D_L01_001DD078; i++) {
        func_0038D890(offset, radius_vec, to_camera, (f32)i * angle_step);
        func_0038CF68(velocity, offset, D_L01_001DD080 * 0.020000001f);
        spin = func_00382468(0x10);
        flip = func_00382468(2);
        color = D_L01_001DD088;
        particle = (Part_0033F1F0 *)func_L01_004669B0(0.5f, 1.0f, D_L01_001DD090, D_L01_001DD084 * 210000.0f, moby + 0x10, flip == 0 ? spin : -spin, velocity, color, 0);
        if (particle != 0) {
            particle_vars = &particle->in;
            particle->hA = D_L01_001DD07C;
            particle_vars->w4 = 2;
            particle_vars->bA = D_L01_001DD08C;
            particle_vars->bB = particle->hA;
        }
    }
}
/* localdecomp:end func_L01_0033F1F0 */
