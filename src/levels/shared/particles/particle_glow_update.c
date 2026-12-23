#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;
typedef struct {
    f32 unk00;
    f32 unk04;
    s32 unk08;
    f32 unk0C;
    f32 unk10;
    s32 unk14;
} S_467288_Sub;
typedef struct {
    u8 unk00;
    u8 unk01;
    u8 unk02;
    u8 unk03;
    s32 unk04;
    u8 unk08;
    u8 unk09;
    s16 unk0A;
    f32 unk0C;
    Vec4 unk10;
    S_467288_Sub sub;
} S_467288;
typedef int s128_467510 __attribute__((mode(TI)));
typedef struct {
    s128_467510 q0;
    f32 f10;
    f32 f14;
    int f18;
} P_467510;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    f32 target;
    f32 base;
    s32 b;
    s32 a;
    f32 scale;
} Sub;
typedef struct {
    char pad0[0x4];
    s32 result;
    char pad8[0xA - 0x8];
    s16 timer;
    f32 out;
    char vec[0x20 - 0x10];
    Sub sub;
} Obj;
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 pos[3];
    s32 unk0C;
    f32 off[3];
    s32 unk1C;
} S_468DC0_Sub;
typedef struct {
    u8 unk00;
    u8 unk01;
    u8 unk02;
    u8 unk03;
    s32 unk04;
    u8 unk08;
    u8 unk09;
    s16 unk0A;
    f32 unk0C;
    Vec4 unk10;
    S_468DC0_Sub sub;
} S_468DC0;
typedef int u128_469BA0 __attribute__((mode(TI)));
typedef struct {
    f32 f0;
    f32 f4;
    s32 x8;
    f32 fC;
    f32 f10;
} Q_469BA0;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 x4;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    u128_469BA0 v10;
    Q_469BA0 q;
} P_469BA0;
typedef struct {
    f32 v[3];
    s32 x0C;
    f32 x10;
    f32 x14;
    s16 x18;
    s16 x1A;
    s16 x1C;
} S_469D90_Q;
typedef struct {
    u8 x0;
    u8 x1;
    u8 x2;
    u8 x3;
    s32 x4;
    u8 x8;
    u8 x9;
    s16 xA;
    f32 xC;
    s128 x10;
    S_469D90_Q q;
} S_469D90;
typedef struct {
    f32 *p;
    f32 radius;
    f32 angle;
    f32 speed;
    f32 rise;
    u8 step;
} Orbit_0046E408;
typedef struct {
    u8 pad0[8];
    u8 b8;
    u8 pad9[3];
    f32 f12;
    f32 f16;
    f32 pad20;
    f32 f24;
    f32 pad28;
    Orbit_0046E408 o;
} Obj_0046E408;

/* localdecomp:start func_L01_00470A28 */
typedef struct Motion_470A28 {
    f32 x, y, z, gravity;
    s32 start_color, end_color;
    s16 total_life, sheds_sparks;
} Motion_470A28;
typedef struct Particle_470A28 {
    u8 a, b, c, d;
    s32 color;
    s16 x, life;
    f32 size;
    vu0_v4 pos;
    Motion_470A28 motion;
} Particle_470A28;
extern s32 D_L01_001DFB40_00470A28;
__asm__(".extern D_L01_001DFB40_00470A28, 4");
extern s32 func_L01_00447470_00470A28(s32, s32, f32);
extern f32 func_003824E0(f32, f32), func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_00465738(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern void func_L01_004CAB30(void *, void *);
extern s32 func_0038CB00(s16 *);
extern void func_003CD250(Obj *);

/* Update of the glow (particle type 0x5B): lerps its color over its life, moves it under gravity
   and with moving platforms, and either sheds a fire puff on odd frames or damps its velocity.
   Frees it when its timer runs out. */
void func_L01_00470A28(Particle_470A28 *particle)
{
    vu0_v4 old_pos;
    vu0_v4 puff_velocity;
    Motion_470A28 *velocity = &particle->motion;
    vu0_v4 *pos;
    f32 speed;

    if (func_0038CB00(&particle->life)) {
        func_003CD250((Obj *)particle);
        return;
    }
    pos = &particle->pos;
    particle->color = func_L01_00447470_00470A28(velocity->end_color, velocity->start_color, (f32)particle->life / (f32)velocity->total_life);
    vec_add_ab(&particle->pos, &particle->pos, velocity);
    velocity->z -= velocity->gravity;
    old_pos = particle->pos;
    if (particle->pos.w != 0.0f) {
        if (particle->pos.w == 2.0f) {
            func_L01_004CAB30(pos, pos);
        }
        particle->pos.w = 2.0f;
    }
    if (velocity->sheds_sparks && (D_L01_001DFB40_00470A28 & 1)) {
        vu0_v4 random_dir = {0.0f, 0.0f, 0.0f, 0.0f};
        random_dir.x = func_003824E0(-1.0f, 1.0f);
        random_dir.y = func_003824E0(-1.0f, 1.0f);
        random_dir.z = func_003824E0(-1.0f, 1.0f);
        puff_velocity = random_dir;
        speed = func_0038CEA8(velocity);
        func_0038CF68(&puff_velocity, &puff_velocity, speed * func_003824E0(0.15f, 0.25f));
        vec_add_ba(&puff_velocity, &puff_velocity, velocity);
        func_0038CE20(&puff_velocity, &puff_velocity, func_003824E0(0.75f, 0.95f));
        func_L01_00465738(pos, &puff_velocity, particle->color, velocity->end_color, (func_00382498(15, 30) * 5 + 2) / 6, 0,
                          particle->c, particle->d, (s32)particle->pos.w, particle->size);
    } else {
        func_0038CE20(velocity, velocity, 0.96f);
    }
}
/* localdecomp:end func_L01_00470A28 */
