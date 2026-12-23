#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S_38C110v;

/* localdecomp:start func_L01_003676F0 */
/* NTSC-U uses a 135-frame colour cycle and computes the spin phase at 60 Hz. */
extern s32 D_L01_001DFBC0_003676F0;
extern f32 refractor_sphere_radius_us;

void refractor_beam_ribbons_draw(u8 *data) {
    extern void func_00388BF0(s128 *, S_38C110v *);
    extern void func_00388F08(s128 *, void *, s128 *);
    extern void func_003886E8(void *, void *, f32);
    extern f32 fast_fmod(f32, f32);
    extern f32 func_00388978(f32);
    extern s32 func_003894A0(s32, s32, f32);
    extern f32 func_003887A0(void *);
    extern f32 func_00388A28(f32, f32);
    extern f32 func_00389410(f32);
    extern void func_003D41E0(void *, s32, f32, s32, s32, s32);
    S_38C110v angles, delta;
    s128 out[4], basis[4], spin[4];
    s32 color;
    f32 progress, phase;

    color = func_003894A0(*(s32 *)(data + 8), *(s32 *)(data + 12),
          (func_00388978(fast_fmod((f32)D_L01_001DFBC0_003676F0, 135.0f) / 135.0f * 6.2831855f) + 1.0f) * 0.5f);
    progress = fast_fmod((f32)D_L01_001DFBC0_003676F0, *(f32 *)(data + 4) * 60.0f)/
             (*(f32 *)(data + 4) * 60.0f);
    phase = fast_fmod((f32)D_L01_001DFBC0_003676F0, *(f32 *)(data + 4) * 60.0f * 10.0f)/
          (*(f32 *)(data + 4) * 60.0f * 10.0f) * 6.2831855f;
    vec_sub_ba(&delta, (S_38C110v *)(data + 0x30), (S_38C110v *)(data + 0x20));
    angles.x = 0.0f;
    angles.y = -func_00388A28(func_003887A0(&delta), delta.z) + 1.5707964f;
    angles.z = func_00388A28(delta.x, delta.y);
    angles.w = 1.0f;
    func_00388BF0(basis, &angles);
    qzero(&angles);
    angles.z = func_00389410(phase);
    func_00388BF0(spin, &angles);
    func_00388F08(out, basis, spin);
    out[3]=*(s128 *)(data + 0x20);
    func_003886E8(&out[0], &out[0], refractor_sphere_radius_us);
    func_003886E8(&out[1], &out[1], refractor_sphere_radius_us);
    func_003886E8(&out[2], &out[2], refractor_sphere_radius_us);
    func_003D41E0(out, *(s32 *)data, progress, color, *(s32 *)(data + 0x10), 1);
    progress += 0.5f;
    angles.z = func_00389410(-phase);
    func_00388BF0(spin, &angles);
    func_00388F08(out, basis, spin);
    out[3]=*(s128 *)(data + 0x20);
    func_003886E8(&out[0], &out[0], refractor_sphere_radius_us);
    func_003886E8(&out[1], &out[1], refractor_sphere_radius_us);
    func_003886E8(&out[2], &out[2], refractor_sphere_radius_us);
    func_003D41E0(out, *(s32 *)data, progress, color, *(s32 *)(data + 0x10), 1);
}
/* localdecomp:end func_L01_003676F0 */
