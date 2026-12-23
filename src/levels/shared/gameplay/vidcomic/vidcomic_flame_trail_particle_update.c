#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern s32 frame_counter;
extern s32 coll_line(void *, void *, s32, void *, s32);

/* localdecomp:start func_L30_00351558 */
#include "vu0.h"
typedef int q_00351558 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00351558;
typedef struct {
    u8 p0[0x68];
    u8 *vars;      /* 0x68 */
    u8 p6C[0xAA - 0x6C];
    s16 class_id;  /* 0xAA */
} VidcomicFlameMoby;
typedef struct {
    V_00351558 dir;       /* 0x00 */
    VidcomicFlameMoby *attacker; /* 0x10 */
    s32 flags;            /* 0x14 */
    u8 b18;
    u8 b19;
    u16 class_id;      /* 0x1A */
    f32 f1C;
    s32 f20;
} VidcomicFlameDamage;
typedef struct {
    VidcomicFlameMoby *moby;  /* 0x0 */
    u8 p4[4];
    u8 b8;
    u8 b9;
    u16 hA;
    f32 fC;
} VidcomicFlameTrailData;
typedef struct {
    u8 p0[2];
    u8 b2;
    u8 b3;
    s32 i4;
    u8 p8[2];
    s16 hA;
    s32 iC;
    V_00351558 v10;
    V_00351558 v20;
    u8 p30[0x2C - 0x30 + 0x10];
} VidcomicFlameTrailParticle;
typedef struct { u8 p0[0x18]; VidcomicFlameMoby *hit; } VidcomicFlameCollResult;

__asm__(".extern D_L30_001DD8AC, 4");
__asm__(".extern D_L30_001DD8B0, 4");
__asm__(".extern D_L30_001DD8B4, 4");
__asm__(".extern D_L30_001DD8B8, 4");
__asm__(".extern D_L30_001DD8BC, 4");
__asm__(".extern D_L30_001DD8C0, 4");
__asm__(".extern D_L30_001DD8C4, 4");
__asm__(".extern D_L30_001DD8C8, 4");
__asm__(".extern D_L30_001DD8CC, 4");
__asm__(".extern D_L30_001DD8D0, 4");
__asm__(".extern D_L30_001DD8F4, 4");
__asm__(".extern D_L30_001DD8F8, 4");
__asm__(".extern D_L30_001DD8FC, 4");
__asm__(".extern D_L30_001DD900, 4");
__asm__(".extern D_L30_001DD860, 4");
__asm__(".extern D_L30_001DD958, 4");
__asm__(".extern D_L30_001DD95C, 4");
__asm__(".extern D_L30_001DD960, 4");
__asm__(".extern D_L30_001DD964, 4");
__asm__(".extern D_L30_001DD968, 4");
__asm__(".extern D_L30_001DD96C, 4");
__asm__(".extern D_L30_001DD970, 4");
extern s32 vidcomic_flame_trail_color_a;
extern s32 vidcomic_flame_trail_color_b;
extern f32 D_L30_001DD8B4;
extern f32 D_L30_001DD8B8;
extern f32 vidcomic_flame_trail_fade_ease;
extern f32 vidcomic_flame_trail_rise_per_age;
extern f32 vidcomic_flame_trail_rise_offset_max;
extern f32 vidcomic_flame_trail_rise_offset_min;
extern f32 vidcomic_flame_trail_length_start;
extern f32 vidcomic_flame_trail_length_end;
extern s32 vidcomic_flame_trail_alt_texture_index;
extern f32 D_L30_001DD8F8;
extern f32 D_L30_001DD8FC;
extern s32 D_L30_001DD900;
extern f32 vidcomic_flame_trail_damage;
extern s32 vidcomic_flame_flake_life_max;
extern s32 vidcomic_flame_flake_life_min;
extern f32 vidcomic_flame_trail_puff_rate_end;
extern f32 vidcomic_flame_trail_puff_rate_start;
extern f32 vidcomic_flame_trail_puff_accumulator;
extern f32 vidcomic_flame_trail_puff_rise_speed;
extern f32 vidcomic_flame_trail_puff_y_offset;
extern u8 vidcomic_flame_trail_emitter[] __attribute__((section(".sdata")));
extern u8 *particle_texture_list_l30[];
__asm__(".extern D_L30_0021F278, 16");
extern s32 frame_counter;
__asm__(".extern D_L30_001DF2C0, 16");
extern VidcomicFlameCollResult coll_result;
extern s32 rand_color_between(s32, s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 progress_ease_in(s32, s32, f32);
extern f32 lerp(f32, f32, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void damage_queue(void *, void *);
extern void particle_spawn_ash_flake(void *, void *, s32);

/* Particle update callback for the particles a flame leaves behind. It drifts and sways, fades
   out, occasionally tests for collision and queues damage on what it touches, and sometimes
   spawns a further puff. */
void vidcomic_flame_trail_particle_update(VidcomicFlameTrailParticle *particle, VidcomicFlameTrailData *data) {
    VidcomicFlameMoby *moby;
    u8 *emitter;
    f32 age_phase;
    f32 f;
    f32 dz;

    if (data == 0) return;
    moby = data->moby;
    emitter = vidcomic_flame_trail_emitter;
    if (moby == 0) return;
    if (emitter == 0) return;
    if (data->b9 & 1) {
        qzero(&particle->v10);
        qzero(&particle->v20);
        data->fC = 0;
        particle->i4 = rand_color_between(vidcomic_flame_trail_color_a, vidcomic_flame_trail_color_b);
        particle->iC = rand_color_between(vidcomic_flame_trail_color_a, vidcomic_flame_trail_color_b);
        if (rand_int(0, 1) == 0) {
            particle->b2 = particle_texture_list_l30[0][vidcomic_flame_trail_alt_texture_index];
        }
        *(f32 *)((u8 *)particle + 0x2C) = rand_range(D_L30_001DD8B4, D_L30_001DD8B8);
        particle->b3 = emitter[0x10];
    }
    age_phase = progress_ease_in(particle->hA, data->b8 << 2, 0.0f);
    f = lerp(vidcomic_flame_trail_rise_offset_min, vidcomic_flame_trail_rise_offset_max, data->hA * (1.0f / 65536.0f));
    dz = ((data->b8 * 4 - particle->hA) + f) * vidcomic_flame_trail_rise_per_age;
    particle->v10.x = particle->v20.x = particle->v20.x + data->fC;
    particle->v20.z += dz;
    particle->v10.z = particle->v20.z + lerp(vidcomic_flame_trail_length_start, vidcomic_flame_trail_length_end, age_phase);
    if ((frame_counter & 0xF) == (((s32)particle >> 8) & 0xF) &&
        coll_line(&particle->v10, &particle->v20, 1, moby, 0) != 0) {
        VidcomicFlameCollResult *collision = &coll_result;
        if (collision->hit != 0) {
            V_00351558 push;
            VidcomicFlameDamage damage;
            VidcomicFlameMoby *hit_moby;
            qzero(&push);
            push.x = data->fC;
            damage.dir = push;
            damage.flags = 0x1010000;
            damage.f1C = vidcomic_flame_trail_damage;
            damage.f20 = 1;
            damage.attacker = moby;
            vec_set_length(&damage, &damage, 1.0f);
            damage.b18 = 3;
            damage.b19 = 2;
            damage.dir.w = 5627.925f;
            damage.class_id = moby->class_id;
            damage_queue(collision->hit, &damage);
            hit_moby = collision->hit;
            if (hit_moby != 0 && hit_moby->class_id >= 0x175F && hit_moby->class_id < 0x1762) {
                *(s32 *)(hit_moby->vars + 0xA8) = D_L30_001DD900;
            }
        }
    }
    particle->i4 = (particle->i4 & 0xFFFFFF) + ((s32)(progress_ease_in(data->b8 - particle->hA, data->b8, vidcomic_flame_trail_fade_ease) * 128.0f) << 24);
    particle->iC = (particle->iC & 0xFFFFFF) + ((s32)(progress_ease_in(data->b8 - particle->hA, data->b8, vidcomic_flame_trail_fade_ease) * 128.0f) << 24);
    particle->v10.w = lerp(D_L30_001DD8F8, D_L30_001DD8FC, age_phase);
    vidcomic_flame_trail_puff_accumulator += lerp(vidcomic_flame_trail_puff_rate_start, vidcomic_flame_trail_puff_rate_end, age_phase);
    if (vidcomic_flame_trail_puff_accumulator > 1.0f) {
        V_00351558 push;
        V_00351558 p;
        vidcomic_flame_trail_puff_accumulator -= 1.0f;
        qzero(&push);
        push.z = vidcomic_flame_trail_puff_rise_speed;
        *(q_00351558 *)&p = *(q_00351558 *)&particle->v20;
        p.y += vidcomic_flame_trail_puff_y_offset;
        particle_spawn_ash_flake(&p, &push, rand_int(vidcomic_flame_flake_life_min, vidcomic_flame_flake_life_max));
    }
}
/* localdecomp:end func_L30_00351558 */

/* localdecomp:start func_L30_003518F0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003518F0;
typedef struct {
    u8 p0[0x10];
    V_003518F0 pos;  /* 0x10 */
    u8 p20[0x48];
    u8 *vars;        /* 0x68 */
} VidcomicFlameSparkOwner;
typedef struct {
    u8 p0[4];
    s32 color;       /* 0x4 */
    u8 b8;
    u8 p9;
    s16 hA;
    f32 fC;
    V_003518F0 pos;  /* 0x10 */
} VidcomicFlameSparkParticle;
typedef struct {
    VidcomicFlameSparkOwner *moby; /* 0x0 */
    s32 i4;
    s16 h8;
    u16 hA;
    u8 bC;
    u8 pD;
    u16 hE;
    f32 vx;          /* 0x10 */
    f32 vz;          /* 0x14 */
    s32 c18;
    s32 c1C;
} VidcomicFlameSparkData;

__asm__(".extern D_L30_001DD904, 4");
__asm__(".extern D_L30_001DD908, 4");
__asm__(".extern D_L30_001DD90C, 4");
__asm__(".extern D_L30_001DD910, 4");
__asm__(".extern D_L30_001DD914, 4");
__asm__(".extern D_L30_001DD918, 4");
__asm__(".extern D_L30_001DD91C, 4");
__asm__(".extern D_L30_001DD924, 4");
__asm__(".extern D_L30_001DD930, 4");
__asm__(".extern D_L30_001DD934, 4");
__asm__(".extern D_L30_001DD938, 4");
__asm__(".extern D_L30_001DD93C, 4");
__asm__(".extern D_L30_001DD944, 4");
__asm__(".extern D_L30_001DD94C, 4");
__asm__(".extern D_L30_001DD950, 4");
__asm__(".extern D_L30_001DD954, 4");
extern f32 vidcomic_flame_spark_fade_ease;
extern f32 vidcomic_flame_spark_spread_angle;
extern f32 vidcomic_flame_spark_gravity;
extern s32 vidcomic_flame_spark_end_color_b;
extern s32 vidcomic_flame_spark_end_color_a;
extern s32 vidcomic_flame_spark_start_color_b;
extern s32 vidcomic_flame_spark_start_color_a;
extern f32 vidcomic_flame_spark_extra_distance;
extern f32 vidcomic_flame_spark_roll_rate;
extern f32 vidcomic_flame_spark_end_size_max;
extern f32 vidcomic_flame_spark_end_size_min;
extern f32 vidcomic_flame_spark_start_size;
extern f32 vidcomic_flame_spark_spawn_radius;
extern f32 vidcomic_flame_spark_speed_max;
extern f32 vidcomic_flame_spark_speed_min;
extern f32 vidcomic_flame_spark_spawn_y_offset;
extern VidcomicFlameCollResult coll_result;
extern f32 rand_range(f32, f32);
extern f32 progress_ease_in(s32, s32, f32);
extern f32 lerp(f32, f32, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);

/* Particle update callback for the third flamethrower emitter: a spark sprayed around the aim
   angle that falls under gravity, rebounds off the world and fades out. */
void vidcomic_flame_spark_update(VidcomicFlameSparkParticle *particle, VidcomicFlameSparkData *data) {
    extern f32 angle_wrap_front(f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern s32 colour_lerp(s32, s32, f32);
    V_003518F0 next_pos;
    V_003518F0 spawn_offset;
    V_003518F0 velocity;
    VidcomicFlameSparkOwner *moby;
    u8 *vars;
    f32 roll_start;
    f32 roll_range;
    f32 size;
    f32 angle;
    f32 speed;
    f32 offset_angle;
    f32 roll_end;
    s32 data_valid;

    if (data == 0) return;
    moby = data->moby;
    vars = moby->vars;
    data_valid = data->i4;
    if (moby == 0) return;
    if (data_valid == 0) return;
    roll_range = vidcomic_flame_spark_roll_rate * (f32)data->h8 * (f32)(data->hE >> 8) * (1.0f / 256.0f);
    roll_start = (f32)(data->hE & 0xFF);
    size = lerp(vidcomic_flame_spark_end_size_min, vidcomic_flame_spark_end_size_max, (f32)data->bC * (1.0f / 256.0f));
    if (data->hA & 1) {
        angle = angle_add(angle_wrap_front(rand_range(-vidcomic_flame_spark_spread_angle, vidcomic_flame_spark_spread_angle)), *(f32 *)(vars + 0x18));
        speed = rand_range(vidcomic_flame_spark_speed_min, vidcomic_flame_spark_speed_max);
        offset_angle = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        spawn_offset.x = fast_cos(offset_angle) * vidcomic_flame_spark_spawn_radius;
        spawn_offset.z = fast_sin(offset_angle) * vidcomic_flame_spark_spawn_radius;
        spawn_offset.y = 0.0f;
        __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(particle->pos) : "m"(moby->pos), "m"(spawn_offset) : "vf1", "vf2");
        particle->pos.y += vidcomic_flame_spark_spawn_y_offset;
        velocity.x = fast_cos(angle) * speed;
        velocity.z = fast_sin(angle) * speed;
        velocity.y = 0.0f;
        data->vx = velocity.x;
        data->vz = velocity.z;
        data->c18 = colour_lerp(vidcomic_flame_spark_start_color_a, vidcomic_flame_spark_start_color_b, rand_range(0.0f, 1.0f));
        *(s32 *)((u8 *)data + 0x1C) = colour_lerp(vidcomic_flame_spark_end_color_a, vidcomic_flame_spark_end_color_b, rand_range(0.0f, 1.0f));
        data->h8 = data->h8 + (s32)(vidcomic_flame_spark_extra_distance / speed);
        particle->hA = data->h8;
    }
    data->vz += vidcomic_flame_spark_gravity;
    next_pos = particle->pos;
    next_pos.x += data->vx;
    next_pos.z += data->vz;
    if (coll_line(&particle->pos, &next_pos, 1, moby, 0) != 0 && coll_result.hit != 0) {
        f32 h = data->vx * 0.74f;
        f32 z = next_pos.z;
        next_pos.x = particle->pos.x + h;
        next_pos.z = particle->pos.y <= *(f32 *)((u8 *)&coll_result + 0x24) ? z - h : z + h;
    }
    particle->pos = next_pos;
    roll_end = roll_start + roll_range;
    particle->fC = lerp(vidcomic_flame_spark_start_size, size, progress_ease_in(particle->hA, data->h8, 0.0f));
    particle->color = colour_lerp(data->c18, data->c1C, progress_ease_in(particle->hA, data->h8, 0.0f));
    particle->color = (particle->color & 0xFFFFFF) + ((s32)(progress_ease_in(data->h8 - particle->hA, data->h8, vidcomic_flame_spark_fade_ease) * 128.0f) << 24);
    particle->b8 = (s32)lerp(roll_start, roll_end, progress_ease_in(particle->hA, data->h8, 0.0f)) % 256;
}
/* localdecomp:end func_L30_003518F0 */
