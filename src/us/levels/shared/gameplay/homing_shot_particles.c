#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "common.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_003DA830 */
#include "vu0.h"
extern f32 homing_shot_trail_length_scale_us;
extern s32 hero_moby[];
__asm__(".extern D_L01_001DF558, 4");
/* Emits the homing shot's trail particles behind it and between its previous position and now,
   with an extra bright one while it homes on `hero_moby`. */
void homing_shot_particles_us(struct Moby *obj, struct HomingShotVars *hit, void *point) {
    extern void vec_scale_us(void *, void *, f32);
    extern f32 vec_length_us(void *);
    extern s32 rand_int_us(s32, s32);
    extern f32 rand_range_us(f32, f32);
    extern u8 *particle_spawn_smoke_us(void *, s32, void *, u32, s32, f32, f32, f32, f32);
    extern void particle_spawn_growing_puff_us(void *, void *, s32, s32, f32, s32);
    vu0_v4 old, velocity, pos, delta;
    s32 shade, color, choice, rgb, blue, low, high;
    f32 length;
    f32 size;
    *(vu0_q *)&old = *(vu0_q *)point;
    pos = obj->position;
    vec_scale_us(&pos, &obj->matrix[0], -1.2f);
    vec_add_ab(&pos, &pos, &obj->position);
    length = vec_length_us(hit);
    vec_scale_us(&velocity, &obj->matrix[0], length * homing_shot_trail_length_scale_us);
    shade = rand_int_us(32, 64);
    { s32 red = shade + 8;
    s32 green = shade << 8;
    green |= 0x7F000000;
    red <<= 16;
    red |= green;
    color = red | shade; }
    choice = rand_int_us(0, 2) - 1;
    particle_spawn_smoke_us(&pos, choice, &velocity, color, 0, 0.25f, 0.8f, 1.01f, rand_range_us(1.5f, 2.0f) * 210000.0f);
    vec_sub_ba(&delta, &obj->position, &old);
    vec_scale_us(&delta, &delta, 0.5f);
    vec_add_ab(&pos, &pos, &delta);
    shade = rand_int_us(64, 128);
    low = (shade << 8) | 0x40000000;
    rgb = (shade << 16) | low;
    color = rgb | shade;
    size = rand_range_us(2.0f, 2.5f) * 210000.0f;
    particle_spawn_growing_puff_us(&pos, &velocity, color, 0x101010, size, rand_int_us(25, 30));
    if (hit->target_moby != 0 && hit->target_moby == hero_moby[0]) {
        color = rgb | (shade << 1);
        size = rand_range_us(2.5f, 3.0f) * 210000.0f;
        particle_spawn_growing_puff_us(&pos, &velocity, color, 0x101010, size, rand_int_us(25, 30));
    }
}
/* localdecomp:end func_L01_003DA830 */
