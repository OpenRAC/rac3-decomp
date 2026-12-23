#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L19_00307548 */
typedef int Q_00307548 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00307548;
typedef struct {
    u8 pad000[0x140];
    V_00307548 pos;
    u8 pad150[4];
    f32 pitch;
    f32 yaw;
} Area_00307548;
typedef struct { Q_00307548 vec; } Wind_00307548;
typedef struct { f32 x; f32 y; } WindXY_00307548;
extern s32 D_001D545C;
extern s32 D_L19_001F2380[];
extern s32 D_L19_001D6C40; __asm__(".extern D_L19_001D6C40, 4");
extern f32 D_L19_001DC528; __asm__(".extern D_L19_001DC528, 4");
extern f32 D_L19_001DC52C; __asm__(".extern D_L19_001DC52C, 4");
extern f32 D_L19_001DC530; __asm__(".extern D_L19_001DC530, 4");
extern s32 D_L19_001DC540; __asm__(".extern D_L19_001DC540, 4");
extern f32 D_L19_001DC544; __asm__(".extern D_L19_001DC544, 4");
extern f32 D_L19_001DC53C; __asm__(".extern D_L19_001DC53C, 4");
extern f32 D_L19_001DC548; __asm__(".extern D_L19_001DC548, 4");
extern f32 D_L19_001DC54C; __asm__(".extern D_L19_001DC54C, 4");
extern f32 D_L19_001DC550; __asm__(".extern D_L19_001DC550, 4");
extern f32 D_L19_001DF9B0; __asm__(".extern D_L19_001DF9B0, 4");
extern s32 D_L19_001E0E14; __asm__(".extern D_L19_001E0E14, 4");
extern WindXY_00307548 D_L19_001E0E00; __asm__(".extern D_L19_001E0E00, 16");
extern f32 D_L19_001E0E10;
extern f32 D_L19_001DF24C;
extern f32 D_L19_001DF250;
extern Wind_00307548 D_L19_001DF9A0 __attribute__((section(".sdata")));
extern Area_00307548 D_L19_001E1F40;
extern void func_L19_00307350(s32 mode);
extern f32 func_L19_003074D8(V_00307548 *p);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038CED8(void *);

/* Reduces a particle count in proportion to the larger of the two fractions, weighted by
   D_L19_001DC550. */
static inline s32 ScaleCount_00307548(s32 count, f32 fraction_a, f32 fraction_b)
{
    return (f32)count * (1.0f - (fraction_a > fraction_b ? fraction_a : fraction_b) * D_L19_001DC550);
}

/* Per-frame update of the falling-particle weather around the camera: spawns drops in front of
   it and close to it, carried by the current drift and slower farther out, skipping those inside
   a shelter cuboid, and on most levels adds two further sets of particles. */
void func_L19_00307548(u8 *moby)
{
    extern s32 func_L01_0044C108(void *);
    extern s32 func_L01_0040E050(void *);
    extern void func_L01_0044FB80(void *, void *, f32, f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_00382380(void *, s32, s32);
    extern void func_L13_004429F0(void *, s32, f32, void *);
    extern void func_L13_0044DB78(void *, s32, void *, f32);
    extern void func_L19_00445488(void *);
    V_00307548 pos;
    V_00307548 camera_motion;
    V_00307548 center;
    V_00307548 dist;
    V_00307548 vel;
    u8 *pvars;
    s32 style;
    s32 extra_particles;
    s32 count;
    s32 n;
    s32 particle_kind;
    f32 slowing, fall_speed, min_fall_speed, jitter;
    f32 a, b, distance, base_count, speed, ground_z, floor_z;

    if (func_L01_0044C108(moby + 0x10) == 0) {
        return;
    }
    D_L19_001D6C40 = D_L19_001F2380[0];
    switch (D_001D545C) {
    case 0xC:
    case 0x13:
    case 0x200:
        style = 1;
        break;
    default:
        style = 0;
        break;
    }
    switch (style) {
    case 1:
        slowing = 0.2f;
        fall_speed = 5.0f;
        min_fall_speed = 0.5f;
        jitter = 0.020000001f;
        extra_particles = 0;
        break;
    case 0:
    default:
        slowing = 0.15f;
        extra_particles = 1;
        fall_speed = 18.0f;
        min_fall_speed = D_L19_001DC528;
        jitter = 0.040000003f;
        break;
    }
    if (0.0f <= D_L19_001DC53C) {
        min_fall_speed = D_L19_001DC53C;
    }
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 2;
        moby[0x30] = 0xFF;
        func_L19_00307350(style);
        break;
    case 2:
        if (func_L01_0040E050(&D_L19_001E0E10) != 0) {
            func_L19_00307350(style);
        }
        a = D_L19_001DF250 - D_L19_001DC548;
        b = D_L19_001DF24C - D_L19_001DC54C;
        vec_sub_ba(&camera_motion, &D_L19_001E1F40.pos, pvars + 0x30);
        D_L19_001DF9A0.vec = *(Q_00307548 *)&camera_motion;
        count = D_L19_001E0E14;
        if (a < 0.0f) {
            a = 0.0f;
        }
        if (b < 0.0f) {
            b = 0.0f;
        }
        a /= 1.0f - D_L19_001DC548;
        b /= 1.0f - D_L19_001DC54C;
        count = ScaleCount_00307548(count, a, b);
        base_count = (f32)count;
        center = *(V_00307548 *)((u8 *)&D_L19_001E1F40 + 0x140);
        func_L01_0044FB80(&center, &center, 16.0f, D_L19_001E1F40.yaw, D_L19_001E1F40.pitch);
        center.z = D_L19_001E1F40.pos.z + D_L19_001DC52C;
        for (n = 0; n < count; n++) {
            pos = center;
            pos.x += func_0038D098(func_003824E0(0.0f, 6.2831855f)) * func_003824E0(0.0f, D_L19_001DC530);
            pos.y += func_0038D0B0(func_003824E0(0.0f, 6.2831855f)) * func_003824E0(0.0f, D_L19_001DC530);
            vec_sub_ab(&vel, &pos, &D_L19_001E1F40.pos);
            dist = vel;
            distance = func_0038CED8(&dist);
            if (distance <= 8.0f) {
                vel.x = D_L19_001E0E00.x + func_003824E0(-jitter, jitter);
                vel.y = D_L19_001E0E00.y + func_003824E0(-jitter, jitter);
                vel.z = -(fall_speed * 0.020000001f);
                vel.w = 0.0f;
            } else {
                speed = (distance - 8.0f) * slowing;
                speed = fall_speed - speed;
                if (speed < min_fall_speed) {
                    speed = min_fall_speed;
                }
                vel.x = D_L19_001E0E00.x + func_003824E0(-jitter, jitter);
                vel.y = D_L19_001E0E00.y + func_003824E0(-jitter, jitter);
                vel.z = -(speed * 0.020000001f);
                vel.w = 0.0f;
            }
            if (func_00382380(&pos, *(s32 *)(pvars + 0x48), 0) != 0) {
                continue;
            }
            D_L19_001DF9B0 = D_L19_001E1F40.pos.z - D_L19_001DC544;
            ground_z = func_L19_003074D8(&pos);
            if (ground_z < D_L19_001E1F40.pos.z + D_L19_001DC52C) {
                if (ground_z < D_L19_001DF9B0) {
                    floor_z = D_L19_001DF9B0;
                } else {
                    floor_z = ground_z;
                }
                particle_kind = 0;
                if (8.0f < distance) {
                    particle_kind = D_L19_001DC540;
                }
                if (style == 0) {
                    func_L13_004429F0(&pos, particle_kind, floor_z, &vel);
                }
                if (style == 1) {
                    func_L13_0044DB78(&pos, particle_kind, &vel, floor_z);
                }
            }
        }
        center = *(V_00307548 *)((u8 *)&D_L19_001E1F40 + 0x140);
        count = (s32)(base_count * 1.4f);
        center.z = D_L19_001E1F40.pos.z + D_L19_001DC52C;
        for (n = 0; n < count; n++) {
            dist.x = D_L19_001E0E00.x + func_003824E0(-jitter, jitter);
            dist.y = D_L19_001E0E00.y + func_003824E0(-jitter, jitter);
            dist.z = -(fall_speed * 0.020000001f);
            dist.w = 0.0f;
            pos = center;
            pos.x += func_0038D098(func_003824E0(0.0f, 6.2831855f)) * func_003824E0(0.0f, 8.0f);
            pos.y += func_0038D0B0(func_003824E0(0.0f, 6.2831855f)) * func_003824E0(0.0f, 8.0f);
            if (func_00382380(&pos, *(s32 *)(pvars + 0x48), 0) != 0) {
                continue;
            }
            D_L19_001DF9B0 = D_L19_001E1F40.pos.z - D_L19_001DC544;
            ground_z = func_L19_003074D8(&pos);
            if (ground_z < D_L19_001E1F40.pos.z + D_L19_001DC52C) {
                if (ground_z < D_L19_001DF9B0) {
                    floor_z = D_L19_001DF9B0;
                } else {
                    floor_z = ground_z;
                }
                if (style == 0) {
                    func_L13_004429F0(&pos, 0, floor_z, &dist);
                }
                if (style == 1) {
                    func_L13_0044DB78(&pos, 0, &dist, floor_z);
                }
            }
        }
        if (extra_particles) {
            center = *(V_00307548 *)((u8 *)&D_L19_001E1F40 + 0x140);
            func_L01_0044FB80(&center, &center, 30.0f, D_L19_001E1F40.yaw, D_L19_001E1F40.pitch);
            center.z = D_L19_001E1F40.pos.z + D_L19_001DC52C;
            for (n = 0; n < count; n++) {
                pos = center;
                pos.x += func_0038D098(func_003824E0(0.0f, 6.2831855f)) * func_003824E0(0.0f, 30.0f);
                pos.y += func_0038D0B0(func_003824E0(0.0f, 6.2831855f)) * func_003824E0(0.0f, 30.0f);
                func_L19_00445488(&pos);
            }
            center = *(V_00307548 *)((u8 *)&D_L19_001E1F40 + 0x140);
            func_L01_0044FB80(&center, &center, 4.0f, D_L19_001E1F40.yaw, D_L19_001E1F40.pitch);
            center.z = D_L19_001E1F40.pos.z + D_L19_001DC52C;
            for (n = 0; n < count; n++) {
                pos = center;
                pos.x += func_0038D098(func_003824E0(0.0f, 6.2831855f)) * func_003824E0(0.0f, 8.0f);
                pos.y += func_0038D0B0(func_003824E0(0.0f, 6.2831855f)) * func_003824E0(0.0f, 8.0f);
                func_L19_00445488(&pos);
            }
        }
        break;
    }
    *(V_00307548 *)(pvars + 0x30) = *(V_00307548 *)((u8 *)&D_L19_001E1F40 + 0x140);
}
/* localdecomp:end func_L19_00307548 */
