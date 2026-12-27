#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
extern u32 D_L01_001DFBC0_004630C0;
extern s32 timer_tick_short_us(s16 *);
typedef struct {
    vu0_q v;
    s32 unk_10;
    s32 unk_14;
    s16 unk_18;
    s16 unk_1A;
    f32 unk_1C;
} TrailingSparkVars;
typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    s32 unk_04;
    u8 unk_08;
    u8 unk_09;
    s16 unk_0A;
    f32 unk_0C;
    vu0_q unk_10;
    TrailingSparkVars sub;
} TrailingSparkParticle;

/* localdecomp:start func_L01_004630C0 */
/* Updates a type-0x15 trailing spark: shrinks it and lerps its color by the life left, then moves
   it under gravity. With shedding on it throws a smaller spark on odd frames, otherwise it keeps
   0.96 of its velocity. */
void particle_update_trailing_spark_us(Particle *particle) {
    extern s32 timer_tick_short_us(s16 *);
    extern void particle_free_us(Particle *);
    extern s32 func_L01_00444338_004630C0(s32, s32, f32);
    extern f32 rand_range_us(f32 low, f32 high);
    extern f32 vec_length_us(void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void vec_scale_us(void *, void *, f32);
    extern s32 rand_int_us(s32, s32);
    extern TrailingSparkParticle *particle_spawn_trailing_spark(vu0_q *, vu0_q *, s32, s32, s32, s32, f32);
    vu0_v4 old;
    vu0_v4 velocity;
    vu0_v4 random;
    FirePuffData *data = &particle->data.fire_puff;
    f32 ratio;
    if (timer_tick_short_us(&particle->timer)) {
        particle_free_us(particle);
        return;
    }
    ratio = 1.0f / data->total_life;
    particle->size = particle->timer * data->start_size * ratio;
    particle->color = func_L01_00444338_004630C0(data->end_color, data->start_color, particle->timer * ratio);
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    data->velocity.z -= 0.001f;
    old = particle->position;
    if (data->sheds && (D_L01_001DFBC0_004630C0 & 1)) {
        f32 speed;
        *(vu0_q *)&random = 0;
        random.x = rand_range_us(-1.0f, 1.0f);
        random.y = rand_range_us(-1.0f, 1.0f);
        random.z = rand_range_us(-1.0f, 1.0f);
        velocity = random;
        speed = vec_length_us(&data->velocity);
        vec_set_length_us(&velocity, &velocity, speed * rand_range_us(0.21f, 0.25f));
        vec_add_ab(&velocity, &velocity, &data->velocity);
        vec_scale_us(&velocity, &velocity, rand_range_us(0.75f, 0.95f));
        particle_spawn_trailing_spark(&particle->position, (vu0_q *)&velocity, particle->color, data->end_color, rand_int_us(15,20), 0, particle->size);
    } else {
        vec_scale_us(&data->velocity, &data->velocity, 0.96f);
    }
}
/* localdecomp:end func_L01_004630C0 */
