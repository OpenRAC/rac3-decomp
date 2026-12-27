#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_effects.h"
#include "structs/effects_types.h"
typedef vu0_v4 V;
extern struct ExplosionParticles *explosion_particles_us;
extern int rand_int_us(int,int);
extern void vec_rotate_axis_us(void *,void *,void *,float),vec_set_length_us(void *,void *,float);

/* localdecomp:start func_L01_00312F80 */


extern f32 float_squared(f32);
extern f32 quad_ease_out(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void gravity_direction_us(void *, void *, s32);
extern f32 angle_add_us(f32, f32);
extern s32 timer_tick_us(void *);

/* Moves and animates every particle of emitter `owner`: blends color, spin, rise speed and size
   over its life, then fades it out and frees it. Once the explosion is fading out, its particles
   other than the opening ring start fading early. */
void explosion_particles_update_us(struct ExplosionParticlesOwner *owner) {
    f32 v0[4];
    f32 a[4];
    f32 b[4];
    struct ExplosionParticles *p;
    f32 t;
    f32 r;
    s32 i;
    struct Moby *h;
    ExplosionOwnerVars *tt;
    s32 n;

    qzero(v0);
    for (i = 0; i < 0x140; i++) {
        p = (struct ExplosionParticles *)(i * 0x80 + (s32)explosion_particles_us);
        if (p->owner != owner) {
            continue;
        }
        t = 1.0f - (f32)p->frames_left / (f32)p->frames_total;
        if (p->phase != 0) {
            if (p->phase != 1) {
                goto common;
            }
            r = float_squared(t);
            p->alpha = (s32)((f32)p->alpha_start - (f32)p->alpha_start * r);
            if (p->type == 2) {
                goto special;
            }
        }
        p->color = colour_lerp_us(p->color64, p->color6c, t);
        p->spin = p->spin_start + (p->spin_end - p->spin_start) * t;
        p->rise = p->rise_start + (p->rise_end - p->rise_start) * t;
        p->size = p->size_start + (p->size_end - p->size_start) * t;
        vec_set_length_us(v0, &p->dir, p->unk_24 * quad_ease_out(t));
        goto common;
    special:
        vec_set_length_us(v0, &p->dir, p->unk_24);
    common:
        gravity_direction_us((u8 *)*(struct Moby **)owner->unk_30 + 0x10, a, 1);
        vec_set_length_us(b, a, p->rise);
        vec_add_ab(&p->pos, &p->pos, b);
        if (p->type != 1) {
            vec_add_ab(&p->pos, v0, &p->pos);
        }
        h = *(struct Moby **)p->owner->unk_30;
        tt = h->pvar;
        p->roll = angle_add_us(p->roll, p->spin);
        if (h->state == 2 && tt->unk_14 < 0x26 && p->type != 2) {
            p->phase = 1;
            n = rand_int_us(0x1E, 0x2D);
            p->frames_left = n;
            p->frames_total = n;
            p->size_start = p->size;
            p->color64 = p->color;
            p->rise_start = p->rise;
            p->alpha_start = p->alpha;
            p->spin_start = p->spin;
        }
        if (timer_tick_us(&p->frames_left) != 0) {
            if (p->phase == 0) {
                p->phase = 1;
                if (p->type == 1) {
                    p->frames_total = 0x1E;
                    p->frames_left = 0x1E;
                } else {
                    p->frames_total = 0x37;
                    p->frames_left = 0x37;
                }
            } else if (p->alpha > 0) {
                p->phase = 2;
                p->alpha = p->alpha - 1;
            } else {
                p->owner->active--;
                switch (p->type) {
                case 0:
                    p->owner->stream_count--;
                    break;
                case 1:
                    p->owner->quad_count--;
                    break;
                }
                p->owner = 0;
            }
        }
    }
}
/* localdecomp:end func_L01_00312F80 */
