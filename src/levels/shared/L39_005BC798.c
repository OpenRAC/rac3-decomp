#include "common.h"

/* localdecomp:start func_L39_005BC798 */
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D028(void *, void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_L01_00448728(s32, f32, s32, f32, f32, f32, s32);
extern void func_0038D570(void *dst, void *src);
extern f32 func_0038D160(f32 y, f32 x);
extern void func_0038D348(void *dst, void *src);
extern void func_0038D640(void *a, void *b, void *c);
extern void func_003C48A8(void *, void *);
#include "vu0.h"

/* Tilts an orientation by a damped spring: measures the angle between the matrix's up axis and
   the given direction, springs towards it around the matching axis and writes the result to
   angles, keeping its z value. */
void func_L39_005BC798(void *matrix, void *angles, void *spring_rate, void *up, f32 gain, f32 damping, f32 max_rate) {
    f32 buf0[16];
    f32 buf1[16];
    f32 mat[16];
    f32 vec[4];
    f32 res[4];
    f32 tilt;
    f32 saved_z;
    f32 elevation;
    f32 t;
    f32 heading;
    f32 target_tilt;
    saved_z = *(f32 *)((u8 *)angles + 8);
    tilt = 0.0f;
    func_0038D570(mat, matrix);
    t = func_0038CE68(up, mat + 8);
    target_tilt = func_0038D160(t, sqrt_asm(1.0f - t * t));
    func_0038CE90(res, up, mat + 8);
    if (res[2] < 0.99f) {
        heading = func_0038D160(res[0], res[1]);
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = -heading;
        func_0038D348(buf1, vec);
        func_0038D640(mat, buf1, mat);
        func_0038D028(res, res, buf1);
        elevation = func_0038D160(res[2], res[0]);
        vec[0] = 0.0f;
        vec[1] = -elevation;
        vec[2] = 0.0f;
        func_0038D348(buf0, vec);
        func_0038D640(mat, buf0, mat);
        func_0038D028(res, res, buf0);
    } else {
        heading = 0.0f;
        elevation = 0.0f;
    }
    func_L01_00448728((s32)&tilt, target_tilt, (s32)spring_rate, gain, damping, max_rate, 0);
    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = tilt;
    func_0038D348(buf1, vec);
    func_0038D640(mat, buf1, mat);
    vec[1] = elevation;
    vec[2] = 0.0f;
    func_0038D348(buf0, vec);
    func_0038D640(mat, buf0, mat);
    vec[1] = 0.0f;
    vec[2] = heading;
    func_0038D348(buf1, vec);
    func_0038D640(mat, buf1, mat);
    func_003C48A8(mat, angles);
    *(f32 *)((u8 *)angles + 8) = saved_z;
}
/* localdecomp:end func_L39_005BC798 */
