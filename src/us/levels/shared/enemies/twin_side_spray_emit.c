#include "common.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L16_003E56F0 (src/levels/shared/L16_003E56F0.c) */
/* localdecomp:start func_L16_003E3840 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_003E56F0;
extern void func_003888C8(void *, void *, void *);
extern s32 func_0037E208(s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern f32 twin_side_spray_height_us;
__asm__(".extern D_L16_001DF4C4, 4");
extern f32 twin_side_spray_reference_scale_us;
__asm__(".extern D_L16_001DF4C8, 4");

void twin_side_spray_emit_us(u8 *p) {
    V4_003E56F0 a;
    V4_003E56F0 b;
    s32 r;
    s32 *q;

    q = *(s32 **)(p + 0x68);
    b = (V4_003E56F0){0.0f, 0.0f, 0.0f, 0.0f};
    b.z = twin_side_spray_height_us * (1.0f / twin_side_spray_reference_scale_us);
    a = b;
    b = (V4_003E56F0){0.0f, 0.0f, 0.0f, 0.0f};
    b.x = 0.033333335f;
    b.z = 0.033333335f;
    func_003888C8(&b, &b, p + 0xC0);
    r = func_0037E208(3, 6);
    moby_particle_spray_us(p, &a, 0.0f, &b, r, 0, 0, 0.033333335f, 0.7f, 15.0f, 1.0f);
    b.x = -0.033333335f;
    b.z = 0.040000003f;
    func_003888C8(&b, &b, p + 0xC0);
    r = func_0037E208(3, 6);
    moby_particle_spray_us(p, &a, 0.0f, &b, r, 1, 0, 0.033333335f, 0.7f, 15.0f, 1.0f);
    *q = func_0037E208(90, 180);
}
/* localdecomp:end func_L16_003E3840 */
