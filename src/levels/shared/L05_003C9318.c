#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003C9318 */
extern void func_0038CF68(void *, void *, f32);
extern void func_003C4C18(void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern u8 *func_L05_00468EA8(void *, void *, void *, s32, s32);
extern vu0_v4 D_L05_001E2680;
__asm__(".extern D_L05_001DED68, 8");
extern u8 D_L05_001DED68[8];
__asm__(".extern D_L05_001DED80, 4");
extern s32 D_L05_001DED80;
__asm__(".extern D_L05_001DED84, 4");
extern f32 D_L05_001DED84;
__asm__(".extern D_L05_001DED88, 4");
extern f32 D_L05_001DED88;
__asm__(".extern D_L05_001DED8C, 4");
extern f32 D_L05_001DED8C;
__asm__(".extern D_L05_001DED90, 4");
extern f32 D_L05_001DED90;
__asm__(".extern D_L05_001DED94, 4");
extern f32 D_L05_001DED94;
__asm__(".extern D_L05_001DED98, 4");
extern f32 D_L05_001DED98;
__asm__(".extern D_L05_001DED9C, 4");
extern f32 D_L05_001DED9C;

/* Emits a few randomly jittered particles just above a position, shifted horizontally with
   respect to the camera. Count, spread and offsets come from tunables. */
void func_L05_003C9318(vu0_v4 *position) {
    vu0_v4 velocity;
    vu0_v4 origin;
    vu0_v4 to_camera;
    s32 i;

    *(vu0_q *)&velocity = 0;
    *(vu0_q *)&origin = *(vu0_q *)position;
    origin.w = 0.0f;
    origin.z += D_L05_001DED98;
    vec_sub_ab(&to_camera, &D_L05_001E2680, &origin);
    to_camera.z = 0.0f;
    func_0038CF68(&to_camera, &to_camera, D_L05_001DED9C);
    vec_add_ab(&origin, &origin, &to_camera);
    for (i = 0; i < D_L05_001DED80; i++) {
        func_003C4C18(&origin, D_L05_001DED84);
        velocity.x = func_003824E0(D_L05_001DED88, D_L05_001DED8C) * 0.020000001f;
        velocity.y = func_003824E0(D_L05_001DED88, D_L05_001DED8C) * 0.020000001f;
        velocity.z = func_003824E0(D_L05_001DED90, D_L05_001DED94) * 0.020000001f;
        func_L05_00468EA8(&origin, &velocity, D_L05_001DED68, func_00382468(2), 1);
    }
}
/* localdecomp:end func_L05_003C9318 */
