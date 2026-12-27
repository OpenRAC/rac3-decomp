#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/effects_types.h"
/* localdecomp:start func_L01_00329678 */
#include "vu0.h"
extern u8 coll_hit_normal_us[];

/*
 * Updates a piece of debris: tumbles and moves it, optionally bouncing off the world at 0.76 of
 * its speed, applies a pull scaled from its pvars, sheds particles and shrinks it over the last
 * quarter of its life.
 */
void debris_update_us(struct Moby *self) {
    extern f32 angle_add_us(f32, f32);
    extern s32 coll_line_us(void *, void *, s32, void *, void *);
    extern void vec_reflect(void *, void *, void *);
    extern f32 vec_length_us(void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void moby_offset_along_gravity(void *, void *, void *, f32);
    extern s32 rand_below_us(s32);
    extern f32 rand_range_us(f32, f32);
    extern void particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
    extern void moby_remove_us(void *);
    extern s32 timer_tick_short_us(void *);
    DebrisUpdateDebrisPieceVars *p = self->pvar;
    vu0_v4 temp;
    s32 quarter;
    s32 i;
    self->rotation.x = angle_add_us(self->rotation.x, p->pitch);
    self->rotation.y = angle_add_us(self->rotation.y, p->yaw);
    if (p->collide) {
        temp = self->position;
        vec_add_ab(&self->position, &self->position, p);
        if (coll_line_us(&temp, &self->position, 16, self, 0)) {
            f32 speed;
            vec_reflect(p, p, coll_hit_normal_us);
            speed = vec_length_us(p);
            vec_set_length_us(p, p, speed * 0.800000012f);
        }
    } else {
        vec_add_ab(&self->position, &self->position, p);
    }
    moby_offset_along_gravity(self, p, p, (f32)p->alpha * 0.0078125f * 0.000277777785f);
    if (p->kind == 1) {
        if (rand_below_us(2)) {
            vu0_v4 random = {0};
            random.x = rand_range_us(-1.0f, 1.0f);
            random.y = rand_range_us(-1.0f, 1.0f);
            random.z = rand_range_us(-1.0f, 1.0f);
            temp = random;
            vec_set_length_us(&temp, &temp, 0.0166666675f);
            particle_spawn_smoke_puff(&self->position, &temp, p->colors[rand_below_us(4)], 0, 0x2D, p->a, p->b, p->texture);
        }
    }
    if (p->kind == 4 || p->kind == 2) {
        for (i = 0; i < 3; i++) {
            vu0_v4 random = {0};
            random.x = rand_range_us(-1.0f, 1.0f);
            random.y = rand_range_us(-1.0f, 1.0f);
            random.z = rand_range_us(-1.0f, 1.0f);
            temp = random;
            vec_set_length_us(&temp, &temp, 0.0166666675f);
            particle_spawn_smoke_puff(&self->position, &temp, p->colors[rand_below_us(4)], 0, 0x2D, p->a, p->b, p->texture);
        }
    }
    if (self->position.x < 0.0f || self->position.y < 0.0f || self->position.z < 0.0f) {
        moby_remove_us(self);
        return;
    }
    quarter = p->duration / 4;
    if (p->timer < quarter)
        self->scale = (f32)p->scale * 0.0078125f * (f32)p->timer / (f32)quarter;
    if (timer_tick_short_us(&p->timer)) {
        moby_remove_us(self);
    }
}
/* localdecomp:end func_L01_00329678 */
