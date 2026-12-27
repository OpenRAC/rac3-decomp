#include "common.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"
#include "structs/moby_types.h"
#include "structs/globals_gameplay.h"


/* declared by functions of L08_003AA1F8.c, which this file was cut from */
extern s32 timer_tick(void *);

/* localdecomp:start func_L08_003AA300 */
#include "vu0.h"



extern struct CollResult coll_result;
extern void vec_scale(void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void vec_reflect(void *, void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_length(void *);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);

static __inline__ void vcopy_003AA300(ThrownExplosiveMoveView *d, ThrownExplosiveMoveView *s) {
    *d = *s;
}

/* Moves the thrown explosive one frame under gravity and bounces it off what it hits (its owner
   excepted), switching it to state 1. When the fuse ends or it has almost stopped, it explodes
   and is removed. */
void thrown_explosive_move(struct Moby *moby) {
    struct ThrownExplosiveVars *velocity;
    ThrownExplosiveMoveView old_position;
    ThrownExplosiveMoveView gravity_step;
    ThrownExplosiveMoveView nudge;
    s32 hit;
    struct Moby *hit_moby;

    velocity = moby->pvar;
    if (velocity == 0) {
        return;
    }
    vcopy_003AA300(&old_position, &moby->position);
    vec_add_ba(&moby->position, velocity, &moby->position);
    {
        vu0_q q;
        __asm__("vmr32.xyzw %0, $vf0" : "=j"(q));
        __asm__("sqc2 %1, %0" : "=m"(gravity_step) : "j"(q));
    }
    vec_scale(&gravity_step, &gravity_step, velocity->unk_28 * 0.00040000002f);
    vec_sub_ab(velocity, velocity, &gravity_step);
    if (coll_sphere_push(&moby->position, 0, moby, 0.1f) != 0) {
        if (coll_result.moby != 0) {
            if (coll_result.moby != (u8 *)moby->parent) {
                *(ThrownExplosiveMoveView *)&moby->position = *(ThrownExplosiveMoveView *)&coll_result.corrected;
                vec_reflect(velocity, velocity, &*(ThrownExplosiveMoveView *)&coll_result.normal);
                velocity->unk_00.z = velocity->unk_00.z * 2.0f;
                vec_scale(velocity, velocity, 0.25000003f);
                *(ThrownExplosiveMoveView *)&moby->position = *(ThrownExplosiveMoveView *)&coll_result.pos;
                moby_set_state(moby, 1, -1);
            }
        } else {
            *(ThrownExplosiveMoveView *)&moby->position = *(ThrownExplosiveMoveView *)&coll_result.corrected;
            vec_reflect(velocity, velocity, &*(ThrownExplosiveMoveView *)&coll_result.normal);
            velocity->unk_00.z = velocity->unk_00.z * 2.0f;
            vec_scale(velocity, velocity, 0.25000003f);
            *(ThrownExplosiveMoveView *)&moby->position = *(ThrownExplosiveMoveView *)&coll_result.pos;
            moby->position.z = moby->position.z + 0.5f;
            moby_set_state(moby, 1, -1);
        }
    } else {
        moby_list_coll_on();
        hit = coll_line(&old_position, &moby->position, 0x10, moby, 0);
        if (hit != 0) {
            hit_moby = coll_result.moby;
            if (hit_moby != 0 && hit_moby->oclass == 0x186D && hit_moby->state != 2 && hit_moby->state != 5) {
                hit_moby->state = 4;
            }
        }
        moby_list_coll_off();
        if (hit != 0) {
            if (coll_result.moby != 0) {
                if (coll_result.moby != (u8 *)moby->parent) {
                    *(ThrownExplosiveMoveView *)&moby->position = *(ThrownExplosiveMoveView *)&coll_result.corrected;
                    vec_reflect(velocity, velocity, &*(ThrownExplosiveMoveView *)&coll_result.normal);
                    velocity->unk_00.z = velocity->unk_00.z * 2.0f;
                    vec_scale(velocity, velocity, 0.25000003f);
                    *(ThrownExplosiveMoveView *)&moby->position = *(ThrownExplosiveMoveView *)&coll_result.pos;
                    moby_set_state(moby, 1, -1);
                }
            } else {
                *(ThrownExplosiveMoveView *)&moby->position = *(ThrownExplosiveMoveView *)&coll_result.pos;
                vec_set_length(&nudge, &*(ThrownExplosiveMoveView *)&coll_result.normal, 0.1f);
                vec_add_ba(&moby->position, &moby->position, &nudge);
                vec_reflect(velocity, velocity, &*(ThrownExplosiveMoveView *)&coll_result.normal);
                velocity->unk_00.z = velocity->unk_00.z * 2.0f;
                vec_scale(velocity, velocity, 0.25000003f);
                *(ThrownExplosiveMoveView *)&moby->position = *(ThrownExplosiveMoveView *)&coll_result.pos;
                moby->position.z = moby->position.z + 0.5f;
                moby_set_state(moby, 1, -1);
            }
        }
    }
    if (timer_tick(velocity->unk_18) != 0 || vec_length(velocity) < 0.010000001f) {
        explosion_spawn(&moby->position, 1, 10, 10, 10, 10, 0x1E, 0, 1.5f, 0.0f, velocity->damage, 2.0f,
                          0, 1, 0, 0, 0, 0, 0x10001, 0, 0x804020, 0x806040, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F804020, 0x28802020, 0xFF6020, 0);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L08_003AA300 */
