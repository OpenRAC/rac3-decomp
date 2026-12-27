#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"

/* localdecomp:start func_L30_00346D08 */
extern s32 vidcomic_fireball_explode_frames;
extern s32 vidcomic_fireball_damage;
extern f32 vidcomic_fireball_radius;
extern u8 vidcomic_fireball_burst_emitter[];

extern int moby_state_entered(struct Moby *);
extern void class_sound_play(int, int, struct Moby *, int);
extern void vidcomic_ball_damage(struct Moby *, void *, int, int, int, int, f32, f32);
extern void particle_emitter_update(void *, struct Moby *);
extern int timer_tick(void *);
extern void moby_remove(struct Moby *);

/* Fireball explosion state: on entry it starts a countdown and plays a sound; each frame it
   deals ball damage and emits particles, and removes the moby when the countdown ends. */
void vidcomic_fireball_explode(struct Moby *moby) {
    struct VidcomicFireballVars *pvars = moby->pvar;
    if (moby_state_entered(moby)) {
        pvars->timer2 = vidcomic_fireball_explode_frames;
        class_sound_play(29, 0, moby, 4963);
    }
    vidcomic_ball_damage(moby, &pvars->velocity, 0, -1, 0, 0, (f32)vidcomic_fireball_damage, vidcomic_fireball_radius);
    particle_emitter_update(vidcomic_fireball_burst_emitter, moby);
    if (timer_tick(&pvars->timer2)) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L30_00346D08 */

/* localdecomp:start func_L30_00346DA8 */
extern s32 vidcomic_fireball_flight_color_a;
extern s32 vidcomic_fireball_flight_color_b;
extern f32 vidcomic_fireball_flight_scatter_radius;
extern f32 vidcomic_fireball_flight_size_max;
extern f32 vidcomic_fireball_flight_size_min;
extern f32 vidcomic_fireball_flight_velocity_share;
extern void vec_jitter_disc_xz(u8 *, f32);
extern f32 rand_range(f32, f32);
extern s32 colour_lerp(s32, f32, s32);
extern s32 rand_int(s32, s32);

/* Update for the fireball's flight particles: on the first frame it places the particle near the
   fireball with a random color, rotation and size and a share of the fireball's velocity; after
   that it drifts and shrinks. */
void vidcomic_fireball_particle_update(struct VidcomicFireballParticleRecord *particle, struct VidcomicFireballParticleParams *params) {
    s32 owner;
    struct VidcomicFireballVars *pvars;
    f32 velocity_share;
    s32 system;
    if (params != 0) {
        owner = params->owner;
        system = params->system;
        pvars = ((struct Moby *)owner)->pvar;
        if (owner != 0 && pvars != 0 && system != 0) {
        if (params->unk_0A & 1) {
            *(vu0_q *)&particle->point = *(vu0_q *)&((struct Moby *)owner)->position;
            vec_jitter_disc_xz(&particle->point, vidcomic_fireball_flight_scatter_radius);
            velocity_share = vidcomic_fireball_flight_velocity_share;
            params->unk_10 = velocity_share * pvars->velocity.x;
            params->unk_14 = velocity_share * pvars->velocity.z;
            particle->color = colour_lerp(vidcomic_fireball_flight_color_a, rand_range(0.0f, 1.0f), vidcomic_fireball_flight_color_b);
            particle->unk_08 = rand_int(0, 0xFF);
            particle->unk_0C = rand_range(vidcomic_fireball_flight_size_min, vidcomic_fireball_flight_size_max);
        }
        {
            s16 life_left = particle->life_left;
            f32 shrink = (f32)life_left / (f32)(life_left + 1);
            particle->point.x = particle->point.x + params->unk_10;
            particle->point.z = particle->point.z + params->unk_14;
            particle->unk_0C = particle->unk_0C * shrink;
        }
    }
    }
}
/* localdecomp:end func_L30_00346DA8 */
