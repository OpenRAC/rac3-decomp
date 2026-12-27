#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "structs/insomniac_museum_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L24_0034D2C8 */
#include "vu0.h"
extern u8 *particle_texture_sets_museum[];
extern u8 *fire_puff_texture_list_museum[];
extern vu0_v4 hero_gravity_down;
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern s32 random_next(void);
extern struct TrailedProjectileTrailRecord *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 rand_below(s32);
extern void vec_jitter(f32 *, f32);
extern struct TrailedProjectileTrailRecord *particle_spawn_fire_puff(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);

/* Leaves a spark trail between the projectile's previous position (pb) and its current one (pa):
   ember particles spaced along its movement and one fire puff at the projectile. */
void trailed_projectile_trail_emit(struct Moby *moby, vu0_v4 *current, vu0_v4 *previous) {
    vu0_v4 end;
    vu0_v4 start;
    vu0_v4 drift;
    vu0_v4 point;
    vu0_v4 step;
    vu0_v4 base_drift;
    vu0_v4 puff_velocity;
    vu0_v4 *velocity;
    f32 length;
    s32 count;
    s32 i;
    s32 color;
    s32 puff_size;
    struct TrailedProjectileTrailRecord *p;
    end = *current;
    velocity = moby->pvar;
    start = *previous;
    length = vec_length(velocity);
    count = (s32)(length / 0.1f);
    point = start;
    vec_sub_ab(&step, &end, &start);
    vec_set_length(&step, &step, length / (f32)count);
    base_drift = hero_gravity_down;
    for (i = 0; i < count; i++) {
        s32 life = (s32)rand_range_signed(1.0f, 3.0f);
        s32 r;
        s32 size;
        s32 color;
        struct TrailedProjectileTrailRecord *p;
        f32 s = rand_range(0.1f, 0.2f) * 0.020000001f;
        vec_scale(&drift, &base_drift, -s);
        r = rand_int(2, 4);
        if (random_next() & 2) {
            size = 0x40;
            color = 0x7F0000FF;
        } else {
            size = 0x60;
            color = 0x7F0000FF;
        }
        p = particle_spawn_ember(&point, &drift, (r * 5 + 2) / 6, size, color, life, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&point, &point, &step);
        if (p != 0) {
            p->unk_02 = *particle_texture_sets_museum[0x5C / 4];
            p->unk_03 = (size == 0x40) ? 0x48 : 0x44;
        }
    }
    vec_scale(&puff_velocity, velocity, -0.040000003f);
    color = 0x7F1010FF;
    vec_jitter(&puff_velocity.x, 0.040000003f);
    puff_velocity.z += 0.040000003f;
    if (rand_below(2)) color = 0x7F2020FF;
    puff_size = rand_int(8, 0x11);
    p = particle_spawn_fire_puff(&moby->position, &puff_velocity, color, 0xFF, puff_size, 0, -1, -1, 0, 73500.0f);
    if (p != 0) {
        p->unk_2C = 0.0024f;
        p->unk_02 = *fire_puff_texture_list_museum[0];
    }
}
/* localdecomp:end func_L24_0034D2C8 */
