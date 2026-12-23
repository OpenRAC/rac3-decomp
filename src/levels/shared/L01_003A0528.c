#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_003A0528 */
typedef struct V_0039EF18 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_0039EF18;

extern void func_L01_004C7D98(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_0038D000(void *, void *, void *);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_003D6218(void *, void *, s32, s32, s32);

/* Lays one egg from a Qwack-O-Ray V4 duck: spawns it just above the duck along the level's up,
   thrown in a random backward direction, and sets the delay of 60 to 120 frames (at 60 per
   second) before the next. */
void func_L01_003A0528(u8 *duck) {
    V_0039EF18 v;
    V_0039EF18 c;
    V_0039EF18 up;
    V_0039EF18 b;
    V_0039EF18 velocity;
    V_0039EF18 position;
    u8 *pvars;
    u8 *egg;
    f32 z;
    f32 yaw;
    f32 pitch;
    f32 spd;

    pvars = *(u8 **)(duck + 0x68);
    func_L01_004C7D98(duck + 0x10, &up);
    z = 0.0f;
    b.x = up.z;
    b.y = up.z;
    b.z = -(up.x + up.y);
    func_0038CF68(&v, &b, 1.0f);
    func_0038CE90(&c, &v, &up);
    up.w = z;
    c.w = z;
    v.w = z;
    spd = func_003824E0(160.0f, 200.0f);
    yaw = func_0038DAB8(*(f32 *)(duck + 0xF8), spd * 0.017453292f);
    pitch = func_003824E0(0.17453292f, 0.87266463f);
    spd = func_003824E0(2.0f, 5.0f);
    func_00382760(&velocity, spd * 0.020000001f, yaw, pitch);
    velocity.w = z;
    func_0038D000(&velocity, &velocity, &v);
    *(s32 *)(pvars + 0xA0) = (func_00382498(0x3C, 0x78) * 5 + 2) / 6;
    func_L01_004C7D98(duck + 0x10, &position);
    func_0038CF68(&position, &position, 0.2f);
    vec_add_ba(&position, duck + 0x10, &position);
    egg = func_L01_003D6218(&position, &velocity, 0, 0, 0);
    if (egg != 0) {
        *(s32 *)(egg + 0xB8) = *(s32 *)(duck + 0xB8);
    }
}
/* localdecomp:end func_L01_003A0528 */
