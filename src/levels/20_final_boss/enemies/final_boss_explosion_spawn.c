#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L20_004026A0 */
#include "vu0.h"
extern u8 particle_texture_lists[];
extern struct Moby *moby_spawn(s32, s32);
extern void final_boss_explosion_chunk_init(void *, void *);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vec_add_dir_from_angles(s32, s32, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 rand_below(s32);
extern f32 rand_range_signed(f32, f32);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void final_boss_explosion_damage(void *, void *);
extern void moby_set_state(void *, s32, s32);


/* Spawns an explosion from a parameter block: creates the moving class 0x1F8C moby, throws two
   random sets of particles around it, applies damage if params +0x34 is positive and starts the
   moby's fuse or active state. Returns the moby, or null. */
struct Moby *final_boss_explosion_spawn(void *params_arg) {
    FinalBossExplosionSpawnFinalBossExplosionParams *params = params_arg;
    struct Moby *moby = moby_spawn(0x1F8C, 0x30);
    if (params != 0 && moby != 0) {
        vu0_v4 pos;
        vu0_v4 dir;
        f32 speed;
        s32 n;
        s32 i;
        s32 j;
        struct Particle *p;
        final_boss_explosion_chunk_init(moby, params);
        n = rand_int(params->n1min, params->n1max);
        speed = params->scale * rand_range(0.0f, 0.015f);
        for (i = 0; i < n; i++) {
            s32 k = (rand_int(0x50, 0x64) * 5 + 2) / 6;
            f32 r = rand_range(0.9f, 1.5f);
            f32 s = params->scale * r;
            f32 d = params->scale * params->unk_30;
            f32 s2;
            f32 yaw;
            pos = moby->position;
            yaw = rand_range(-3.1415927f, 3.1415927f);
            s2 = s + s;
            vec_add_dir_from_angles((s32)&pos, (s32)&pos, d, yaw, rand_range(-3.1415927f, 3.1415927f));
            vec_sub_ab(&dir, &pos, &moby->position);
            vec_set_length(&dir, &dir, speed);
            p = particle_spawn_spinning_sprite(&pos, &dir, k, rand_int(-1, 1), params->start_color, 0, 0, s * 210000.0f, s2 * 210000.0f, 0.0f);
            if (p != 0) {
                FinalBossExplosionSpawnData *g = particle_texture_lists;
                p->draw_range = 0xF2;
                p->texture = (g->unk_184)[3];
                if (params->chance > 0 && rand_below(params->chance) == 0) {
                    p->blend = 0x44;
                }
            }
        }
        n = rand_int(params->n2min, params->n2max);
        for (j = 0; j < n; j++) {
            f32 d;
            f32 yaw;
            s32 life;
            s32 k;
            pos = moby->position;
            d = params->scale * params->unk_30;
            yaw = rand_range(-3.1415927f, 3.1415927f);
            vec_add_dir_from_angles((s32)&pos, (s32)&pos, d, yaw, rand_range(-3.1415927f, 3.1415927f));
            vec_sub_ab(&dir, &pos, &moby->position);
            vec_set_length(&dir, &dir, params->scale * rand_range(0.15f, 0.3f));
            life = rand_range_signed(2.0f, 5.0f);
            k = (rand_int(0x1E, 0x28) * 5 + 2) / 6;
            p = particle_spawn_sprite(&pos, &dir, k, params->color, life, 0x7F, 0x7F, params->scale * (rand_range(0.1f, 0.2f) * 210000.0f), 0.0f, 0.0f, 1);
            if (p != 0) {
                p->draw_range = 0xF2;
            }
        }
        if (params->unk_34 > 0.0f) {
            final_boss_explosion_damage(moby, params);
        }
        if (params->timer <= 0) {
            moby_set_state(moby, 2, -1);
        } else {
            moby_set_state(moby, 1, -1);
            moby->state_time = params->timer;
        }
    }
    return moby;
}
/* localdecomp:end func_L20_004026A0 */

/* localdecomp:start func_L20_00402AD0 */
#include "vu0.h"
typedef struct {
    vu0_v4 vel;
    s32 sprite;
    f32 scale;
    u8 pad18[2];
    s16 chance;
    f32 travelled;
    f32 speed;
    f32 range;
    f32 emit_fraction;
    f32 rate;
} FinalBossExplosionChunk;
extern u8 particle_texture_lists[] __attribute__((section(".sdata")));
/* Moves the object by its velocity and leaves a trail of sprite particles along the path, spaced
   by the emission rate and shrinking as the distance travelled approaches the maximum range. */
void final_boss_explosion_chunk_move(struct Moby *moby, FinalBossExplosionChunk *trail) {
    extern s32 rand_int(s32, s32);
    extern f32 rand_range(f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern f32 vec_length(void *);
    extern void vec_jitter(void *, f32);
    extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);
    extern s32 rand_below(s32);
    vu0_v4 pos, step, spawn, dir;
    f32 emit_amount, speed, distance, width, height, fade;
    s32 count, life, i;
    struct Particle *p;
    pos = moby->position;
    vec_add_ab(&moby->position, &moby->position, &trail->vel);
    emit_amount = trail->rate * (1.5f / trail->speed);
    count = emit_amount;
    trail->emit_fraction += emit_amount - (f32)count;
    if (trail->emit_fraction >= 1.0f) {
        trail->emit_fraction -= 1.0f;
        count++;
    }
    if (count > 0) {
        vec_set_length(&step, trail, trail->speed / (f32)count);
        distance = trail->travelled;
        speed = vec_length(&step);
        for (i = 0; i < count; i++) {
            vec_add_ab(&pos, &pos, &step);
            life = (rand_int(90, 110) * 5 + 2) / 6;
            distance += speed;
            width = trail->scale * rand_range(1.5f, 2.0f);
            fade = ((trail->range - distance) / trail->range) * 0.8f + 0.19999999f;
            spawn = pos;
            height = width + width;
            width *= fade;
            height *= fade;
            vec_jitter(&pos, trail->scale * 0.15f);
            qzero(&dir);
            p = particle_spawn_spinning_sprite(&spawn, &dir, life, rand_int(-1, 1), trail->sprite, 0, 0,
                                 width * 210000.0f, height * 210000.0f, 0.0f);
            if (p) {
                FinalBossExplosionSpawnData *g = particle_texture_lists;
                p->draw_range = 0xF2;
                p->texture = (g->unk_184)[3];
                if (trail->chance > 0 && rand_below(trail->chance) == 0) p->blend = 0x44;
            }

        }
    }
}
/* localdecomp:end func_L20_00402AD0 */
