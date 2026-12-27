#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L30_00350A30 */
#include "vu0.h"
typedef struct {
    f32 angle;
    s32 unk_04;
    f32 first_accumulator;
    f32 second_accumulator;
    u8 unk_10[0x20];
    u8 velocity[0x10];
} VidcomicMissileTrailVars;
__asm__(".extern D_L30_001DD74C, 4");
__asm__(".extern D_L30_001DD75C, 4");
__asm__(".extern D_L30_001DD760, 4");
__asm__(".extern D_L30_001DD764, 4");
__asm__(".extern D_L30_001DD768, 4");
__asm__(".extern D_L30_001DD76C, 4");
__asm__(".extern D_L30_001DD770, 4");
__asm__(".extern D_L30_001DD774, 4");
__asm__(".extern D_L30_001DD778, 4");
__asm__(".extern D_L30_001DD77C, 4");
__asm__(".extern D_L30_001DD780, 4");
__asm__(".extern D_L30_001DD784, 4");
__asm__(".extern D_L30_001DD788, 4");
__asm__(".extern D_L30_001DD78C, 4");
__asm__(".extern D_L30_001DD790, 4");
__asm__(".extern D_L30_001DD794, 4");
__asm__(".extern D_L30_001DD798, 4");
__asm__(".extern D_L30_001DD79C, 4");
__asm__(".extern D_L30_001DD7A0, 4");
__asm__(".extern D_L30_001DD7A4, 4");
__asm__(".extern D_L30_001DD7A8, 1");
__asm__(".extern D_L30_001DD7AC, 4");
__asm__(".extern D_L30_001DD7B0, 4");
__asm__(".extern D_L30_001DD7B4, 4");
__asm__(".extern D_L30_001DD7B8, 4");
__asm__(".extern D_L30_001DD7BC, 4");
__asm__(".extern D_L30_001DD7C0, 4");
__asm__(".extern D_L30_001DD7C4, 4");
__asm__(".extern D_L30_001DD7C8, 4");
__asm__(".extern D_L30_001DD7CC, 4");
__asm__(".extern D_L30_001DD7D0, 4");
extern f32 vidcomic_missile_spin_rate;
extern s32 vidcomic_missile_trail_end_color_a;
extern s32 vidcomic_missile_trail_start_color_a;
extern s32 vidcomic_missile_trail_end_color_b;
extern s32 vidcomic_missile_trail_start_color_b;
extern s32 vidcomic_missile_trail_life_max;
extern s32 vidcomic_missile_trail_life_min;
extern s32 vidcomic_missile_trail_spin_range;
extern f32 vidcomic_missile_trail_size;
extern f32 vidcomic_missile_trail_end_scale_max;
extern f32 vidcomic_missile_trail_end_scale_min;
extern f32 vidcomic_missile_trail_rate;
extern s32 vidcomic_missile_trail_texture;
extern f32 vidcomic_missile_trail_velocity_scale;
extern f32 vidcomic_missile_trail_offset_max;
extern f32 vidcomic_missile_trail_offset_min;
extern f32 vidcomic_missile_swirl_angle_jitter;
extern s32 vidcomic_missile_swirl_start_color_a;
extern s32 vidcomic_missile_swirl_start_color_b;
extern s32 vidcomic_missile_swirl_end_color;
extern u8 vidcomic_missile_swirl_blend;
extern s32 vidcomic_missile_swirl_life_max;
extern s32 vidcomic_missile_swirl_life_min;
extern s32 vidcomic_missile_swirl_spin_range;
extern f32 vidcomic_missile_swirl_size;
extern f32 vidcomic_missile_swirl_end_scale_max;
extern f32 vidcomic_missile_swirl_end_scale_min;
extern f32 vidcomic_missile_swirl_rate;
extern s32 vidcomic_missile_swirl_texture;
extern f32 vidcomic_missile_swirl_speed_scale;
extern f32 vidcomic_missile_swirl_offset;
extern u8 *crawler_particle_texture_table[];
extern f32 angle_add(f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern s32 colour_lerp(s32, s32, f32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern f32 fast_cos(f32);
extern f32 vec_length(void *);
extern f32 fast_sin(f32);

/* Spins the flying shot and emits its trail: two particle streams, each fed by its own
   accumulator so that the rate can be fractional. */
void vidcomic_missile_trail(struct Moby *moby) {
    struct Moby *self = (struct Moby *)moby;
    VidcomicMissileTrailVars *vars = self->pvar;

    self->rotation.y = -vars->angle;
    self->rotation.x = angle_add(self->rotation.x, vidcomic_missile_spin_rate);
    vars->first_accumulator += vidcomic_missile_trail_rate;
    if (vars->first_accumulator > 1.0f) {
        do {
            f32 a[4] __attribute__((aligned(16)));
            f32 b[4] __attribute__((aligned(16)));
            s32 c0;
            s32 c1;
            s32 c2;
            s32 c3;
            f32 t;
            struct Particle *r;

            vars->first_accumulator -= 1.0f;
            vec_set_length(a, vars->velocity, rand_range(vidcomic_missile_trail_offset_min, vidcomic_missile_trail_offset_max));
            vec_add_ab(a, a, (u8 *)&self->position);
            vec_scale(b, vars->velocity, vidcomic_missile_trail_velocity_scale);
            c0 = rand_int(vidcomic_missile_trail_life_min, vidcomic_missile_trail_life_max);
            c1 = rand_int(-vidcomic_missile_trail_spin_range, vidcomic_missile_trail_spin_range);
            t = rand_range(0.0f, 1.0f);
            c2 = colour_lerp(vidcomic_missile_trail_start_color_a, vidcomic_missile_trail_start_color_b, t);
            c3 = colour_lerp(vidcomic_missile_trail_end_color_a, vidcomic_missile_trail_end_color_b, t);
            r = particle_spawn_spinning_sprite(a, b, c0, c1, c2, c3,
                                  vidcomic_missile_trail_size, vidcomic_missile_trail_size * rand_range(vidcomic_missile_trail_end_scale_min, vidcomic_missile_trail_end_scale_max), 0.0f, 0);
            if (r != 0) {
                r->texture = crawler_particle_texture_table[117][vidcomic_missile_trail_texture];
                r->blend = 0x48;
            }
        } while (vars->first_accumulator > 1.0f);
    }
    vars->second_accumulator += vidcomic_missile_swirl_rate;
    if (vars->second_accumulator > 1.0f) {
        do {
            f32 a[4] __attribute__((aligned(16)));
            f32 b[4] __attribute__((aligned(16)));
            s32 c0;
            s32 c1;
            s32 c2;
            f32 ang;
            f32 scale;
            struct Particle *r;

            vars->second_accumulator -= 1.0f;
            ang = angle_add(vars->angle, rand_range(-vidcomic_missile_swirl_angle_jitter, vidcomic_missile_swirl_angle_jitter));
            vec_set_length(a, vars->velocity, vidcomic_missile_swirl_offset);
            vec_add_ab(a, a, (u8 *)&self->position);
            b[0] = fast_cos(ang) * vec_length(vars->velocity) * vidcomic_missile_swirl_speed_scale;
            b[2] = fast_sin(ang) * vec_length(vars->velocity) * vidcomic_missile_swirl_speed_scale;
            b[1] = 0.0f;
            c0 = rand_int(vidcomic_missile_swirl_life_min, vidcomic_missile_swirl_life_max);
            c1 = rand_int(-vidcomic_missile_swirl_spin_range, vidcomic_missile_swirl_spin_range);
            c2 = colour_lerp(vidcomic_missile_swirl_start_color_a, vidcomic_missile_swirl_start_color_b, rand_range(0.0f, 1.0f));
            scale = rand_range(vidcomic_missile_swirl_end_scale_min, vidcomic_missile_swirl_end_scale_max);
            r = particle_spawn_spinning_sprite(a, b, c0, c1, c2, vidcomic_missile_swirl_end_color, vidcomic_missile_swirl_size, vidcomic_missile_swirl_size * scale, 0.0f, 0);
            if (r != 0) {
                r->texture = crawler_particle_texture_table[117][vidcomic_missile_swirl_texture];
                r->blend = vidcomic_missile_swirl_blend;
            }
        } while (vars->second_accumulator > 1.0f);
    }
}
/* localdecomp:end func_L30_00350A30 */

/* localdecomp:start func_L30_00350DB0 */
__asm__(".extern D_L30_001DD744, 4");
__asm__(".extern D_L30_001DD748, 4");
__asm__(".extern D_L30_001DD750, 4");
__asm__(".extern D_L30_001DD820, 4");
__asm__(".extern D_L30_001DD824, 4");
__asm__(".extern D_L30_001DD848, 4");
__asm__(".extern D_L30_001DD84C, 4");
extern s32 vidcomic_missile_emitter_ready;
extern f32 vidcomic_missile_scale;
extern f32 vidcomic_missile_speed;
extern s32 vidcomic_missile_emitter_max_life;
extern s32 vidcomic_missile_emitter_min_life;
extern f32 vidcomic_missile_emitter_rate;
extern s32 vidcomic_missile_emitter_texture;
extern u8 vidcomic_explosion_emitter[] __attribute__((section(".sdata")));
extern s32 vidcomic_explosion_emitter_blend;
extern u8 crawler_coll_hit_point[];
extern struct Moby *moby_spawn(s32, s32);
extern void vidcomic_explosion_particle_update();
extern void particle_emitter_init(void *, s32, s32, f32, s32, void *);
extern s32 vidcomic_moby_behind_wall(void *);

/* Spawns a vid-comic exploding shot at the given position, traveling at angle f in the x/z
   plane, and returns it (0 if no moby slot is free). If something lies between it and the hero's
   x it starts at the hit point and explodes at once; the first call also sets up the blast's
   particle emitter. */
struct Moby *vidcomic_missile_spawn(u8 *position, f32 angle) {
    struct Moby *shot;
    struct VidcomicMissileVars *vars;
    f32 velocity_z;
    s32 emitter_ready;
    shot = moby_spawn(0x1679, 0x80);
    if (shot == 0) {
        return 0;
    }
    *(vu0_q *)&shot->position = *(vu0_q *)position;
    shot->update_dist = 0xFF;
    shot->draw_dist = 0x40;
    shot->scale = vidcomic_missile_scale * shot->pclass->scale;
    vars = shot->pvar;
    vars->angle = angle;
    vars->unk_10 = -1;
    vars->unk_30 = fast_cos(angle) * vidcomic_missile_speed;
    velocity_z = fast_sin(vars->angle) * vidcomic_missile_speed;
    emitter_ready = vidcomic_missile_emitter_ready;
    vars->unk_34 = 0;
    vars->velocity_z = velocity_z;
    if (emitter_ready == 0) {
        vidcomic_missile_emitter_ready = 1;
        particle_emitter_init(vidcomic_explosion_emitter, vidcomic_missile_emitter_max_life, vidcomic_missile_emitter_min_life, vidcomic_missile_emitter_rate, vidcomic_missile_emitter_texture, vidcomic_explosion_particle_update);
        vidcomic_explosion_emitter_blend = 0x44;
    }
    if (vidcomic_moby_behind_wall(shot)) {
        *(vu0_q *)&shot->position = *(vu0_q *)crawler_coll_hit_point;
        moby_set_state(shot, 1, -1);
    } else {
        moby_set_state(shot, 0, -1);
    }
    return shot;
}
/* localdecomp:end func_L30_00350DB0 */
