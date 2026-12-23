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
    f32 *centre;
    f32 radius;
    f32 angle;
    f32 speed;
    f32 growth;
    u8 spin;
} Orbit_0046E408;
typedef struct {
    u8 pad0[8];
    u8 roll;
    u8 pad9[3];
    f32 size;
    f32 x;
    f32 pad20;
    f32 z;
    f32 pad28;
    Orbit_0046E408 o;
} Obj_0046E408;

/* declared by func_L01_00470A28 in L01_00470A28.c, which this file was cut from */
extern f32 func_003824E0(f32, f32), func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_00465738(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern void func_L01_004CAB30(void *, void *);
extern s32 func_0038CB00(s16 *);
extern void func_003CD250(Obj *);

/* localdecomp:start func_L01_00470E48 */
typedef struct {
    f32 end_size;
    f32 start_size;
    s16 total_life;
    u8 spin;
    u8 start_alpha;
    f32 velocity[3];
    f32 delay;
    u8 pad1C[2];
    s16 grow_frames;
} S_00470E48;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 color;
    u8 roll, b9;
    s16 life;
    f32 size;
    vu0_v4 pos;
    S_00470E48 s;
} P_00470E48;
extern s32 func_0038CAD0(void *);
extern int func_0038CB00(short *);
extern void func_L01_004CAB30(void *, void *);
extern void func_003CD250(Obj *);

/* Copies three floats into the x, y and z of out and sets its w to 0. */
static __inline__ void vcopy3_00470E48(vu0_v4 *out, f32 *in) {
    out->x = in[0];
    out->y = in[1];
    out->z = in[2];
    out->w = 0.0f;
}

/* Update of a burst part (particle type 0x5C): after its delay, for the first grow_frames it
   moves from its starting size toward the middle size and half alpha, then on to the end size
   and alpha 0, moving all the while. Frees it outside the 2 to 1021 range or when its timer runs
   out. */
void func_L01_00470E48(P_00470E48 *particle) {
    S_00470E48 *data = &particle->s;
    vu0_v4 step;
    s32 age;
    u8 start_alpha;
    s32 half_alpha;
    s32 alpha;
    f32 blend;
    f32 start_size;
    particle->roll += data->spin;
    if (func_0038CAD0(&data->delay)) {
        age = data->total_life - particle->life;
        if (age < data->grow_frames) {
            blend = (f32)age / 5.0f;
            start_size = data->start_size;
            particle->size = start_size + ((data->end_size + start_size) * 0.5f - start_size) * blend;
            half_alpha = data->start_alpha >> 1;
            start_alpha = data->start_alpha;
            alpha = (s32)((f32)start_alpha + (f32)(half_alpha - start_alpha) * blend);
        } else {
            blend = (f32)particle->life / (f32)(data->total_life - 6);
            particle->size = data->end_size + ((data->end_size + data->start_size) * 0.5f - data->end_size) * blend;
            alpha = (s32)((f32)(data->start_alpha >> 1) * blend + 0.0f);
        }
        particle->color = (alpha << 24) | (particle->color & 0xFFFFFF);
        vcopy3_00470E48(&step, data->velocity);
        vec_add_ab(&particle->pos, &particle->pos, &step);
        if (particle->pos.x < 2.0f || 1021.0f < particle->pos.x || particle->pos.y < 2.0f || 1021.0f < particle->pos.y || particle->pos.z < 2.0f || 1021.0f < particle->pos.z || func_0038CB00(&particle->life)) {
            func_003CD250((Obj *)particle);
            return;
        }
    }
    if (particle->pos.w != 0.0f) {
        if (particle->pos.w == 2.0f) {
            func_L01_004CAB30(&particle->pos, &particle->pos);
        }
        particle->pos.w = 2.0f;
    }
}
/* localdecomp:end func_L01_00470E48 */

LINKER_REMNANT("asm/levels", func_L01_004710E8);

/* localdecomp:start func_L01_004710F8 */
typedef struct {
    Vec4 vel;
    f32 age_time;
    f32 growth_rate;
    u8 spin;
} Q_004710F8;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    Q_004710F8 q;
} T_004710F8;

extern s32 func_0038CB00(s16 *);
extern void func_003CD250(Obj *);

/* Update of particle type 0x5E: grows it and moves it under gravity, with a pale color whose
   alpha is the frames left. */
void func_L01_004710F8(T_004710F8 *particle) {
    Q_004710F8 *data = &particle->q;
    Vec4 velocity;
    data->age_time = data->age_time + 0.001f;
    data->vel.z = data->vel.z - 0.0043200003f;
    particle->size = data->growth_rate * data->age_time * 210000.0f;
    velocity = particle->q.vel;
    vec_add_ba(&particle->pos, &particle->pos, &velocity);
    particle->color = (particle->life << 24) | 0xFFD2D2;
    particle->roll += data->spin;
    if (func_0038CB00(&particle->life) != 0) {
        func_003CD250((Obj *)particle);
    }
}
/* localdecomp:end func_L01_004710F8 */

/* localdecomp:start func_L01_004711C0 */
#include "vu0.h"
/* Update of particle type 0x5F, a two-ended streak: moves it under gravity, puts the tail 0.4 of
   the velocity behind the head and fades both ends near the end of its life. */
void func_L01_004711C0(u8 *particle) {
    u8 *velocity = particle + 0x30;
    vu0_v4 old_pos;
    vu0_v4 trail;
    f32 speed;
    s32 life_left;
    s32 fade_frames;
    s32 alpha;
    if (func_0038CB00((s16 *)(particle + 0xA)) != 0) {
        func_003CD250((Obj *)particle);
        return;
    }
    *(vu0_q *)&old_pos = *(vu0_q *)(particle + 0x10);
    vec_add_ba(particle + 0x10, particle + 0x10, velocity);
    *(f32 *)(velocity + 8) = *(f32 *)(velocity + 8) - *(f32 *)(velocity + 0xC);
    speed = func_0038CEA8(velocity);
    func_0038CF68(&trail, velocity, speed * 0.4f);
    vec_sub_ab(particle + 0x20, particle + 0x10, &trail);
    *(f32 *)(particle + 0x2C) = 1.0f;
    life_left = *(s16 *)(particle + 0xA);
    fade_frames = particle[8];
    if (life_left < fade_frames) {
        alpha = (s32)((f32)life_left / (f32)fade_frames * 127.0f);
        *(s32 *)(particle + 0xC) = (alpha << 24) | 0xFFFFFF;
        *(s32 *)(particle + 4) = (alpha << 24) | 0xFFFFFF;
    }
}
/* localdecomp:end func_L01_004711C0 */

LINKER_REMNANT("asm/levels", func_L01_004712D8);

/* localdecomp:start func_L01_004712E0 */
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    u8 padC[4];
    s32 fade_frames;
    u8 pad14[8];
    f32 gravity;
} Q_004712E0;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    Q_004712E0 q;
} T_004712E0;

__asm__(".extern D_L01_001D7F84, 4");
extern f32 D_L01_001D7F84;
extern void func_0038CE20(void *, void *, f32);
extern s32 func_0038CB00(s16 *);
extern void func_003CD250(Obj *);

/* Update of particle type 0x60: damps and moves it under gravity, keeps alpha 64 until its last
   frames and then fades it out. */
void func_L01_004712E0(T_004712E0 *particle) {
    Q_004712E0 *data = &particle->q;
    func_0038CE20(data, data, D_L01_001D7F84);
    data->f8 = data->f8 - data->gravity;
    vec_add_ab(&particle->pos, &particle->pos, data);
    if (particle->life < data->fade_frames) {
        particle->color = ((s32)((f32)particle->life / (f32)data->fade_frames * 64.0f) << 24) | 0x808080;
    } else {
        particle->color = 0x40808080;
    }
    particle->roll += *((u8 *)data + 0x14);
    if (func_0038CB00(&particle->life) != 0) {
        func_003CD250((Obj *)particle);
    }
}
/* localdecomp:end func_L01_004712E0 */

/* localdecomp:start func_L01_004713C8 */
#include "vu0.h"
typedef int ge_q __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z;
    f32 gravity;
    f32 size_step;
    u8 alpha_step;
    u8 spin;
    u8 pad16[6];
    void (*fn)(void);
} GeSub;
typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    ge_q pos;
    GeSub sub;
} GeSpr;
extern u8 *D_L01_0022121C[];
extern GeSpr *func_L01_004618E0(s32);
extern s32 func_00382468(s32);
extern void func_L01_00471530();
/* Spawns a sprite (particle type 0x61) whose size and alpha go from start to end values over
   life frames, flying with a velocity under gravity. Returns the particle, or 0. */
GeSpr *func_L01_004713C8(ge_q *start_pos, f32 *velocity, s32 life, s32 color, s32 spin, s32 start_alpha, s32 end_alpha, f32 start_size,
                         f32 end_size, f32 gravity, s32 texture_entry) {
    GeSpr *particle = func_L01_004618E0(0x61);
    GeSub *data;
    if (particle != 0) {
        particle->pos = *start_pos;
        particle->b9 = 0x44;
        particle->b3 = 0x48;
        particle->color = (start_alpha << 24) | color;
        particle->b1 = 0;
        particle->size = start_size;
        particle->roll = func_00382468(0xFF);
        particle->b2 = D_L01_0022121C[0][texture_entry];
        particle->life = life;
        data = &particle->sub;
        data->x = velocity[0];
        data->y = velocity[1];
        data->z = velocity[2];
        data->fn = func_L01_00471530;
        data->gravity = gravity;
        data->spin = spin;
        data->size_step = (end_size - start_size) / (f32)life;
        data->alpha_step = (end_alpha - start_alpha) / life;
    }
    return particle;
}
/* localdecomp:end func_L01_004713C8 */

/* localdecomp:start func_L01_00471530 */
#include "vu0.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 gravity;
    f32 size_step;
    u8 alpha_step;
    u8 spin;
} Q_00471530;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    Q_00471530 q;
} T_00471530;

extern s32 D_L01_001D673C_00471530;
extern s32 func_0038CB00(s16 *);
extern void func_003CD250(Obj *);
extern void func_L01_004CAB30_00471530(void *, void *);
extern void func_L01_004C7D98_00471530(void *, void *);
extern void func_0038CF68(void *, void *, f32);

/* Update of the sprite (particle type 0x61): steps its alpha, size and roll and moves it with
   moving platforms. Gravity is straight down, or along the direction func_L01_004C7D98 gives
   when a flag is set. */
void func_L01_00471530(T_00471530 *particle) {
    Q_00471530 *data;
    Vec4 velocity;
    Vec4 up;
    if (func_0038CB00(&particle->life) != 0) {
        func_003CD250((Obj *)particle);
        return;
    }
    data = &particle->q;
    particle->color = (particle->color & 0xFFFFFF) | (((particle->color >> 24) + data->alpha_step) << 24);
    velocity.x = data->f0;
    velocity.y = data->f4;
    velocity.z = data->f8;
    velocity.w = 0.0f;
    vec_add_ab(&particle->pos, &particle->pos, &velocity);
    func_L01_004CAB30_00471530(&particle->pos, &particle->pos);
    if (D_L01_001D673C_00471530 == 0) {
        data->f8 = data->f8 - data->gravity;
    } else {
        func_L01_004C7D98_00471530(&particle->pos, &up);
        func_0038CF68(&up, &up, -data->gravity);
        vec_add_ab(&particle->pos, &particle->pos, &up);
    }
    particle->roll += data->spin;
    particle->size += data->size_step;
}
/* localdecomp:end func_L01_00471530 */

LINKER_REMNANT("asm/levels", func_L01_00471668);

/* localdecomp:start func_L01_00471670 */
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 gravity;
    f32 size_step;
    u8 alpha_step;
    u8 spin;
} Q_00471670;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    Q_00471670 q;
} T_00471670;

extern s32 func_0038CB00(s16 *);
extern void func_003CD250(Obj *);

/* Update of particle type 0x62: steps its alpha, size and roll and moves it under gravity until
   its timer runs out. */
void func_L01_00471670(T_00471670 *particle) {
    Q_00471670 *data = &particle->q;
    Vec4 velocity;
    if (func_0038CB00(&particle->life) != 0) {
        func_003CD250((Obj *)particle);
        return;
    }
    particle->color = (particle->color & 0xFFFFFF) | (((particle->color >> 24) + data->alpha_step) << 24);
    velocity.x = data->f0;
    velocity.y = data->f4;
    velocity.z = data->f8;
    velocity.w = 0.0f;
    vec_add_ba(&particle->pos, &particle->pos, &velocity);
    particle->roll += data->spin;
    particle->size += data->size_step;
    data->f8 = data->f8 - data->gravity;
}
/* localdecomp:end func_L01_00471670 */

LINKER_REMNANT("asm/levels", func_L01_00471740);

/* localdecomp:start func_L01_00471748 */
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 gravity;
    f32 f10;
    s16 fade_frames;
    s16 spin;
    f32 f18;
    f32 sway_phase;
} Q_00471748;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    Q_00471748 q;
} T_00471748;

typedef struct {
    u8 pad0[0x80];
    Vec4 pos;
    u8 pad90[0x170 - 0x90];
    f32 speed;
} H_00471748;

extern H_00471748 D_001A4BE0;
extern s32 D_L01_001DFB40_00471748;
__asm__(".extern D_L01_001DFB40_00471748, 16");
extern vu0_v4 D_L01_001E2880;
extern s32 func_0038CB00(s16 *);
extern void func_003CD250(Obj *);
extern void func_L01_004CAB30(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CF00(void *, void *);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);

/* Update of particle type 0x63, probably smoke: drifts and slows with a slight sway, is pushed
   aside and spun when the moving hero is within 1.05 units, and fades out. Two color sets are
   chosen by the length of the fade. */
void func_L01_00471748(T_00471748 *particle) {
    Q_00471748 *data = &particle->q;
    Vec4 push;
    Vec4 hero_pos;
    s32 fade_frames;
    Vec4 *hero_pos_ptr;

    func_L01_004CAB30(&particle->pos, &particle->pos);
    func_0038CE20(data, data, 0.9f);
    data->f8 = data->f8 - data->gravity;
    vec_add_ab(&particle->pos, &particle->pos, data);
    hero_pos_ptr = &D_001A4BE0.pos;
    if (func_0038CF00(&particle->pos, hero_pos_ptr) < 1.05f) {
        if (D_001A4BE0.speed != 0.0f) {
            hero_pos = *hero_pos_ptr;
            vec_sub_ab(&push, &particle->pos, &hero_pos);
            func_0038CF68(&push, &push, D_001A4BE0.speed * 0.2f + func_003824E0(0.1f, 2.0f) * 0.020000001f * 0.15f);
            particle->roll += (s32)((f32)data->spin * D_001A4BE0.speed * 0.5f);
            vec_add_ab(&particle->pos, &particle->pos, &push);
        }
    }
    if (D_L01_001DFB40_00471748 % 10 == 0) {
        f32 sway;
        data->sway_phase = func_0038DAB8(data->sway_phase, 1.0f);
        sway = func_0038D0B0(data->sway_phase) * 0.0075f;
        func_0038CF68(&push, &D_L01_001E2880, sway);
        vec_add_ab(data, data, &push);
    }
    fade_frames = data->fade_frames;
    if (fade_frames >= 0xA0) {
        if (particle->life < fade_frames) {
            particle->color = ((s32)((f32)particle->life / (f32)fade_frames * 128.0f) << 24) | 0x353535;
        } else {
            particle->color = 0x9F353535;
        }
    } else {
        if (particle->life < fade_frames) {
            particle->color = ((s32)((f32)particle->life / (f32)fade_frames * 64.0f) << 24) | 0x909090;
        } else {
            particle->color = 0x40909090;
        }
    }
    particle->roll += data->spin;
    if (func_0038CB00(&particle->life) != 0) {
        func_003CD250((Obj *)particle);
    }
}
/* localdecomp:end func_L01_00471748 */

/* localdecomp:start func_L01_00471A30 */
extern int func_0038CB00(short *);
extern u8 *D_L35_0021F3E8[];
extern f32 D_L35_001D7DB4;
__asm__(".extern D_L35_001D7DB4, 4");

/* Update of particle type 0x64: moves it by its velocity and an optional second one, applies
   gravity once its timer has run out, grows it when it uses the first texture of its list, and
   frees it below its floor height. */
void func_L01_00471A30(char *particle) {
    char *data = particle + 0x20;
    char *extra_velocity;
    if (func_0038CB00((short *)(particle + 0xA))) {
        *(f32 *)(data + 8) -= *(f32 *)(data + 0x18);
    }
    __asm__ __volatile__(
        "lqc2    $vf1, 0x10(%0)\n"
        "lqc2    $vf2, 0x20(%0)\n"
        "vadd.xyz $vf1, $vf1, $vf2\n"
        "sqc2    $vf1, 0x10(%0)\n"
        : : "r"(particle) : "memory");
    extra_velocity = *(char **)(data + 0x1C);
    if (extra_velocity != 0) {
        __asm__ __volatile__(
            "lqc2    $vf2, 0x0(%1)\n"
            "lqc2    $vf1, 0x10(%0)\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2    $vf1, 0x10(%0)\n"
            : : "r"(particle), "r"(extra_velocity) : "memory");
    }
    particle[8] += *(u8 *)(data + 0x14);
    if ((u8)particle[2] == D_L35_0021F3E8[0][0]) {
        *(f32 *)(particle + 0xC) += D_L35_001D7DB4 * 0.020000001f * 210000.0f;
    }
    if (*(f32 *)(particle + 0x18) < *(f32 *)(data + 0x10)) {
        func_003CD250((Obj *)particle);
    }
}
/* localdecomp:end func_L01_00471A30 */

/* localdecomp:start func_L01_00471B20 */
extern void func_003CD250(Obj *);


extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DBA0(f32, f32);

/* Update of particle type 0x65: circles it in the x-z plane round a center while its size
   changes, and frees it when the angle reaches the end angle. */
void func_L01_00471B20(Obj_0046E408 *particle) {
    Orbit_0046E408 *orbit = &particle->o;

    particle->roll += orbit->spin;
    orbit->angle = func_0038DAB8(orbit->angle, orbit->speed);
    particle->size += orbit->growth;
    particle->x = particle->o.centre[0] + orbit->radius * func_0038D098(orbit->angle);
    particle->z = particle->o.centre[2] + orbit->radius * func_0038D0B0(orbit->angle);
    if (func_0038DBA0(orbit->angle, particle->o.centre[4]) < __builtin_fabsf(orbit->speed + orbit->speed)) {
        ((void (*)(Obj_0046E408 *))func_003CD250)(particle);
    }
}
/* localdecomp:end func_L01_00471B20 */

/* localdecomp:start func_L01_00471BF0 */
extern u8 *func_L01_004618E0_00471BF0(s32);
extern u8 *D_L01_00221230_00471BF0[];
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_00382538(void);
extern f32 func_003C3D30(void *, s32, s32, f32);

/* Spawns particle type 0x66, a small flake with a random size, gravity and spin that settles on
   the ground below pos. n is the life, converted by 5/6. Returns the particle, or 0. */
u8 *func_L01_00471BF0(s128 *pos, s128 *velocity, s32 life) {
    u8 *particle = func_L01_004618E0_00471BF0(0x66);
    u8 *data;
    u8 *particle_pos;
    if (particle != 0) {
        particle[9] = 0x42;
        particle[3] = 0x44;
        particle[1] = 0;
        data = particle + 0x20;
        particle_pos = particle + 0x10;
        particle[2] = D_L01_00221230_00471BF0[0][0];
        *(f32 *)(particle + 0xC) = func_003824E0(0.03f, 0.175f) * 210000.0f;
        particle[8] = func_00382468(0xFF);
        *(s16 *)(particle + 0xA) = (life * 5 + 2) / 6;
        *(s128 *)(particle + 0x10) = *pos;
        *(s128 *)(particle + 0x20) = *velocity;
        *(f32 *)(data + 0xC) = func_003824E0(4.6f, 8.6f) * 0.00040000002f;
        *(f32 *)(data + 0x18) = *(f32 *)(particle + 0xC) + *(f32 *)(particle + 0xC);
        *(s16 *)(data + 0x16) = func_00382498(0, 3);
        *(s16 *)(data + 0x14) = (life / 2 * 5 + 2) / 6;
        *(f32 *)(data + 0x1C) = func_00382538();
        *(f32 *)(data + 0x10) = func_003C3D30(particle_pos, 0, 0, 0.5f);
    }
    return particle;
}
/* localdecomp:end func_L01_00471BF0 */

/* localdecomp:start func_L01_00471D88 */
typedef struct {
    f32 v0, v4, f8, gravity, ground_height;
    s16 fade_frames;
    u8 spin;
    u8 pad17;
    f32 f18;
    f32 sway_phase;
} S_00471D88;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 color;
    u8 roll, b9;
    s16 life;
    f32 fC;
    vu0_v4 pos;
    S_00471D88 s;
} P_00471D88;
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern int func_0038CB00(short *);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_003CD250(Obj *);
extern vu0_v4 D_L01_001E2880;
extern s32 D_L01_001DFB40;

/* Update of particle type 0x66: slows it, lets it fall with a slight sway until it is close to
   the ground height, re-checks the ground there, and fades it out near the end. */
void func_L01_00471D88(P_00471D88 *particle) {
    S_00471D88 *data = &particle->s;
    vu0_v4 *pos = &particle->pos;
    vu0_v4 vec;
    f32 sway;
    func_0038CE20(data, data, 0.9f);
    vec_add_ab(&particle->pos, &particle->pos, data);
    if (data->ground_height + 0.25f < particle->pos.z) {
        data->f8 -= data->gravity;
        particle->roll += data->spin;
        if (D_L01_001DFB40 % 10 == 0) {
            data->sway_phase = func_0038DAB8(data->sway_phase, 1.0f);
            sway = func_0038D0B0(data->sway_phase) * 0.0075f;
            func_0038CF68(&vec, &D_L01_001E2880, sway);
            vec_add_ab(data, data, &vec);
        }
    } else {
        vec = particle->pos;
        vec.z -= 0.35f;
        if (func_003D3CB0(pos, &vec, 2, 0, 0) == 0) {
            data->ground_height = func_003C3D30(pos, 0, 0, 0.5f);
        }
    }
    if (particle->life < data->fade_frames) {
        particle->color = ((s32)((f32)particle->life / (f32)data->fade_frames * 128.0f) << 24) | 0x50505;
    } else {
        particle->color = 0x9F050505;
    }
    if (func_0038CB00(&particle->life)) {
        func_003CD250((Obj *)particle);
    }
}
/* localdecomp:end func_L01_00471D88 */

LINKER_REMNANT("asm/levels", func_L01_00471F70);

/* localdecomp:start func_L01_00471F78 */
extern void func_003CD250(Obj *);
extern s32 func_0038CB00(s16 *);
/* Update of particle type 0x67: frees it when its timer runs out. */
void func_L01_00471F78(u8 *particle) {
    if (((s32 (*)(u8 *))func_0038CB00)(particle + 10)) {
        ((void (*)(u8 *))func_003CD250)(particle);
    }
}
/* localdecomp:end func_L01_00471F78 */

/* localdecomp:start func_L01_00471FB0 */
typedef struct {
    vu0_v4 vel;
    s32 max_alpha;
    s32 timed;
} Sub_471FB0;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 pad9;
    s16 life;
    u8 pad0C[4];
    vu0_v4 pos;
    Sub_471FB0 s20;
} Obj_471FB0;

extern f32 D_L01_001E29C8[];
extern s32 D_L01_001E02B4;
extern s32 D_L01_001E02B4_00471FB0;
__asm__(".extern D_L01_001E02B4_00471FB0, 4");
extern f32 D_L01_001E02C0;
__asm__(".extern D_L01_001E02C0, 16");
extern s32 D_L01_001DFB40;
extern vu0_v4 D_L01_001E29F0;
extern void func_L01_004CAB30(void *, void *);
extern f32 func_0038D0B0(f32);

/* Update of particle type 0x68, a drifting ambient particle: fades in, and fades out once it is
   7 below the camera or its optional timer ends, then frees itself and lowers a shared count.
   Without the timer it also sways. */
void func_L01_00471FB0(Obj_471FB0 *particle)
{
    Sub_471FB0 *data;
    vu0_v4 sway;
    s32 alpha;
    s32 rgba;
    f32 height;

    data = &particle->s20;
    height = particle->pos.z - D_L01_001E29C8[0];
    if (height < -7.0f || (data->timed != 0 && func_0038CB00((s16 *)&particle->life) != 0)) {
        alpha = data->max_alpha - 1;
        data->max_alpha = alpha;
        if (alpha <= 0) {
            func_003CD250((Obj *)particle);
            D_L01_001E02B4_00471FB0 = D_L01_001E02B4 - 1;
            return;
        }
        particle->color = (particle->color & 0xFFFFFF) + (alpha << 24);
    } else {
        rgba = particle->color;
        if ((rgba >> 24) < data->max_alpha) {
            particle->color = rgba + 0x1000000;
        }
    }
    if (((s32)particle & 0x80) == 0) {
        particle->roll = particle->roll + 2;
    } else {
        particle->roll = particle->roll - 2;
    }
    vec_add_ba(&particle->pos, &particle->pos, &data->vel);
    vec_add_ab(&particle->pos, &particle->pos, &D_L01_001E02C0);
    func_L01_004CAB30(&particle->pos, &particle->pos);
    if (data->timed == 0) {
        height = func_0038D0B0((f32)(D_L01_001DFB40 & (particle->life - 1)) / (f32)particle->life * 6.2831855f);
        func_0038CE20(&sway, &D_L01_001E29F0, height * 0.020000001f);
        vec_add_ba(&particle->pos, &sway, &particle->pos);
    }
}
/* localdecomp:end func_L01_00471FB0 */

LINKER_REMNANT("asm/levels", func_L01_00472150);

/* localdecomp:start func_L01_00472158 */
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 gravity;
    f32 size_step;
    u8 alpha_step;
    u8 spin;
} Q_00472158;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    Q_00472158 q;
} T_00472158;

extern s32 func_0038CB00(s16 *);
extern void func_003CD250(Obj *);
extern void func_L01_004CAB30(void *, void *);

/* Update of particle type 0x69: steps its alpha, size and roll and moves it under gravity and
   with moving platforms until its timer runs out. */
void func_L01_00472158(T_00472158 *particle) {
    Q_00472158 *data;
    Vec4 velocity;
    if (func_0038CB00(&particle->life) != 0) {
        func_003CD250((Obj *)particle);
        return;
    }
    data = &particle->q;
    particle->color = (particle->color & 0xFFFFFF) | (((particle->color >> 24) + data->alpha_step) << 24);
    velocity.x = data->f0;
    velocity.y = data->f4;
    velocity.z = data->f8;
    velocity.w = 0.0f;
    vec_add_ba(&particle->pos, &particle->pos, &velocity);
    func_L01_004CAB30(&particle->pos, &particle->pos);
    data->f8 = data->f8 - data->gravity;
    particle->roll += data->spin;
    particle->size += data->size_step;
}
/* localdecomp:end func_L01_00472158 */

/* localdecomp:start func_L01_00472238 */
#include "vu0.h"
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern u8 *D_L01_00221240[];
typedef struct {
    f32 f0, f4, f8;
    s32 end_color;
    u8 spin, total_life, alpha, phase;
    f32 start_size, end_size, speed_scale;
} Q_472238;
typedef struct {
    u8 b0, b1, b2, b3;
    u32 color;
    u8 b8, b9;
    s16 hA;
    u32 wC;
    vu0_v4 v10;
    Q_472238 q;
} P_472238;
/* Spawns particle type 0x6A, probably a smoke puff: a random dark color and alpha, growing from
   a small to a large random size, with velocity scaled by speed_scale. Returns the particle, or
   0. */
P_472238 *func_L01_00472238(vu0_v4 *pos, f32 *velocity, f32 speed_scale, s32 blend, s32 life) {
    P_472238 *particle = (P_472238 *)func_L01_004618E0(0x6A);
    Q_472238 *data;
    vu0_q t;
    s32 grey;
    if (particle != 0) {
        t = *(vu0_q *)pos;
        particle->b3 = blend;
        data = &particle->q;
        *(vu0_q *)&particle->v10 = t;
        particle->b1 = 0;
        particle->b9 = 0x44;
        particle->b8 = func_00382468(0xFF);
        particle->b2 = D_L01_00221240[0][0];
        particle->hA = life;
        data->f0 = velocity[0];
        data->f4 = velocity[1];
        data->f8 = velocity[2];
        grey = func_00382498(0xF, 0x1F);
        data->end_color = (grey << 16) + (grey << 8) + grey;
        data->spin = func_00382498(1, 4);
        data->total_life = life;
        data->phase = 0;
        data->alpha = func_00382498(0x5F, 0x7F);
        data->start_size = func_003824E0(0.0625f, 0.125f) * 210000.0f;
        data->end_size = func_003824E0(0.5f, 0.6f) * 210000.0f;
        data->speed_scale = speed_scale;
        particle->color = (data->alpha << 24) | 0x103080;
    }
    return particle;
}
/* localdecomp:end func_L01_00472238 */

/* localdecomp:start func_L01_004723B0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_4723B0;
extern void func_L01_004CAB30(void *, void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern f32 func_L01_004451A8(f32);
extern f32 func_L01_004451A0(f32);

/* Update of particle type 0x6A: in its first phase it changes color and grows while its movement
   eases out; when that timer ends it gets 17 more frames to fade out, then it is freed. */
void func_L01_004723B0(u8 *particle)
{
    u8 *data = particle + 0x20;
    V4_4723B0 step;
    V4_4723B0 velocity;
    f32 life_left;
    f32 age_fraction;

    velocity.w = 0.0f;
    velocity.x = *(f32 *)(particle + 0x20);
    velocity.y = *(f32 *)(data + 4);
    velocity.z = *(f32 *)(data + 8);
    func_L01_004CAB30(particle + 0x10, particle + 0x10);
    life_left = (f32)*(s16 *)(particle + 0xA) / (f32)data[0x11];
    age_fraction = 1.0f - life_left;
    if (data[0x13] == 0) {
        *(u32 *)(particle + 4) = func_0038DBD8(0x103080, *(s32 *)(data + 0xC), age_fraction) | (data[0x12] << 24);
        *(f32 *)(particle + 0xC) = *(f32 *)(data + 0x14) + (*(f32 *)(data + 0x18) - *(f32 *)(data + 0x14)) * age_fraction;
        func_0038CE20(&step, &velocity, *(f32 *)(data + 0x1C) * func_L01_004451A8(age_fraction));
    } else {
        f32 fade = func_L01_004451A0(age_fraction);
        f32 alpha = (f32)data[0x12];
        *(u32 *)(particle + 4) = *(s32 *)(data + 0xC) | ((s32)(alpha - alpha * fade) << 24);
        func_0038CE20(&step, &velocity, *(f32 *)(data + 0x1C));
    }
    vec_add_ba(particle + 0x10, &step, particle + 0x10);
    particle[8] = particle[8] + data[0x10];
    if (func_0038CB00((s16 *)(particle + 0xA)) != 0) {
        if (data[0x13] == 0) {
            data[0x13] = 1;
            data[0x11] = 0x11;
            *(s16 *)(particle + 0xA) = 0x11;
        } else {
            func_003CD250((Obj *)particle);
        }
    }
}
/* localdecomp:end func_L01_004723B0 */

/* localdecomp:start func_L01_00472560 */
extern u8 *func_L01_004618E0_00472560(s32);
extern u8 *D_L01_00221244[];
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);

/* Spawns particle type 0x6B, a dark puff with random spin, size and speed that travels at most
   scale units along vel. Returns the particle, or 0. */
u8 *func_L01_00472560(s128 *pos, f32 *velocity, f32 max_distance, s32 blend, s32 life) {
    u8 *particle;
    u8 *data;
    s32 grey;

    particle = func_L01_004618E0_00472560(0x6B);
    if (particle != 0) {
        *(s128 *)(particle + 0x10) = *pos;
        particle[3] = blend;
        particle[1] = 0;
        data = particle + 0x20;
        particle[9] = 0x44;
        particle[8] = func_00382468(0xFF);
        particle[2] = *D_L01_00221244[0];
        *(s16 *)(particle + 0xA) = life;
        *(f32 *)(data + 0) = velocity[0];
        *(f32 *)(data + 4) = velocity[1];
        *(f32 *)(data + 8) = velocity[2];
        grey = func_00382498(0xF, 0xB);
        *(s32 *)(data + 0xC) = (grey << 16) + (grey << 8) + grey;
        data[0x10] = func_00382498(1, 4);
        data[0x11] = life;
        data[0x13] = 0;
        data[0x12] = func_00382498(0x5F, 0x7F);
        *(f32 *)(data + 0x18) = func_003824E0(0.125f, 0.15f) * 0.5f * 210000.0f;
        *(f32 *)(data + 0x1C) = func_003824E0(0.25f, 0.5f) * 210000.0f;
        data[0x14] = (s32)(max_distance * 128.0f);
        data[0x15] = (s32)(func_003824E0(0.9f, 1.1f) * 0.10000001f * 128.0f);
        data[0x16] = (s32)(func_003824E0(0.0f, 0.0125f) * 128.0f);
        data[0x17] = 0;
        *(s32 *)(particle + 4) = (data[0x12] << 24) | 0x103080;
    }
    return particle;
}
/* localdecomp:end func_L01_00472560 */

/* localdecomp:start func_L01_00472758 */
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    s32 end_color;
    u8 spin;
    u8 total_life;
    u8 alpha;
    u8 flags;
    u8 max_distance;
    u8 start_speed;
    u8 end_speed;
    u8 travelled;
    f32 start_size;
    f32 end_size;
} P_00472758;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_v4 pos;
    P_00472758 p;
} O_00472758;

extern s32 func_0038DBD8(s32, s32, f32);
extern f32 func_L01_004451A0(f32);

/* Update of particle type 0x6B: first changes color and size while its speed goes from the start
   to the end value, then fades out over 17 frames. It moves along its velocity until it has gone
   its full distance. */
void func_L01_00472758(O_00472758 *particle) {
    P_00472758 *data;
    vu0_v4 velocity;
    vu0_v4 step;
    f32 start_speed;
    f32 max_distance;
    f32 end_speed;
    f32 travelled;
    f32 age_fraction;
    f32 fade;
    f32 speed;

    data = &particle->p;
    velocity.x = data->f0;
    start_speed = (f32)data->start_speed * 0.0078125f;
    velocity.w = 0.0f;
    end_speed = (f32)data->end_speed * 0.0078125f;
    max_distance = (f32)data->max_distance * 0.0078125f;
    travelled = (f32)data->travelled * 0.0078125f;
    velocity.y = data->f4;
    velocity.z = data->f8;
    func_L01_004CAB30(&particle->pos, &particle->pos);
    age_fraction = 1.0f - (f32)particle->life / (f32)data->total_life;
    if ((data->flags & 1) == 0) {
        particle->color = func_0038DBD8(0x103080, data->end_color, age_fraction) | (data->alpha << 24);
        speed = start_speed + (end_speed - start_speed) * age_fraction;
        particle->size = data->start_size + (data->end_size - data->start_size) * age_fraction;
    } else {
        fade = func_L01_004451A0(age_fraction);
        speed = end_speed;
        particle->color = data->end_color | ((s32)((f32)data->alpha - (f32)data->alpha * fade) << 24);
    }
    /* Speeds and distances are bytes in units of 1/128. Flag 1: fading out; flag 2: stopped
       moving. */
    if ((data->flags & 2) == 0) {
        func_0038CE20(&step, &velocity, speed);
        travelled = travelled + speed;
        vec_add_ab(&particle->pos, &particle->pos, &step);
        if (travelled <= max_distance) {
            data->travelled = (s32)(travelled * 128.0f);
        } else {
            data->flags = data->flags | 2;
            func_0038CE20(&step, &velocity, max_distance - travelled);
            vec_add_ab(&particle->pos, &step, &particle->pos);
        }
    }
    particle->roll = particle->roll + data->spin;
    if (func_0038CB00(&particle->life) != 0) {
        if ((data->flags & 1) == 0) {
            data->flags = data->flags | 1;
            data->total_life = 17;
            particle->life = 17;
        } else {
            func_003CD250((Obj *)particle);
        }
    }
}
/* localdecomp:end func_L01_00472758 */
