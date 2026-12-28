#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "common.h"
#include "vu0.h"
extern u8 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 timer_tick_short_us(void *);
extern void particle_free_us(Particle *);
extern void vec_copy_unless_flag(void *, void *);
extern s32 timer_tick_short_us(void *p);
extern void particle_free_us(Particle *a0);
#include "structs/hero.h"
#include "structs/particles_types.h"
#include "structs/globals_network.h"
extern struct Hero hero_us;
extern u8 *D_L01_00221174_00472100[];

/* localdecomp:start func_L01_00472100 */
#include "structs/hero.h"
extern u8 game_camera_us[];
/* Update of particle type 0x7E: it changes color for its first life, then falls until it reaches
   its floor height (making one sprite puff there if flagged) for 300 frames, then fades for 150
   and is freed. */
void particle_update_debris_us(Particle *particle) {
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 colour_lerp_us(s32, s32, f32);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern u8 rand_int_us(s32, s32);
    extern s32 rand_below_us(s32);
    extern Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern s32 timer_tick_short_us(void *);
    extern void particle_free_us(Particle *);
    f32 pos[4], vel[4];
    f32 *velocity;
    DebrisData *data = &particle->data.debris;
    Particle *created;
    f32 angle, random;
    s32 life, spin;
    vec_copy_unless_flag(&particle->position, &particle->position);
    if (data->state == 0) {
        particle->color = colour_lerp_us(0x7F232323, 0x7F373737, (f32)particle->timer * data->inverse_life);
    } else if (data->state == 1) {
        if (particle->position.z > data->floor_z) {
            __asm__("lqc2 $vf1, %0\n\tlqc2 $vf2, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "+m"(particle->position) : "m"(particle->data.debris.velocity) : "vf1", "vf2");
            data->velocity.z -= data->velocity.w;
        } else if (data->landing_puff) {
            angle = fast_atan2_us(hero_us.pos.x - ((struct GameCameraMp *)game_camera_us)->x, hero_us.pos.y - ((struct GameCameraMp *)game_camera_us)->y);
            /* BUG: the result is not used. */
            rand_range_signed_us(1.0f, 2.0f);
            pos[0] = particle->position.x + rand_range_signed_us(0.0f, 0.15f);
            pos[1] = particle->position.y + rand_range_signed_us(0.0f, 0.15f);
            pos[2] = particle->position.z + 0.1f;
            random = angle_add_us(angle, rand_range_signed_us(0.0f, -DEG_TO_RAD(360.0f)));
            vel[0] = fast_cos_us(random) * 0.0333333351f;
            vel[1] = fast_sin_us(random) * 0.0333333351f;
            velocity = vel;
            vel[2] = 0.0f;
            life = (rand_int_us(10, 30));
            /* BUG: the limits are the wrong way round, so this is always -2. */
            spin = rand_int_us(-2, -4);
            created = particle_spawn_sprite_us(pos, velocity, life, 0x202020, spin, 127, 0, 189000.0f, 84000.0f, 0.0f, 0);
            if (created) {
                created->texture = D_L01_00221174_00472100[0][0];
                created->blend = rand_below_us(6) ? 72 : 68;
            }
            data->landing_puff = 0;
        }
    } else if (data->state == 2) {
        particle->color = colour_lerp_us(0x00232323, 0x7F232323, (f32)particle->timer * data->inverse_life);
    }
    /* BUG: each test ticks the timer again, so it runs down up to three times a frame. */
    if (timer_tick_short_us(&particle->timer) && data->state == 0) {
        data->state = 1;
        particle->timer = 300;
    } else if (timer_tick_short_us(&particle->timer) && data->state == 1) {
        data->state = 2;
        particle->timer = 150;
        data->inverse_life = 0.00666666683f;
    } else if (timer_tick_short_us(&particle->timer) && data->state == 2) {
        particle_free_us(particle);
    }
}
/* localdecomp:end func_L01_00472100 */
