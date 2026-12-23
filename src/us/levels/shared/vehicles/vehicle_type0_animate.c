#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00530B00 (src/levels/shared/L39_00530B00.c): 148 -> 178; 150 -> 180; 0.0004 -> 0.000277778 */
/* localdecomp:start func_L39_005304B8 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00530B00;
typedef struct {
    u8 pad0[0x270];
    V_00530B00 f270;
    u8 pad280[0x2D8 - 0x280];
    u8 *f2D8;
    u8 pad2DC[0x2E8 - 0x2DC];
    s32 f2E8;
    u8 pad2EC[0x310 - 0x2EC];
    f32 f310;
} VehicleType0AnimRecord;
typedef struct {
    u8 pad0[0x2B0];
    u8 f2B0[0x100];
    u8 f3B0[0x6D0 - 0x3B0];
    VehicleType0AnimRecord *f6D0;
    u8 pad6D4[0x6F0 - 0x6D4];
    f32 f6F0;
    f32 f6F4;
    u8 pad6F8[0x74C - 0x6F8];
    f32 f74C;
    f32 f750;
} VehicleType0AnimVars;
typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x68 - 0x1C];
    VehicleType0AnimVars *f68;
    u8 pad6C[0xBC - 0x6C];
    u8 fBC;
    u8 padBD[3];
    V_00530B00 fC0;
    V_00530B00 fD0;
    V_00530B00 fE0;
    f32 fF0;
    f32 fF4;
} VehicleType0AnimMoby;
__asm__(".extern D_L39_0024AD2C, 4");
extern f32 vehicle_type0_part_tilt_per_speed_us;
__asm__(".extern D_L39_0024AD30, 4");
extern f32 vehicle_type0_part_steer_limit_us;
__asm__(".extern D_L39_0024AD34, 4");
extern f32 vehicle_type0_part_steer_gain_us;
__asm__(".extern D_L39_0024AD3C, 4");
extern f32 vehicle_type0_part_steer_spring_gain_us;
__asm__(".extern D_L39_0024AD40, 4");
extern f32 vehicle_type0_part_steer_spring_damping_us;
__asm__(".extern D_L39_0024AC20_005304B8, 8");
extern u8 D_L39_0024AC20_005304B8[] __attribute__((section(".sdata")));
extern void moby_play_sound_mp(s32, s32, void *);
extern f32 rand_range_mp_us(f32, f32);
extern void func_003886E8(void *, void *, f32);
extern s32 rand_int_mp_us(s32, s32);
extern void hover_vehicle_splash_spawn_us(void *, void *, s32, s32, s32);
extern s32 func_00388398(void *);
extern f32 func_00389380(f32, f32);
extern f32 angle_spring(s32, f32, s32, f32, f32, f32, s32);
extern void func_003BEA80(void *, void *);
extern void hover_vehicle_front_pod_pose(void *, s32);
extern void hover_vehicle_sprung_pod_pose_us(void *, s32);
extern void vehicle_spawn_damage_effects(int a, u8 *b, int c, void *d);

/* Updates a moby while its state byte is 11: after a countdown plays a sound and throws out spark
 * particles, drifts and grows it, then eases its rotation angles with angle_spring. */
void vehicle_type0_animate(VehicleType0AnimMoby *m) {
    V_00530B00 v0;
    V_00530B00 v1;
    VehicleType0AnimVars *p = m->f68;
    VehicleType0AnimRecord *g = p->f6D0;

    if (m->fBC == 11) {
        if (g->f2E8 >= 0xB2) {
            if (g->f2E8 == 0xB4) {
                moby_play_sound_mp(10, 0, m);
            }
            func_003886E8(&v0, &m->fC0, rand_range_mp_us(-1.5f, 1.5f));
            func_003886E8(&v1, &m->fD0, rand_range_mp_us(-1.5f, 1.5f));
            vec_add_ba(&v0, &v0, &v1);
            func_003886E8(&v1, &m->fE0, rand_range_mp_us(-1.0f, 0.0f));
            vec_add_ab(&v0, &v0, &v1);
            hover_vehicle_splash_spawn_us(m, &v0, 5, rand_int_mp_us(0x14, 0x23), 2);
        }
        m->fF0 += 0.003f;
        m->fF4 += 0.003f;
        m->f18 -= 0.01f;
        g->f310 = 0.0f;
        qzero(&g->f270);
        func_00388398(&g->f2E8);
    }
    p->f6F4 = g->f310 * vehicle_type0_part_tilt_per_speed_us;
    p->f6F0 = func_00389380(p->f6F0, p->f6F4);
    if (g->f2D8 != 0) {
        angle_spring((s32)&p->f74C, *(f32 *)(g->f2D8 + 0x110) * vehicle_type0_part_steer_gain_us, (s32)&p->f750,
                          vehicle_type0_part_steer_spring_gain_us * 0.017453292f * 0.000277777785f, vehicle_type0_part_steer_spring_damping_us * 0.017453292f * 0.000277777785f, 0.0f, 0);
        if (vehicle_type0_part_steer_limit_us < p->f74C) {
            p->f74C = vehicle_type0_part_steer_limit_us;
        }
        if (p->f74C < -vehicle_type0_part_steer_limit_us) {
            p->f74C = -vehicle_type0_part_steer_limit_us;
        }
    }
    qzero(&v0);
    v0.x = p->f6F0;
    v0.y = p->f74C;
    func_003BEA80(p->f2B0, &v0);
    qzero(&v0);
    v0.x = p->f6F0;
    v0.y = -p->f74C;
    func_003BEA80(p->f3B0, &v0);
    hover_vehicle_front_pod_pose(p, 0);
    hover_vehicle_front_pod_pose(p, 1);
    hover_vehicle_sprung_pod_pose_us(p, 2);
    hover_vehicle_sprung_pod_pose_us(p, 3);
    vehicle_spawn_damage_effects((int)g, (u8 *)m, 5, D_L39_0024AC20_005304B8);
}
/* localdecomp:end func_L39_005304B8 */
