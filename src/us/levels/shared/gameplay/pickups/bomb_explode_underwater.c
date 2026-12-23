#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_002FAAA0 (src/levels/shared/L01_002F7800.c). */
#include "common.h"
#include "vu0.h"
typedef struct { u8 b[0x50]; } __attribute__((aligned(16))) P_002FAAA0;
extern f32 func_0037E250(f32, f32);
extern void func_003BD360(void *);

/* localdecomp:start func_L01_002FAAC8 */
typedef int Q_002FAAA0 __attribute__((mode(TI)));
typedef struct {
    vu0_v4 pos;
    u8 pad10[0x10];
    f32 radius;
    u8 pad24[4];
    s32 x28;
    s32 x2C;
} BombWaterShakeCamera;
extern const P_002FAAA0 bomb_explosion_light_template_us;
extern BombWaterShakeCamera camera_transform_us;
extern u8 *particle_type_textures_us[];
void bomb_explode_underwater_us(u8 *self, vu0_v4 *dir, vu0_v4 *axis) {
    extern f32 func_0037E250(f32, f32);
    extern void func_003BD360(void *);
    extern f32 func_003BE988(u8 *position, f32 *out);
    extern void func_003886E8(f32 *, f32 *, f32);
    extern void particle_spawn_bubble_us(u8 *position, f32 *velocity, f32 size, f32 f13, s32 colour);
    extern f32 func_00388770(void *);
    extern void func_00388830(void *, void *, f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern s32 func_0037E208(s32, s32);
    extern f32 func_00388730(void *, void *);
    extern void class_sound_play(s32, s32, u8 *, s32);
    extern f32 func_003BE7F0(void *, s32, f32, s32);
    extern f32 ground_height_under(void *);
    extern f32 func_0037E2A8(void);
    extern void particle_spawn_bursting_ember(vu0_v4 *, vu0_v4 *, s32, f32, f32, s32, s32, s32, f32);
    extern s32 func_L01_00444338(s32, s32, f32);
    extern void particle_spawn_fire_puff_us(vu0_v4 *, vu0_v4 *, s32, s32, f32, s32, s32, s32, s32, s32);
    extern void light_moby_spawn(void *, u8 *, s32, s32);
    extern u8 *debris_piece_spawn_us(Q_002FAAA0 *, Q_002FAAA0 *, s32, s32, s32, s32);
    P_002FAAA0 params;
    vu0_v4 v60;
    vu0_v4 v70;
    vu0_v4 v80;
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 vB0;
    s32 *vars = *(s32 **)(self + 0x68);
    f32 scale;
    f32 dist;
    f32 ground;
    f32 r;
    f32 floor;
    f32 size;
    f32 mag;
    f32 ang;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 colA;
    s32 colB;
    BombWaterShakeCamera *light;
    s32 r8;
    s32 g8;
    s32 b8;

    params = bomb_explosion_light_template_us;
    scale = 2.0f;
    func_003886E8((f32 *)dir, (f32 *)dir, scale);
    vec_sub_ba(&v60, &camera_transform_us, self + 0x10);
    dist = func_00388770(&v60);
    for (i = 0; i < 10; i++) {
        *(Q_002FAAA0 *)&v90 = 0;
        v90.x = func_0037E250(-1.0f, 1.0f);
        v90.y = func_0037E250(-1.0f, 1.0f);
        v80 = v90;
        func_00388830(&v70, axis, func_00388730(&v80, axis));
        vec_sub_ab(&v80, &v80, &v70);
        func_00388830(&v70, axis, func_0037E250(0.0f, 1.0f));
        vec_add_ab(&v80, &v80, &v70);
        func_00388830(&v80, &v80, scale * func_0037E250(3.5f, 6.5f) * 0.0166666675f);
        vec_add_ab(&v80, &v80, dir);
        debris_piece_spawn_us((Q_002FAAA0 *)(self + 0x10), (Q_002FAAA0 *)&v80, func_0037E208(60, 120), 0, 1, 0);
    }
    *(f32 *)(self + 0x18) += 1.0f;
    ground = func_003BE988(self + 0x10, (f32 *)&v80);
    *(f32 *)(self + 0x18) -= 1.0f;
    for (j = 0; j < 150; j++) {
        *(Q_002FAAA0 *)&vA0 = 0;
        vA0.x = func_0037E250(-1.0f, 1.0f);
        vA0.y = func_0037E250(-1.0f, 1.0f);
        vA0.z = func_0037E250(-0.5f, 2.0f);
        v90 = vA0;
        func_00388830(&v90, &v90, scale * func_0037E250(0.0666666701f, 0.13333334f));
        particle_spawn_bubble_us(self + 0x10, (f32 *)&v90, func_0037E250(0.05f, 0.1f) * 210000.0f, ground, 0x88A0A0A0);
    }
    *vars = 0;
    self[0xBC] = 0;
    class_sound_play(0x16, 0, self, 0);
    v90 = *(vu0_v4 *)(self + 0x10);
    v90.z += 3.5f;
    ground = func_003BE7F0(&v90, 0, 0.5f, 0);
    floor = ground_height_under(&v90);
    r8 = 0x60;
    g8 = 0x60;
    b8 = 0x7F;
    if (ground != floor && ground - floor < 1.2f) {
        for (k = 0; k < 100; k++) {
            *(Q_002FAAA0 *)&vB0 = 0;
            vB0.x = func_0037E250(-0.0125000011f, 0.0125000011f);
            vB0.y = func_0037E250(-0.0125000011f, 0.0125000011f);
            vB0.z = func_0037E250(0.0666666701f, 0.233333349f);
            vA0 = vB0;
            mag = func_0037E250(0.0f, 0.35f);
            ang = func_0037E2A8();
            vB0.x = func_00388960(ang) * mag;
            vB0.y = func_00388978(ang) * mag;
            vB0.z = 0.0f;
            vec_add_ba(&vB0, &vB0, self + 0x10);
            vB0.z = ground + 0.5f;
            vA0.z -= mag * 0.0166666675f * 8.0f;
            particle_spawn_bursting_ember(&vB0, &vA0, 0, func_0037E250(0.25f, 1.0f), ground, (0x16 << 24) | (b8 << 16) | (g8 << 8) | r8, (b8 << 16) | (g8 << 8) | r8, 1, 0.00555555569f);
        }
        for (m = 0; m < 20; m++) {
            colA = func_L01_00444338(0x7F000000, 0x7F000000 | (b8 << 16) | (g8 << 8) | r8, func_0037E250(0.25f, 1.0f));
            colB = func_L01_00444338(0, ((b8 / 2) << 16) | ((g8 / 2) << 8) | (r8 / 2), func_0037E250(0.5f, 1.0f));
            vB0.x = func_0037E250(-3.0f, 3.0f);
            vB0.y = func_0037E250(-3.0f, 3.0f);
            vB0.z = func_0037E250(0.0666666701f, 0.233333349f);
            func_00388830(&vB0, &vB0, func_0037E250(1.5f, 3.0f) * 0.0166666675f);
            r = func_0037E250(3.0f, 6.0f);
            vA0 = *(vu0_v4 *)(self + 0x10);
            vB0.z = r * 0.0166666675f;
            vA0.z = ground;
            size = func_0037E250(31500.002f, 52500.0f);
            particle_spawn_fire_puff_us(&vA0, &vB0, colA, colB, size, func_0037E208(0x5a, 0x96), 1, *particle_type_textures_us[11], -1, 0);
        }
    }
    light = &camera_transform_us;
    if (dist < 20.0f) {
        light->radius = 0.4f - dist * 0.0175f;
    } else {
        light->radius = 0.050000012f;
    }
    camera_transform_us.x28 = 0x19;
    camera_transform_us.x2C = 0;
    light_moby_spawn(&params, self + 0x10, 0, 0);
    func_003BD360(self);
}
/* localdecomp:end func_L01_002FAAC8 */
