#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/particles/particle_spawn_ripple.h"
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
} DriftParticle;
typedef int u128_469BA0 __attribute__((mode(TI)));
typedef struct {
    f32 f0;
    f32 f4;
    s32 x8;
    f32 fC;
    f32 f10;
} DriftingPuffData;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 x4;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    u128_469BA0 v10;
    DriftingPuffData q;
} P_469BA0;
typedef struct {
    f32 v[3];
    s32 target;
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
} OrbitTrailParticle;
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

/* localdecomp:start func_L01_0046A938 */



extern u8 *ripple_textures[];
extern S_467288 *particle_alloc(s32 size);
extern s32 rand_below(s32);
extern s32 func_0013D3E0(void);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* Spawns a water ripple (particle type 0x2D) drifting slowly in a random direction across. color
   -1 picks grey with a random low alpha; height, if not null, is a surface the ripple stays on;
   growth is added to its size each frame. Returns the particle, or 0. */
S_467288 *particle_spawn_ripple(Vec4 *pos, s32 height, s32 color, f32 size, f32 growth) {
    S_467288 *particle = particle_alloc(45);
    if (particle != 0) {
        S_467288_Sub *data;
        f32 angle;
        f32 speed;
        s32 rgba;

        particle->unk10 = *pos;
        if (color == -1) {
            rgba = ((rand_below(6) + 20) << 24) | 0x808080;
        } else {
            rgba = color;
        }
        particle->unk04 = rgba;
        particle->unk09 = 33;
        particle->unk03 = 72;
        particle->unk01 = 1;
        data = &particle->sub;
        particle->unk02 = *ripple_textures[0];
        particle->unk08 = func_0013D3E0();
        particle->unk0A = 4;
        particle->unk0C = size * 210000.0f;
        angle = rand_angle();
        speed = rand_range(0.0015f, 0.0025f);
        particle->sub.unk00 = fast_cos(angle) * speed;
        data->unk04 = fast_sin(angle) * speed;
        data->unk14 = height;
        data->unk10 = growth;
        data->unk08 = 0;
    }
    return particle;
}
/* localdecomp:end func_L01_0046A938 */

/* localdecomp:start func_L01_0046AA88 */
typedef struct {
    Vec4 vel;
    f32 growth;
    f32 *surface_height;
} RippleData;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    RippleData q;
} RippleParticle;

__asm__(".extern D_L01_001D7F30, 4");
extern f32 ripple_surface_lift;
extern void particle_free(Obj *);

/* Update of the water ripple (particle type 0x2D): moves and grows it, holds it just above the
   surface if it has one, takes 1 off its alpha every 4 frames and frees it when the alpha is
   gone or it leaves the 2 to 1021 range on any axis. */
void particle_ripple_update(RippleParticle *particle) {
    RippleData *data = &particle->q;
    vec_add_ab(&particle->pos, &particle->pos, &data->vel);
    if (particle->pos.x < 2.0f || particle->pos.x > 1021.0f || particle->pos.y < 2.0f || particle->pos.y > 1021.0f || particle->pos.z < 2.0f || particle->pos.z > 1021.0f) {
        particle_free((Obj *)particle);
        return;
    }
    particle->size += data->growth;
    particle->roll++;
    if (data->surface_height != 0) {
        particle->pos.z = *data->surface_height + ripple_surface_lift;
    }
    particle->life--;
    if (particle->life == 0) {
        particle->color += 0xFF000000;
        particle->life = 4;
    }
    if ((particle->color & 0xFF000000) == 0) {
        particle_free((Obj *)particle);
    }
}
/* localdecomp:end func_L01_0046AA88 */

/* localdecomp:start func_L01_0046ABC0 */
extern S_467288 *particle_alloc(s32 size);


extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern u8 *spinning_puff_textures[];

/* Spawns particle type 0x2E at pos, moving by dir each frame, with a random starting roll, grey
   at a random alpha of 38 to 47. surface_height is the height it snaps to when close; spin is
   its roll speed. Returns the particle, or 0. */
u8 *particle_spawn_spinning_puff(s128_467510 *pos, s128_467510 *dir, int surface_height, f32 size, f32 spin) {
    u8 *particle = ((u8 * (*)(s32))particle_alloc)(46);
    P_467510 *data;

    if (particle != 0) {
        *(s128_467510 *)(particle + 0x10) = *pos;
        data = (P_467510 *)(particle + 0x20);
        *(u32 *)(particle + 4) = ((rand_below(10) + 38) << 24) | 0x808080;
        particle[9] = 33;
        particle[3] = 72;
        particle[1] = 1;
        particle[2] = *spinning_puff_textures[0];
        *(s16 *)(particle + 10) = 5;
        *(f32 *)(particle + 12) = size * 210000.0f;
        data->q0 = *dir;
        data->f10 = rand_range(0.0f, 256.0f);
        particle[8] = (int)data->f10;
        data->f14 = spin;
        data->f18 = surface_height;
    }
    return particle;
}
/* localdecomp:end func_L01_0046ABC0 */

/* localdecomp:start func_L01_0046ACD0 */
typedef struct {
    Vec4 vel;
    f32 roll_angle;
    f32 spin;
    f32 *surface_height;
} SpinningPuffData;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    SpinningPuffData q;
} SpinningPuffParticle;

extern void particle_free(Obj *);

/* Update of particle type 0x2E: moves and grows it while its spin slowly dies down, snaps it
   just above the surface when within 0.2 of it, fades its alpha and frees it when the alpha is
   gone. */
void particle_spinning_puff_update(SpinningPuffParticle *particle) {
    SpinningPuffData *data = &particle->q;
    f32 surface_z;
    vec_add_ab(&particle->pos, &particle->pos, &data->vel);
    particle->size += 5880.0f;
    data->spin = data->spin * 0.98f;
    data->roll_angle = data->roll_angle + data->spin;
    particle->roll = (s32)data->roll_angle;
    if (data->surface_height != 0) {
        surface_z = *data->surface_height;
        if (fabs_asm(particle->pos.z - surface_z) < 0.2f) {
            particle->pos.z = surface_z + 0.02f;
        }
    }
    particle->life--;
    if (particle->life == 0) {
        particle->color += 0xFF000000;
        particle->life = 1;
    }
    if ((particle->color & 0xFF000000) == 0) {
        particle_free((Obj *)particle);
    }
}
/* localdecomp:end func_L01_0046ACD0 */

/* localdecomp:start func_L01_0046ADE0 */
extern S_467288 *particle_alloc(s32 size);

extern u8 *fading_puff_textures[];
extern s32 rand_below(s32);

/* Spawns particle type 0x2F at a, moving by b each frame, grey at a random alpha of 40 to 47 and
   with a random roll. Returns the particle, or 0. */
u8 *particle_spawn_fading_puff(u128_t *pos, u128_t *velocity, f32 size) {
    u8 *particle;

    particle = ((u8 * (*)(s32))particle_alloc)(47);
    if (particle != 0) {
        *(u128_t *)(particle + 16) = *pos;
        *(u32 *)(particle + 4) = ((rand_below(8) + 40) << 24) | 0x808080;
        particle[9] = 34;
        particle[3] = 72;
        particle[1] = 0;
        particle[2] = *fading_puff_textures[0];
        *(f32 *)(particle + 12) = size;
        *(u128_t *)(particle + 32) = *velocity;
        particle[8] = rand_below(256);
    }
    return particle;
}
/* localdecomp:end func_L01_0046ADE0 */

/* localdecomp:start func_L01_0046AE98 */
typedef struct {
    Vec4 vel;
    u8 spin;
} FadingPuffData;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    FadingPuffData q;
} FadingPuffParticle;

extern void vec_scale(void *, void *, f32);
extern void particle_free(Obj *);

/* Update of particle type 0x2F: slows it, moves and grows it, takes 2 off its alpha each frame
   and frees it once the alpha wraps below zero. */
void particle_fading_puff_update(FadingPuffParticle *particle) {
    FadingPuffData *data = &particle->q;
    vec_scale(data, data, 0.975f);
    vec_add_ab(&particle->pos, &particle->pos, &data->vel);
    particle->size += 14700.0f;
    particle->roll += data->spin;
    particle->color += 0xFE000000;
    if (particle->color < 0) {
        particle_free((Obj *)particle);
    }
}
/* localdecomp:end func_L01_0046AE98 */

LINKER_REMNANT("asm/levels", func_L01_0046AF30);

/* localdecomp:start func_L01_0046AF38 */
typedef struct {
    Vec4 vel;
    f32 blend_rate;
    s32 i14;
    s32 i18;
    u8 spin;
} ColorPulseData;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    ColorPulseData q;
} ColorPulseParticle;

extern s32 colour_lerp(s32, s32, f32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);

/* Update of particle type 0x30: rolls and moves it, blends its color between two values
   according to |life x rate - 1|, and frees it when its timer runs out. */
void particle_color_pulse_update(ColorPulseParticle *particle) {
    ColorPulseData *data = &particle->q;
    particle->roll += data->spin;
    vec_add_ab(&particle->pos, &particle->pos, &data->vel);
    particle->color = colour_lerp(data->i18, data->i14, fabs_asm((f32)particle->life * data->blend_rate - 1.0f));
    if (timer_tick_short(&particle->life) != 0) {
        particle_free((Obj *)particle);
    }
}
/* localdecomp:end func_L01_0046AF38 */

LINKER_REMNANT("asm/levels", func_L01_0046AFD0);

/* localdecomp:start func_L01_0046AFD8 */
typedef struct {
    f32 x, y, z;
    s32 skip_moby;
} StreakData;

typedef struct {
    u8 pad0[0xA];
    s16 life;
    f32 size;
    Vec4 pos;
    Vec4 other_end;
    StreakData q;
} StreakParticle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);
extern int coll_line(void *, void *, int, int, int);
extern Vec4 coll_hit_point_l01_0046AFD8;
/* Update of particle type 0x31, a particle with two ends (probably a streak): moves both, frees
   it when its timer runs out, and when the line between them hits the world puts one end on the
   hit point so it dies on the next tick. */
void particle_two_point_streak_update(StreakParticle *particle) {
    StreakData *data = &particle->q;
    Vec4 *other_end = &particle->other_end;
    Vec4 *head = &particle->pos;
    Vec4 step;

    step.x = data->x;
    step.y = data->y;
    step.z = data->z;
    step.w = 0.0f;
    vec_add_ab(head, head, &step);
    vec_add_ab(other_end, other_end, &step);
    if (timer_tick_short(&particle->life) != 0) {
        particle_free((Obj *)particle);
    } else if (coll_line(other_end, head, 0x10, data->skip_moby, 0) != 0) {
        *head = coll_hit_point_l01_0046AFD8;
        particle->life = 0;
    }
}
/* localdecomp:end func_L01_0046AFD8 */

/* localdecomp:start func_L01_0046B0B8 */
typedef struct {
    f32 x, y, z, w;
    f32 floor;
    u8 increment;
    u8 pad[3];
    f32 gravity;
} DelayedGravityMotion;
typedef struct {
    u8 a, b, c, d;
    s32 color;
    u8 angle, unused;
    s16 life;
    f32 size;
    vu0_v4 pos;
    DelayedGravityMotion motion;
} DelayedGravityParticle;
extern u8 *delayed_gravity_textures[];
extern f32 delayed_gravity_growth_scale;
__asm__(".extern D_L01_001D7F34, 4");
extern s32 timer_tick_short(s16 *);

/* Update of particle type 0x32: moves and rolls it, starts applying gravity once its timer has
   run out, grows it when it uses the first texture of its list, and frees it below the floor
   height. */
void particle_delayed_gravity_update(DelayedGravityParticle *particle)
{
    DelayedGravityMotion *motion = &particle->motion;
    if (timer_tick_short(&particle->life)) {
        motion->z -= motion->gravity;
    }
    vec_add_ab(&particle->pos, &particle->pos, motion);
    particle->angle += motion->increment;
    if (particle->c == delayed_gravity_textures[0][0]) {
        particle->size += delayed_gravity_growth_scale * 0.020000001f * 210000.0f;
    }
    if (particle->pos.z < motion->floor) {
        particle_free((Obj *)particle);
    }
}
/* localdecomp:end func_L01_0046B0B8 */

LINKER_REMNANT("asm/levels", func_L01_0046B190);

/* localdecomp:start func_L01_0046B198 */
extern void vec3_scale_in_place(void *, void *, f32);

/* Update of particle type 0x33: damps its velocity while it rises a little faster each frame,
   takes 2 off its alpha, and frees it when the alpha leaves 1 to 0x5F or its timer runs out.
   Otherwise rolls it and eases its size toward 210000. */
void particle_rising_fade_update(u8 *particle)
{
    vu0_v4 position;
    vu0_q qa;
    vu0_q qb;
    vu0_q qr;
    u32 rgba;
    f32 *velocity = (f32 *)(particle + 0x20);

    vec3_scale_in_place(&position, velocity, 0.95f);
    velocity[2] += 0.002f;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(particle + 0x10)));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(particle + 0x20)));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(particle + 0x10)) : "j"(qr));
    __asm__("sqc2 %1, %0" : "=m"(position) : "j"(qr));
    rgba = *(u32 *)(particle + 4) + 0xFE000000;
    *(u32 *)(particle + 4) = rgba;
    if ((rgba & 0xFF000000) - 1 > 0x5EFFFFFF || timer_tick_short((s16 *)(particle + 0xA)) != 0) {
        particle_free((Obj *)particle);
    } else {
        f32 size = *(f32 *)(particle + 0xC);
        particle[8]++;
        *(f32 *)(particle + 0xC) = size + (210000.0f - size) * 0.07f;
    }
}
/* localdecomp:end func_L01_0046B198 */

/* localdecomp:start func_L01_0046B288 */
typedef struct {
    f32 start_size;
    f32 end_size;
    s32 start_color;
    s32 end_color;
    f32 inv_life;
} GasCloudData;

typedef struct {
    u8 b0, b1, b2, b3;
    s32 color;
    u8 roll, b9;
    s16 life;
    f32 size;
    u128_t v10;
    GasCloudData q;
} GasCloudParticle;

extern S_467288 *particle_alloc(s32 size);
extern u8 *gas_cloud_textures[];
extern s32 rand_below(s32);

/* Spawns a gas cloud (particle type 0x34) just above pos that does not move; its update lerps
   from color and size to end_color and end_size over life frames. Returns the particle, or 0. */
GasCloudParticle *particle_spawn_gas_cloud(u128_t *pos, s32 color, s32 end_color, s32 life, f32 size, f32 end_size) {
    GasCloudParticle *particle = ((GasCloudParticle * (*)(s32))particle_alloc)(0x34);
    GasCloudData *data;
    if (particle != 0) {
        particle->v10 = *pos;
        particle->b3 = 0x44;
        particle->b9 = 0x22;
        particle->b1 = 1;
        particle->color = color;
        ((f32 *)&particle->v10)[2] += 0.05f;
        particle->b2 = *gas_cloud_textures[0];
        particle->life = life;
        particle->size = size * 210000.0f;
        data = &particle->q;
        particle->roll = rand_below(255);
        data->start_color = color;
        data->end_color = end_color;
        data->start_size = size;
        data->end_size = end_size;
        data->inv_life = 1.0f / (f32)life;
    }
    return particle;
}
/* localdecomp:end func_L01_0046B288 */

/* localdecomp:start func_L01_0046B3A8 */


extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);
extern void vec_copy_unless_flag(void *, void *);
extern s32 colour_lerp(s32, s32, f32);

/* Update of the gas cloud (particle type 0x34): frees it when its timer runs out, else carries
   it with any moving platform and lerps its size and color by the share of life left. */
void particle_update_gas_cloud(Obj *particle) {
    Sub *data;
    f32 life_left;

    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
        return;
    }
    data = &particle->sub;
    vec_copy_unless_flag(particle->vec, particle->vec);
    life_left = particle->timer * data->scale;
    particle->result = colour_lerp(data->a, data->b, life_left);
    /* t goes from 1 to 0, so target is the starting size and base the final one. */
    particle->out = ((particle->sub.target - data->base) * life_left + data->base) * 210000.0f;
}
/* localdecomp:end func_L01_0046B3A8 */

/* localdecomp:start func_L01_0046B458 */
extern S_467288 *particle_alloc(s32 size);

extern u8 *sparkle_textures[];
extern s32 rand_below(s32);

#define U8(p, o) (*(u8 *)((p) + (o)))
#define S16(p, o) (*(s16 *)((p) + (o)))
#define S32(p, o) (*(s32 *)((p) + (o)))
#define F32(p, o) (*(f32 *)((p) + (o)))

/* Spawns a sparkle (particle type 0x35) that goes from start_size at full alpha toward size and
   alpha 0. roll_mode picks the starting roll (0: none, 1: 32, else random), spin is added each
   frame, gravity comes off the vertical speed; a non-zero carry lets moving platforms carry it.
   Returns the particle, or 0. */
u8 *particle_spawn_sparkle(s128 *pos, s32 life, s32 color, s32 roll_mode, s32 spin, f32 *velocity, s32 carry, f32 size, f32 start_size, f32 gravity) {
    u8 *particle;
    u8 *data;
    f32 *data_velocity;
    u8 texture;

    particle = ((u8 * (*)(s32))particle_alloc)(53);
    if (particle != 0) {
        data = particle + 32;
        *(s128 *)(particle + 16) = *pos;
        F32(particle, 28) = (f32)carry;
        F32(particle, 24) += 0.05f;
        U8(particle, 3) = 72;
        S32(particle, 4) = color;
        U8(particle, 9) = 32;
        U8(particle, 1) = 0;
        texture = *sparkle_textures[0];
        S16(particle, 10) = life;
        U8(particle, 2) = texture;
        F32(particle, 12) = size * 210000.0f;
        if (roll_mode == 0) {
            U8(particle, 8) = 0;
        } else if (roll_mode == 1) {
            U8(particle, 8) = 32;
        } else {
            U8(particle, 8) = rand_below(255);
        }
        F32(data, 0) = F32(particle, 12);
        S16(data, 8) = life;
        F32(data, 4) = start_size * 210000.0f;
        U8(data, 10) = spin;
        U8(data, 11) = color >> 24;
        F32(data, 24) = gravity;
        data_velocity = (f32 *)(data + 12);
        data_velocity[0] = velocity[0];
        data_velocity[1] = velocity[1];
        data_velocity[2] = velocity[2];
    }
    return particle;
}
/* localdecomp:end func_L01_0046B458 */

/* localdecomp:start func_L01_0046B5F0 */
typedef struct {
    f32 end_size;
    f32 start_size;
    s16 total_life;
    u8 spin;
    u8 start_alpha;
    f32 velocity[3];
    f32 gravity;
} SparkleData;
typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 pad9;
    s16 life;
    f32 size;
    Vec4 pos;
    SparkleData sub;
} SparkleParticle;

extern void particle_free(Obj *);
extern s32 timer_tick_short(s16 *);
extern void vec_copy_unless_flag(void *, void *);

/* Copies three floats into the x, y and z of out and sets its w to 0. */
static __inline__ void vcopy3_0046B5F0(Vec4 *out, f32 *in) {
    out->x = in[0];
    out->y = in[1];
    out->z = in[2];
    out->w = 0.0f;
}

/* Update of the sparkle (particle type 0x35): over the first 5 frames goes from its starting
   size to halfway and its alpha to half, then on to the final size and alpha 0. Moves it with
   gravity and frees it outside the 2 to 1021 range or when its timer runs out. */
void particle_sparkle_update(SparkleParticle *particle) {
    SparkleData *data = &particle->sub;
    s32 age;
    s32 alpha;
    s32 base_alpha;
    s32 half_alpha;
    f32 blend;
    Vec4 step;

    particle->roll += data->spin;
    age = data->total_life - particle->life;
    if (age < 6) {
        blend = (f32)age / 5.0f;
        particle->size = data->start_size + ((data->end_size + data->start_size) * 0.5f - data->start_size) * blend;
        half_alpha = data->start_alpha >> 1;
        base_alpha = data->start_alpha;
        alpha = (s32)((f32)base_alpha + (f32)(half_alpha - base_alpha) * blend);
    } else {
        blend = (f32)particle->life / (f32)(data->total_life - 6);
        particle->size = data->end_size + ((data->end_size + data->start_size) * 0.5f - data->end_size) * blend;
        alpha = (s32)((f32)(data->start_alpha >> 1) * blend + 0.0f);
    }
    particle->color = (alpha << 24) | (particle->color & 0xFFFFFF);
    vcopy3_0046B5F0(&step, data->velocity);
    vec_add_ba(&particle->pos, &particle->pos, &step);
    data->velocity[2] -= data->gravity;
    if (particle->pos.w != step.w) {
        if (particle->pos.w == 2.0f) {
            vec_copy_unless_flag(&particle->pos, &particle->pos);
        }
        particle->pos.w = 2.0f;
    }
    if (particle->pos.x < 2.0f || particle->pos.x > 1021.0f || particle->pos.y < 2.0f || particle->pos.y > 1021.0f || particle->pos.z < 2.0f || particle->pos.z > 1021.0f) {
        particle_free((Obj *)particle);
        return;
    }
    if (timer_tick_short(&particle->life) != 0) {
        particle_free((Obj *)particle);
    }
}
/* localdecomp:end func_L01_0046B5F0 */

LINKER_REMNANT("asm/levels", func_L01_0046B890);

/* localdecomp:start func_L01_0046B898 */
extern u8 ball_touched_mobys[];
extern void func_L01_00477888_0046B898(s32 a0, f32 *a1, f32 *a2, void *a3, f32 f12, f32 f13);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);
extern s32 colour_from_floats(f32 a, f32 b, f32 c, f32 d);
extern s32 ball_damage_0046B898(void *, s32, void *, s32, f32);
extern void blast_damage_apply(s32 a0, void *a1, void *a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 stack0, f32 f12, f32 f13, f32 f14);
/* Update of particle type 0x36: advances a parameter and passes it with the position to
   func_L01_00477888, fades it over its last 6 frames, damages what it touches (ignoring its
   owner) and applies a blast there. */
void particle_damage_blast_update(u8 *particle) {
    u8 *data = particle + 0x20;
    u8 *pos = particle + 0x10;
    s32 hit;
    f32 frames_left;
    f32 old_pos[4] __attribute__((aligned(16)));
    f32 blast_pos[4] __attribute__((aligned(16)));
    f32 loc30;
    f32 loc34;
    *(u128_t *)old_pos = *(u128_t *)pos;
    *(f32 *)(data + 4) = *(f32 *)(data + 4) + *(f32 *)(data + 8);
    func_L01_00477888_0046B898(*(s32 *)(particle + 0x20), &loc30, &loc34, pos, *(f32 *)(data + 4), *(f32 *)(data + 0xC));
    if (timer_tick_short((s16 *)(particle + 0xA)) != 0) {
        particle_free((Obj *)particle);
        return;
    }
    frames_left = (f32)*(s16 *)(particle + 0xA);
    if (frames_left < 6.25f) {
        *(s32 *)(particle + 4) = colour_from_floats(0.7f, 0.7f, 0.7f, frames_left * 0.08f / 6.25f);
    }
    hit = ball_damage_0046B898(pos, 0x10, (void *)*(s32 *)(data + 0x14), 0, 0.15f);
    *(u128_t *)blast_pos = *(u128_t *)pos;
    blast_damage_apply(*(s32 *)(data + 0x14), blast_pos, ball_touched_mobys, hit, 0, 0x01010001, 2, 1, -1, 2.0f, 1.0f, 1.0f);
}
/* localdecomp:end func_L01_0046B898 */

/* localdecomp:start func_L01_0046B9E8 */
typedef struct {
    u8 *moby;
    s32 point;
    s32 moby_class;
    f32 width;
} MobyStripData;

typedef struct {
    u8 b0, b1, b2, b3;
    s32 c4;
    u8 b8, b9;
    s16 hA;
    s32 iC;
    u128_t v10;
    u128_t v20;
    MobyStripData q;
} MobyStripParticle;

extern u8 *moby_strip_textures[];
extern void moby_point_position(void *, s32, void *);

/* Spawns particle type 0x37, a two-ended strip that starts at one of the moby's points (or its
   position when point is 0 or less), with a color and width for each end. Returns the particle,
   or 0. */
MobyStripParticle *particle_spawn_moby_strip(u8 *moby, s32 point, s32 color, f32 width, s32 tail_color, f32 tail_width) {
    MobyStripParticle *particle = ((MobyStripParticle * (*)(s32))particle_alloc)(0x37);
    MobyStripData *data;
    if (particle != 0) {
        particle->c4 = color;
        particle->iC = tail_color;
        particle->b9 = 0x20;
        particle->b3 = 0x48;
        particle->b1 = 3;
        particle->b2 = *moby_strip_textures[0];
        if (point > 0) {
            moby_point_position(moby, point, &particle->v10);
        } else {
            particle->v10 = *(u128_t *)(moby + 0x10);
        }
        particle->v20 = particle->v10;
        ((f32 *)particle)[7] = width;
        ((f32 *)particle)[11] = tail_width;
        data = &particle->q;
        data->moby = moby;
        data->moby_class = *(s16 *)(moby + 0xAA);
        data->point = point;
        data->width = width;
    }
    return particle;
}
/* localdecomp:end func_L01_0046B9E8 */

/* localdecomp:start func_L01_0046BAE0 */
#include "vu0.h"

typedef struct {
    u8 *moby;
    s32 point;
    s32 moby_class;
    f32 width;
} Q_0046BAE0;
typedef struct {
    u8 pad[0x10];
    vu0_v4 pos;
    vu0_v4 tail;
    Q_0046BAE0 q;
} T_0046BAE0;

extern void particle_free(Obj *);
extern f32 rand_range(f32, f32);
extern void moby_point_position(void *, s32, void *);
extern f32 vec_distance(void *, void *);
extern void vec_set_length(void *, void *, f32);

/* Update of particle type 0x37: keeps the head on the moby's point with a flickering width and
   drags the tail behind it, never more than 1.5 units away. Frees it when the moby is gone or
   has changed class. */
void particle_moby_strip_update(T_0046BAE0 *particle) {
    Q_0046BAE0 *data = &particle->q;
    u8 *moby = data->moby;
    vu0_v4 offset;
    f32 width;
    f32 tail_width;
    vu0_v4 *head;

    if (moby == 0 || *(s16 *)(moby + 0xAA) != data->moby_class || moby[0x20] == 0xFE || moby[0x20] == 0xFD) {
        particle_free((Obj *)particle);
        return;
    }
    head = &particle->pos;
    width = data->width * rand_range(0.5f, 1.0f);
    tail_width = particle->tail.w;
    offset = particle->pos;
    if (data->point > 0) {
        moby_point_position(data->moby, data->point, head);
    } else {
        particle->pos = ((T_0046BAE0 *)data->moby)->pos;
    }
    if (vec_distance(head, &particle->tail) > 1.5f) {
        vec_sub_ba(&offset, &offset, &particle->pos);
        vec_set_length(&offset, &offset, 1.5f);
        vec_add_ab(&particle->tail, &particle->pos, &offset);
    }
    particle->pos.w = width;
    particle->tail.w = tail_width;
}
/* localdecomp:end func_L01_0046BAE0 */

LINKER_REMNANT("asm/levels", func_L01_0046BC10);

/* localdecomp:start func_L01_0046BC18 */
typedef struct {
    u8 b0, b1, b2, b3;
    u8 b4, b5, b6, b7;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    Vec4 pos;
    Vec4 vel;
} DarkeningPuffParticle;

extern void vec_scale(void *, void *, f32);
extern void particle_free(Obj *);

/* Update of particle type 0x38: slows, moves and grows it, darkens its grey color by 4 each
   frame and frees it when the color reaches 0. */
void particle_darkening_puff_update(DarkeningPuffParticle *particle) {
    s32 grey;
    vec_scale(&particle->vel, &particle->vel, 0.975f);
    vec_add_ab(&particle->pos, &particle->pos, &particle->vel);
    particle->fC += 6300.0f;
    grey = particle->b4 - 4;
    if (grey <= 0) {
        particle_free((Obj *)particle);
    } else {
        *(s32 *)&particle->b4 = 0x60000000 | (grey << 16) | (grey << 8) | grey;
    }
}
/* localdecomp:end func_L01_0046BC18 */

/* localdecomp:start func_L01_0046BCB0 */
typedef struct {
    Vec4 vel;
    f32 roll_angle;
    f32 spin;
} SpinningFadeData;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    SpinningFadeData q;
} SpinningFadeParticle;

extern void particle_free(Obj *);

/* Update of particle type 0x39: moves and grows it with a decaying spin, and sets its alpha from
   the frames left, so it fades in from 128 frames and out below 64. */
void particle_spinning_fade_update(SpinningFadeParticle *particle) {
    SpinningFadeData *data = &particle->q;
    s32 life_left;
    vec_add_ab(&particle->pos, &particle->pos, &data->vel);
    particle->size += 5880.0f;
    data->spin = data->spin * 0.98f;
    data->roll_angle = data->roll_angle + data->spin;
    particle->roll = (s32)data->roll_angle;
    particle->life--;
    if (particle->life <= 0) {
        particle_free((Obj *)particle);
    }
    life_left = particle->life;
    if (life_left > 0x40) {
        particle->color = ((0x80 - life_left) << 24) | 0x808080;
    } else {
        particle->color = (life_left << 24) | 0x808080;
    }
}
/* localdecomp:end func_L01_0046BCB0 */

/* localdecomp:start func_L01_0046BD88 */
typedef struct {
    u8 velocity[16];
    u8 kind, warmup_frames, emit_frames, sparks_per_frame, state, spark_life, alpha, c17;
    s32 attacker;
    f32 damage;
} FireVentData;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 color;
    u8 roll, b9;
    s16 life;
    f32 size;
    s128 pos;
    FireVentData sub;
} FireVentParticle;

extern S_467288 *particle_alloc_0046BD88(s32 size);
extern s32 func_0013D3E0(void);
extern u8 *fire_vent_textures_0046BD88[];
extern f32 func_L01_004439C0_0046BD88(f32, f32);
extern f32 func_L01_00443A78_0046BD88(void);
extern void func_L01_00443E10_0046BD88(void *, f32, f32, f32);

/* Spawns particle type 0x3A, a fire vent or one of its sparks. Kind 0 or 1 is the vent, which
   warms up, then throws sparks (kind 1 skips that); kind 2 is a spark thrown almost straight up.
   attacker and damage are used when the vent burns the hero. Returns the particle, or 0. */
u8 *particle_spawn_fire_vent(void *pos, u8 kind, u8 warmup_frames, u8 emit_frames, u8 sparks_per_frame, u8 spark_life, s32 attacker, f32 damage, f32 speed_scale) {
    FireVentParticle *particle = (FireVentParticle *)particle_alloc_0046BD88(0x3A);
    if (particle != 0) {
        f32 speed, yaw;
        s32 alpha;
        s32 mode;
        FireVentData *data;

        particle->pos = *(s128 *)pos;
        data = &particle->sub;
        particle->b9 = 0x70;
        particle->b3 = 0x44;
        particle->b1 = 0;
        particle->b2 = fire_vent_textures_0046BD88[0][func_0013D3E0() & 7];
        particle->size = 21000.0f;
        particle->roll = func_0013D3E0();
        data->kind = kind;
        data->emit_frames = emit_frames;
        data->sparks_per_frame = sparks_per_frame;
        data->attacker = attacker;
        data->damage = damage;
        data->warmup_frames = warmup_frames;
        data->spark_life = spark_life;
        mode = data->kind;
        switch (mode) {
        case 0:
        case 1:
            particle->life = warmup_frames;
            particle->color = 0xFF808080;
            data->state = 0;
            break;
        case 2:
            speed = func_L01_004439C0_0046BD88(3.0f, 9.0f) * speed_scale * 0.020000001f;
            yaw = func_L01_00443A78_0046BD88();
            func_L01_00443E10_0046BD88(data->velocity, speed, yaw, func_L01_004439C0_0046BD88(1.3439035f, 1.7976891f));
            particle->size = 42000.0f;
            alpha = (func_0013D3E0() & 0x1F) + 0x10;
            data->alpha = alpha;
            particle->color = (data->alpha << 24) | 0x808080;
            particle->life = spark_life;
            data->state = mode;
            break;
        }
    }
    return (u8 *)particle;
}
/* localdecomp:end func_L01_0046BD88 */

/* localdecomp:start func_L01_0046BF78 */
extern s32 colour_lerp(s32, s32, f32);
extern void vec_jitter(void *, f32);
extern u8 *particle_spawn_fire_vent(void *, u8, u8, u8, u8, u8, s32, f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void damage_queue_add(s32, s32, s32, void *, void *, f32);
extern s32 func_0013D3E0(void);
extern Vec4 hero_position;
extern u8 *fire_vent_textures[];
extern u8 *particle_array;

/* Update of particle type 0x3A. State 0 warms up the vent, state 1 throws sparks and damages the
   hero when close, pushing him away, and state 2 is a spark: it moves, changes color, grows then
   shrinks, and flickers between 8 textures. */
void particle_fire_vent_update(u8 *particle)
{
    u8 *data = particle + 0x20;
    u8 *hero_data;
    u8 *hero_pos;
    vu0_v4 vec;
    f32 age_fraction;
    f32 spark_scale;
    s32 i;
    s32 random;

    switch (data[0x14]) {
    case 0:
        *(s32 *)(particle + 4) = colour_lerp(0xFF4080FF, 0, ((f32)data[0x11] - (f32)*(s16 *)(particle + 0xA)) / (f32)data[0x11]);
        if (timer_tick_short((s16 *)(particle + 0xA)) == 0) {
            return;
        }
        if (data[0x10] == 1) {
            particle_free((Obj *)particle);
            return;
        }
        data[0x14] = 1;
        *(s16 *)(particle + 0xA) = data[0x12];
        return;
    case 1:
        i = 0;
        if (data[0x13] != 0) {
            do {
                vec = *(vu0_v4 *)(particle + 0x10);
                vec_jitter(&vec, 0.05f);
                spark_scale = 1.0f;
                if (*(s16 *)(particle + 0xA) < 8) {
                    spark_scale = (f32)*(s16 *)(particle + 0xA) * 0.125f;
                }
                i++;
                particle_spawn_fire_vent(&vec, 2, data[0x11], data[0x12], data[0x13], data[0x15], *(s32 *)(data + 0x18), *(f32 *)(data + 0x1C), spark_scale);
            } while (i < data[0x13]);
        }
        if (timer_tick_short((s16 *)(particle + 0xA)) != 0) {
            particle_free((Obj *)particle);
        }
        if (vec_distance_xy(particle + 0x10, (u8 *)&hero_position) < 0.3f) {
            hero_pos = (u8 *)&hero_position;
            hero_data = hero_pos - 0x80;
            if (*(f32 *)(hero_data + 0x88) < *(f32 *)(particle + 0x18) + 1.2f) {
                vec_sub_ab(&vec, hero_pos, particle + 0x10);
                vec_set_length(&vec, &vec, 1.0f);
                vec.z = 1.0f;
                damage_queue_add(*(s32 *)(hero_data + 0x25C0), *(s32 *)(data + 0x18), 1, particle + 0x10, &vec, *(f32 *)(data + 0x1C));
            }
        }
        return;
    case 2:
        vec_add_ab(particle + 0x10, particle + 0x10, particle + 0x20);
        age_fraction = ((f32)data[0x15] - (f32)*(s16 *)(particle + 0xA)) / (f32)data[0x15];
        *(s32 *)(particle + 4) = colour_lerp((data[0x16] << 24) | 0x4060, 0x8FAFFF, age_fraction);
        if (age_fraction < 0.6f) {
            *(f32 *)(particle + 0xC) = *(f32 *)(particle + 0xC) + 10836.001f;
        } else {
            *(f32 *)(particle + 0xC) = *(f32 *)(particle + 0xC) - 20160.0f;
        }
        random = func_0013D3E0();
        particle[2] = fire_vent_textures[0][random & 7];
        if (((particle - particle_array) >> 6) & 1) {
            particle[8] = particle[8] + 1;
        } else {
            particle[8] = particle[8] - 1;
        }
        if (timer_tick_short((s16 *)(particle + 0xA)) != 0) {
            particle_free((Obj *)particle);
        }
        return;
    }
}
/* localdecomp:end func_L01_0046BF78 */

/* localdecomp:start func_L01_0046C2E8 */
typedef struct {
    Vec4 offset;
    s32 mode;
    u8 *anchor;
} StillData;

typedef struct {
    u8 b0, b1, b2, b3;
    s32 c4;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    u128_t v10;
    StillData q;
} StillParticle;

extern S_467288 *particle_alloc(s32 size);
extern u8 *hero_moby[];
extern u8 *particle_type_textures[];

/* Spawns a still particle (type 0x3B) at pos. In mode 1 it keeps its offset from the hero's body
   moby; blend_flag picks blend 0x44 over 0x48. Returns the particle, or 0. */
StillParticle *particle_spawn_still(u128_t *pos, s32 color, u8 roll, s32 texture_entry, s32 blend_flag, s32 life, s32 mode, u8 *anchor, f32 size) {
    StillParticle *particle = ((StillParticle * (*)(s32))particle_alloc)(0x3B);
    StillData *data;
    u8 *ratchet_moby;
    if (particle != 0) {
        data = &particle->q;
        data->anchor = anchor;
        data->mode = mode;
        /* The anchor passed in is replaced by the hero's body moby. */
        ratchet_moby = hero_moby[0];
        data->anchor = ratchet_moby;
        if (mode == 1) {
            if (ratchet_moby != 0) {
                vec_sub_ba(&data->offset, pos, ratchet_moby + 0x10);
            }
        }
        particle->v10 = *pos;
        particle->c4 = color;
        particle->b9 = 0x21;
        if (blend_flag != 0) {
            particle->b3 = 0x44;
        } else {
            particle->b3 = 0x48;
        }
        particle->b8 = roll;
        particle->fC = size * 210000.0f;
        particle->b1 = 0;
        particle->b2 = *particle_type_textures[texture_entry];
        particle->hA = life;
    }
    return particle;
}
/* localdecomp:end func_L01_0046C2E8 */

/* localdecomp:start func_L01_0046C418 */
#include "vu0.h"
/* Update of particle type 0x3B: in mode 1 keeps it at its stored offset from the hero, and frees
   it when its timer runs out. */
void particle_still_update(u8 *particle) {
    if (*(s32 *)(particle + 0x30) == 1) {
        vec_add_ba(particle + 0x10, &hero_position, particle + 0x20);
    }
    if (timer_tick_short((s16 *)(particle + 0xA))) {
        particle_free((Obj *)particle);
    }
}
/* localdecomp:end func_L01_0046C418 */

/* localdecomp:start func_L01_0046C470 */
extern S_467288 *particle_alloc(s32 size);



extern Vec4 hero_position;
extern u8 *sparkle_textures[];

/* Spawns a drifting particle (type 0x3C) with a constant velocity. In mode 1 it moves along with
   the hero. draw_distance is stored in steps of 32. Returns the particle, or 0. */
DriftParticle *particle_spawn_drift(Vec4 *pos, f32 *velocity, s32 color, s32 life, u8 roll, s32 mode, s32 draw_distance, s32 t3, f32 world_size) {
    DriftParticle *particle = ((DriftParticle * (*)(s32 size))particle_alloc)(60);
    if (particle != 0) {
        S_468DC0_Sub *data = &particle->sub;
        particle->unk10 = *pos;
        data->pos[0] = velocity[0];
        data->pos[1] = velocity[1];
        data->pos[2] = velocity[2];
        data->unk0C = t3;
        data->unk1C = mode;
        if (mode == 1) {
            Vec4 hero_pos = hero_position;
            data->off[0] = particle->unk10.x - hero_pos.x;
            data->off[1] = particle->unk10.y - hero_pos.y;
            data->off[2] = particle->unk10.z - hero_pos.z;
        }
        particle->unk04 = color;
        particle->unk09 = ((draw_distance >> 5) << 4) + 1;
        particle->unk03 = 72;
        particle->unk0C = world_size * 210000.0f;
        particle->unk08 = roll;
        particle->unk01 = 0;
        particle->unk02 = *sparkle_textures[0];
        particle->unk0A = life;
    }
    return particle;
}
/* localdecomp:end func_L01_0046C470 */

/* localdecomp:start func_L01_0046C5C8 */
extern Vec4 hero_position;
extern s32 colour_lerp(s32, s32, f32);

/* Update of the drifting particle (type 0x3C): adds its velocity (on top of the hero's movement
   in mode 1), frees it outside the 2 to 1021 range or when its timer runs out, and fades its
   alpha during the last 250 frames. */
void particle_drift_update(u8 *particle)
{
    f32 velocity[4] __attribute__((aligned(16)));
    f32 hero_pos[4] __attribute__((aligned(16)));
    u8 *data = particle + 0x20;
    s32 life;

    velocity[3] = 0.0f;
    velocity[0] = *(f32 *)(particle + 0x20);
    velocity[1] = *(f32 *)(data + 4);
    velocity[2] = *(f32 *)(data + 8);
    if (*(s32 *)(data + 0x1C) == 1) {
        *(u128_t *)hero_pos = *(u128_t *)&hero_position;
        *(f32 *)(particle + 0x10) = hero_pos[0] + *(f32 *)(data + 0x10);
        *(f32 *)(particle + 0x14) = hero_pos[1] + *(f32 *)(data + 0x14);
        *(f32 *)(particle + 0x18) = hero_pos[2] + *(f32 *)(data + 0x18);
        vec_add_ab(particle + 0x10, particle + 0x10, velocity);
        *(f32 *)(data + 0x10) = *(f32 *)(particle + 0x10) - hero_pos[0];
        *(f32 *)(data + 0x14) = *(f32 *)(particle + 0x14) - hero_pos[1];
        *(f32 *)(data + 0x18) = *(f32 *)(particle + 0x18) - hero_pos[2];
    } else {
        vec_add_ab(particle + 0x10, particle + 0x10, velocity);
    }
    if (*(f32 *)(particle + 0x10) < 2.0f || 1021.0f < *(f32 *)(particle + 0x10) ||
        *(f32 *)(particle + 0x14) < 2.0f || 1021.0f < *(f32 *)(particle + 0x14) ||
        *(f32 *)(particle + 0x18) < 2.0f || 1021.0f < *(f32 *)(particle + 0x18) ||
        timer_tick_short((s16 *)(particle + 0xA)) != 0) {
        particle_free((Obj *)particle);
        return;
    }
    life = *(s16 *)(particle + 0xA);
    if (life < 250) {
        *(s32 *)(particle + 4) = colour_lerp(*(s32 *)(particle + 4) & 0xFFFFFF, *(s32 *)(particle + 4), (f32)(life - 1) / (f32)life);
    }
}
/* localdecomp:end func_L01_0046C5C8 */

LINKER_REMNANT("asm/levels", func_L01_0046C788);

/* localdecomp:start func_L01_0046C790 */
typedef struct {
    u8 *moby;
    f32 alpha;
    f32 roll_turns;
    s16 frame;
    s16 point;
    f32 alpha_step;
    f32 camera_pull;
} PointGlowData;
typedef struct {
    u8 pad0[2];
    u8 b2;
    u8 pad3;
    s32 color;
    u8 roll;
    u8 pad9;
    s16 life;
    f32 size;
    Vec4 pos;
    PointGlowData sub;
} PointGlowParticle;

extern u8 *point_glow_textures[];
extern u8 camera_position_0046C790[];
extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);

/* Update of particle type 0x3D, a glow on a moby's point pulled toward the camera: eases its
   size toward 159600, cycles 16 texture entries, pulses its alpha and frees it when the alpha
   runs out, its timer ends or the moby is gone. */
void particle_point_glow_update(PointGlowParticle *particle) {
    PointGlowData *data;
    Vec4 point_pos;
    Vec4 to_camera;

    if (particle == 0) {
        return;
    }
    data = &particle->sub;
    if (timer_tick_short(&particle->life) != 0 || particle->sub.moby == 0 || (s8)particle->sub.moby[0x20] < 0) {
        particle_free((Obj *)particle);
        return;
    }
    data->frame = (data->frame + 1) & 0xF;
    if (particle->size < 159600.0f) {
        particle->size += 4788.0f;
        if (159600.0f < particle->size) {
            particle->size = 159600.0f;
        }
    } else if (159600.0f < particle->size) {
        particle->size -= 19152.0f;
        if (particle->size < 159600.0f) {
            particle->size = 159600.0f;
        }
    }
    data->roll_turns += 0.0012f;
    particle->roll = (s32)(data->roll_turns * 255.0f);
    particle->b2 = point_glow_textures[0][data->frame];
    if (particle->size <= 159600.0f || data->alpha_step > 0.0f) {
        data->alpha += data->alpha_step;
    }
    if (particle->size <= 159600.0f) {
        if (0.3f < data->alpha) {
            data->alpha_step = -data->alpha_step;
            data->alpha += data->alpha_step;
        } else if (data->alpha < 0.0f) {
            particle_free((Obj *)particle);
            return;
        }
    } else {
        if (0.15f < data->alpha) {
            data->alpha_step = -data->alpha_step;
            data->alpha += data->alpha_step;
        } else if (data->alpha < 0.0f) {
            particle_free((Obj *)particle);
            return;
        }
    }
    particle->color = (particle->color & 0xFFFFFF) + ((s32)(data->alpha * 256.0f) << 24);
    data->camera_pull += (1.0f - data->camera_pull) * 0.21000001f;
    moby_point_position(data->moby, data->point, &point_pos);
    vec_sub_ba(&to_camera, camera_position_0046C790, &point_pos);
    vec_set_length(&to_camera, &to_camera, data->camera_pull);
    vec_add_ab(&particle->pos, &point_pos, &to_camera);
}
/* localdecomp:end func_L01_0046C790 */

/* localdecomp:start func_L01_0046CA28 */
typedef struct {
    s16 fade_step;
    u8 kind;
    u8 carry;
} Q_0046CA28;

typedef struct {
    u8 b0, b1, b2, b3;
    s32 c4;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    u128_t v10;
    Q_0046CA28 q;
} T_0046CA28;

__asm__(".extern D_L01_001D7F38, 4");
extern f32 follow_sparkle_size;
extern S_467288 *particle_alloc(s32 size);
extern u8 *follow_sparkle_textures[];
extern s32 rand_below(s32);

/* Spawns a following sparkle (particle type 0x3E) that fades out over life frames. kind 1 does
   not fade and kind 2 follows a moby; a non-zero carry lets moving platforms carry it. Returns
   the particle, or 0. */
T_0046CA28 *particle_spawn_follow_sparkle(u128_t *pos, s32 life, s32 kind, s32 carry) {
    T_0046CA28 *particle = ((T_0046CA28 * (*)(s32))particle_alloc)(0x3E);
    Q_0046CA28 *data;
    if (particle != 0) {
        data = &particle->q;
        particle->v10 = *pos;
        particle->fC = 30000.0f;
        particle->c4 = 0x7F7F4040;
        particle->b9 = 0x44;
        particle->b3 = 0x48;
        particle->b1 = 0;
        follow_sparkle_size = 30000.0f;
        particle->b8 = rand_below(255);
        data->kind = kind;
        data->carry = carry;
        if (kind >= 2) {
            kind = 0;
        }
        particle->b2 = follow_sparkle_textures[0][kind];
        particle->hA = life;
        data->fade_step = (s32)(127.0f / (f32)life);
    }
    return particle;
}
/* localdecomp:end func_L01_0046CA28 */

/* localdecomp:start func_L01_0046CB28 */
typedef struct FollowSparkleParticle FollowSparkleParticle;
typedef struct {
    s16 fade_step;
    u8 kind;
    u8 carry;
    FollowSparkleParticle *target;
    char pad8[0x10 - 0x8];
    f32 offset[3];
} FollowSparkleData;
struct FollowSparkleParticle {
    u8 b0, b1, b2, b3;
    s32 c4;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    f32 pos[4];
    FollowSparkleData q;
};

__asm__(".extern D_L01_001D7F38_0046CB28, 4");
extern f32 follow_sparkle_size_0046CB28;
extern s32 game_mode_current_0046CB28;
extern void particle_free(Obj *);
extern void vec_copy_unless_flag_0046CB28(void *, void *);

/* Update of the following sparkle (particle type 0x3E): hides it in game mode 7, follows its
   moby in kind 2, fades its alpha (except kind 1) and carries it with moving platforms if asked. */
void particle_follow_sparkle_update(FollowSparkleParticle *particle) {
    FollowSparkleData *data = &particle->q;
    s32 alpha;

    if (data == 0) {
        return;
    }
    if (game_mode_current_0046CB28 == 7) {
        follow_sparkle_size_0046CB28 = particle->fC;
        particle->fC = 0.0f;
    } else {
        particle->fC = follow_sparkle_size_0046CB28;
    }
    if (data->kind != 1) {
        if (data->kind == 2) {
            FollowSparkleData *follow = &particle->q;
            particle->pos[0] = follow->target->pos[0] + follow->offset[0];
            particle->pos[1] = follow->target->pos[1] + follow->offset[1];
            particle->pos[2] = follow->target->pos[2] + follow->offset[2];
        }
        alpha = particle->c4 >> 24;
        alpha -= data->fade_step;
        if (alpha <= 0) {
            particle_free((Obj *)particle);
            return;
        }
        particle->c4 = (particle->c4 & 0xFFFFFF) | (alpha << 24);
    }
    if (data->carry != 0) {
        vec_copy_unless_flag_0046CB28(particle->pos, particle->pos);
    }
}
/* localdecomp:end func_L01_0046CB28 */

LINKER_REMNANT("asm/levels", func_L01_0046CC18);

/* localdecomp:start func_L01_0046CC20 */
extern void particle_free(Obj *);
extern s32 timer_tick_short(s16 *);
/* Update of particle type 0x3F: frees it when its timer runs out. */
void particle_timed_free_update(u8 *particle) {
    if (((s32 (*)(u8 *))timer_tick_short)(particle + 10)) {
        ((void (*)(u8 *))particle_free)(particle);
    }
}
/* localdecomp:end func_L01_0046CC20 */

/* localdecomp:start func_L01_0046CC58 */
typedef struct {
    u128_t velocity;
    f32 floor_height;
    f32 gravity;
    s32 end_color;
} BurstingEmberData;

typedef struct {
    u8 b0, b1, b2, b3;
    s32 c4;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    u128_t v10;
    BurstingEmberData q;
} BurstingEmberParticle;

extern u8 *bursting_ember_textures[];

/* Spawns particle type 0x40, a flying ember that bursts into a fire puff when it falls below
   floor_height. gravity applies once its timer runs out; end_color is the puff's. Uses a
   different draw flag within 80 units of the hero. Returns the particle, or 0. */
BurstingEmberParticle *particle_spawn_bursting_ember(u128_t *pos, u128_t *velocity, s32 life, f32 size, f32 floor_height, s32 color, s32 end_color, s32 blend_flag, f32 gravity) {
    BurstingEmberParticle *particle = ((BurstingEmberParticle * (*)(s32))particle_alloc)(0x40);
    BurstingEmberData *data;
    u128_t vel;
    f32 roll;
    if (particle != 0) {
        particle->v10 = *pos;
        data = &particle->q;
        if (vec_distance_xy(&hero_position, pos) < 80.0f) {
            particle->b9 = 0x31;
        } else {
            particle->b9 = 0x21;
        }
        if (blend_flag != 0) {
            particle->b3 = 0x48;
        } else {
            particle->b3 = 0x44;
        }
        particle->b1 = 0;
        particle->b2 = bursting_ember_textures[0][1];
        particle->c4 = color;
        particle->fC = size * 210000.0f;
        roll = rand_range(0.0f, 255.0f);
        particle->hA = life;
        particle->b8 = (s32)roll;
        vel = *velocity;
        data->end_color = end_color;
        data->floor_height = floor_height;
        data->gravity = gravity;
        data->velocity = vel;
    }
    return particle;
}
/* localdecomp:end func_L01_0046CC58 */

/* localdecomp:start func_L01_0046CDA8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_46CDA8;
extern s32 ember_big_burst_range;
__asm__(".extern D_L01_001D7F50, 4");
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void *particle_spawn_fire_puff(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
typedef struct { u8 pad[16]; V_46CDA8 pos, vel; } Particle_46CDA8;

/* Update of particle type 0x40: moves it, applies gravity once its timer has run out, and when
   it drops below its floor height replaces it with a fire puff thrown back up, now and then a
   much bigger and faster one. */
void particle_bursting_ember_update(u8 *particle)
{
    u8 *data = particle + 0x20;
    u8 *pos;

    if (timer_tick_short((s16 *)(particle + 0xA))) {
        *(f32 *)(data + 8) -= *(f32 *)(data + 0x14);
    }
    vec_add_ab(&((Particle_46CDA8 *)particle)->pos, &((Particle_46CDA8 *)particle)->pos, &((Particle_46CDA8 *)particle)->vel);
    pos = particle + 0x10;
    {
        f32 z = *(f32 *)(particle + 0x18);
        particle[8] += 2;
        if (z < *(f32 *)(data + 0x10)) {
            if (!rand_below(ember_big_burst_range - 1)) {
                *(f32 *)(particle + 0x18) = *(f32 *)(data + 0x10);
                *(f32 *)(particle + 0x20) *= rand_range(1.0f, 3.5f);
                *(f32 *)(data + 4) *= rand_range(1.0f, 3.5f);
                *(f32 *)(data + 8) *= rand_range(-1.0f, -1.5f);
                particle_spawn_fire_puff(pos, data, *(s32 *)(particle + 4), *(s32 *)(data + 0x18), rand_int(50, 100), 0, particle[2], particle[3], 0, *(f32 *)(particle + 0xC) * 0.5f);
            } else {
                *(f32 *)(particle + 0x18) = *(f32 *)(data + 0x10);
                *(f32 *)(particle + 0x20) += rand_range(-5.0f, 5.0f) * 0.020000001f;
                *(f32 *)(data + 4) += rand_range(-5.0f, 5.0f) * 0.020000001f;
                *(f32 *)(data + 8) *= rand_range(-0.5f, -1.0f);
                particle_spawn_fire_puff(pos, data, *(s32 *)(particle + 4), *(s32 *)(data + 0x18), rand_int(25, 50), 0, particle[2], particle[3], 0, *(f32 *)(particle + 0xC) * 0.25f);
            }
            particle_free((Obj *)particle);
        }
    }
}
/* localdecomp:end func_L01_0046CDA8 */

/* localdecomp:start func_L01_0046CFD8 */
typedef struct {
    f32 x, y, z;
    f32 gravity;
    f32 r, g, b, a;
} CoolingSparkData;

typedef struct {
    u8 pad0[4];
    u32 color;
    u8 roll;
    u8 pad9;
    s16 life;
    f32 size;
    Vec4 pos;
    CoolingSparkData q;
} CoolingSparkParticle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);
extern int coll_line(void *, void *, int, int, int);
extern s32 colour_from_floats_0046CFD8(f32, f32, f32, f32);
extern Vec4 coll_hit_point_l01_0046CFD8;

/* Update of particle type 0x41, probably a hot spark: shrinks it, moves it under gravity until
   it hits the world, where it stops and doubles in size, and dims red, green and blue at
   different rates. Frees it when it is used up. */
void particle_cooling_spark_update(CoolingSparkParticle *particle) {
    CoolingSparkData *data;
    Vec4 next_pos;

    if (particle == 0) {
        return;
    }
    data = &particle->q;
    data->a += 0.0f;
    particle->size += -120.00001f;
    vec_add_ab(&next_pos, &particle->pos, data);
    if (data->x != 0.0f || data->y != 0.0f || data->z != 0.0f) {
        if (coll_line(&particle->pos, &next_pos, 2, (int)particle, 0) != 0) {
            particle->pos = coll_hit_point_l01_0046CFD8;
            qzero(data);
            particle->size += particle->size;
        } else {
            particle->pos = next_pos;
            if (data->gravity != 0.0f) {
                data->z += data->gravity;
            } else {
                data->z += -0.009072f;
            }
        }
    }
    if (data->a <= 0.0f || timer_tick_short(&particle->life) != 0 || particle->size < 0.0f ||
        next_pos.x < 0.01f || next_pos.y < 0.01f || next_pos.z < 0.01f) {
        particle_free((Obj *)particle);
        return;
    }
    data->r += -0.012f;
    if (data->r < 0.0f) {
        data->r = 0.0f;
    }
    data->g += -0.036012f;
    if (data->g < 0.0f) {
        data->g = 0.0f;
    }
    data->b += -0.060000002f;
    if (data->b < 0.0f) {
        data->b = 0.0f;
    }
    data->a += 0.0f;
    if (data->a < 0.0f) {
        data->a = 0.0f;
    }
    particle->color = colour_from_floats_0046CFD8(data->r, data->g, data->b, data->a);
    particle->roll--;
}
/* localdecomp:end func_L01_0046CFD8 */

/* localdecomp:start func_L01_0046D250 */
extern S_467288 *particle_alloc(s32 size);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 func_0013D3E0(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern u8 *drifting_puff_textures[];

/* Spawns particle type 0x42 drifting slowly in a random direction across, with one of two
   textures; growth is added to its size each frame. color -1 picks grey with a random low alpha.
   Returns the particle, or 0. */
P_469BA0 *particle_spawn_drifting_puff(u128_469BA0 *pos, s32 color, f32 size, f32 growth) {
    P_469BA0 *particle = ((void * (*)(s32))particle_alloc)(66);
    DriftingPuffData *data;
    f32 angle;
    f32 speed;
    s32 rgba;

    if (particle != 0) {
        particle->v10 = *pos;
        if (color == -1) {
            rgba = ((rand_below(6) + 20) << 24) | 0x808080;
        } else {
            rgba = color;
        }
        particle->x4 = rgba;
        particle->b9 = 33;
        particle->b3 = 72;
        particle->b1 = 1;
        if (rand_below(256) & 1) {
            particle->b2 = drifting_puff_textures[0][0];
        } else {
            particle->b2 = drifting_puff_textures[0][1];
        }
        particle->b8 = func_0013D3E0();
        data = &particle->q;
        particle->hA = 4;
        particle->fC = size * 210000.0f;
        angle = rand_angle();
        speed = rand_range(0.0015f, 0.0025f);
        data->f0 = fast_cos(angle) * speed;
        data->f4 = fast_sin(angle) * speed;
        data->x8 = 0;
        data->f10 = growth;
    }
    return particle;
}
/* localdecomp:end func_L01_0046D250 */

/* localdecomp:start func_L01_0046D3B0 */
typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    Vec4 vel;
    f32 growth;
} DriftingPuffParticle;

extern void particle_free(Obj *);

/* Update of particle type 0x42: moves, rolls and grows it, takes 1 off its alpha every other
   frame and frees it when the alpha is gone. */
void particle_drifting_puff_update(DriftingPuffParticle *particle) {
    vec_add_ab(&particle->pos, &particle->pos, &particle->vel);
    particle->size += particle->growth;
    particle->roll++;
    particle->life--;
    if (particle->life == 0) {
        particle->color += 0xFF000000;
        particle->life = 2;
    }
    if ((particle->color & 0xFF000000) == 0) {
        particle_free((Obj *)particle);
    }
}
/* localdecomp:end func_L01_0046D3B0 */

/* localdecomp:start func_L01_0046D440 */
extern S_467288 *particle_alloc(s32 size);
extern u8 *orbit_trail_textures[];
extern s32 rand_below(s32);
/* Spawns particle type 0x43. Mode 0 is a trail piece that fades out over life frames; other
   modes are the light that leaves the trail. color is OR-ed into a fixed tint. Returns the
   particle, or 0. */
OrbitTrailParticle *particle_spawn_orbit_trail(s32 target, void *pos, s32 life, f32 angle_a, f32 angle_b, s32 mode, s32 color, f32 *velocity) {
    OrbitTrailParticle *particle;
    S_469D90_Q *data;
    particle = ((OrbitTrailParticle * (*)(s32))particle_alloc)(67);
    if (particle) {
        particle->x10 = *(s128 *)pos;
        data = &particle->q;
        data->target = target;
        data->x10 = angle_a;
        data->x14 = angle_b;
        particle->x1 = 0;
        particle->x4 = color | 0x409B9B00;
        particle->x9 = 68;
        particle->x3 = 72;
        particle->xC = 52500.0f;
        particle->x8 = rand_below(255);
        data->x1C = mode;
        data->x18 = 0;
        if (mode == 0) {
            particle->x2 = orbit_trail_textures[0][0];
        } else {
            particle->x2 = orbit_trail_textures[0][1];
        }
        if (mode == 0) {
            data->x1A = 127.0f / (f32)life;
        }
        if (velocity) {
            data->v[0] = velocity[0];
            data->v[1] = velocity[1];
            data->v[2] = velocity[2];
        }
        particle->xA = life;
    }
    return particle;
}
/* localdecomp:end func_L01_0046D440 */

/* localdecomp:start func_L01_0046D5A8 */
typedef struct {
    f32 f0, f4, f8;
    u8 *target;
    f32 angle, wobble_angle;
    s16 h18, fade_step, mode;
} OrbitTrailData;
extern s32 decrement_packed_countdown(u8 *, s32);
extern void matrix_from_angles(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 angle_add(f32, f32);

/* Update of particle type 0x43. A trail piece (mode 0) fades out, following its target if it has
   one. Otherwise it leaves a trail piece each frame, and in mode 1 circles its target on two
   combined orbits. */
void particle_orbit_trail_update(u8 *particle)
{
    OrbitTrailData *data;
    OrbitTrailParticle *trail;
    vu0_v4 offset;
    vu0_v4 wobble;
    vu0_v4 angles;
    f32 matrix[16] __attribute__((aligned(16)));

    data = (OrbitTrailData *)(particle + 0x20);
    if (data->mode == 0) {
        if (decrement_packed_countdown(particle + 4, data->fade_step) != 0) {
            particle_free((Obj *)particle);
            return;
        }
        if (data->target == 0) {
            return;
        }
        offset.x = data->f0;
        offset.y = data->f4;
        offset.z = data->f8;
        vec_scale(&offset, &offset, (f32)data->h18);
        vec_add_ba(particle + 0x10, data->target + 0x10, &offset);
        return;
    }
    if (timer_tick_short((s16 *)(particle + 0xA)) != 0 || (*(s16 *)(particle + 0xA) < 8 && decrement_packed_countdown(particle + 4, 0x10) != 0)) {
        particle_free((Obj *)particle);
        return;
    }
    if (data->mode == 1) {
        particle_spawn_orbit_trail(0, particle + 0x10, 8, 0.0f, 0.0f, 0, *(s8 *)(particle + 7), 0);
    } else {
        offset.x = data->f0;
        offset.y = data->f4;
        offset.z = data->f8;
        trail = particle_spawn_orbit_trail((s32)data->target, particle + 0x10, 8, 0.0f, 0.0f, 0, *(s8 *)(particle + 7), &offset.x);
        if (trail != 0) {
            *(u16 *)((u8 *)trail + 0x38) = data->h18;
        }
    }
    if (data->mode == 1) {
        *(u128_t *)(particle + 0x10) = *(u128_t *)(data->target + 0x10);
        offset.x = fast_cos(data->angle) * 2.25f;
        offset.y = fast_sin(data->angle) * 2.25f;
        offset.z = offset.x;
        offset.x = 0.0f;
        wobble.x = fast_cos(data->wobble_angle) * 0.28f;
        wobble.y = fast_sin(data->wobble_angle) * 0.28f;
        wobble.z = wobble.x;
        wobble.x = 0.0f;
        qzero(&angles);
        angles.y = data->angle;
        matrix_from_angles(matrix, &angles);
        vec4_transform(&wobble, &wobble, matrix);
        vec_add_ba(&offset, &offset, &wobble);
        vec_rotate_by_matrix(&offset, &offset, data->target + 0xC0);
        vec_add_ba(particle + 0x10, particle + 0x10, &offset);
        data->angle = angle_add(data->angle, 0.019198622f);
        data->wobble_angle = angle_add(data->wobble_angle, 0.0872664675f);
    }
}
/* localdecomp:end func_L01_0046D5A8 */

LINKER_REMNANT("asm/levels", func_L01_0046D848);

/* localdecomp:start func_L01_0046D850 */
typedef struct {
    u8 *moby;
    u8 joint;
    u8 range;
    s16 moby_class;
    f32 scale;
    f32 amp;
} JointStripData;
typedef struct {
    char pad0[0x10];
    Vec4 base;
    Vec4 pos;
    JointStripData sub;
} JointStripParticle;

extern void particle_free(Obj *);
extern f32 rand_range(f32, f32);
extern void moby_point_position(void *, s32, void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);

/* Update of particle type 0x44, a flickering two-ended strip on a moby's joint: puts one end on
   the joint and the other a random length along the joint's first axis. Frees it when the moby
   is gone or has changed class. */
void particle_moby_joint_strip_update(JointStripParticle *particle)
{
    JointStripData *data = &particle->sub;
    vu0_v4 joint_matrix[4];
    vu0_v4 offset;
    f32 width;
    f32 end_width;
    f32 length;

    if (data->moby == 0 || *(s16 *)(data->moby + 0xAA) != data->moby_class || data->moby[0x20] == 0xFE || data->moby[0x20] == 0xFD) {
        particle_free((Obj *)particle);
        return;
    }
    width = data->scale * rand_range(0.05f, 1.0f);
    end_width = particle->pos.w;
    moby_point_position(data->moby, data->joint, &particle->base);
    moby_joint_matrix(data->moby, data->joint, joint_matrix);
    length = (f32)data->range;
    length = rand_range(-length, length) / 100.0f;
    length -= 1.0f;
    vec_set_length(&offset, joint_matrix, length * data->amp);
    vec_add_ab(&particle->pos, &particle->base, &offset);
    particle->base.w = width;
    particle->pos.w = end_width;
}
/* localdecomp:end func_L01_0046D850 */

LINKER_REMNANT("asm/levels", func_L01_0046D978);

/* localdecomp:start func_L01_0046D980 */
typedef struct {
    Vec4 vel;
    f32 f10;
    s16 h14;
    s16 kind;
    s32 rgb;
    u8 *moby;
} MobyFollowData;
typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 pad9;
    s16 life;
    f32 size;
    Vec4 pos;
    MobyFollowData sub;
} MobyFollowParticle;

extern void particle_free(Obj *);
extern s32 timer_tick_short(s16 *);
extern f32 rand_range_signed(f32, f32);

/* Update of particle type 0x45: by kind it follows one of three points in a moby's pvars, sits
   just above the moby, or flies on its velocity. Spins it at random and sets its alpha from the
   frames left. */
void particle_moby_follow_update(MobyFollowParticle *particle) {
    MobyFollowData *data = &particle->sub;
    s32 roll;

    if (particle->pos.x < 2.0f || particle->pos.x > 1021.0f || particle->pos.y < 2.0f || particle->pos.y > 1021.0f || particle->pos.z < 2.0f || particle->pos.z > 1021.0f) {
        particle_free((Obj *)particle);
        return;
    }
    if (data->kind == 1) {
        particle->pos = *(Vec4 *)(*(u8 **)(data->moby + 0x68) + 0xE0);
    } else if (data->kind == 3) {
        particle->pos = *(Vec4 *)(*(u8 **)(data->moby + 0x68) + 0xF0);
    } else if (data->kind == 2) {
        particle->pos = *(Vec4 *)(*(u8 **)(data->moby + 0x68) + 0x200);
    } else if (data->kind == 4) {
        particle->pos = *(Vec4 *)(data->moby + 0x10);
        particle->pos.z += 0.2f;
    } else {
        vec_add_ab(&particle->pos, &particle->pos, &particle->sub.vel);
    }
    if (particle->pos.x < 2.0f || particle->pos.x > 1021.0f || particle->pos.y < 2.0f || particle->pos.y > 1021.0f || particle->pos.z < 2.0f || particle->pos.z > 1021.0f) {
        particle_free((Obj *)particle);
        return;
    }
    roll = particle->roll;
    roll += (s32)rand_range_signed(0.0f, 64.0f);
    if (roll > 0xFF) {
        roll -= 0xFF;
    }
    particle->roll = roll;
    if (timer_tick_short(&particle->life) != 0) {
        particle_free((Obj *)particle);
        return;
    }
    particle->color = ((s32)((f32)particle->life * data->f10 * (f32)data->h14) << 24) | data->rgb;
}
/* localdecomp:end func_L01_0046D980 */

/* localdecomp:start func_L01_0046DBE8 */
extern void particle_free(Obj *);
/* Update of particle type 0x46: takes 1 off its alpha every 2 frames and frees it when the alpha
   is gone. */
void func_L01_0046DBE8(u8 *particle) {
    if (--*(s16 *)(particle + 10) == 0) { *(s16 *)(particle + 10) = 2; *(s32 *)(particle + 4) += 0xFF000000; }
    if ((*(u32 *)(particle + 4) & 0xFF000000) == 0) {
        ((void (*)(u8 *particle))particle_free)(particle);
    }
}
/* localdecomp:end func_L01_0046DBE8 */

LINKER_REMNANT("asm/levels", func_L01_0046DC48);

/* localdecomp:start func_L01_0046DC50 */
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s16 fade_in_frames;
    s16 blend_frames;
    s16 fade_out_frames;
    u8 pad16[2];
    vu0_v4 *target;
} ThreePhaseData;
typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 pad9;
    s16 life;
    u8 padC[4];
    vu0_v4 x10;
    ThreePhaseData s;
} ThreePhaseParticle;
extern s32 frame_counter_0046DC50;
extern u8 hero_pickup_point[];
extern f32 func_L01_0040E4E0_0046DC50(void *, void *);
extern f32 func_L01_0040E468_0046DC50(void *);
extern void func_L01_0040E620_0046DC50(void *, void *, f32);
extern void func_L01_0044E028_0046DC50(void *, void *);
extern s32 func_L01_0040F550_0046DC50(s32, s32, f32);
extern void vec_unpack_biased_bytes(void *, void *);
extern s32 func_L01_0040DFF0_0046DC50(u8 *);
extern void func_L01_0040E398_0046DC50(void *, void *, void *, f32);
extern void func_L01_00461A28_0046DC50(ThreePhaseParticle *);

/* Update of particle type 0x47, a three-phase particle: fades in, blends from its first velocity
   to its second, then fades out. Near the hero it brightens and is pulled toward a target point. */
void particle_three_phase_blend_update(ThreePhaseParticle *particle) {
    vu0_v4 step;
    vu0_v4 vec_a;
    vu0_v4 vec_b;
    ThreePhaseData *data = &particle->s;
    f32 distance;

    if (frame_counter_0046DC50 & 1) {
        particle->roll++;
    }
    distance = func_L01_0040E4E0_0046DC50(&particle->x10, hero_pickup_point);
    if (distance < 5.0f && 0.0f < data->target->z) {
        vec_sub_ab(&vec_a, data->target, &particle->x10);
        if (0.5f < func_L01_0040E468_0046DC50(&vec_a)) {
            func_L01_0040E620_0046DC50(&vec_a, &vec_a, 0.1f / distance);
            vec_add_ab(&particle->x10, &particle->x10, &vec_a);
        } else {
            func_L01_0040E620_0046DC50(&vec_a, &vec_a, 0.005f);
            func_L01_0044E028_0046DC50(&vec_a, &data->x4);
        }
    }
    distance = (2.5f - (distance - 0.5f)) / 2.5f;
    if (distance > 1.0f) {
        distance = 1.0f;
    } else if (distance < 0.0f) {
        distance = 0.0f;
    }
    particle->color = func_L01_0040F550_0046DC50(data->x8, data->xC, distance);
    if (data->fade_in_frames != 0) {
        vec_unpack_biased_bytes(&step, data);
        vec_add_ab(&particle->x10, &particle->x10, &step);
        particle->color = func_L01_0040F550_0046DC50(particle->color & 0xFFFFFF, particle->color, 1.0f - (f32)particle->life / (f32)data->fade_in_frames);
        if (func_L01_0040DFF0_0046DC50((u8 *)&particle->life)) {
            data->fade_in_frames = 0;
            particle->life = data->blend_frames;
        }
    } else if (data->blend_frames != 0) {
        vec_unpack_biased_bytes(&vec_a, data);
        vec_unpack_biased_bytes(&vec_b, &data->x4);
        func_L01_0040E398_0046DC50(&step, &vec_b, &vec_a, (f32)particle->life / (f32)data->blend_frames);
        vec_add_ab(&particle->x10, &particle->x10, &step);
        if (func_L01_0040DFF0_0046DC50((u8 *)&particle->life)) {
            data->blend_frames = 0;
            particle->life = data->fade_out_frames;
        }
    } else {
        vec_unpack_biased_bytes(&step, &data->x4);
        vec_add_ab(&particle->x10, &particle->x10, &step);
        particle->color = func_L01_0040F550_0046DC50(particle->color & 0xFFFFFF, particle->color, (f32)particle->life / (f32)data->fade_out_frames);
        if (func_L01_0040DFF0_0046DC50((u8 *)&particle->life)) {
            func_L01_00461A28_0046DC50(particle);
        }
    }
}
/* localdecomp:end func_L01_0046DC50 */

LINKER_REMNANT("asm/levels", func_L01_0046DF88);

/* localdecomp:start func_L01_0046DF90 */
/* from rac2-decomp's func_002C4B10, renamed */
void particle_roll_until_empty_update(u8 *particle)
{
    f32 size = *(f32 *)(particle + 0x0C);
    *(u8 *)(particle + 0x08) = *(u8 *)(particle + 0x08) + *(u8 *)(particle + 0x38);
    if (size <= 0.0f) {
        *(f32 *)(particle + 0x0C) = 0.0f;
        particle_free((Obj *)particle);
    }
}
/* localdecomp:end func_L01_0046DF90 */

/* localdecomp:start func_L01_0046DFD0 */
typedef struct {
    u8 pad_00[0x10];
    vu0_v4 pos;
    vu0_v4 vel;
} SinkingDriftParticle;

extern f32 sinking_particle_drift;
__asm__(".extern D_L01_001E02A0, 16");
extern f32 sinking_particle_floor_step;

/* Update of particle type 0x49: moves it with its velocity, a small downward pull and a shared
   drift, and frees it below a height (kept in the velocity's w) that itself changes by a shared
   step each frame. */
void particle_sinking_drift_update(SinkingDriftParticle *particle)
{
    vu0_v4 step;
    vu0_v4 *velocity = &particle->vel;
    f32 floor_height = velocity->w;

    if (*(f32 *)((u8 *)particle + 0x18) < floor_height) {
        particle_free((Obj *)particle);
        return;
    }
    step = particle->vel;
    step.w = 0.0f;
    vec_add_ba(&particle->pos, &particle->pos, &step);
    step.z = -0.00020000001f;
    step.x = 0.0f;
    step.y = 0.0f;
    vec_add_ba(&particle->pos, &particle->pos, &sinking_particle_drift);
    step.w = 0.0f;
    vec_add_ba(&particle->vel, &step, &particle->vel);
    velocity->w = floor_height + sinking_particle_floor_step;
}
/* localdecomp:end func_L01_0046DFD0 */

/* localdecomp:start func_L01_0046E078 */
typedef struct {
    f32 x, y, z;
    u8 *owner;
    f32 local_x, local_y, local_z;
    s32 *config;
} JetPuffData;

typedef struct {
    u8 b0, b1, b2, b3;
    s32 c4;
    u8 b8, b9;
    s16 hA;
    s32 iC;
    u128_t v10;
    JetPuffData q;
} T_0046E078;

extern S_467288 *particle_alloc_0046E078(s32 size);
extern s32 func_0013D3E0(void);
extern u8 *D_L01_002211C0_0046E078[];
extern void matrix_transpose_rotation(void *, void *);
extern void vec4_transform(void *, void *, void *);

/* Spawns a jet puff (particle type 0x4A) at pos with velocity v, taking colors and life from the
   config src. With an owner moby it also stores the position in the owner's frame so the puff
   follows it. Returns the particle, or 0. */
T_0046E078 *particle_spawn_jet(u8 *owner, u128_t *pos, f32 *velocity, s32 *config, s32 blend_flag) {
    T_0046E078 *particle = ((T_0046E078 * (*)(s32))particle_alloc_0046E078)(0x4A);
    JetPuffData *data;
    if (particle != 0) {
        particle->b9 = 0xA0;
        if (blend_flag != 0) {
            particle->b3 = 0x48;
        } else {
            particle->b3 = 0x44;
        }
        particle->b1 = 0;
        data = &particle->q;
        particle->b2 = *D_L01_002211C0_0046E078[0];
        particle->b8 = func_0013D3E0();
        particle->iC = 0;
        particle->v10 = *pos;
        data->x = velocity[0];
        data->y = velocity[1];
        data->z = velocity[2];
        if (owner != 0) {
            Vec4 local_pos;
            Vec4 inverse[4];
            vec_sub_ba(&local_pos, pos, owner + 0x10);
            qzero(&inverse[0]);
            qzero(&inverse[1]);
            qzero(&inverse[2]);
            qzero(&inverse[3]);
            matrix_transpose_rotation(inverse, owner + 0xC0);
            vec4_transform(&local_pos, &local_pos, inverse);
            data->local_x = local_pos.x;
            data->local_y = local_pos.y;
            data->local_z = local_pos.z;
        }
        data->owner = owner;
        data->config = config;
        particle->hA = *(u16 *)((u8 *)config + 0xC);
        particle->c4 = config[0];
    }
    return particle;
}
/* localdecomp:end func_L01_0046E078 */

/* localdecomp:start func_L01_0046E1B8 */
typedef struct {
    s32 start_color;
    s32 end_color;
    s16 size_growth;
    s16 start_size;
    s32 total_life;
} JetPuffConfig;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 b20;
} JetPuffOwner;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    JetPuffOwner *owner;
    f32 vx, vy, vz;
    JetPuffConfig *config;
} Sub_0046E1B8;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_v4 pos;
    Sub_0046E1B8 sub;
} JetPuffParticle;

extern s32 game_mode_current_0046E1B8;
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void particle_free(Obj *);
extern s32 func_L01_00447470_0046E1B8(s32, s32, f32);
extern s32 timer_tick_short(s16 *);

/* Update of the jet puff (particle type 0x4A): sets its size and color from its age, damps its
   velocity and moves it, in the owner moby's frame when it has one and the game mode is 0. Frees
   it when the owner is gone or its timer runs out. */
void particle_jet_update(JetPuffParticle *particle) {
    Sub_0046E1B8 *data = &particle->sub;
    JetPuffConfig *config;
    vu0_v4 velocity;
    vu0_v4 local_pos;
    vu0_v4 world_offset;
    vu0_q qa, qb, qr;

    if (data != 0) {
        config = data->config;
        particle->size = (f32)((config->size_growth * (config->total_life - particle->life)) / config->total_life + config->start_size) * 1000.0f;
        velocity.x = data->f0;
        velocity.y = data->f4;
        velocity.z = data->f8;
        vec_scale(&velocity, &velocity, 0.976f);
        data->f0 = velocity.x;
        data->f4 = velocity.y;
        data->f8 = velocity.z;
        if (game_mode_current_0046E1B8 == 0 && data->owner != 0) {
            if (data->owner->b20 == 0xFE) {
                goto kill;
            }
            if (data->owner->b20 != 0xFD) {
                local_pos.x = data->vx;
                local_pos.y = data->vy;
                local_pos.z = data->vz;
                vec_add_ba(&local_pos, &local_pos, &velocity);
                data->vx = local_pos.x;
                data->vy = local_pos.y;
                data->vz = local_pos.z;
                vec_rotate_by_matrix(&world_offset, &local_pos, (u8 *)data->owner + 0xC0);
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(world_offset));
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(data->owner->pos));
            } else {
kill:
                particle_free((Obj *)particle);
                return;
            }
        } else {
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(particle->pos));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(velocity));
        }
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(particle->pos) : "j"(qr));
        particle->roll++;
        particle->color = func_L01_00447470_0046E1B8(config->end_color, config->start_color, (f32)particle->life / (f32)config->total_life);
        if (timer_tick_short(&particle->life) != 0) {
            particle_free((Obj *)particle);
        }
    }
}
/* localdecomp:end func_L01_0046E1B8 */

LINKER_REMNANT("asm/levels", func_L01_0046E378);

/* localdecomp:start func_L01_0046E380 */
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    u8 padC[4];
    u8 pad10[4];
    f32 half_growth;
    u8 pad18[4];
    s32 fade_step;
} GravityDragData;

typedef struct {
    u8 pad0[8];
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    GravityDragData q;
} GravityDragParticle;

extern f32 vec_length_xy(void *);
extern s32 timer_tick_short(s16 *);
extern s32 decrement_packed_countdown(u8 *, s32);
extern void particle_free(Obj *);

/* Update of particle type 0x4B: rolls and moves it under gravity with sideways drag. While its
   timer runs the size changes, with a floor of 15000; afterwards it fades out and is freed. */
void particle_gravity_drag_update(GravityDragParticle *particle) {
    GravityDragData *data = &particle->q;
    f32 speed;
    f32 drag;
    f32 new_size;
    particle->roll += ((u8 *)data)[0x12];
    vec_add_ab(&particle->pos, &particle->pos, data);
    data->f8 = data->f8 - 0.0043200003f;
    speed = vec_length_xy(data);
    drag = ((speed * 0.97f - 1.0f) * 1.2f + 1.0f) / speed;
    data->f0 = data->f0 * drag;
    data->f4 = data->f4 * drag;
    if (timer_tick_short(&particle->life) == 0) {
        new_size = particle->size + (data->half_growth + data->half_growth);
        particle->size = new_size;
        if (new_size < 15000.0f) {
            particle->size = 15000.0f;
        }
    } else if (decrement_packed_countdown((u8 *)particle + 4, data->fade_step) != 0) {
        particle->size = 0;
        particle_free((Obj *)particle);
    }
}
/* localdecomp:end func_L01_0046E380 */

/* localdecomp:start func_L01_0046E4A0 */
__asm__(".extern D_L01_001D7F68, 4");
extern s32 alpha_fade_particle_step;
extern s32 decrement_packed_countdown(u8 *, s32);
extern s32 func_L01_0040DFF0(u8 *);
extern void particle_free(Obj *);

/* Update of particle type 0x4C: lowers its alpha by a shared step and frees it when its timer
   runs out. */
void particle_alpha_fade_update(u8 *particle) {
    decrement_packed_countdown(particle + 4, alpha_fade_particle_step);
    if (func_L01_0040DFF0(particle + 0xA) != 0) {
        particle_free((Obj *)particle);
    }
}
/* localdecomp:end func_L01_0046E4A0 */

LINKER_REMNANT("asm/levels", func_L01_0046E4E8);

/* localdecomp:start func_L01_0046E4F0 */
typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    Vec4 velocity;
} LifeFadeParticle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);

/* Update of particle type 0x4D: moves it by its velocity and scales its alpha and roll by the
   share of life left (the velocity's w holds the total life). */
void particle_life_fade_update(LifeFadeParticle *particle) {
    Vec4 velocity;
    f32 life_left;
    velocity = particle->velocity;
    life_left = (f32)particle->life / velocity.w;
    velocity.w = 0.0f;
    particle->color = ((s32)(life_left * 38.0f) << 24) | 0x808080;
    particle->roll = (s32)(life_left * 33.0f);
    vec_add_ba(&particle->pos, &particle->pos, &velocity);
    if (timer_tick_short(&particle->life) != 0) {
        particle_free((Obj *)particle);
    }
}
/* localdecomp:end func_L01_0046E4F0 */

/* localdecomp:start func_L01_0046E5A8 */
extern S_467288 *particle_alloc(s32 size);

extern u8 *homing_spark_textures[];
extern s32 rand_below(s32);
extern u8 *moby_damage_record(s32);

#define U8(p, o) (*(u8 *)((p) + (o)))
#define S16(p, o) (*(s16 *)((p) + (o)))
#define S32(p, o) (*(s32 *)((p) + (o)))
#define F32(p, o) (*(f32 *)((p) + (o)))

/* Spawns a homing spark (particle type 0x4E): like the sparkle, but it can be given a target
   moby to steer toward. Returns the particle, or 0. */
u8 *particle_spawn_homing_spark(s128 *pos, s32 life, s32 color, s32 roll_mode, s32 spin, f32 *velocity, s32 target, f32 size, f32 start_size) {
    u8 *particle = ((u8 * (*)(s32))particle_alloc)(78);
    u8 *data;
    u8 *damage_record;
    f32 *data_velocity;
    if (particle != 0) {
        *(s128 *)(particle + 16) = *pos;
        U8(particle, 3) = 72;
        U8(particle, 9) = 36;
        data = particle + 32;
        S32(particle, 4) = color;
        U8(particle, 1) = 0;
        U8(particle, 2) = *homing_spark_textures[0];
        S16(particle, 10) = life;
        F32(particle, 12) = size * 210000.0f;
        if (roll_mode == 0) {
            U8(particle, 8) = 0;
        } else if (roll_mode == 1) {
            U8(particle, 8) = 32;
        } else {
            U8(particle, 8) = rand_below(255);
        }
        F32(data, 0) = F32(particle, 12);
        F32(data, 4) = start_size * 210000.0f;
        S16(data, 8) = life;
        U8(data, 10) = spin;
        U8(data, 11) = color >> 24;
        S32(data, 24) = target;
        S32(data, 28) = 0;
        if (target != 0) {
            damage_record = moby_damage_record(target);
            if (damage_record != 0) {
                F32(data, 28) = F32(damage_record, 16);
            }
        }
        data_velocity = (f32 *)(data + 12);
        data_velocity[0] = velocity[0];
        data_velocity[1] = velocity[1];
        data_velocity[2] = velocity[2];
    }
    return particle;
}
/* localdecomp:end func_L01_0046E5A8 */

/* localdecomp:start func_L01_0046E720 */
typedef struct {
    u8 pad0[0x10];
    Vec4 pos;
} HomingSparkTarget;
typedef struct {
    f32 end_size;
    f32 start_size;
    s16 total_life;
    u8 spin;
    u8 start_alpha;
    f32 velocity[3];
    HomingSparkTarget *target;
} HomingSparkData;
typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 pad9;
    s16 life;
    f32 size;
    Vec4 pos;
    HomingSparkData sub;
} HomingSparkParticle;

extern f32 homing_spark_swirl_length;
__asm__(".extern D_L01_001D7F74, 4");
extern u8 hero_gravity_down[];
extern void particle_free(Obj *);
extern s32 timer_tick_short(s16 *);
extern void vec_copy_unless_flag(void *, void *);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_length(void *);

/* Copies three floats into the x, y and z of out and sets its w to 0. */
static __inline__ void vcopy3_0046E720(Vec4 *out, f32 *in) {
    out->x = in[0];
    out->y = in[1];
    out->z = in[2];
    out->w = 0.0f;
}

/* Update of the homing spark (particle type 0x4E): the sparkle's two-stage size and alpha curve,
   moved with any platform. Within 2 units of its target it swirls around it and steers its
   velocity toward it. */
void particle_homing_spark_update(HomingSparkParticle *particle) {
    HomingSparkData *data = &particle->sub;
    s32 age;
    s32 alpha;
    s32 base_alpha;
    s32 half_alpha;
    f32 blend;
    Vec4 step;
    Vec4 to_target;
    Vec4 swirl;
    f32 *velocity;

    particle->roll += data->spin;
    age = data->total_life - particle->life;
    if (age < 6) {
        blend = (f32)age / 5.0f;
        particle->size = data->start_size + ((data->end_size + data->start_size) * 0.5f - data->start_size) * blend;
        half_alpha = data->start_alpha >> 1;
        base_alpha = data->start_alpha;
        alpha = (s32)((f32)base_alpha + (f32)(half_alpha - base_alpha) * blend);
    } else {
        blend = (f32)particle->life / (f32)(data->total_life - 6);
        particle->size = data->end_size + ((data->end_size + data->start_size) * 0.5f - data->end_size) * blend;
        alpha = (s32)((f32)(data->start_alpha >> 1) * blend + 0.0f);
    }
    particle->color = (alpha << 24) | (particle->color & 0xFFFFFF);
    vcopy3_0046E720(&step, data->velocity);
    vec_add_ba(&particle->pos, &particle->pos, &step);
    vec_copy_unless_flag(&particle->pos, &particle->pos);
    if (data->target != 0) {
        vec_sub_ab(&to_target, &data->target->pos, &particle->pos);
        if (fabs_asm(to_target.x) <= 2.0f && fabs_asm(to_target.y) <= 2.0f) {
            vec3_cross(&swirl, &to_target, hero_gravity_down);
            vec_set_length(&swirl, &swirl, homing_spark_swirl_length);
            vec_add_ab(&particle->pos, &particle->pos, &swirl);
            if (to_target.x <= 0.5f && to_target.y <= 0.5f) {
                vec_set_length(&step, &to_target, 0.03f);
            } else {
                vec_set_length(&step, &to_target, vec_length(&step));
            }
            step.z += 0.02f;
            velocity = data->velocity;
            velocity[0] = step.x;
            velocity[1] = step.y;
            velocity[2] = step.z;
        }
    }
    if (timer_tick_short(&particle->life) != 0) {
        particle_free((Obj *)particle);
    }
}
/* localdecomp:end func_L01_0046E720 */

/* localdecomp:start func_L01_0046EA10 */
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    u8 padC[4];
    f32 f10;
    f32 f14;
    f32 f18;
    u8 *moby;
} MobyRelativeData;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 pad8[2];
    s16 life;
    f32 size;
    Vec4 pos;
    MobyRelativeData q;
} MobyRelativeParticle;

extern s32 timer_tick_short(s16 *);
extern s32 colour_lerp(s32, s32, f32);
extern void particle_free(Obj *);

/* Update of particle type 0x4F: moves it by its velocity, relative to a moby if it has one, and
   fades it out until its timer runs out. */
void particle_moby_relative_fade_update(MobyRelativeParticle *particle) {
    MobyRelativeData *data = &particle->q;
    if (data->moby != 0) {
        data->f0 = data->f0 + data->f10;
        data->f4 = data->f4 + data->f14;
        data->f8 = data->f8 + data->f18;
        vec_add_ab(&particle->pos, data->moby + 0x10, data);
    } else {
        particle->pos.x = particle->pos.x + data->f10;
        particle->pos.y = particle->pos.y + data->f14;
        particle->pos.z = particle->pos.z + data->f18;
    }
    if (timer_tick_short(&particle->life) != 0) {
        particle_free((Obj *)particle);
        return;
    }
    if (data->moby != 0) {
        particle->color = colour_lerp(particle->color & 0xFFFFFF, particle->color, (f32)(particle->life - 1) / (f32)particle->life);
    } else {
        particle->color = colour_lerp(0, particle->color, (f32)(particle->life - 1) / (f32)particle->life);
    }
}
/* localdecomp:end func_L01_0046EA10 */

/* localdecomp:start func_L01_0046EB58 */
typedef struct {
    u8 pad0[4];
    s32 color;
    u8 pad8[2];
    s16 life;
    f32 size;
    Vec4 pos;
    s32 i20;
} ShrinkFadeParticle;

extern s32 timer_tick_short(s16 *);
extern s32 colour_lerp(s32, s32, f32);
extern void particle_free(Obj *);

/* Update of particle type 0x50: shrinks it and fades it toward one of two colors, chosen by a
   flag, and frees it outside the 2 to 1021 range or when its timer runs out. */
void particle_shrink_fade_update(ShrinkFadeParticle *particle) {
    if (particle->pos.x < 2.0f || particle->pos.x > 1021.0f || particle->pos.y < 2.0f || particle->pos.y > 1021.0f || particle->pos.z < 2.0f || particle->pos.z > 1021.0f || timer_tick_short(&particle->life) != 0) {
        particle_free((Obj *)particle);
        return;
    }
    if (particle->i20 != 0) {
        particle->size = particle->size * 0.99f;
        particle->color = colour_lerp(0x30FFFFFF, particle->color, (f32)(particle->life - 1) / (f32)particle->life);
    } else {
        particle->size = particle->size * 0.95f;
        particle->color = colour_lerp(0x603F1008, particle->color, (f32)(particle->life - 1) / (f32)particle->life);
    }
}
/* localdecomp:end func_L01_0046EB58 */

/* localdecomp:start func_L01_0046ECB8 */
typedef struct {
    u8 pad00[0x10];
    s16 emit_frames;
    u8 kind;
    u8 sparks_per_frame;
    u8 state;
    u8 spark_life;
    u8 alpha;
    u8 phase;
    s32 attacker;
    f32 damage;
} S_46ECB8_Sub;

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
    s128 pos;
    S_46ECB8_Sub sub;
} FlameEmitterParticle;

extern S_467288 *particle_alloc(s32 size);
extern u8 *fire_vent_textures[];
extern s32 func_0013D3E0(void);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);

/* Spawns particle type 0x51, a flame emitter (kind 0) or one of its sparks (kind 1), thrown
   almost straight up. phase staggers the emitter's damage ticks. Returns the particle, or 0. */
FlameEmitterParticle *particle_spawn_flame_emitter(s128 *pos, u8 phase, u8 kind, s16 emit_frames, u8 sparks_per_frame, u8 spark_life, s32 attacker, f32 damage, f32 speed_scale) {
    FlameEmitterParticle *particle;
    S_46ECB8_Sub *data;
    f32 speed;
    f32 yaw;
    s32 random;
    u8 state_kind;

    particle = ((FlameEmitterParticle * (*)(s32))particle_alloc)(0x51);
    if (particle != 0) {
        data = &particle->sub;
        particle->pos = *pos;
        particle->b9 = 0x70;
        particle->b3 = 0x44;
        particle->b1 = 0;
        random = func_0013D3E0();
        particle->b2 = fire_vent_textures[0][random & 7];
        particle->size = 21000.0f;
        particle->roll = func_0013D3E0();
        data->kind = kind;
        data->sparks_per_frame = sparks_per_frame;
        state_kind = data->kind;
        data->attacker = attacker;
        data->damage = damage;
        data->phase = phase;
        data->emit_frames = emit_frames;
        data->spark_life = spark_life;
        switch (state_kind) {
        case 0:
            particle->life = emit_frames;
            particle->color = 0xFF808080;
            data->state = 0;
            break;
        case 1:
            speed = rand_range(3.0f, 9.0f) * speed_scale * 0.0200000014f;
            yaw = rand_angle();
            dir_from_angles(data, speed, yaw, rand_range(1.34390354f, 1.79768908f));
            particle->size = 42000.0f;
            random = func_0013D3E0();
            data->alpha = (random & 0x1F) + 0x10;
            particle->color = (data->alpha << 24) | 0x808080;
            particle->life = spark_life;
            data->state = state_kind;
            break;
        }
    }
    return particle;
}
/* localdecomp:end func_L01_0046ECB8 */

/* localdecomp:start func_L01_0046EEA0 */
typedef struct {
    s128 q;
    s32 body_moby;
    s32 b;
    u8 c, d;
    s16 e;
    f32 f;
    s32 g;
} FlameDamageInfo;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);
extern s32 colour_lerp(s32, s32, f32);
extern void vec_jitter(void *, f32);
extern s32 func_0013D3E0(void);
extern u8 *fire_vent_textures_0046EEA0[];
extern u8 *particle_array_0046EEA0;
extern FlameEmitterParticle *particle_spawn_flame_emitter_0046EEA0(s128 *pos, u8 a1, u8 a2, s16 a3, u8 a4, u8 a5, s32 a6, f32 sx, f32 sy);
extern void ball_damage(void *, s32, void *, void *, f32);
extern u8 hero[];
extern s32 frame_counter_0046EEA0;
__asm__(".extern D_L01_001DFB40_0046EEA0, 16");

static __inline__ s32 read_ratchet_moby(u8 *h) { return *(s32 *)(h + 0x25C0); }

/* Update of particle type 0x51. The emitter (state 0) throws sparks each frame and every 10th
   frame damages what it touches in the hero's name; a spark (state 1) moves, changes color,
   grows then shrinks and flickers between 8 textures. */
void particle_flame_emitter_update(u8 *particle)
{
    u8 *data = particle + 0x20;
    vu0_v4 spark_pos;
    FlameDamageInfo damage;
    f32 age_fraction;
    f32 spark_scale;
    s32 i;
    s32 random;

    switch (data[0x14]) {
    case 0:
        i = 0;
        if (data[0x13] != 0) {
            do {
                spark_pos = *(vu0_v4 *)(particle + 0x10);
                vec_jitter(&spark_pos, 0.05f);
                spark_scale = 1.0f;
                if (*(s16 *)(particle + 0xA) < 8) {
                    spark_scale = (f32)*(s16 *)(particle + 0xA) * 0.125f;
                }
                i++;
                particle_spawn_flame_emitter_0046EEA0((s128 *)&spark_pos, 0, 1, *(s16 *)(data + 0x10), data[0x13], data[0x15], *(s32 *)(data + 0x18), *(f32 *)(data + 0x1C), spark_scale);
            } while (i < data[0x13]);
        }
        if (timer_tick_short((s16 *)(particle + 0xA)) != 0) {
            particle_free((Obj *)particle);
        }
        qzero(&damage.q);
        damage.body_moby = read_ratchet_moby(hero);
        damage.b = 0x10000;
        damage.c = 2;
        damage.e = 0x820;
        damage.d = 1;
        damage.f = 1.0f;
        damage.g = 0;
        if ((frame_counter_0046EEA0 + data[0x17]) % 10 == 0) {
            ball_damage(particle + 0x10, 0x10, (void *)damage.body_moby, &damage, 0.2f);
        }
        return;
    case 1:
        vec_add_ab(particle + 0x10, particle + 0x10, particle + 0x20);
        age_fraction = ((f32)data[0x15] - (f32)*(s16 *)(particle + 0xA)) / (f32)data[0x15];
        *(s32 *)(particle + 4) = colour_lerp((data[0x16] << 24) | 0x4060, 0x8FAFFF, age_fraction);
        if (age_fraction < 0.6f) {
            *(f32 *)(particle + 0xC) = *(f32 *)(particle + 0xC) + 10836.001f;
        } else {
            *(f32 *)(particle + 0xC) = *(f32 *)(particle + 0xC) - 20160.0f;
        }
        random = func_0013D3E0();
        particle[2] = fire_vent_textures_0046EEA0[0][random & 7];
        if (((particle - particle_array_0046EEA0) >> 6) & 1) {
            particle[8] = particle[8] + 1;
        } else {
            particle[8] = particle[8] - 1;
        }
        if (timer_tick_short((s16 *)(particle + 0xA)) != 0) {
            particle_free((Obj *)particle);
        }
        return;
    }
}
/* localdecomp:end func_L01_0046EEA0 */

/* localdecomp:start func_L01_0046F148 */
typedef struct {
    u128_t velocity;
    f32 roll_turns;
    s16 h14;
    s16 h16;
    u8 flags;
    s32 skip_moby;
} Q_0046F148;

typedef struct {
    u8 b0, b1, b2, b3;
    s32 c4;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    u128_t v10;
    Q_0046F148 q;
} T_0046F148;

extern S_467288 *particle_alloc(s32 size);
extern s32 colour_from_floats(f32, f32, f32, f32);
extern f32 rand_range(f32, f32);
extern s32 func_0013D3E0(void);
extern u8 *wisp_textures[];

/* Spawns a faint grey wisp (particle type 0x52) with a random texture and roll. flags below 5
   give a random size and a short random life, else size 10000 and 15 frames. skip_moby is
   ignored by its collision. Returns the particle, or 0. */
T_0046F148 *particle_spawn_wisp(u128_t *pos, u128_t *velocity, u8 flags, s32 skip_moby) {
    T_0046F148 *particle = ((T_0046F148 * (*)(s32))particle_alloc)(0x52);
    Q_0046F148 *data;
    if (particle != 0) {
        particle->v10 = *pos;
        data = &particle->q;
        data->velocity = *velocity;
        particle->c4 = colour_from_floats(0.7f, 0.7f, 0.7f, 0.08f);
        particle->b1 = 0;
        particle->b9 = 0x44;
        particle->b3 = 0x44;
        data->roll_turns = rand_range(0.0f, 1.0f);
        particle->b8 = (s32)(data->roll_turns * 256.0f);
        particle->b2 = wisp_textures[0][func_0013D3E0() & 7];
        data->flags = flags;
        data->h14 = 0;
        data->h16 = 0;
        if (flags < 5) {
            particle->fC = rand_range(7000.0f, 10000.0f);
            particle->hA = 15 - func_0013D3E0() % 12;
        } else {
            particle->hA = 15;
            particle->fC = 10000.0f;
        }
        data->skip_moby = skip_moby;
    }
    return particle;
}
/* localdecomp:end func_L01_0046F148 */

/* localdecomp:start func_L01_0046F2B8 */
typedef struct {
    f32 x, y, z, w;
    f32 roll_turns;
    s16 h14;
    s16 h16;
    u8 flags;
    s32 skip_moby;
} WispData;

typedef struct {
    u8 b0, b1, b2, b3;
    s32 c4;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    vu0_v4 pos;
    WispData q;
} WispParticle;

typedef struct {
    u128_t v;
    s32 w30;
    s32 w34;
    s32 w38;
    f32 f3C;
    s32 w40;
} WispHitInfo;

extern u8 *wisp_textures_0046F2B8[];

/* Update of the wisp (particle type 0x52): moves it, rising and spinning, until it hits the
   world, then spreads out, fades and shrinks. When its first timer runs out it also leaves a
   second wisp with a jittered velocity. */
void particle_wisp_update(WispParticle *particle) {
    extern s32 timer_tick_short(s16 *);
    extern void particle_free(Obj *);
    extern f32 rand_range(f32, f32);
    extern void vec_scale(void *, void *, f32);
    extern s32 rand_below(s32);
    extern int coll_line(void *, void *, int, int, int);
    extern WispParticle *particle_spawn_wisp_0046F2B8(u128_t *, u128_t *, u8, s32);
    WispData *data = &particle->q;
    vu0_v4 next_pos;
    vu0_v4 prev_pos;
    WispHitInfo hit_info;
    WispParticle *child;
    u8 *textures;
    f32 spread;
    f32 f;
    f32 spin_direction;
    f32 phase;
    s32 hit_world;
    s32 n;
    u8 flags;
    s32 flag_bits;

    if (particle->hA != 0 && timer_tick_short(&particle->hA)) {
        data->flags |= 0x88;
        spread = particle->fC / 900000.0f;
        particle->fC *= 0.8f;
        vec_scale(&next_pos, data, rand_range(0.5f, 0.7f));
        prev_pos.x = particle->pos.x + rand_range(-spread, spread);
        prev_pos.y = particle->pos.y + rand_range(-spread, spread);
        prev_pos.z = particle->pos.z + rand_range(-spread, spread);
        next_pos.x += rand_range(-data->x * 0.2f, data->x * 0.2f);
        next_pos.y += rand_range(-data->y * 0.2f, data->y * 0.2f);
        next_pos.z += rand_range(-data->z * 0.2f, 0.0f);
        child = particle_spawn_wisp_0046F2B8((u128_t *)&prev_pos, (u128_t *)&next_pos, 0x88, data->skip_moby);
        if (child != 0) {
            child->hA = 2;
            child->fC = particle->fC;
        }
        vec_scale(data, data, rand_range(0.5f, 0.7f));
        data->x += rand_range(-data->x * 0.2f, data->x * 0.2f);
        data->y += rand_range(-data->y * 0.2f, data->y * 0.2f);
        data->z += rand_range(-data->z * 0.2f, 0.0f);
        particle->pos.x += rand_range(-spread, spread);
        particle->pos.y += rand_range(-spread, spread);
        particle->pos.z += rand_range(-spread, spread);
    }
    textures = wisp_textures_0046F2B8[0];
    n = particle->b2 - textures[0];
    particle->b2 = textures[(particle->hA + data->h16 + n) & 7];
    hit_world = 0;
    vec_add_ab(&next_pos, &particle->pos, data);
    if (data->h14 >= 3) {
        vec_sub_ab(&prev_pos, &particle->pos, data);
    } else {
        *(u128_t *)&prev_pos = *(u128_t *)&particle->pos;
    }
    vec_scale(&hit_info, &hit_info, 0.01f);
    flags = data->flags;
    if (flags & 8) {
        if ((particle->c4 & 0xFF000000) == 0) {
            particle_free((Obj *)particle);
            return;
        }
        data->flags = flags | 8;
        if (rand_below(3) == 0) {
            hit_world = coll_line(&prev_pos, &next_pos, 0, data->skip_moby, 0) != 0;
        }
    } else {
        hit_info.w30 = data->skip_moby;
        hit_info.f3C = 1.0f;
        hit_info.v = *(u128_t *)data;
        hit_info.w34 = 1;
        hit_info.w40 = 1;
        if (rand_below(3) == 0) {
            hit_world = coll_line(&prev_pos, &next_pos, 0, data->skip_moby, (int)&hit_info) != 0;
        }
    }
    /* Flag 8 means the wisp has hit the world. */
    if (hit_world) {
        data->flags |= 8;
    } else {
        *(u128_t *)&particle->pos = *(u128_t *)&next_pos;
    }
    if (data->flags & 8) {
        data->h16++;
        particle->fC -= 26000.002f;
        if (particle->fC <= 0.0f) {
            particle_free((Obj *)particle);
            return;
        }
    } else {
        particle->fC += 20800.002f;
    }
    f = (f32)data->h14 / 15.0f * 0.0064000003f + 0.08f;
    if (f < 0.0f) {
        f = 0.0f;
    }
    if (0.08f < f) {
        f = 0.08f;
    }
    if (data->flags & 8) {
        f = f / ((f32)data->h16 / 7.0f + 1.0f);
    }
    particle->c4 = (particle->c4 & 0xFFFFFF) | ((s32)(f * 256.0f) << 24);
    data->z += 0.000288f;
    if (data->h14 >= 22 || (data->flags & 8)) {
        data->x *= 0.95f;
        data->y *= 0.95f;
    }
    flag_bits = data->flags;
    spin_direction = -1.0f;
    if (flag_bits & 1) {
        spin_direction = 1.0f;
    }
    if (flag_bits & 8) {
        data->z += 0.000288f;
        data->roll_turns += spin_direction * -0.012f / (f32)data->h16;
    } else {
        data->roll_turns += spin_direction * -0.012f;
    }
    if (1.0f < data->roll_turns) {
        data->roll_turns -= 1.0f;
    }
    if (data->roll_turns < 0.0f) {
        data->roll_turns += 1.0f;
    }
    particle->b8 = (s32)(data->roll_turns * 256.0f);
}
/* localdecomp:end func_L01_0046F2B8 */

LINKER_REMNANT("asm/levels", func_L01_0046F930);

/* localdecomp:start func_L01_0046F938 */
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 gravity;
    f32 f10;
    f32 growth_rate;
    u16 age;
    u8 spin;
    f32 water_height;
} WaterSprayData;

typedef struct {
    u8 pad0[8];
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    WaterSprayData q;
} WaterSprayParticle;

extern s32 rand_below(s32);
extern S_467288 *particle_spawn_ripple(Vec4 *, s32, s32, f32, f32);
extern void particle_spawn_falling(void *, void *, s32, s32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);

/* Update of particle type 0x53, probably a water spray: grows it and moves it under gravity, now
   and then leaving a ripple below the water height and, after 50 frames, shedding falling drops. */
void particle_water_spray_update(WaterSprayParticle *particle) {
    WaterSprayData *data = &particle->q;
    Vec4 *pos = &particle->pos;
    data->f10 = data->f10 + 0.0090000005f;
    data->f8 = data->f8 - data->gravity;
    particle->size = data->growth_rate * data->f10 * 210000.0f;
    particle->roll += data->spin;
    vec_add_ab(&particle->pos, &particle->pos, data);
    if (particle->pos.z <= data->water_height) {
        if (rand_below(6) == 1) {
            particle_spawn_ripple(pos, 0, -1, 0.4f, 31500.002f);
        }
    }
    if (rand_below(6) == 1 && (s16)data->age >= 0x32) {
        particle_spawn_falling(&particle->pos, data, 1, 0x11);
    }
    data->age++;
    if (timer_tick_short(&particle->life) != 0) {
        particle_free((Obj *)particle);
    }
}
/* localdecomp:end func_L01_0046F938 */

LINKER_REMNANT("asm/levels", func_L01_0046FA80);

/* localdecomp:start func_L01_0046FA88 */
extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);
extern f32 fast_sin(f32);

/* Update of particle type 0x54: pulses its alpha as a sine of the time left, with a set
   amplitude, and frees it when the timer runs out. */
void particle_alpha_sine_update(Obj *particle) {
    if (particle != 0) {
        Sub *data = &particle->sub;
        if (timer_tick_short((s16 *)&data->base) != 0) {
            particle_free(particle);
        } else {
            f32 angle = (f32)*(s16 *)((u8 *)data + 4) / (f32)*(s16 *)((u8 *)data + 6) * 6.2831855f;
            f32 alpha;
            s32 rgba;

            alpha = (f32)data->a * fast_sin(angle);
            rgba = particle->result;
            particle->result = (rgba & 0xFFFFFF) + ((s32)fabs_asm(alpha) << 24);
        }
    }
}
/* localdecomp:end func_L01_0046FA88 */

/* localdecomp:start func_L01_0046FB40 */
extern void particle_flame_update(u8 *);
/* Retail saves $s3 with a 128-bit sq. SN cc1's register_precision attribute sets that save
   width, as rac2 src/levels/shared/L01_00324550-narrowsave.c does for $ra. */
u8 *particle_spawn_flame(u128_t *src, f32 *pos, s32 life, s32 color, s32 b15, s32 alpha, s32 alpha2, s32 w,
                      f32 size, f32 size2, f32 f2C) __attribute__((register_precision(s3, 128)));
extern u8 *particle_type_textures[];
extern s32 rand_below(s32);
extern S_467288 *particle_alloc(s32 size);
extern void particle_flame_update(u8 *);
/* Spawns a flame (particle type 0x55) whose alpha and size go from alpha and size to end_alpha
   and end_size over life frames. spin is added to its roll each frame, gravity comes off the
   vertical speed, and it stores `particle_flame_update` as its update. Returns the particle, or 0. */
u8 *particle_spawn_flame(u128_t *start, f32 *velocity, s32 life, s32 color, s32 spin, s32 alpha, s32 end_alpha, s32 carry,
                      f32 size, f32 end_size, f32 gravity) {
    u8 *particle;
    f32 frames;
    f32 alpha_rate;
    u8 *data;

    particle = (u8 *)particle_alloc(0x55);
    if (particle != 0) {
        *(u128_t *)(particle + 0x10) = *start;
        *(f32 *)(particle + 0x1C) = (f32)carry;
        *(s32 *)(particle + 4) = (alpha << 24) | color;
        particle[9] = 0x44;
        particle[3] = 0x48;
        particle[1] = 0;
        *(f32 *)(particle + 0xC) = size;
        particle[8] = rand_below(0xFF);
        particle[2] = particle_type_textures[0x55][0];
        frames = (f32)life;
        alpha_rate = (f32)(end_alpha - alpha) / frames * 0.05f;
        data = particle + 0x20;
        *(f32 *)(data + 0) = velocity[0];
        *(f32 *)(data + 4) = velocity[1];
        *(f32 *)(data + 8) = velocity[2];
        *(f32 *)(data + 0xC) = gravity;
        data[0x15] = spin;
        if (alpha_rate > 1.0f) alpha_rate = 1.0f;
        *(f32 *)(data + 0x18) = (f32)alpha;
        *(s16 *)(data + 0x16) = alpha_rate * 32767.0f;
        *(f32 *)(data + 0x10) = (end_size - size) / frames;
        *(s16 *)(particle + 0xA) = abs_asm(life);
        *(void **)(data + 0x1C) = particle_flame_update;
    }
    return particle;
}
/* localdecomp:end func_L01_0046FB40 */

/* localdecomp:start func_L01_0046FD18 */
#include "vu0.h"
/* Update of the flame: steps its alpha and size, moves it under gravity, carries it with moving
   platforms when asked, and frees it when its timer runs out. */
void particle_flame_update(u8 *particle) {
    u8 *data;
    vu0_v4 velocity;
    f32 alpha;
    f32 carry;
    if (timer_tick_short((s16 *)(particle + 0xA)) != 0) {
        particle_free((Obj *)particle);
        return;
    }
    data = particle + 0x20;
    alpha = *(f32 *)(data + 0x18) + (f32)*(s16 *)(data + 0x16) * 0.00061037f;
    *(f32 *)(data + 0x18) = alpha;
    *(s32 *)(particle + 4) = (*(s32 *)(particle + 4) & 0xFFFFFF) | ((s32)alpha << 24);
    velocity.x = *(f32 *)(data + 0);
    velocity.y = *(f32 *)(data + 4);
    velocity.z = *(f32 *)(data + 8);
    velocity.w = 0.0f;
    vec_add_ab(particle + 0x10, particle + 0x10, &velocity);
    *(f32 *)(data + 8) = *(f32 *)(data + 8) - *(f32 *)(data + 0xC);
    carry = *(f32 *)(particle + 0x1C);
    if (carry != 0.0f) {
        if (carry == 2.0f) {
            vec_copy_unless_flag(particle + 0x10, particle + 0x10);
        }
        *(f32 *)(particle + 0x1C) = 2.0f;
    }
    particle[8] = particle[8] + data[0x15];
    *(f32 *)(particle + 0xC) = *(f32 *)(particle + 0xC) + *(f32 *)(data + 0x10);
}
/* localdecomp:end func_L01_0046FD18 */

LINKER_REMNANT("asm/levels", func_L01_0046FE58);

/* localdecomp:start func_L01_0046FE60 */
typedef struct {
    u32 *colors;
    s16 *sizes;
    s16 *frames;
    s16 last_key;
    u8 padE[2];
    u16 total_life;
    u8 pad12[2];
    f32 drag;
} ParticleKeyframes;

typedef struct {
    vu0_v4 vel;
    ParticleKeyframes *anim;
    s16 key;
    u8 pad16[2];
    u8 spin;
} KeyframeState;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 pad9;
    u16 life;
    f32 size;
    vu0_v4 pos;
    KeyframeState st;
} KeyframeParticle;

extern s32 func_L01_00447470_0046FE60(s32, s32, f32);

/* Update of particle type 0x56, a keyframed particle: damps and moves it, and lerps its color
   and size between the keys of its animation by age. Frees it when its timer runs out. */
void particle_keyframe_update(KeyframeParticle *particle)
{
    KeyframeState *data;
    ParticleKeyframes *anim;
    s32 age;
    f32 blend;

    data = &particle->st;
    anim = data->anim;
    vec_scale(data, data, (anim->drag - 1.0f) * 1.2f + 1.0f);
    vec_add_ab(&particle->pos, &particle->pos, &particle->st);
    particle->roll = particle->roll + data->spin;
    age = (s16)(anim->total_life - particle->life);
    if (anim->frames[data->key + 1] < age && data->key < anim->last_key) {
        data->key = (u16)data->key + 1;
    }
    blend = (f32)(age - anim->frames[data->key]) / (f32)(anim->frames[data->key + 1] - anim->frames[data->key]);

    particle->color = func_L01_00447470_0046FE60(anim->colors[data->key], anim->colors[data->key + 1], blend);
    particle->size = ((f32)anim->sizes[data->key] + blend * (f32)(anim->sizes[data->key + 1] - anim->sizes[data->key])) * 1000.0f;

    if (timer_tick_short((s16 *)&particle->life) != 0) {
        particle_free((Obj *)particle);
    }
}
/* localdecomp:end func_L01_0046FE60 */

LINKER_REMNANT("asm/levels", func_L01_0046FFF8);

/* localdecomp:start func_L01_00470000 */
typedef struct {
    u8 pad0[0x10];
    s128 pos;
    u8 state;
    u8 pad21[0x31 - 0x21];
    u8 unk31;
    u8 pad32[2];
    u16 unk34;
} GlowMoby;
typedef struct {
    GlowMoby *moby;
    u8 pad4[2];
    s16 point;
    u8 pad8[3];
    s8 max_alpha;
} MobyGlowLink;
typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 pad9[0x10 - 0x9];
    s128 pos;
    MobyGlowLink att;
} MobyGlowParticle;

extern s32 decrement_packed_countdown_00470000(u8 *, s32);
extern void particle_free(Obj *);
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern vu0_v4 camera_position_00470000;

/* Update of particle type 0x57, a glow on a moby: fades its alpha up to a set level while a byte
   at the moby's +0x31 is set (probably drawn) and down otherwise, and keeps it on the moby or a
   point of it, pulled toward the camera. Fades out and frees it once the moby is gone. */
void particle_moby_glow_update(MobyGlowParticle *particle) {
    vu0_v4 point_pos;
    vu0_v4 to_camera;
    MobyGlowLink *link;
    GlowMoby *moby;
    s32 alpha;
    s32 max_alpha;

    if (particle == 0) {
        return;
    }
    link = &particle->att;
    particle->roll++;
    moby = link->moby;
    if (moby == 0 || moby->state == 0xFE || moby->state == 0xFD) {
        if (decrement_packed_countdown_00470000((u8 *)&particle->color, 4)) {
            particle_free((Obj *)particle);
        }
        return;
    }
    alpha = particle->color >> 24;
    max_alpha = link->max_alpha;
    if (moby->unk31 != 0 && !(moby->unk34 & 2)) {
        if (alpha < max_alpha) {
            alpha += 4;
            if (max_alpha < alpha) {
                alpha = max_alpha;
            }
        }
    } else {
        alpha -= 4;
        if (alpha < 0) {
            alpha = 0;
        }
    }
    particle->color = (particle->color & 0xFFFFFF) | (alpha << 24);
    if (link->point == -1) {
        particle->pos = link->moby->pos;
        return;
    }
    moby_point_position(link->moby, link->point, &point_pos);
    vec_sub_ba(&to_camera, &camera_position_00470000, &point_pos);
    vec_set_length(&to_camera, &to_camera, 0.4f);
    vec_add_ab(&particle->pos, &point_pos, &to_camera);
}
/* localdecomp:end func_L01_00470000 */

LINKER_REMNANT("asm/levels", func_L01_00470148);
