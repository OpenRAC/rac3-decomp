#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/variants/levels/shared/particles/particle_burst_update.h"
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
} OrbitTrailParticle;
typedef struct {
    f32 *centre;
    f32 radius;
    f32 angle;
    f32 speed;
    f32 growth;
    u8 spin;
} ParticleOrbit;
typedef struct {
    u8 pad0[8];
    u8 roll;
    u8 pad9[3];
    f32 size;
    f32 x;
    f32 pad20;
    f32 z;
    f32 pad28;
    ParticleOrbit o;
} OrbitingParticle;

/* declared by `particle_glow_update` in L01_00470A28.c, which this file was cut from */
extern f32 rand_range(f32, f32), vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_fire_puff(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern void vec_copy_unless_flag(void *, void *);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);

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
} BurstPartData;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 color;
    u8 roll, b9;
    s16 life;
    f32 size;
    vu0_v4 pos;
    BurstPartData s;
} BurstPartParticle;
extern s32 timer_tick(void *);
extern int timer_tick_short(short *);
extern void vec_copy_unless_flag(void *, void *);
extern void particle_free(Obj *);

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
void particle_burst_update(BurstPartParticle *particle) {
    BurstPartData *data = &particle->s;
    vu0_v4 step;
    s32 age;
    u8 start_alpha;
    s32 half_alpha;
    s32 alpha;
    f32 blend;
    f32 start_size;
    particle->roll += data->spin;
    if (timer_tick(&data->delay)) {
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
        if (particle->pos.x < 2.0f || 1021.0f < particle->pos.x || particle->pos.y < 2.0f || 1021.0f < particle->pos.y || particle->pos.z < 2.0f || 1021.0f < particle->pos.z || timer_tick_short(&particle->life)) {
            particle_free((Obj *)particle);
            return;
        }
    }
    if (particle->pos.w != 0.0f) {
        if (particle->pos.w == 2.0f) {
            vec_copy_unless_flag(&particle->pos, &particle->pos);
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
} GrowingDropData;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    GrowingDropData q;
} GrowingDropParticle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);

/* Update of particle type 0x5E: grows it and moves it under gravity, with a pale color whose
   alpha is the frames left. */
void particle_growing_drop_update(GrowingDropParticle *particle) {
    GrowingDropData *data = &particle->q;
    Vec4 velocity;
    data->age_time = data->age_time + 0.001f;
    data->vel.z = data->vel.z - 0.0043200003f;
    particle->size = data->growth_rate * data->age_time * 210000.0f;
    velocity = particle->q.vel;
    vec_add_ba(&particle->pos, &particle->pos, &velocity);
    particle->color = (particle->life << 24) | 0xFFD2D2;
    particle->roll += data->spin;
    if (timer_tick_short(&particle->life) != 0) {
        particle_free((Obj *)particle);
    }
}
/* localdecomp:end func_L01_004710F8 */

/* localdecomp:start func_L01_004711C0 */
#include "vu0.h"
/* Update of particle type 0x5F, a two-ended streak: moves it under gravity, puts the tail 0.4 of
   the velocity behind the head and fades both ends near the end of its life. */
void particle_streak_update(u8 *particle) {
    u8 *velocity = particle + 0x30;
    vu0_v4 old_pos;
    vu0_v4 trail;
    f32 speed;
    s32 life_left;
    s32 fade_frames;
    s32 alpha;
    if (timer_tick_short((s16 *)(particle + 0xA)) != 0) {
        particle_free((Obj *)particle);
        return;
    }
    *(vu0_q *)&old_pos = *(vu0_q *)(particle + 0x10);
    vec_add_ba(particle + 0x10, particle + 0x10, velocity);
    *(f32 *)(velocity + 8) = *(f32 *)(velocity + 8) - *(f32 *)(velocity + 0xC);
    speed = vec_length(velocity);
    vec_set_length(&trail, velocity, speed * 0.4f);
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
} DampedFallData;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    DampedFallData q;
} DampedFallParticle;

__asm__(".extern D_L01_001D7F84, 4");
extern f32 particle_damped_fall_drag;
extern void vec_scale(void *, void *, f32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);

/* Update of particle type 0x60: damps and moves it under gravity, keeps alpha 64 until its last
   frames and then fades it out. */
void particle_damped_fall_update(DampedFallParticle *particle) {
    DampedFallData *data = &particle->q;
    vec_scale(data, data, particle_damped_fall_drag);
    data->f8 = data->f8 - data->gravity;
    vec_add_ab(&particle->pos, &particle->pos, data);
    if (particle->life < data->fade_frames) {
        particle->color = ((s32)((f32)particle->life / (f32)data->fade_frames * 64.0f) << 24) | 0x808080;
    } else {
        particle->color = 0x40808080;
    }
    particle->roll += *((u8 *)data + 0x14);
    if (timer_tick_short(&particle->life) != 0) {
        particle_free((Obj *)particle);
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
extern u8 *particle_sprite_textures[];
extern GeSpr *particle_alloc(s32);
extern s32 rand_below(s32);
extern void particle_sprite_update();
/* Spawns a sprite (particle type 0x61) whose size and alpha go from start to end values over
   life frames, flying with a velocity under gravity. Returns the particle, or 0. */
GeSpr *particle_spawn_sprite(ge_q *start_pos, f32 *velocity, s32 life, s32 color, s32 spin, s32 start_alpha, s32 end_alpha, f32 start_size,
                         f32 end_size, f32 gravity, s32 texture_entry) {
    GeSpr *particle = particle_alloc(0x61);
    GeSub *data;
    if (particle != 0) {
        particle->pos = *start_pos;
        particle->b9 = 0x44;
        particle->b3 = 0x48;
        particle->color = (start_alpha << 24) | color;
        particle->b1 = 0;
        particle->size = start_size;
        particle->roll = rand_below(0xFF);
        particle->b2 = particle_sprite_textures[0][texture_entry];
        particle->life = life;
        data = &particle->sub;
        data->x = velocity[0];
        data->y = velocity[1];
        data->z = velocity[2];
        data->fn = particle_sprite_update;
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
} SpriteParticleData;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    SpriteParticleData q;
} SpriteParticle;

extern s32 level_custom_gravity;
extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);
extern void vec_copy_unless_flag_00471530(void *, void *);
extern void gravity_up(void *, void *);
extern void vec_set_length(void *, void *, f32);

/* Update of the sprite (particle type 0x61): steps its alpha, size and roll and moves it with
   moving platforms. Gravity is straight down, or along the direction `gravity_up` gives
   when a flag is set. */
void particle_sprite_update(SpriteParticle *particle) {
    SpriteParticleData *data;
    Vec4 velocity;
    Vec4 up;
    if (timer_tick_short(&particle->life) != 0) {
        particle_free((Obj *)particle);
        return;
    }
    data = &particle->q;
    particle->color = (particle->color & 0xFFFFFF) | (((particle->color >> 24) + data->alpha_step) << 24);
    velocity.x = data->f0;
    velocity.y = data->f4;
    velocity.z = data->f8;
    velocity.w = 0.0f;
    vec_add_ab(&particle->pos, &particle->pos, &velocity);
    vec_copy_unless_flag_00471530(&particle->pos, &particle->pos);
    if (level_custom_gravity == 0) {
        data->f8 = data->f8 - data->gravity;
    } else {
        gravity_up(&particle->pos, &up);
        vec_set_length(&up, &up, -data->gravity);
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
} LerpFallData;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    LerpFallData q;
} LerpFallParticle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);

/* Update of particle type 0x62: steps its alpha, size and roll and moves it under gravity until
   its timer runs out. */
void particle_lerp_fall_update(LerpFallParticle *particle) {
    LerpFallData *data = &particle->q;
    Vec4 velocity;
    if (timer_tick_short(&particle->life) != 0) {
        particle_free((Obj *)particle);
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
} PushableSmokeData;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    PushableSmokeData q;
} PushableSmokeParticle;

typedef struct {
    u8 pad0[0x80];
    Vec4 pos;
    u8 pad90[0x170 - 0x90];
    f32 speed;
} HeroPushSource;

extern HeroPushSource hero;
extern s32 frame_counter_00471748;
__asm__(".extern D_L01_001DFB40_00471748, 16");
extern vu0_v4 game_camera;
extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);
extern void vec_copy_unless_flag(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_distance(void *, void *);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);

/* Update of particle type 0x63, probably smoke: drifts and slows with a slight sway, is pushed
   aside and spun when the moving hero is within 1.05 units, and fades out. Two color sets are
   chosen by the length of the fade. */
void particle_pushable_smoke_update(PushableSmokeParticle *particle) {
    PushableSmokeData *data = &particle->q;
    Vec4 push;
    Vec4 hero_pos;
    s32 fade_frames;
    Vec4 *hero_pos_ptr;

    vec_copy_unless_flag(&particle->pos, &particle->pos);
    vec_scale(data, data, 0.9f);
    data->f8 = data->f8 - data->gravity;
    vec_add_ab(&particle->pos, &particle->pos, data);
    hero_pos_ptr = &hero.pos;
    if (vec_distance(&particle->pos, hero_pos_ptr) < 1.05f) {
        if (hero.speed != 0.0f) {
            hero_pos = *hero_pos_ptr;
            vec_sub_ab(&push, &particle->pos, &hero_pos);
            vec_set_length(&push, &push, hero.speed * 0.2f + rand_range(0.1f, 2.0f) * 0.020000001f * 0.15f);
            particle->roll += (s32)((f32)data->spin * hero.speed * 0.5f);
            vec_add_ab(&particle->pos, &particle->pos, &push);
        }
    }
    if (frame_counter_00471748 % 10 == 0) {
        f32 sway;
        data->sway_phase = angle_add(data->sway_phase, 1.0f);
        sway = fast_sin(data->sway_phase) * 0.0075f;
        vec_set_length(&push, &game_camera, sway);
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
    if (timer_tick_short(&particle->life) != 0) {
        particle_free((Obj *)particle);
    }
}
/* localdecomp:end func_L01_00471748 */

/* localdecomp:start func_L01_00471A30 */
extern int timer_tick_short(short *);
extern u8 *particle_floor_fall_textures[];
extern f32 particle_floor_fall_growth;
__asm__(".extern D_L35_001D7DB4, 4");

/* Update of particle type 0x64: moves it by its velocity and an optional second one, applies
   gravity once its timer has run out, grows it when it uses the first texture of its list, and
   frees it below its floor height. */
void particle_floor_fall_update(char *particle) {
    char *data = particle + 0x20;
    char *extra_velocity;
    if (timer_tick_short((short *)(particle + 0xA))) {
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
    if ((u8)particle[2] == particle_floor_fall_textures[0][0]) {
        *(f32 *)(particle + 0xC) += particle_floor_fall_growth * 0.020000001f * 210000.0f;
    }
    if (*(f32 *)(particle + 0x18) < *(f32 *)(data + 0x10)) {
        particle_free((Obj *)particle);
    }
}
/* localdecomp:end func_L01_00471A30 */

/* localdecomp:start func_L01_00471B20 */
extern void particle_free(Obj *);


extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_between(f32, f32);

/* Update of particle type 0x65: circles it in the x-z plane round a center while its size
   changes, and frees it when the angle reaches the end angle. */
void particle_orbit_update(OrbitingParticle *particle) {
    ParticleOrbit *orbit = &particle->o;

    particle->roll += orbit->spin;
    orbit->angle = angle_add(orbit->angle, orbit->speed);
    particle->size += orbit->growth;
    particle->x = particle->o.centre[0] + orbit->radius * fast_cos(orbit->angle);
    particle->z = particle->o.centre[2] + orbit->radius * fast_sin(orbit->angle);
    if (angle_between(orbit->angle, particle->o.centre[4]) < __builtin_fabsf(orbit->speed + orbit->speed)) {
        ((void (*)(OrbitingParticle *))particle_free)(particle);
    }
}
/* localdecomp:end func_L01_00471B20 */

/* localdecomp:start func_L01_00471BF0 */
extern u8 *particle_alloc_00471BF0(s32);
extern u8 *D_L01_00221230_00471BF0[];
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern f32 raycast_down_height_front(void *, s32, s32, f32);

/* Spawns particle type 0x66, a small flake with a random size, gravity and spin that settles on
   the ground below pos. n is the life, converted by 5/6. Returns the particle, or 0. */
u8 *particle_spawn_ash_flake(s128 *pos, s128 *velocity, s32 life) {
    u8 *particle = particle_alloc_00471BF0(0x66);
    u8 *data;
    u8 *particle_pos;
    if (particle != 0) {
        particle[9] = 0x42;
        particle[3] = 0x44;
        particle[1] = 0;
        data = particle + 0x20;
        particle_pos = particle + 0x10;
        particle[2] = D_L01_00221230_00471BF0[0][0];
        *(f32 *)(particle + 0xC) = rand_range(0.03f, 0.175f) * 210000.0f;
        particle[8] = rand_below(0xFF);
        *(s16 *)(particle + 0xA) = (life * 5 + 2) / 6;
        *(s128 *)(particle + 0x10) = *pos;
        *(s128 *)(particle + 0x20) = *velocity;
        *(f32 *)(data + 0xC) = rand_range(4.6f, 8.6f) * 0.00040000002f;
        *(f32 *)(data + 0x18) = *(f32 *)(particle + 0xC) + *(f32 *)(particle + 0xC);
        *(s16 *)(data + 0x16) = rand_int(0, 3);
        *(s16 *)(data + 0x14) = (life / 2 * 5 + 2) / 6;
        *(f32 *)(data + 0x1C) = rand_angle();
        *(f32 *)(data + 0x10) = raycast_down_height_front(particle_pos, 0, 0, 0.5f);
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
} AshFlakeData;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 color;
    u8 roll, b9;
    s16 life;
    f32 fC;
    vu0_v4 pos;
    AshFlakeData s;
} AshFlakeParticle;
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern int timer_tick_short(short *);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void particle_free(Obj *);
extern vu0_v4 game_camera;
extern s32 frame_counter;

/* Update of particle type 0x66: slows it, lets it fall with a slight sway until it is close to
   the ground height, re-checks the ground there, and fades it out near the end. */
void particle_ash_flake_update(AshFlakeParticle *particle) {
    AshFlakeData *data = &particle->s;
    vu0_v4 *pos = &particle->pos;
    vu0_v4 vec;
    f32 sway;
    vec_scale(data, data, 0.9f);
    vec_add_ab(&particle->pos, &particle->pos, data);
    if (data->ground_height + 0.25f < particle->pos.z) {
        data->f8 -= data->gravity;
        particle->roll += data->spin;
        if (frame_counter % 10 == 0) {
            data->sway_phase = angle_add(data->sway_phase, 1.0f);
            sway = fast_sin(data->sway_phase) * 0.0075f;
            vec_set_length(&vec, &game_camera, sway);
            vec_add_ab(data, data, &vec);
        }
    } else {
        vec = particle->pos;
        vec.z -= 0.35f;
        if (coll_line(pos, &vec, 2, 0, 0) == 0) {
            data->ground_height = raycast_down_height_front(pos, 0, 0, 0.5f);
        }
    }
    if (particle->life < data->fade_frames) {
        particle->color = ((s32)((f32)particle->life / (f32)data->fade_frames * 128.0f) << 24) | 0x50505;
    } else {
        particle->color = 0x9F050505;
    }
    if (timer_tick_short(&particle->life)) {
        particle_free((Obj *)particle);
    }
}
/* localdecomp:end func_L01_00471D88 */

LINKER_REMNANT("asm/levels", func_L01_00471F70);

/* localdecomp:start func_L01_00471F78 */
extern void particle_free(Obj *);
extern s32 timer_tick_short(s16 *);
/* Update of particle type 0x67: frees it when its timer runs out. */
void particle_lifetime_update(u8 *particle) {
    if (((s32 (*)(u8 *))timer_tick_short)(particle + 10)) {
        ((void (*)(u8 *))particle_free)(particle);
    }
}
/* localdecomp:end func_L01_00471F78 */

/* localdecomp:start func_L01_00471FB0 */
typedef struct {
    vu0_v4 vel;
    s32 max_alpha;
    s32 timed;
} AmbientParticleData;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 pad9;
    s16 life;
    u8 pad0C[4];
    vu0_v4 pos;
    AmbientParticleData s20;
} AmbientParticle;

extern f32 camera_position_z[];
extern s32 ambient_particle_count;
extern s32 ambient_particle_count_00471FB0;
__asm__(".extern D_L01_001E02B4_00471FB0, 4");
extern f32 ambient_particle_wind;
__asm__(".extern D_L01_001E02C0, 16");
extern s32 frame_counter;
extern vu0_v4 D_L01_001E29F0;
extern void vec_copy_unless_flag(void *, void *);
extern f32 fast_sin(f32);

/* Update of particle type 0x68, a drifting ambient particle: fades in, and fades out once it is
   7 below the camera or its optional timer ends, then frees itself and lowers a shared count.
   Without the timer it also sways. */
void particle_ambient_drift_update(AmbientParticle *particle)
{
    AmbientParticleData *data;
    vu0_v4 sway;
    s32 alpha;
    s32 rgba;
    f32 height;

    data = &particle->s20;
    height = particle->pos.z - camera_position_z[0];
    if (height < -7.0f || (data->timed != 0 && timer_tick_short((s16 *)&particle->life) != 0)) {
        alpha = data->max_alpha - 1;
        data->max_alpha = alpha;
        if (alpha <= 0) {
            particle_free((Obj *)particle);
            ambient_particle_count_00471FB0 = ambient_particle_count - 1;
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
    vec_add_ab(&particle->pos, &particle->pos, &ambient_particle_wind);
    vec_copy_unless_flag(&particle->pos, &particle->pos);
    if (data->timed == 0) {
        height = fast_sin((f32)(frame_counter & (particle->life - 1)) / (f32)particle->life * 6.2831855f);
        vec_scale(&sway, &D_L01_001E29F0, height * 0.020000001f);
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
} PlatformLerpData;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    PlatformLerpData q;
} PlatformLerpParticle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);
extern void vec_copy_unless_flag(void *, void *);

/* Update of particle type 0x69: steps its alpha, size and roll and moves it under gravity and
   with moving platforms until its timer runs out. */
void particle_lerp_fall_platform_update(PlatformLerpParticle *particle) {
    PlatformLerpData *data;
    Vec4 velocity;
    if (timer_tick_short(&particle->life) != 0) {
        particle_free((Obj *)particle);
        return;
    }
    data = &particle->q;
    particle->color = (particle->color & 0xFFFFFF) | (((particle->color >> 24) + data->alpha_step) << 24);
    velocity.x = data->f0;
    velocity.y = data->f4;
    velocity.z = data->f8;
    velocity.w = 0.0f;
    vec_add_ba(&particle->pos, &particle->pos, &velocity);
    vec_copy_unless_flag(&particle->pos, &particle->pos);
    data->f8 = data->f8 - data->gravity;
    particle->roll += data->spin;
    particle->size += data->size_step;
}
/* localdecomp:end func_L01_00472158 */

/* localdecomp:start func_L01_00472238 */
#include "vu0.h"
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern u8 *particle_ember_smoke_textures[];
typedef struct {
    f32 f0, f4, f8;
    s32 end_color;
    u8 spin, total_life, alpha, phase;
    f32 start_size, end_size, speed_scale;
} EmberSmokeData;
typedef struct {
    u8 b0, b1, b2, b3;
    u32 color;
    u8 b8, b9;
    s16 hA;
    u32 wC;
    vu0_v4 v10;
    EmberSmokeData q;
} EmberSmokeParticle;
/* Spawns particle type 0x6A, probably a smoke puff: a random dark color and alpha, growing from
   a small to a large random size, with velocity scaled by speed_scale. Returns the particle, or
   0. */
EmberSmokeParticle *particle_spawn_ember_smoke(vu0_v4 *pos, f32 *velocity, f32 speed_scale, s32 blend, s32 life) {
    EmberSmokeParticle *particle = (EmberSmokeParticle *)particle_alloc(0x6A);
    EmberSmokeData *data;
    vu0_q t;
    s32 grey;
    if (particle != 0) {
        t = *(vu0_q *)pos;
        particle->b3 = blend;
        data = &particle->q;
        *(vu0_q *)&particle->v10 = t;
        particle->b1 = 0;
        particle->b9 = 0x44;
        particle->b8 = rand_below(0xFF);
        particle->b2 = particle_ember_smoke_textures[0][0];
        particle->hA = life;
        data->f0 = velocity[0];
        data->f4 = velocity[1];
        data->f8 = velocity[2];
        grey = rand_int(0xF, 0x1F);
        data->end_color = (grey << 16) + (grey << 8) + grey;
        data->spin = rand_int(1, 4);
        data->total_life = life;
        data->phase = 0;
        data->alpha = rand_int(0x5F, 0x7F);
        data->start_size = rand_range(0.0625f, 0.125f) * 210000.0f;
        data->end_size = rand_range(0.5f, 0.6f) * 210000.0f;
        data->speed_scale = speed_scale;
        particle->color = (data->alpha << 24) | 0x103080;
    }
    return particle;
}
/* localdecomp:end func_L01_00472238 */

/* localdecomp:start func_L01_004723B0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_4723B0;
extern void vec_copy_unless_flag(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern f32 quad_ease_out(f32);
extern f32 float_squared(f32);

/* Update of particle type 0x6A: in its first phase it changes color and grows while its movement
   eases out; when that timer ends it gets 17 more frames to fade out, then it is freed. */
void particle_ember_smoke_update(u8 *particle)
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
    vec_copy_unless_flag(particle + 0x10, particle + 0x10);
    life_left = (f32)*(s16 *)(particle + 0xA) / (f32)data[0x11];
    age_fraction = 1.0f - life_left;
    if (data[0x13] == 0) {
        *(u32 *)(particle + 4) = colour_lerp(0x103080, *(s32 *)(data + 0xC), age_fraction) | (data[0x12] << 24);
        *(f32 *)(particle + 0xC) = *(f32 *)(data + 0x14) + (*(f32 *)(data + 0x18) - *(f32 *)(data + 0x14)) * age_fraction;
        vec_scale(&step, &velocity, *(f32 *)(data + 0x1C) * quad_ease_out(age_fraction));
    } else {
        f32 fade = float_squared(age_fraction);
        f32 alpha = (f32)data[0x12];
        *(u32 *)(particle + 4) = *(s32 *)(data + 0xC) | ((s32)(alpha - alpha * fade) << 24);
        vec_scale(&step, &velocity, *(f32 *)(data + 0x1C));
    }
    vec_add_ba(particle + 0x10, &step, particle + 0x10);
    particle[8] = particle[8] + data[0x10];
    if (timer_tick_short((s16 *)(particle + 0xA)) != 0) {
        if (data[0x13] == 0) {
            data[0x13] = 1;
            data[0x11] = 0x11;
            *(s16 *)(particle + 0xA) = 0x11;
        } else {
            particle_free((Obj *)particle);
        }
    }
}
/* localdecomp:end func_L01_004723B0 */

/* localdecomp:start func_L01_00472560 */
extern u8 *particle_alloc_00472560(s32);
extern u8 *particle_ranged_ember_textures[];
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);

/* Spawns particle type 0x6B, a dark puff with random spin, size and speed that travels at most
   scale units along vel. Returns the particle, or 0. */
u8 *particle_spawn_ranged_ember_smoke(s128 *pos, f32 *velocity, f32 max_distance, s32 blend, s32 life) {
    u8 *particle;
    u8 *data;
    s32 grey;

    particle = particle_alloc_00472560(0x6B);
    if (particle != 0) {
        *(s128 *)(particle + 0x10) = *pos;
        particle[3] = blend;
        particle[1] = 0;
        data = particle + 0x20;
        particle[9] = 0x44;
        particle[8] = rand_below(0xFF);
        particle[2] = *particle_ranged_ember_textures[0];
        *(s16 *)(particle + 0xA) = life;
        *(f32 *)(data + 0) = velocity[0];
        *(f32 *)(data + 4) = velocity[1];
        *(f32 *)(data + 8) = velocity[2];
        grey = rand_int(0xF, 0xB);
        *(s32 *)(data + 0xC) = (grey << 16) + (grey << 8) + grey;
        data[0x10] = rand_int(1, 4);
        data[0x11] = life;
        data[0x13] = 0;
        data[0x12] = rand_int(0x5F, 0x7F);
        *(f32 *)(data + 0x18) = rand_range(0.125f, 0.15f) * 0.5f * 210000.0f;
        *(f32 *)(data + 0x1C) = rand_range(0.25f, 0.5f) * 210000.0f;
        data[0x14] = (s32)(max_distance * 128.0f);
        data[0x15] = (s32)(rand_range(0.9f, 1.1f) * 0.10000001f * 128.0f);
        data[0x16] = (s32)(rand_range(0.0f, 0.0125f) * 128.0f);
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
} RangedEmberData;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_v4 pos;
    RangedEmberData p;
} RangedEmberParticle;

extern s32 colour_lerp(s32, s32, f32);
extern f32 float_squared(f32);

/* Update of particle type 0x6B: first changes color and size while its speed goes from the start
   to the end value, then fades out over 17 frames. It moves along its velocity until it has gone
   its full distance. */
void particle_ranged_ember_smoke_update(RangedEmberParticle *particle) {
    RangedEmberData *data;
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
    vec_copy_unless_flag(&particle->pos, &particle->pos);
    age_fraction = 1.0f - (f32)particle->life / (f32)data->total_life;
    if ((data->flags & 1) == 0) {
        particle->color = colour_lerp(0x103080, data->end_color, age_fraction) | (data->alpha << 24);
        speed = start_speed + (end_speed - start_speed) * age_fraction;
        particle->size = data->start_size + (data->end_size - data->start_size) * age_fraction;
    } else {
        fade = float_squared(age_fraction);
        speed = end_speed;
        particle->color = data->end_color | ((s32)((f32)data->alpha - (f32)data->alpha * fade) << 24);
    }
    /* Speeds and distances are bytes in units of 1/128. Flag 1: fading out; flag 2: stopped
       moving. */
    if ((data->flags & 2) == 0) {
        vec_scale(&step, &velocity, speed);
        travelled = travelled + speed;
        vec_add_ab(&particle->pos, &particle->pos, &step);
        if (travelled <= max_distance) {
            data->travelled = (s32)(travelled * 128.0f);
        } else {
            data->flags = data->flags | 2;
            vec_scale(&step, &velocity, max_distance - travelled);
            vec_add_ab(&particle->pos, &step, &particle->pos);
        }
    }
    particle->roll = particle->roll + data->spin;
    if (timer_tick_short(&particle->life) != 0) {
        if ((data->flags & 1) == 0) {
            data->flags = data->flags | 1;
            data->total_life = 17;
            particle->life = 17;
        } else {
            particle_free((Obj *)particle);
        }
    }
}
/* localdecomp:end func_L01_00472758 */
