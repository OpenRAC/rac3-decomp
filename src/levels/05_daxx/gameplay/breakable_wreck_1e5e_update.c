#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003DBE18 */
typedef int u128_t_3DBE18 __attribute__((mode(TI)));
extern f32 D_L05_001DF168;
__asm__(".extern D_L05_001DF168, 4");
extern f32 D_L05_001DF16C;
__asm__(".extern D_L05_001DF16C, 4");
extern s32 D_L05_001DF160;
__asm__(".extern D_L05_001DF160, 4");
extern s32 D_L05_001DF164;
__asm__(".extern D_L05_001DF164, 4");
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *func_L01_00452460(void *, s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void func_0038D000(void *, void *, void *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* Update of a breakable object: when hit it throws debris, spawns a moby of class 0x1E5E, sprays
   particles, explodes at a point on the object, drops bolts and is removed. */
void func_L05_003DBE18(u8 *moby) {
    vu0_v4 debris_velocity;
    vu0_v4 point;
    vu0_v4 temp;
    vu0_v4 *velocity_ptr;
    u8 *axes;

    if (func_L01_00447490(moby, -1, 0) != 0) {
        velocity_ptr = &debris_velocity;
        axes = moby + 0xC0;
        debris_velocity = *(vu0_v4 *)axes;
        debris_velocity.z -= 0.5f;
        func_0038CF68(velocity_ptr, velocity_ptr, 0.120000005f);
        func_L01_00451FE0(moby, 0x7F, velocity_ptr, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        func_003A52A0(0, 0, moby);
        func_L01_00452460(moby, 0x1E5E, 0);
        *(u128_t_3DBE18 *)&temp = 0;
        temp.x = D_L05_001DF168;
        point = temp;
        func_0038CE20(&point, &point, 15.651901f);
        *(u128_t_3DBE18 *)&temp = 0;
        temp.z = -0.14000001f;
        func_L02_003E2E38(moby, &point, 0.1f, &temp, 0x14, 0, 0, 0.18f, 1.5f, 20.0f, 1.0f);
        func_0038CE20(&point, &point, *(f32 *)(moby + 0x2C));
        func_0038D000(&point, &point, axes);
        vec_add_ab(&point, &point, moby + 0x10);
        func_L01_003303B8(&point, 0, 0, 0, 0, 2, 5, 0, D_L05_001DF16C * 15.651901f * 0.06389f, 0.0f, 0.0f, 0.0f,
                          0, 0, 0, 0, 0, 0, 0x1000000, 0, D_L05_001DF160, D_L05_001DF160, 0, 0, 0, 0,
                          D_L05_001DF164, D_L05_001DF164, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L05_003DBE18 */

/* localdecomp:start func_L05_003DC0B0 */
typedef int u128_t_3DC0B0 __attribute__((mode(TI)));
extern u8 D_L05_001D66B0[8];
__asm__(".extern D_L05_001D66B0, 16");
extern f32 D_L05_001DF170;
__asm__(".extern D_L05_001DF170, 4");
extern f32 D_L05_001DF174;
__asm__(".extern D_L05_001DF174, 4");
extern f32 D_L05_001DF178;
__asm__(".extern D_L05_001DF178, 4");
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *func_L01_00452460(void *, s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void func_0038D000(void *, void *, void *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* Update of another breakable object: when hit it throws debris, spawns a moby of class 0x1E85,
   sprays particles, explodes, drops bolts and is removed. */
void func_L05_003DC0B0(u8 *moby) {
    vu0_v4 point;
    vu0_v4 temp;

    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0x7F, D_L05_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        func_L01_00452460(moby, 0x1E85, 0);
        *(u128_t_3DC0B0 *)&temp = 0;
        temp.y = D_L05_001DF170;
        temp.z = D_L05_001DF174;
        point = temp;
        func_0038CE20(&point, &point, 5.7342734f);
        *(u128_t_3DC0B0 *)&temp = 0;
        temp.z = -0.14000001f;
        func_L02_003E2E38(moby, &point, 0.1f, &temp, 0x14, 0, 0, 0.18f, 1.5f, 20.0f, 1.0f);
        func_0038CE20(&point, &point, *(f32 *)(moby + 0x2C));
        func_0038D000(&point, &point, moby + 0xC0);
        vec_add_ab(&point, &point, moby + 0x10);
        func_L01_003303B8(&point, 0, 0, 0, 0, 2, 5, 0, D_L05_001DF178 * 5.7342734f * 0.17439000f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L05_003DC0B0 */

/* localdecomp:start func_L05_003DC320 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_003DC320;
extern void func_0038D000(void *, void *, void *);
extern s32 func_00382498(s32, s32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern f32 D_001DF17C_sda;
__asm__(".extern D_001DF17C_sda, 4");
extern f32 D_001DF180_sda;
__asm__(".extern D_001DF180_sda, 4");

/* Sprays particles to both sides of the moby from a point above its origin, then stores a random
   wait of 90 to 180 sixtieths of a second (in 50 Hz frames) in the first pvars word. */
void func_L05_003DC320(u8 *moby) {
    V4_003DC320 point;
    V4_003DC320 velocity;
    s32 value;
    s32 *timer;

    timer = *(s32 **)(moby + 0x68);
    velocity = (V4_003DC320){0.0f, 0.0f, 0.0f, 0.0f};
    velocity.z = D_001DF17C_sda * (1.0f / D_001DF180_sda);
    point = velocity;
    velocity = (V4_003DC320){0.0f, 0.0f, 0.0f, 0.0f};
    velocity.x = 0.040000003f;
    velocity.z = 0.040000003f;
    func_0038D000(&velocity, &velocity, moby + 0xC0);
    value = func_00382498(3, 6);
    func_L02_003E2E38(moby, &point, 0.0f, &velocity, value, 0, 0, 0.040000003f, 0.9f, 15.0f, 1.0f);
    velocity.x = -0.040000003f;
    velocity.z = 0.048000004f;
    func_0038D000(&velocity, &velocity, moby + 0xC0);
    value = func_00382498(3, 6);
    func_L02_003E2E38(moby, &point, 0.0f, &velocity, value, 1, 0, 0.040000003f, 0.9f, 15.0f, 1.0f);
    value = func_00382498(90, 180);
    *timer = (value * 5 + 2) / 6;
}
/* localdecomp:end func_L05_003DC320 */
