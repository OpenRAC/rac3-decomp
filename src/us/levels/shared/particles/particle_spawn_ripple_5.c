#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
#include "structs/shared_particles_records.h"
extern s32 random_next_us(void);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 timer_tick_short_us(s16 *);
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L01_004688C8 */
extern void vec_jitter_us(void *, f32);
extern u8 *particle_spawn_fire_vent_us(void *, u8, u8, u8, u8, u8, s32, f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern void damage_queue_add(s32, s32, s32, void *, void *, f32);
extern vu0_v4 hero_position_us;
extern u8 *D_L01_00221200_004688C8[];
extern Particle *particle_array_us;

/* Update of particle type 0x3A. State 0 warms up the vent, state 1 throws sparks and damages the
   hero when close, pushing him away, and state 2 is a spark: it moves, changes color, grows then
   shrinks, and flickers between 10 textures. */
void particle_fire_vent_update_us(Particle *particle)
{
    FireVentData *data = &particle->data.fire_vent;
    struct ParticleFireVentHeroData *h;
    u8 *hp;
    vu0_v4 t;
    f32 f;
    f32 sc;
    s32 i;
    s32 r;

    switch (data->state) {
    case 0:
        particle->color = colour_lerp_us(0xFF4080FF, 0, ((f32)data->warmup_frames - (f32)particle->timer) / (f32)data->warmup_frames);
        if (timer_tick_short_us(&particle->timer) == 0) {
            return;
        }
        if (data->kind == 1) {
            particle_free_us(particle);
            return;
        }
        data->state = 1;
        particle->timer = data->emit_frames;
        return;
    case 1:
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
                particle_spawn_fire_vent_us(&t, 2, data->warmup_frames, data->emit_frames, data->sparks_per_frame, data->spark_life, data->attacker, data->damage, sc);
            } while (i < data->sparks_per_frame);
        }
        if (timer_tick_short_us(&particle->timer) != 0) {
            /* BUG: no return here: the freed vent still hurts the hero below. */
            particle_free_us(particle);
        }
        if (vec_distance_xy_us(&particle->position, &hero_position_us) < 0.3f) {
            hp = (u8 *)&hero_position_us;
            h = hp - 0x80;
            if (h->unk_88 < particle->position.z + 1.2f) {
                vec_sub_ab(&t, hp, &particle->position);
                vec_set_length_us(&t, &t, 1.0f);
                t.z = 1.0f;
                damage_queue_add(h->unk_25C0, data->attacker, 1, &particle->position, &t, data->damage);
            }
        }
        return;
    case 2:
        vec_add_ab(&particle->position, &particle->position, &particle->data.fire_vent.velocity);
        f = ((f32)data->spark_life - (f32)particle->timer) / (f32)data->spark_life;
        particle->color = colour_lerp_us((data->alpha << 24) | 0x4060, 0x8FAFFF, f);
        if (f < 0.6f) {
            particle->size = particle->size + 9030.0f;
        } else {
            particle->size = particle->size - 16800.0f;
        }
        r = random_next_us();
        particle->texture = D_L01_00221200_004688C8[0][r & 7];
        if ((particle - particle_array_us) & 1) {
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
/* localdecomp:end func_L01_004688C8 */
