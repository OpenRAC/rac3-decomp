#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L16_003E8580.c, which this file was cut from */
extern float func_00382538(void);

/* localdecomp:start func_L16_003E8690 */
#include "vu0.h"

typedef struct {
    vu0_v4 x0;
    vu0_v4 x10;
    s32 x20;
    s32 x24;
    f32 x28;
    f32 x2C;
    f32 x30;
} D_003E8690;

typedef struct {
    u8 pad0[0x18];
    u8 *x18;
    u8 pad1C[4];
    vu0_v4 x20;
} G_003E8690;

extern s32 D_L16_001DF61C;
extern f32 D_L16_001DF620;
extern s32 D_L16_001DF624;
extern f32 D_L16_001DF628;
extern f32 D_L16_001DF62C;
extern f32 D_L16_001DF630;
extern f32 D_L16_001DF634;
__asm__(".extern D_L16_001DF61C, 4");
__asm__(".extern D_L16_001DF620, 4");
__asm__(".extern D_L16_001DF624, 4");
__asm__(".extern D_L16_001DF628, 4");
__asm__(".extern D_L16_001DF62C, 4");
__asm__(".extern D_L16_001DF630, 4");
__asm__(".extern D_L16_001DF634, 4");
extern u8 *D_L16_001E98D8[];
extern G_003E8690 D_L16_001E98C0;
extern u8 *D_L16_001ED940[];
extern u8 *D_L16_00220734[];
typedef struct {
    u8 pad0[0x35C];
    s32 x35C;
    u8 pad360[0x25C0 - 0x360];
    u8 *x25C0;
} H_003E8690;
extern H_003E8690 D_1A4BE0;
extern u8 *D_001A71A0[];

extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(void *);
extern f32 func_003824E0(f32, f32);
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_00382538(void);
extern void func_L01_00466588(void *, void *, s32, s32, s32, s32, f32);
extern void func_L01_004CB320(void);
extern void func_L01_004CB358(void);
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern s32 func_003C4D58(u8 *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern void func_L01_003C39A8(u8 *);
extern void func_003C2880(void *);

/* Update of a homing shot: steers towards a moving target point with a capped step, leaves ember
   and line particles, and explodes on a collision, on arrival or after a maximum age, damaging
   what it touches. */
void func_L16_003E8690(u8 *moby) {
    D_003E8690 *pvars;
    vu0_v4 aim_point;
    vu0_v4 step;
    vu0_v4 velocity;
    vu0_v4 particle_pos;
    vu0_v4 streak_axis;
    f32 half_dist;
    f32 step_len;
    f32 radius;
    s32 explode;
    s32 hit_target;
    s32 hit;
    u8 *o;
    u8 *particle;
    u8 *hero_moby;
    u8 **pp;
    vu0_q qpos, qvel;

    pvars = *(D_003E8690 **)(moby + 0x68);
    explode = 0;
    hit_target = 0;
    __asm__("lqc2 %0, %1" : "=j"(qpos) : "m"(*(vu0_v4 *)(moby + 0x10)));
    __asm__("lqc2 %0, %1" : "=j"(qvel) : "m"(pvars->x10));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qpos) : "j"(qpos), "j"(qvel));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(moby + 0x10)) : "j"(qpos));
    vec_add_ba(&pvars->x0, &pvars->x0, &pvars->x10);
    pvars->x2C = func_0038DAB8(pvars->x2C, 0.25132742f);
    {
        vu0_q qd;
        __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(pvars->x0));
        __asm__("lqc2 %0, %1" : "=j"(qpos) : "m"(*(vu0_v4 *)(moby + 0x10)));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qd) : "j"(qd), "j"(qpos));
        __asm__("sqc2 %1, %0" : "=m"(step) : "j"(qd));
    }
    half_dist = func_0038CEA8(&step) * 0.5f;
    if (half_dist < 0.2f) {
        explode = 1;
    }
    step_len = (f32)pvars->x24 / 8.666667f;
    /* MIN(D_L16_001DF62C, MIN(half, lim)), a min macro expanded: retail evaluates the inner one twice */
    step_len = D_L16_001DF62C < (half_dist < step_len ? half_dist : step_len) ? D_L16_001DF62C : (half_dist < step_len ? half_dist : step_len);
    step_len = step_len * pvars->x28;
    qzero(&aim_point);
    aim_point.z = step_len;
    func_0038D890(&aim_point, &aim_point, &step, pvars->x2C);
    vec_add_ab(&aim_point, &aim_point, &pvars->x0);
    vec_sub_ba(&step, &aim_point, moby + 0x10);
    func_0038CF68(&step, &step, D_L16_001DF620);
    *(f32 *)(moby + 0xF8) = func_0038D160(step.x, step.y);
    *(f32 *)(moby + 0xF4) = -func_0038D160(func_0038CED8(&step), step.z);
    vec_add_ba(moby + 0x10, moby + 0x10, &step);
    *(vu0_q *)&particle_pos = 0;
    particle_pos.x = func_003824E0(-1.0f, 1.0f);
    particle_pos.y = func_003824E0(-1.0f, 1.0f);
    particle_pos.z = func_003824E0(-1.0f, 1.0f);
    velocity = particle_pos;
    func_0038CF68(&velocity, &velocity, func_003824E0(0.1f, 0.2f) * 0.020000001f);
    func_0038CF68(&particle_pos, &step, -func_003824E0(0.002f, 0.020000001f));
    vec_add_ba(&velocity, &velocity, &particle_pos);
    vec_add_ab(&velocity, &velocity, &pvars->x10);
    func_0038CF68(&particle_pos, &step, func_003824E0(0.0f, D_L16_001DF620));
    vec_add_ab(&particle_pos, &particle_pos, moby + 0x10);
    particle = func_L01_0046A610(&particle_pos, &velocity, 0x32, 0x7F, 0x606060, 3, 40000.0f, 1000.0f, 1.0f, -0.0002f, 0.0f);
    if (particle != 0) {
        u8 c = D_L16_00220734[0][0];
        particle[3] = 0x44;
        particle[2] = c;
    }
    func_L01_0046A610(moby + 0x10, &velocity, 5, 0x7F, 0xB0B0B0, 3, 40000.0f, 1000.0f, 1.0f, -0.0004f, 0.0f);
    *(vu0_q *)&streak_axis = 0;
    streak_axis.z = 0.02f;
    func_0038D000(&streak_axis, &streak_axis, moby + 0xC0);
    func_0038D890(&streak_axis, &streak_axis, moby + 0xC0, func_00382538());
    func_L01_00466588(&particle_pos, &streak_axis, 0x4F007FFF, 0x1FFFFFFF, 4, 1, 20000.0f);
    radius = D_L16_001DF630;
    /* The listed mobys get their collision back only for this test; a class 0x186D moby that the
       shot touches is switched to state 4. */
    func_L01_004CB320();
    hit = func_L01_003FB640(moby + 0x10, 0, moby, radius);
    if (hit != 0) {
        o = D_L16_001E98D8[0];
        if (o != 0 && *(s16 *)(o + 0xAA) == 0x186D && o[0x20] != 2 && o[0x20] != 5) {
            o[0x20] = 4;
        }
    }
    func_L01_004CB358();
    if (hit != 0) {
        u8 *q = D_L16_001E98C0.x18;
        if (q == 0 || q != *(u8 **)(moby + 0xB8)) {
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)&D_L16_001E98C0.x20;
            explode = 1;
            if (D_L16_001E98C0.x18 == D_1A4BE0.x25C0) {
                hit_target = D_1A4BE0.x35C;
            } else if (func_003C4D58(D_L16_001E98C0.x18) != 0) {
                hit_target = (s32)D_L16_001E98C0.x18;
            }
        }
    }
    if (++pvars->x24 >= D_L16_001DF61C) {
        explode = 1;
    }
    if (explode) {
        func_L01_003303B8(moby + 0x10, 0, 6, 6, 6, 10, 5, 0, D_L16_001DF634, 0.0f, pvars->x30, D_L16_001DF628,
                          0, 1, 0, 0, 0, 0, D_L16_001DF624, hit_target, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                          0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        hero_moby = D_001A71A0[0];
        func_L01_004CB320();
        hit = func_003D4D00(moby + 0x10, 1, hero_moby, 0, 2.0f);
        if (hit != 0) {
            o = D_L16_001E98D8[0];
            if (o != 0 && *(s16 *)(o + 0xAA) == 0x186D && o[0x20] != 2 && o[0x20] != 5) {
                o[0x20] = 4;
            }
        }
        func_L01_004CB358();
        if (hit > 0) {
            pp = D_L16_001ED940;
            do {
                o = *pp;
                hit--;
                if (o != 0 && *(s16 *)(o + 0xAA) == 0x1ADA) {
                    func_L01_003C39A8(o);
                }
                pp++;
            } while (hit != 0);
        }
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L16_003E8690 */
