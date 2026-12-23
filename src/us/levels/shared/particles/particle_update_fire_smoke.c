#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00472C98 (src/levels/shared/L01_00472C98.c). */
#include "common.h"
/* localdecomp:start func_L01_0046F548 */
#include "vu0.h"
void particle_update_fire_smoke(u8 *p) {
    extern void func_L01_004C6EC8_0046F548(void *, void *);
    extern s32 func_003894A0(s32, s32, f32);
    extern f32 float_squared(f32);
    extern void func_003886E8(void *, void *, f32);
    extern void func_00388830(void *, void *, f32);
    extern s32 func_003883C8(void *);
    extern void func_003C7CE0(u8 *);
    vu0_v4 movement, accel, velocity, impulse;
    u8 *d = p + 0x20;
    s32 extra = (s32)p + 0x30;
    s32 rgb, alpha, mode, spin;
    f32 scale0, scale1, base0, base1, size0, size1, speed, t, applied;
    accel.w = 0.0f;
    accel.x = *(f32 *)(p + 0x20);
    accel.y = *(f32 *)(d + 4);
    accel.z = *(f32 *)(d + 8);
    velocity.x = *(f32 *)(extra + 0);
    velocity.y = *(f32 *)(extra + 4);
    velocity.z = *(f32 *)(extra + 8);
    velocity.w = 0.0f;
    base0 = (f32)d[0x1E] * 0.0078125f;
    base1 = (f32)d[0x1F] * 0.0078125f;
    scale0 = (f32)d[0x1C] * 0.0078125f;
    scale1 = (f32)d[0x1D] * 0.0078125f;
    rgb = d[0xC] & 15;
    rgb = rgb | ((rgb << 16) | (rgb << 8));
    alpha = (d[0xC] >> 4) | 0x70;
    spin = d[0xD] >> 4;
    mode = d[0xD] & 15;
    speed = (f32)d[0xF] * 0.0078125f;
    size0 = base0 * 210000.0f;
    size1 = base1 * 210000.0f;

    func_L01_004C6EC8_0046F548(p + 0x10, p + 0x10);
    t = 1.0f - (f32)*(s16 *)(p + 0xA) / (f32)d[0xE];
    if (mode == 0) {
        *(s32 *)(p + 4) = func_003894A0(0x103080, rgb, t) | (alpha << 24);
        *(f32 *)(p + 0xC) = size0 + (size1 - size0) * t;
        applied = scale0 + (scale1 - scale0) * t;
        func_003886E8(&movement, &velocity, speed * float_squared(t));
    } else {
        f32 fade = float_squared(t);
        applied = scale1;
        *(s32 *)(p + 4) = rgb | ((s32)((f32)alpha - (f32)alpha * fade) << 24);
        func_003886E8(&movement, &velocity, speed);
    }
    func_00388830(&impulse, &accel, applied);
    vec_add_ba(p + 0x10, p + 0x10, &impulse);
    vec_add_ab(p + 0x10, &movement, p + 0x10);
    p[8] += spin;
    if (func_003883C8(p + 0xA)) {
        if (mode == 0) {
            d[0xE] = 20;
            d[0xD] |= 1;
            *(s16 *)(p + 0xA) = 20;
        } else func_003C7CE0(p);
    }
}
/* localdecomp:end func_L01_0046F548 */
