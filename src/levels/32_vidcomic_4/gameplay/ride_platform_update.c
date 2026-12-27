#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"
#include "structs/vidcomic_4_records.h"

/* localdecomp:start func_L32_003B5828 */

extern void ride_platform_fall(void *);
extern void ride_platform_init(void *);
extern void moby_set_state(void *, s32, s32);
extern void ride_platform_travel(void *);
extern void ride_platform_wait_for_rider(void *);
extern void ride_platform_carry_and_explode(void *, void *);

/* Update of a large moving platform the hero can ride: runs the handler for its state (0 init, 1
   falling, 2 to 4 moving, 5 waiting), then applies this frame's movement to what travels with
   it. */
void ride_platform_update(struct Moby *moby) {
    u8 previous_pos[16] __attribute__((aligned(16)));

    *(vu0_q *)previous_pos = *(vu0_q *)&moby->position;
    switch (moby->state) {
    case 1:
        ride_platform_fall(moby);
        break;
    case 0:
        ride_platform_init(moby);
        moby_set_state(moby, 5, -1);
        break;
    case 2:
    case 3:
    case 4:
        ride_platform_travel(moby);
        break;
    case 5:
        ride_platform_wait_for_rider(moby);
        break;
    }
    ride_platform_carry_and_explode(moby, previous_pos);
}
/* localdecomp:end func_L32_003B5828 */

/* localdecomp:start func_L32_003B58D0 */
#include "vu0.h"
extern f32 ride_platform_damage_spawn_radius;
__asm__(".extern D_L32_001DEEC0, 4");
extern f32 ride_platform_damage_trail_threshold;
__asm__(".extern D_L32_001DEEC4, 4");
extern s32 ride_platform_damage_textures[2];
__asm__(".extern D_L32_001DEEC8, 8");
extern f32 ride_platform_damage_trail_factor_max;
__asm__(".extern D_L32_001DEED4, 4");
extern f32 ride_platform_damage_trail_factor_min;
__asm__(".extern D_L32_001DEED8, 4");
extern f32 ride_platform_damage_y_offset;
__asm__(".extern D_L32_001DEEDC, 4");
extern s32 ride_platform_damage_end_color;
__asm__(".extern D_L32_001DEE90, 4");
extern s32 ride_platform_damage_start_color_a;
__asm__(".extern D_L32_001DEE94, 4");
extern s32 ride_platform_damage_start_color_b;
__asm__(".extern D_L32_001DEE98, 4");
extern f32 ride_platform_damage_size_max;
__asm__(".extern D_L32_001DEEB0, 4");
extern f32 ride_platform_damage_size_min;
__asm__(".extern D_L32_001DEEB4, 4");
extern f32 ride_platform_damage_spin_rate;
__asm__(".extern D_L32_001DEEAC, 4");
extern u8 *D_0021FAEC[];

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 color;
    /* 0x08 */ u8 alpha;
    /* 0x09 */ u8 pad9;
    /* 0x0A */ s16 age;
    /* 0x0C */ f32 size;
    /* 0x10 */ f32 x, y, z, w;
} RidePlatformDamageParticle;
/* Particle update for the platform's exhaust or debris. A new particle starts at a random one of
   the platform's damage points reached so far and drifts, mostly with the platform's velocity;
   then it shifts color, spins and shrinks. */
void ride_platform_damage_particle_update(RidePlatformDamageParticle *particle, struct RidePlatformDamageParticleInfo *info) {
    extern f32 rand_range(f32, f32);
    extern f32 angle_wrap_front(f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern s32 ride_platform_random_passed_mark(void *);
    extern void moby_point_position(void *, s32, void *);
    extern f32 vec_length(f32 *);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern s32 rand_color_between(s32, s32);
    extern s32 rand_int(s32, s32);
    extern s32 colour_lerp(f32, s32, s32);
    extern f32 cycle_phase_curve(f32, f32, f32, s32, s32, s32);
    extern f32 progress_ease_in(s32, s32, f32);
    extern f32 lerp(f32, f32, f32);
    f32 offset[4] __attribute__((aligned(16)));
    struct Moby *moby;
    u8 *emitter;
    struct RidePlatformVars *pvars;
    f32 end_rotation;
    f32 start_rotation;
    f32 radius;
    f32 angle;
    f32 speed;
    f32 cur;
    f32 age_fraction;
    s32 point;
    f32 roll;

    if (info != 0) {
        moby = *(u8 **)info;
        emitter = info->emitter;
        pvars = moby->pvar;
        if (moby != 0 && pvars != 0 && emitter != 0) {
            if (info->unk_0A & 1) {
                radius = rand_range(0.0f, ride_platform_damage_spawn_radius);
                angle = angle_wrap_front(rand_range(0.0f, 6.2831855f));
                offset[0] = fast_cos(angle) * radius;
                offset[2] = fast_sin(angle) * radius;
                offset[1] = 0.0f;
                point = ride_platform_random_passed_mark(moby);
                if (point == -2) {
                    particle->age = 0;
                    return;
                }
                if (point == -1) {
                    moby_point_position(moby, 1, &particle->x);
                } else {
                    moby_point_position(moby, point % 8 + 2, &particle->x);
                }
                vec_add_ab(&particle->x, &particle->x, offset);
                particle->y = particle->y + ride_platform_damage_y_offset;
                roll = rand_range(0.0f, 1.0f);
                if (ride_platform_damage_trail_threshold < roll) {
                    roll = rand_range(ride_platform_damage_trail_factor_min, ride_platform_damage_trail_factor_max);
                    info->unk_10 = roll * pvars->velocity.x;
                    info->unk_14 = roll * pvars->velocity.z;
                } else {
                    speed = vec_length(&pvars->velocity.x);
                    vec_set_length(offset, offset, speed * rand_range(0.0f, 0.2f));
                    info->unk_10 = pvars->velocity.x + offset[0];
                    info->unk_14 = pvars->velocity.z + offset[2];
                }
                *(s32 *)&info->unk_18 = rand_color_between(ride_platform_damage_start_color_a, ride_platform_damage_start_color_b);
                particle->size = rand_range(ride_platform_damage_size_min, ride_platform_damage_size_max);
                particle->unk_03 = emitter[0x10];
                point = ride_platform_damage_textures[rand_int(0, 2)];
                particle->unk_02 = *(D_0021FAEC[0] + point);
                if (rand_range(0.0f, 1.0f) < 0.5f) {
                    particle->unk_03 = 0x48;
                    particle->size = particle->size * 1.5f;
                } else {
                    particle->unk_03 = 0x44;
                }
            }
            age_fraction = cycle_phase_curve((f32)particle->age, (f32)(info)->total, 1.0f, 1, 0, 0);
            particle->x = particle->x + info->unk_10;
            particle->z = particle->z + info->unk_14;
            particle->color = colour_lerp(age_fraction, info->unk_18, ride_platform_damage_end_color);
            start_rotation = (f32)(info->unk_0E & 0xFF);
            end_rotation = start_rotation + ride_platform_damage_spin_rate * (f32)(info)->total * (f32)(info->unk_0E >> 8) * 0.00390625f;
            roll = progress_ease_in(particle->age, info->total, 0.0f);
            particle->alpha = (s32)lerp(start_rotation, end_rotation, roll) % 256;
            particle->size = particle->size * ((f32)particle->age / (f32)(particle->age + 1));
        }
    }
}
/* localdecomp:end func_L32_003B58D0 */
