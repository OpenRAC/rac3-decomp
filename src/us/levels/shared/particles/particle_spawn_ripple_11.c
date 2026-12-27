#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/particle.h"
#include "vu0.h"

typedef struct FlameEmitterParticle FlameEmitterParticle;

/* localdecomp:start func_L01_0046B7D0 */
typedef struct {
    vu0_q q;
    s32 hero;
    s32 b;
    u8 c, d;
    s16 e;
    f32 f;
    s32 g;
} FlameDamageInfo;

extern s32 timer_tick_short_us(s16 *);
extern void particle_free_us(void *);
extern s32 colour_lerp_us(s32, s32, f32);
extern void vec_jitter_us(void *, f32);
extern s32 random_next_us(void);
extern u8 *D_L01_00221200_0046B7D0[];
extern Particle *D_L01_001E02F8_0046B7D0;
extern FlameEmitterParticle *func_L01_0046B5E8_0046B7D0(vu0_q *pos, u8 a1, u8 a2, s16 a3, u8 a4, u8 a5, s32 a6, f32 sx, f32 sy);
extern s32 ball_damage_us(void *, s32, void *, void *, f32);
extern struct Hero hero_us;
extern s32 D_L01_001DFBC0_0046B7D0;

static __inline__ s32 read_ratchet_moby(struct Hero *h) { return h->body_moby; }

/* Update of particle type 0x51. */
void particle_flame_emitter_update_us(Particle *particle)
{
    FlameEmitterData *data = &particle->data.flame_emitter;
    vu0_v4 t;
    FlameDamageInfo s;
    f32 f;
    f32 sc;
    s32 i;
    s32 r;

    switch (data->state) {
    case 0:
        i = 0;
        if (data->sparks_per_frame != 0) {
            do {
                t = particle->position;
                vec_jitter_us(&t, 0.05f);
                sc = 1.0f;
                if (particle->timer < 10) {
                    sc = (f32)particle->timer / 10.0f;
                }
                i++;
                func_L01_0046B5E8_0046B7D0((vu0_q *)&t, 0, 1, data->emit_frames, data->sparks_per_frame, data->spark_life, data->attacker, data->damage, sc);
            } while (i < data->sparks_per_frame);
        }
        if (timer_tick_short_us(&particle->timer) != 0) {
            /* BUG: no return here: the code below still uses the freed particle. */
            particle_free_us(particle);
        }
        qzero(&s.q);
        s.hero = read_ratchet_moby(&hero_us);
        s.b = 0x10000;
        s.c = 2;
        s.e = 0x820;
        s.d = 1;
        s.f = 1.0f;
        s.g = 0;
        if ((D_L01_001DFBC0_0046B7D0 + data->phase) % 10 == 0) {
            ball_damage_us(&particle->position, 0x10, (void *)s.hero, &s, 0.2f);
        }
        return;
    case 1:
        vec_add_ab(&particle->position, &particle->position, &particle->data.flame_emitter.velocity);
        f = ((f32)data->spark_life - (f32)particle->timer) / (f32)data->spark_life;
        particle->color = colour_lerp_us((data->alpha << 24) | 0x4060, 0x8FAFFF, f);
        if (f < 0.6f) {
            particle->size = particle->size + 9030.0f;
        } else {
            particle->size = particle->size - 16800.0f;
        }
        r = random_next_us();
        particle->texture = D_L01_00221200_0046B7D0[0][r & 7];
        if ((particle - D_L01_001E02F8_0046B7D0) & 1) {
            particle->spin = particle->spin + 1;
        } else {
            particle->spin = particle->spin - 1;
        }
        if (timer_tick_short_us(&particle->timer) != 0) {
            particle_free_us(particle);
        }
        return;
    }
}
/* localdecomp:end func_L01_0046B7D0 */
