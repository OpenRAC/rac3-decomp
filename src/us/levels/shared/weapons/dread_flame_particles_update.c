#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/effects_types.h"
typedef vu0_v4 V;
typedef struct {
    /* 0x00 */ V axis;
    /* 0x10 */ V dir;
    /* 0x20 */ V pos;
    /* 0x30 */ char unk_30[8];
    /* 0x38 */ int active;
    /* 0x3C */ float size;
    /* 0x40 */ int timer;
    /* 0x44 */ int timer2;
} Source;
typedef struct {
    /* 0x00 */ V pos;
    /* 0x10 */ V dir;
    /* 0x20 */ float unk_20;
    /* 0x24 */ float scale;
    /* 0x28 */ float angle3;
    /* 0x2C */ float angle;
    /* 0x30 */ float spin_end;
    /* 0x34 */ float angle2;
    /* 0x38 */ float rise_start;
    /* 0x3C */ float f3c;
    /* 0x40 */ float rise_end;
    /* 0x44 */ float size_start;
    /* 0x48 */ float size;
    /* 0x4C */ float f4c;
    /* 0x50 */ int unk_50;
    /* 0x54 */ int timer;
    /* 0x58 */ int duration;
    /* 0x5C */ int f5c;
    /* 0x60 */ int alpha;
    /* 0x64 */ int color64;
    /* 0x68 */ int color68;
    /* 0x6C */ int color6c;
    /* 0x70 */ int mode;
    /* 0x74 */ int state;
    /* 0x78 */ int type;
    /* 0x7C */ Source *owner;
} Particle;
extern Particle *D_L01_001E209C;
extern int rand_int_us(int,int);
extern void vec_rotate_axis_us(void *,void *,void *,float),vec_set_length_us(void *,void *,float);

/* localdecomp:start func_L01_00392F48 */


extern f32 float_squared(f32);
extern f32 quad_ease_out(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void gravity_direction_us(void *, void *, s32);
extern f32 angle_add_us(f32, f32);
extern s32 timer_tick_us(void *);

/* Updates the flame particles of one emitter: interpolates color, spin, rise and size over each
   phase, moves them along their velocity and the gravity up axis, switches them to fading when
   the blast is ending, and frees the finished ones. */
void dread_flame_particles_update_us(Source *owner) {
    f32 v0[4];
    f32 a[4];
    f32 b[4];
    Particle *p;
    f32 t;
    f32 r;
    s32 i;
    struct Moby *h;
    ExplosionOwnerVars *tt;
    s32 n;

    qzero(v0);
    for (i = 0; i < 300; i++) {
        p = (Particle *)(i * 0x80 + (s32)D_L01_001E209C);
        if (p->owner != owner) {
            continue;
        }
        t = 1.0f - (f32)p->timer / (f32)p->duration;
        if (p->state != 0) {
            if (p->state != 1) {
                goto common;
            }
            r = float_squared(t);
            p->alpha = (s32)((f32)p->f5c - (f32)p->f5c * r);
            if (p->type == 2) {
                goto special;
            }
        }
        p->color68 = colour_lerp_us(p->color64, p->color6c, t);
        p->angle = p->angle3 + (p->spin_end - p->angle3) * t;
        p->f3c = p->rise_start + (p->rise_end - p->rise_start) * t;
        p->size = p->size_start + (p->f4c - p->size_start) * t;
        vec_set_length_us(v0, &p->dir, p->scale * quad_ease_out(t));
        goto common;
    special:
        vec_set_length_us(v0, &p->dir, p->scale);
    common:
        gravity_direction_us((u8 *)*(struct Moby **)owner->unk_30 + 0x10, a, 1);
        vec_set_length_us(b, a, p->f3c);
        vec_add_ab(&p->pos, &p->pos, b);
        if (p->type != 1) {
            vec_add_ab(&p->pos, v0, &p->pos);
        }
        h = *(struct Moby **)p->owner->unk_30;
        tt = h->pvar;
        p->angle2 = angle_add_us(p->angle2, p->angle);
        if (h->state == 2 && tt->timer < 0x26 && p->type != 2) {
            p->state = 1;
            n = rand_int_us(0x1E, 0x2D);
            p->timer = n;
            p->duration = n;
            p->size_start = p->size;
            p->color64 = p->color68;
            p->rise_start = p->f3c;
            p->f5c = p->alpha;
            p->angle3 = p->angle;
        }
        if (timer_tick_us(&p->timer) != 0) {
            if (p->state == 0) {
                p->state = 1;
                if (p->type == 1) {
                    p->duration = 0x1E;
                    p->timer = 0x1E;
                } else {
                    p->duration = 0x37;
                    p->timer = 0x37;
                }
            } else if (p->alpha > 0) {
                p->state = 2;
                p->alpha = p->alpha - 1;
            } else {
                p->owner->active--;
                switch (p->type) {
                case 0:
                    p->owner->timer--;
                    break;
                case 1:
                    p->owner->timer2--;
                    break;
                }
                p->owner = 0;
            }
        }
    }
}
/* localdecomp:end func_L01_00392F48 */
