#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
extern u8 D_L20_00220258_004006F8[];
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 rand_below_us(s32);

/* localdecomp:start func_L20_004006F8 */
#include "vu0.h"
typedef struct {
    vu0_v4 vel;
    s32 start_color;
    f32 scale;
    u8 pad18[2];
    s16 chance;
    f32 distance;
    f32 period;
    f32 total;
    f32 fraction;
    f32 rate;
} FinalBossExplosionChunk;
extern u8 D_L20_00220258_004006F8[] __attribute__((section(".sdata")));

typedef struct {
    /* 0x000 */ u8 pad_00[0x184];
    /* 0x184 */ u8 *unk_184;
} FinalBossExplosionSpawn2Data;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_v4 pos;
} FinalBossExplosionSpawn2Obj;



/*
 * Update for a moving trail moby: state 1 counts down a fuse, state 2 moves it and lays particles
 * until 144 frames pass or the range is used up, and state 3 hands it to
 * `gui_set_screen_size_forward`.
 */
void final_boss_explosion_chunk_update_us(u8 *obj, FinalBossExplosionChunk *s) {
    extern s32 rand_int_us(s32, s32);
    extern f32 rand_range_us(f32, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern f32 vec_length_us(void *);
    extern void vec_jitter_us(void *, f32);
    extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);
    extern s32 rand_below_us(s32);
    vu0_v4 pos, step, spawn, dir;
    f32 amount, speed, distance, width, height, factor;
    s32 count, life, i;
    struct Particle *p;
    pos = ((FinalBossExplosionSpawn2Obj *)obj)->pos;
    vec_add_ab(obj + 0x10, obj + 0x10, &s->vel);
    amount = s->rate * (1.5f / s->period);
    count = amount;
    s->fraction += amount - (f32)count;
    if (s->fraction >= 1.0f) {
        s->fraction -= 1.0f;
        count++;
    }
    if (count > 0) {
        vec_set_length_us(&step, s, s->period / (f32)count);
        distance = s->distance;
        speed = vec_length_us(&step);
        for (i = 0; i < count; i++) {
            vec_add_ab(&pos, &pos, &step);
            life = rand_int_us(90, 110);
            distance += speed;
            width = s->scale * rand_range_us(1.5f, 2.0f);
            factor = ((s->total - distance) / s->total) * 0.8f + 0.19999999f;
            spawn = pos;
            height = width + width;
            width *= factor;
            height *= factor;
            vec_jitter_us(&pos, s->scale * 0.15f);
            qzero(&dir);
            p = particle_spawn_spinning_sprite(&spawn, &dir, life, rand_int_us(-1, 1), s->start_color, 0, 0,
                                 width * 210000.0f, height * 210000.0f, 0.0f);
            if (p) {
                FinalBossExplosionSpawn2Data *g = D_L20_00220258_004006F8;
                p->draw_range = 0xF2;
                p->texture = (g->unk_184)[3];
                if (s->chance > 0 && rand_below_us(s->chance) == 0) p->blend = 0x44;
            }

        }
    }
}
/* localdecomp:end func_L20_004006F8 */
