#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3119F0;

extern V4_3119F0 D_L01_001E2A40;
extern f32 func_0038CEA8(void *);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern s32 func_00382498(s32, s32);
extern s32 func_0013D3E0(void);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0040E6B8(void *, void *, f32);
extern void func_L01_002FB660(void *, void *, s32, s32, s32, s32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_0038D000(void *, void *, void *);

/* localdecomp:start func_L01_003119F0 */
/* Throws debris from `pos`: one piece lobbed toward the camera and nine more in a random upward
   cone turned by the moby's matrix. */
void func_L01_003119F0(u8 *moby, f32 *pos) {
    V4_3119F0 to_camera;
    V4_3119F0 velocity;
    V4_3119F0 v;
    f32 distance;
    f32 pitch;
    f32 yaw;
    s32 i;
    s32 mode;

    vec_sub_ab(&to_camera, &D_L01_001E2A40, pos);
    distance = func_0038CEA8(&to_camera);
    v = (V4_3119F0){0.0f, 0.0f, 0.0f, 0.0f};
    v.x = func_003824E0(-1.0f, 1.0f);
    v.y = func_003824E0(-1.0f, 1.0f);
    v.z = func_003824E0(-1.0f, 1.0f);
    velocity = v;
    to_camera.z = to_camera.z + distance * 0.5f;
    func_0038CF68(&velocity, &velocity, distance / 5.0f * 0.0200000014f);
    func_0038CF68(&to_camera, &to_camera, (distance + distance) * 0.0200000014f);
    vec_add_ab(&velocity, &velocity, &to_camera);
    func_L01_0040E6B8(&velocity, &velocity, 0.200000018f);
    func_L01_002FB660(pos, &velocity, func_00382498(50, 75), 0, 0, 0);
    for (i = 8; i >= 0; i--) {
        pitch = func_003824E0(0.2617994f, 1.3089969f);
        yaw = func_00382538();
        func_00382760(&v, func_003824E0(8.0f, 12.0f) * 0.0200000014f, yaw, pitch);
        v.z = v.z + 0.0600000024f;
        if (func_0013D3E0() % 3 == 0) {
            mode = 1;
        } else {
            mode = 0;
        }
        func_0038D000(&v, &v, moby + 0xC0);
        func_L01_002FB660(pos, &v, func_00382498(50, 75), mode, 0, 0);
    }
}
/* localdecomp:end func_L01_003119F0 */
