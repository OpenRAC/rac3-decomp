#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003C69D8 */
extern void func_L01_0040EE50(void *, void *);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D0C8(f32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);

/* Turns the moby about its own up axis towards the target point at pvars +0x220, easing the turn
   rate kept at pvars +0x124. Works in the moby's local frame, so it also holds on tilted
   surfaces. */
void func_L05_003C69D8(u8 *moby) {
    u8 *pvars;
    u8 to_local[0x30];
    vu0_v4 local_dir;
    u8 rotation[0x30];
    vu0_v4 spin;
    f32 angle;
    f32 yaw_error;

    pvars = *(u8 **)(moby + 0x68);
    func_L01_0040EE50(to_local, moby + 0xC0);
    vec_sub_ba(&local_dir, pvars + 0x220, moby + 0x10);
    func_0038D000(&local_dir, &local_dir, to_local);
    local_dir.z = 0.0f;
    func_0038CF68(&local_dir, &local_dir, 1.0f);
    yaw_error = func_0038D0C8(local_dir.y);
    if (local_dir.x < 0.0f) {
        yaw_error = -yaw_error;
    }
    {
        f32 p = *(f32 *)(pvars + 0x84);
        f32 q = *(f32 *)(pvars + 0x88);
        f32 s = *(f32 *)(pvars + 0x8C);
        angle = 0.0f;
        func_L01_00448890(&angle, yaw_error, pvars + 0x124, p, q, s, 0);
    }
    qzero(&spin);
    spin.z = *(f32 *)(pvars + 0x124);
    func_0038D308(rotation, &spin);
    func_0038D5F0(moby + 0xC0, moby + 0xC0, rotation);
}
/* localdecomp:end func_L05_003C69D8 */
