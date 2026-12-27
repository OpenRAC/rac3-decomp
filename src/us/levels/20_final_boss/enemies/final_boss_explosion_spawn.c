#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L20_004002F8 */
#include "vu0.h"
extern u8 D_L20_00220258_004002F8[];
extern u8 *moby_spawn_us(s32, s32);
extern void final_boss_explosion_chunk_init(void *, void *);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void vec_add_dir_from_angles(s32, s32, f32, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 rand_below_us(s32);
extern f32 rand_range_signed_us(f32, f32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void final_boss_explosion_damage(void *, void *);
extern void moby_set_state(void *, s32, s32);


/* Spawns an explosion from a parameter block: creates the moving class 0x1F8C moby, throws two
   random sets of particles around it, applies damage if params +0x34 is positive and starts the
   moby's fuse or active state. Returns the moby, or null. */
void *final_boss_explosion_spawn_us(void *arg) {
    FinalBossExplosionSpawnFinalBossExplosionParams *a = arg;
    struct Moby *m = moby_spawn_us(0x1F8C, 0x30);
    if (a != 0 && m != 0) {
        vu0_v4 pos;
        vu0_v4 dir;
        f32 spd;
        s32 n;
        s32 i;
        s32 j;
        struct Particle *p;
        final_boss_explosion_chunk_init(m, a);
        n = rand_int_us(a->n1min, a->n1max);
        spd = a->scale * rand_range_us(0.0f, 0.015f);
        for (i = 0; i < n; i++) {
            s32 k = rand_int_us(0x50, 0x64);
            f32 r = rand_range_us(0.9f, 1.5f);
            f32 s = a->scale * r;
            f32 d = a->scale * a->unk_30;
            f32 s2;
            f32 yaw;
            pos = m->position;
            yaw = rand_range_us(-3.1415927f, 3.1415927f);
            s2 = s + s;
            vec_add_dir_from_angles((s32)&pos, (s32)&pos, d, yaw, rand_range_us(-3.1415927f, 3.1415927f));
            vec_sub_ab(&dir, &pos, &m->position);
            vec_set_length_us(&dir, &dir, spd);
            p = particle_spawn_spinning_sprite(&pos, &dir, k, rand_int_us(-1, 1), a->start_color, 0, 0, s * 210000.0f, s2 * 210000.0f, 0.0f);
            if (p != 0) {
                FinalBossExplosionSpawnData *g = D_L20_00220258_004002F8;
                p->draw_range = 0xF2;
                p->texture = (g->unk_184)[3];
                if (a->chance > 0 && rand_below_us(a->chance) == 0) {
                    p->blend = 0x44;
                }
            }
        }
        n = rand_int_us(a->n2min, a->n2max);
        for (j = 0; j < n; j++) {
            f32 d;
            f32 yaw;
            s32 life;
            s32 k;
            pos = m->position;
            d = a->scale * a->unk_30;
            yaw = rand_range_us(-3.1415927f, 3.1415927f);
            vec_add_dir_from_angles((s32)&pos, (s32)&pos, d, yaw, rand_range_us(-3.1415927f, 3.1415927f));
            vec_sub_ab(&dir, &pos, &m->position);
            vec_set_length_us(&dir, &dir, a->scale * rand_range_us(0.15f, 0.3f));
            life = rand_range_signed_us(2.0f, 5.0f);
            k = rand_int_us(0x1E, 0x28);
            p = particle_spawn_sprite_us(&pos, &dir, k, a->color, life, 0x7F, 0x7F, a->scale * (rand_range_us(0.1f, 0.2f) * 210000.0f), 0.0f, 0.0f, 1);
            if (p != 0) {
                p->draw_range = 0xF2;
            }
        }
        if (a->unk_34 > 0.0f) {
            final_boss_explosion_damage(m, a);
        }
        if (a->timer <= 0) {
            moby_set_state(m, 2, -1);
        } else {
            moby_set_state(m, 1, -1);
            m->state_time = a->timer;
        }
    }
    return m;
}
/* localdecomp:end func_L20_004002F8 */
