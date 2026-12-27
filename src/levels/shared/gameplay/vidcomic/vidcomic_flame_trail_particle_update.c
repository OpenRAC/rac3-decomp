#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern s32 frame_counter;
extern s32 coll_line(void *, void *, s32, void *, s32);

/* localdecomp:start func_L30_00351558 */
#include "vu0.h"
typedef struct {
    vu0_v4 dir;       /* 0x00 */
    struct Moby *attacker; /* 0x10 */
    s32 flags;            /* 0x14 */
    u8 unk_18;
    u8 unk_19;
    u16 class_id;      /* 0x1A */
    f32 unk_1C;
    s32 unk_20;
} VidcomicFlameDamage;
typedef struct {
    struct Moby *moby;  /* 0x0 */
    u8 unk_04[4];
    u8 total;
    u8 unk_09;
    u16 unk_0A;
    f32 unk_0C;
} VidcomicFlameTrailData;
typedef struct {
    u8 unk_00[2];
    u8 unk_02;
    u8 unk_03;
    s32 unk_04;
    u8 unk_08[2];
    s16 unk_0A;
    s32 unk_0C;
    vu0_v4 unk_10;
    vu0_v4 unk_20;
    u8 unk_30[0x2C - 0x30 + 0x10];
} VidcomicFlameTrailParticle;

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
__asm__(".extern D_L30_001DF2C0, 16");
extern struct CollResult coll_result;
extern s32 rand_color_between(s32, s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 progress_ease_in(s32, s32, f32);
extern f32 lerp(f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void damage_queue(void *, void *);
extern void particle_spawn_ash_flake(void *, void *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xA8];
    /* 0xA8 */ s32 unk_A8;
} VidcomicFlameTrailParticleUpdateVarsView;


/* Particle update callback for the particles a flame leaves behind. It drifts and sways, fades
   out, occasionally tests for collision and queues damage on what it touches, and sometimes
   spawns a further puff. */
void vidcomic_flame_trail_particle_update(VidcomicFlameTrailParticle *particle, VidcomicFlameTrailData *data) {
    struct Moby *moby;
    u8 *emitter;
    f32 age_phase;
    f32 f;
    f32 dz;

    if (data == 0) return;
    moby = data->moby;
    emitter = vidcomic_flame_trail_emitter;
    if (moby == 0) return;
    if (emitter == 0) return;
    if (data->unk_09 & 1) {
        qzero(&particle->unk_10);
        qzero(&particle->unk_20);
        data->unk_0C = 0;
        particle->unk_04 = rand_color_between(vidcomic_flame_trail_color_a, vidcomic_flame_trail_color_b);
        particle->unk_0C = rand_color_between(vidcomic_flame_trail_color_a, vidcomic_flame_trail_color_b);
        if (rand_int(0, 1) == 0) {
            particle->unk_02 = particle_texture_list_l30[0][vidcomic_flame_trail_alt_texture_index];
        }
        particle->unk_20.w = rand_range(D_L30_001DD8B4, D_L30_001DD8B8);
        particle->unk_03 = emitter[0x10];
    }
    age_phase = progress_ease_in(particle->unk_0A, data->total << 2, 0.0f);
    f = lerp(vidcomic_flame_trail_rise_offset_min, vidcomic_flame_trail_rise_offset_max, data->unk_0A * (1.0f / 65536.0f));
    dz = ((data->total * 4 - particle->unk_0A) + f) * vidcomic_flame_trail_rise_per_age;
    particle->unk_10.x = particle->unk_20.x = particle->unk_20.x + data->unk_0C;
    particle->unk_20.z += dz;
    particle->unk_10.z = particle->unk_20.z + lerp(vidcomic_flame_trail_length_start, vidcomic_flame_trail_length_end, age_phase);
    if ((frame_counter & 0xF) == (((s32)particle >> 8) & 0xF) &&
        coll_line(&particle->unk_10, &particle->unk_20, 1, moby, 0) != 0) {
        struct CollResult *collision = &coll_result;
        if (collision->moby != 0) {
            vu0_v4 push;
            VidcomicFlameDamage damage;
            struct Moby *hit_moby;
            qzero(&push);
            push.x = data->unk_0C;
            damage.dir = push;
            damage.flags = 0x1010000;
            damage.unk_1C = vidcomic_flame_trail_damage;
            damage.unk_20 = 1;
            damage.attacker = moby;
            vec_set_length(&damage, &damage, 1.0f);
            damage.unk_18 = 3;
            damage.unk_19 = 2;
            damage.dir.w = 5627.925f;
            damage.class_id = moby->oclass;
            damage_queue(collision->moby, &damage);
            hit_moby = collision->moby;
            if (hit_moby != 0 && hit_moby->oclass >= 0x175F && hit_moby->oclass < 0x1762) {
                ((VidcomicFlameTrailParticleUpdateVarsView *)hit_moby->pvar)->unk_A8 = D_L30_001DD900;
            }
        }
    }
    particle->unk_04 = (particle->unk_04 & 0xFFFFFF) + ((s32)(progress_ease_in(data->total - particle->unk_0A, data->total, vidcomic_flame_trail_fade_ease) * 128.0f) << 24);
    particle->unk_0C = (particle->unk_0C & 0xFFFFFF) + ((s32)(progress_ease_in(data->total - particle->unk_0A, data->total, vidcomic_flame_trail_fade_ease) * 128.0f) << 24);
    particle->unk_10.w = lerp(D_L30_001DD8F8, D_L30_001DD8FC, age_phase);
    vidcomic_flame_trail_puff_accumulator += lerp(vidcomic_flame_trail_puff_rate_start, vidcomic_flame_trail_puff_rate_end, age_phase);
    if (vidcomic_flame_trail_puff_accumulator > 1.0f) {
        vu0_v4 push;
        vu0_v4 p;
        vidcomic_flame_trail_puff_accumulator -= 1.0f;
        qzero(&push);
        push.z = vidcomic_flame_trail_puff_rise_speed;
        *(vu0_q *)&p = *(vu0_q *)&particle->unk_20;
        p.y += vidcomic_flame_trail_puff_y_offset;
        particle_spawn_ash_flake(&p, &push, rand_int(vidcomic_flame_flake_life_min, vidcomic_flame_flake_life_max));
    }
}
/* localdecomp:end func_L30_00351558 */

/* localdecomp:start func_L30_003518F0 */
#include "vu0.h"
typedef struct {
    u8 unk_00[4];
    s32 color;       /* 0x4 */
    u8 unk_08;
    u8 unk_09;
    s16 total;
    f32 unk_0C;
    vu0_v4 pos;  /* 0x10 */
} VidcomicFlameSparkParticle;
typedef struct {
    struct Moby *moby; /* 0x0 */
    s32 data_valid;
    s16 total;
    u16 unk_0A;
    u8 unk_0C;
    u8 unk_0D;
    u16 unk_0E;
    f32 vx;          /* 0x10 */
    f32 vz;          /* 0x14 */
    s32 color;
    s32 unk_1C;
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

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 angle;
} VidcomicFlameTrailParticleUpdateVars;


/* Particle update callback for the third flamethrower emitter: a spark sprayed around the aim
   angle that falls under gravity, rebounds off the world and fades out. */
void vidcomic_flame_spark_update(VidcomicFlameSparkParticle *particle, VidcomicFlameSparkData *data) {
    extern f32 angle_wrap_front(f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern s32 colour_lerp(s32, s32, f32);
    vu0_v4 next_pos;
    vu0_v4 spawn_offset;
    vu0_v4 velocity;
    struct Moby *moby;
    VidcomicFlameTrailParticleUpdateVars *vars;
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
    vars = moby->pvar;
    data_valid = data->data_valid;
    if (moby == 0) return;
    if (data_valid == 0) return;
    roll_range = vidcomic_flame_spark_roll_rate * (f32)data->total * (f32)(data->unk_0E >> 8) * (1.0f / 256.0f);
    roll_start = (f32)(data->unk_0E & 0xFF);
    size = lerp(vidcomic_flame_spark_end_size_min, vidcomic_flame_spark_end_size_max, (f32)data->unk_0C * (1.0f / 256.0f));
    if (data->unk_0A & 1) {
        angle = angle_add(angle_wrap_front(rand_range(-vidcomic_flame_spark_spread_angle, vidcomic_flame_spark_spread_angle)), vars->angle);
        speed = rand_range(vidcomic_flame_spark_speed_min, vidcomic_flame_spark_speed_max);
        offset_angle = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        spawn_offset.x = fast_cos(offset_angle) * vidcomic_flame_spark_spawn_radius;
        spawn_offset.z = fast_sin(offset_angle) * vidcomic_flame_spark_spawn_radius;
        spawn_offset.y = 0.0f;
        __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(particle->pos) : "m"(moby->position), "m"(spawn_offset) : "vf1", "vf2");
        particle->pos.y += vidcomic_flame_spark_spawn_y_offset;
        velocity.x = fast_cos(angle) * speed;
        velocity.z = fast_sin(angle) * speed;
        velocity.y = 0.0f;
        data->vx = velocity.x;
        data->vz = velocity.z;
        data->color = colour_lerp(vidcomic_flame_spark_start_color_a, vidcomic_flame_spark_start_color_b, rand_range(0.0f, 1.0f));
        *(s32 *)&data->unk_1C = colour_lerp(vidcomic_flame_spark_end_color_a, vidcomic_flame_spark_end_color_b, rand_range(0.0f, 1.0f));
        data->total = data->total + (s32)(vidcomic_flame_spark_extra_distance / speed);
        particle->total = data->total;
    }
    data->vz += vidcomic_flame_spark_gravity;
    next_pos = particle->pos;
    next_pos.x += data->vx;
    next_pos.z += data->vz;
    if (coll_line(&particle->pos, &next_pos, 1, moby, 0) != 0 && coll_result.moby != 0) {
        f32 h = data->vx * 0.74f;
        f32 z = next_pos.z;
        next_pos.x = particle->pos.x + h;
        next_pos.z = particle->pos.y <= (&coll_result)->pos.y ? z - h : z + h;
    }
    particle->pos = next_pos;
    roll_end = roll_start + roll_range;
    particle->unk_0C = lerp(vidcomic_flame_spark_start_size, size, progress_ease_in(particle->total, data->total, 0.0f));
    particle->color = colour_lerp(data->color, data->unk_1C, progress_ease_in(particle->total, data->total, 0.0f));
    particle->color = (particle->color & 0xFFFFFF) + ((s32)(progress_ease_in(data->total - particle->total, data->total, vidcomic_flame_spark_fade_ease) * 128.0f) << 24);
    particle->unk_08 = (s32)lerp(roll_start, roll_end, progress_ease_in(particle->total, data->total, 0.0f)) % 256;
}
/* localdecomp:end func_L30_003518F0 */
