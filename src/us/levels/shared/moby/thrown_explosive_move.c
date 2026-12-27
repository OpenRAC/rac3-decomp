#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"
#include "structs/moby_types.h"
#include "structs/globals_gameplay.h"

extern s32 timer_tick_us(void *);

/* localdecomp:start func_L08_003A8420 */
#include "vu0.h"



extern struct CollResult D_L08_001E8A80_003A8420;
extern void vec_scale_us(void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void vec_reflect(void *, void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_length_us(void *);
extern void func_L01_0032FE90_003A8420(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove_us(void *);

static __inline__ void vcopy_003AA300(ThrownExplosiveMoveView *d, ThrownExplosiveMoveView *s) {
    *d = *s;
}

/* Moves the thrown explosive one frame under gravity and bounces it off what it hits (its owner
   excepted), switching it to state 1. When the fuse ends or it has almost stopped, it explodes
   and is removed. */
void thrown_explosive_move_us(struct Moby *o) {
    struct ThrownExplosiveVars *p;
    ThrownExplosiveMoveView old;
    ThrownExplosiveMoveView g;
    ThrownExplosiveMoveView d;
    s32 hit;
    struct Moby *m;

    p = o->pvar;
    if (p == 0) {
        return;
    }
    vcopy_003AA300(&old, &o->position);
    vec_add_ba(&o->position, p, &o->position);
    {
        vu0_q q;
        __asm__("vmr32.xyzw %0, $vf0" : "=j"(q));
        __asm__("sqc2 %1, %0" : "=m"(g) : "j"(q));
    }
    vec_scale_us(&g, &g, p->unk_28 * 0.000277777785f);
    vec_sub_ab(p, p, &g);
    if (coll_sphere_push(&o->position, 0, o, 0.1f) != 0) {
        if (D_L08_001E8A80_003A8420.moby != 0) {
            if (D_L08_001E8A80_003A8420.moby != (u8 *)o->parent) {
                *(ThrownExplosiveMoveView *)&o->position = *(ThrownExplosiveMoveView *)&D_L08_001E8A80_003A8420.corrected;
                vec_reflect(p, p, &*(ThrownExplosiveMoveView *)&D_L08_001E8A80_003A8420.normal);
                p->unk_00.z = p->unk_00.z * 2.0f;
                vec_scale_us(p, p, 0.208333343f);
                *(ThrownExplosiveMoveView *)&o->position = *(ThrownExplosiveMoveView *)&D_L08_001E8A80_003A8420.pos;
                moby_set_state(o, 1, -1);
            }
        } else {
            *(ThrownExplosiveMoveView *)&o->position = *(ThrownExplosiveMoveView *)&D_L08_001E8A80_003A8420.corrected;
            vec_reflect(p, p, &*(ThrownExplosiveMoveView *)&D_L08_001E8A80_003A8420.normal);
            p->unk_00.z = p->unk_00.z * 2.0f;
            vec_scale_us(p, p, 0.208333343f);
            *(ThrownExplosiveMoveView *)&o->position = *(ThrownExplosiveMoveView *)&D_L08_001E8A80_003A8420.pos;
            o->position.z = o->position.z + 0.5f;
            moby_set_state(o, 1, -1);
        }
    } else {
        moby_list_coll_on();
        hit = coll_line_us(&old, &o->position, 0x10, o, 0);
        if (hit != 0) {
            m = D_L08_001E8A80_003A8420.moby;
            if (m != 0 && m->oclass == 0x186D && m->state != 2 && m->state != 5) {
                m->state = 4;
            }
        }
        moby_list_coll_off();
        if (hit != 0) {
            if (D_L08_001E8A80_003A8420.moby != 0) {
                if (D_L08_001E8A80_003A8420.moby != (u8 *)o->parent) {
                    *(ThrownExplosiveMoveView *)&o->position = *(ThrownExplosiveMoveView *)&D_L08_001E8A80_003A8420.corrected;
                    vec_reflect(p, p, &*(ThrownExplosiveMoveView *)&D_L08_001E8A80_003A8420.normal);
                    p->unk_00.z = p->unk_00.z * 2.0f;
                    vec_scale_us(p, p, 0.208333343f);
                    *(ThrownExplosiveMoveView *)&o->position = *(ThrownExplosiveMoveView *)&D_L08_001E8A80_003A8420.pos;
                    moby_set_state(o, 1, -1);
                }
            } else {
                *(ThrownExplosiveMoveView *)&o->position = *(ThrownExplosiveMoveView *)&D_L08_001E8A80_003A8420.pos;
                vec_set_length_us(&d, &*(ThrownExplosiveMoveView *)&D_L08_001E8A80_003A8420.normal, 0.1f);
                vec_add_ba(&o->position, &o->position, &d);
                vec_reflect(p, p, &*(ThrownExplosiveMoveView *)&D_L08_001E8A80_003A8420.normal);
                p->unk_00.z = p->unk_00.z * 2.0f;
                vec_scale_us(p, p, 0.208333343f);
                *(ThrownExplosiveMoveView *)&o->position = *(ThrownExplosiveMoveView *)&D_L08_001E8A80_003A8420.pos;
                o->position.z = o->position.z + 0.5f;
                moby_set_state(o, 1, -1);
            }
        }
    }
    if (timer_tick_us(p->unk_18) != 0 || vec_length_us(p) < 0.00833333377f) {
        func_L01_0032FE90_003A8420(&o->position, 1, 10, 10, 10, 10, 0x1E, 0, 1.5f, 0.0f, p->damage, 2.0f,
                          0, 1, 0, 0, 0, 0, 0x10001, 0, 0x804020, 0x806040, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F804020, 0x28802020, 0xFF6020, 0);
        moby_remove_us(o);
    }
}
/* localdecomp:end func_L08_003A8420 */
