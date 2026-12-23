#include "common.h"

/* localdecomp:start func_L08_003BE9C0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003BE9C0;
__asm__(".extern D_L08_001DE818, 4");
__asm__(".extern D_L08_001DE81C, 4");
__asm__(".extern D_L08_001DE820, 4");
__asm__(".extern D_L08_001DE824, 4");
extern s32 D_L08_001DE818;
extern s32 D_L08_001DE81C;
extern f32 D_L08_001DE820;
extern f32 D_L08_001DE824;
extern void func_00382580(void *, f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *out, void *v, f32 r);
extern s32 func_00382498(s32, s32);
extern void *func_L01_00470668(void *, void *, s32, f32);

/* Sprays D_L08_001DE818 glare streaks from a point, each in a random direction added to the base
   velocity, with random speed and life scaled from the level's tuning values. */
void func_L08_003BE9C0(V4_003BE9C0 *origin, V4_003BE9C0 *base_velocity, f32 scale) {
    V4_003BE9C0 position;
    V4_003BE9C0 velocity;
    f32 speed;
    s32 i;
    s32 life;

    position = *origin;
    for (i = 0; i < D_L08_001DE818; i++) {
        speed = D_L08_001DE820 * scale;
        func_00382580(&velocity, speed * 0.5f, speed);
        vec_add_ab(&velocity, &velocity, base_velocity);
        func_0038CF68(&velocity, &velocity, func_003824E0(D_L08_001DE824 * 0.5f, D_L08_001DE824) * 0.020000001f);
        life = (func_00382498((f32)D_L08_001DE81C * 0.5f, D_L08_001DE81C) * 5 + 2) / 6;
        func_L01_00470668(&position, &velocity, life, func_003824E0(10.0f, 15.0f) * 0.00040000002f);
    }
}
/* localdecomp:end func_L08_003BE9C0 */

/* localdecomp:start func_L08_003BEB20 */
#include "vu0.h"

extern u8 D_L08_001D66B0[8];
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L08_003BE9C0(V4_003BE9C0 *, V4_003BE9C0 *, f32);
extern u8 *func_L01_00452460(void *, s32, s32);
extern void func_003C2880(void *);

/* Once the moby is hit, breaks it into debris, sprays glares from two points on it, spawns a
   class 0x1CF3 moby and removes it. */
void func_L08_003BEB20(u8 *moby) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    f32 scale;

    if (func_L01_00447490(moby, -1, 0) == 0) {
        return;
    }
    func_L01_00451FE0(moby, 0x3F, D_L08_001D66B0, 1.0f, 3.0f, 1.0f, 3.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    func_003A52A0(0, 0, moby);
    scale = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    func_L01_00451E78(moby, 1, 0.0f);
    *(vu0_q *)&a = 0;
    *(vu0_q *)&b = 0;
    a.x = -0.46f;
    b.x = 8.06f;
    func_0038D000(&a, &a, moby + 0xC0);
    func_0038D000(&b, &b, moby + 0xC0);
    func_0038CE20(&c, &a, scale);
    vec_add_ab(&a, &c, moby + 0x10);
    func_0038CE20(&c, &b, scale);
    vec_add_ab(&b, &c, moby + 0x10);
    func_0038CE20(&c, moby + 0xE0, -1.0f);
    func_L08_003BE9C0((V4_003BE9C0 *)&a, (V4_003BE9C0 *)&c, scale);
    func_L08_003BE9C0((V4_003BE9C0 *)&b, (V4_003BE9C0 *)&c, scale);
    func_L01_00452460(moby, 0x1CF3, 0);
    func_003C2880(moby);
}
/* localdecomp:end func_L08_003BEB20 */
