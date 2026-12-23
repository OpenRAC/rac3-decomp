#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_00346D08 */
extern s32 vidcomic_fireball_explode_frames;
extern s32 vidcomic_fireball_damage;
extern f32 vidcomic_fireball_radius;
extern u8 vidcomic_fireball_burst_emitter[];

extern int moby_state_entered(u8 *);
extern void class_sound_play(int, int, u8 *, int);
extern void vidcomic_ball_damage(u8 *, void *, int, int, int, int, f32, f32);
extern void particle_emitter_update(void *, u8 *);
extern int timer_tick(void *);
extern void moby_remove(u8 *);

/* Fireball explosion state: on entry it starts a countdown and plays a sound; each frame it
   deals ball damage and emits particles, and removes the moby when the countdown ends. */
void vidcomic_fireball_explode(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    if (moby_state_entered(moby)) {
        *(s32 *)(pvars + 164) = vidcomic_fireball_explode_frames;
        class_sound_play(29, 0, moby, 4963);
    }
    vidcomic_ball_damage(moby, pvars + 144, 0, -1, 0, 0, (f32)vidcomic_fireball_damage, vidcomic_fireball_radius);
    particle_emitter_update(vidcomic_fireball_burst_emitter, moby);
    if (timer_tick(pvars + 164)) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L30_00346D08 */

/* localdecomp:start func_L30_00346DA8 */
typedef int q_00346DA8 __attribute__((mode(TI)));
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
void vidcomic_fireball_particle_update(u8 *particle, u8 *params) {
    s32 owner;
    u8 *pvars;
    f32 velocity_share;
    s32 system;
    if (params != 0) {
        owner = *(s32 *)params;
        system = *(s32 *)(params + 4);
        pvars = *(u8 **)(owner + 0x68);
        if (owner != 0 && pvars != 0 && system != 0) {
        if (*(u16 *)(params + 0xA) & 1) {
            *(q_00346DA8 *)(particle + 0x10) = *(q_00346DA8 *)(owner + 0x10);
            vec_jitter_disc_xz(particle + 0x10, vidcomic_fireball_flight_scatter_radius);
            velocity_share = vidcomic_fireball_flight_velocity_share;
            *(f32 *)(params + 0x10) = velocity_share * *(f32 *)(pvars + 0x90);
            *(f32 *)(params + 0x14) = velocity_share * *(f32 *)(pvars + 0x98);
            *(s32 *)(particle + 4) = colour_lerp(vidcomic_fireball_flight_color_a, rand_range(0.0f, 1.0f), vidcomic_fireball_flight_color_b);
            *(u8 *)(particle + 8) = rand_int(0, 0xFF);
            *(f32 *)(particle + 0xC) = rand_range(vidcomic_fireball_flight_size_min, vidcomic_fireball_flight_size_max);
        }
        {
            s16 life_left = *(s16 *)(particle + 0xA);
            f32 shrink = (f32)life_left / (f32)(life_left + 1);
            *(f32 *)(particle + 0x10) = *(f32 *)(particle + 0x10) + *(f32 *)(params + 0x10);
            *(f32 *)(particle + 0x18) = *(f32 *)(particle + 0x18) + *(f32 *)(params + 0x14);
            *(f32 *)(particle + 0xC) = *(f32 *)(particle + 0xC) * shrink;
        }
    }
    }
}
/* localdecomp:end func_L30_00346DA8 */
