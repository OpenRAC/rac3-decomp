#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00388AC8 (src/levels/shared/L01_00386B38.c). */
#include "common.h"
#include "vu0.h"
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S_38C110v;
#include "vu0.h"
extern f32 rand_range_signed(f32, f32);
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_003877D8 */
#include "vu0.h"
typedef struct {
    u8 pad_0[0x110];
    s128 velocity;              /* 0x110 */
    u8 pad_120[0x360 - 0x120];
    s32 moving;                 /* 0x360 */
    u8 pad_364[0x6C0 - 0x364];
    S_38C110v axes[2];          /* 0x6C0 */
} Hero_00388AC8;
extern Hero_00388AC8 hero_us;
extern u8 *particle_type_textures_us[];

/* A burst of 20 smoke puffs (particle_spawn_smoke) and embers (particle_spawn_ember) from position,
 * thrown out along a direction tilted 20 deg about the hero's axes and spun by a random angle each
 * time, carrying 1.7 x the hero's velocity when he moves. */
void shock_cannon_muzzle_burst_us(void *unused, s128 *position) {
    extern void func_00389158(f32 *, f32 *, f32 *, f32);
    extern void func_003886E8(void *, void *, f32);
    extern f32 func_0037E250(f32, f32);
    extern f32 func_00389380(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void func_003BF2F8(void *, void *, f32);
    extern void func_00389118(void *, void *, void *);
    S_38C110v spin, direction, base, origin, velocity, point, inherited, offset;
    s32 i, kind;
    f32 angle = 0.0f;
    u8 *particle;

    *(s128 *)&base = 0;
    base.x = 0.3f;
    base.y = -1.0f;
    base.w = 1.0f;
    *(s128 *)&origin = *position;
    func_00389158((f32 *)&base, (f32 *)&hero_us.axes[0], (f32 *)&hero_us.axes[1], 0.34906584f);
    direction = base;
    qzero(&inherited);
    if (hero_us.moving)
        func_003886E8(&inherited, &hero_us.velocity, 1.7f);
    func_003886E8(&offset, &hero_us.axes[0], 0.4f);
    vec_add_ab(&origin, &origin, &offset);
    for (i = 0; i < 20; i++) {
        angle = func_00389380(angle, func_0037E250(0.0f, 0.62831855f));
        func_003886E8(&velocity, &direction, func_0037E250(0.200000018f, 0.266666681f));
        vec_add_ab(&velocity, &velocity, &inherited);
        point.x = origin.x + rand_range_signed(0.0f, 0.3f);
        point.y = origin.y + rand_range_signed(0.0f, 0.3f);
        point.z = origin.z + rand_range_signed(0.0f, 0.3f);
        kind = (s32)rand_range_signed(1.0f, 2.0f);
        particle = particle_spawn_smoke_us(&point, 0.0f, 1.0f, 1.01f, func_0037E250(0.2f, 0.75f) * 210000.0f, kind,
                                     &hero_us.velocity, 0x7FFFFFFF, 0);
        if (particle) {
            u8 *p;
            particle[3] = 72;
            *(s16 *)(particle + 10) = 60;
            p = particle + 0x20;
            particle[9] = 68;
            *(f32 *)(p + 0x1C) = 5.0f;
            *(s32 *)(p + 4) = 3;
            p[10] = 48;
            p[11] = particle[10];
        }
        point.x = origin.x + rand_range_signed(0.0f, 0.6f);
        point.y = origin.y + rand_range_signed(0.0f, 0.6f);
        point.z = origin.z + rand_range_signed(0.0f, 0.6f);
        {
            f32 size = func_0037E250(0.2f, 1.75f);
            vec_sub_ab(&point, &point, &velocity);
            particle = particle_spawn_ember_us(&point, &velocity, 6, 127, 0x404040, kind, size * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
        }
        if (particle) particle[2] = particle_type_textures_us[0x5B][1];
        if (fabs_asm(angle) > 0.00001f) {
            func_003BF2F8(&spin, &hero_us.axes[0], angle);
            func_00389118(&direction, &base, &spin);
        }
    }
    {
        f32 scale = func_0037E250(8.0f, 12.0f) * 0.0166666675f;
        func_003886E8(&base, &hero_us.axes[0], scale);
    }
}
/* localdecomp:end func_L01_003877D8 */
