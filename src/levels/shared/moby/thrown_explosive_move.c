#include "common.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct V_003A8330 {
    f32 x, z, y, w;
} __attribute__((aligned(16))) V_003A8330;

/* declared by functions of L08_003AA1F8.c, which this file was cut from */
extern s32 timer_tick(void *);

/* localdecomp:start func_L08_003AA300 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x18];
    u8 *moby;
    u8 pad1[4];
    V_003A8330 hit_point;
    V_003A8330 pushed_position;
    V_003A8330 normal;
} S_003AA300;

extern S_003AA300 coll_result;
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

static __inline__ void vcopy_003AA300(V_003A8330 *d, V_003A8330 *s) {
    *d = *s;
}

/* Moves the thrown explosive one frame under gravity and bounces it off what it hits (its owner
   excepted), switching it to state 1. When the fuse ends or it has almost stopped, it explodes
   and is removed. */
void thrown_explosive_move(u8 *moby) {
    u8 *velocity;
    V_003A8330 old_position;
    V_003A8330 gravity_step;
    V_003A8330 nudge;
    s32 hit;
    u8 *hit_moby;

    velocity = *(u8 **)(moby + 0x68);
    if (velocity == 0) {
        return;
    }
    vcopy_003AA300(&old_position, (V_003A8330 *)(moby + 0x10));
    vec_add_ba(moby + 0x10, velocity, moby + 0x10);
    {
        vu0_q q;
        __asm__("vmr32.xyzw %0, $vf0" : "=j"(q));
        __asm__("sqc2 %1, %0" : "=m"(gravity_step) : "j"(q));
    }
    vec_scale(&gravity_step, &gravity_step, *(f32 *)(velocity + 0x28) * 0.00040000002f);
    vec_sub_ab(velocity, velocity, &gravity_step);
    if (coll_sphere_push(moby + 0x10, 0, moby, 0.1f) != 0) {
        if (coll_result.moby != 0) {
            if (coll_result.moby != *(u8 **)(moby + 0xB8)) {
                *(V_003A8330 *)(moby + 0x10) = coll_result.pushed_position;
                vec_reflect(velocity, velocity, &coll_result.normal);
                *(f32 *)(velocity + 8) = *(f32 *)(velocity + 8) * 2.0f;
                vec_scale(velocity, velocity, 0.25000003f);
                *(V_003A8330 *)(moby + 0x10) = coll_result.hit_point;
                moby_set_state(moby, 1, -1);
            }
        } else {
            *(V_003A8330 *)(moby + 0x10) = coll_result.pushed_position;
            vec_reflect(velocity, velocity, &coll_result.normal);
            *(f32 *)(velocity + 8) = *(f32 *)(velocity + 8) * 2.0f;
            vec_scale(velocity, velocity, 0.25000003f);
            *(V_003A8330 *)(moby + 0x10) = coll_result.hit_point;
            *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + 0.5f;
            moby_set_state(moby, 1, -1);
        }
    } else {
        moby_list_coll_on();
        hit = coll_line(&old_position, moby + 0x10, 0x10, moby, 0);
        if (hit != 0) {
            hit_moby = coll_result.moby;
            if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
                hit_moby[0x20] = 4;
            }
        }
        moby_list_coll_off();
        if (hit != 0) {
            if (coll_result.moby != 0) {
                if (coll_result.moby != *(u8 **)(moby + 0xB8)) {
                    *(V_003A8330 *)(moby + 0x10) = coll_result.pushed_position;
                    vec_reflect(velocity, velocity, &coll_result.normal);
                    *(f32 *)(velocity + 8) = *(f32 *)(velocity + 8) * 2.0f;
                    vec_scale(velocity, velocity, 0.25000003f);
                    *(V_003A8330 *)(moby + 0x10) = coll_result.hit_point;
                    moby_set_state(moby, 1, -1);
                }
            } else {
                *(V_003A8330 *)(moby + 0x10) = coll_result.hit_point;
                vec_set_length(&nudge, &coll_result.normal, 0.1f);
                vec_add_ba(moby + 0x10, moby + 0x10, &nudge);
                vec_reflect(velocity, velocity, &coll_result.normal);
                *(f32 *)(velocity + 8) = *(f32 *)(velocity + 8) * 2.0f;
                vec_scale(velocity, velocity, 0.25000003f);
                *(V_003A8330 *)(moby + 0x10) = coll_result.hit_point;
                *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + 0.5f;
                moby_set_state(moby, 1, -1);
            }
        }
    }
    if (timer_tick(velocity + 0x18) != 0 || vec_length(velocity) < 0.010000001f) {
        explosion_spawn(moby + 0x10, 1, 10, 10, 10, 10, 0x1E, 0, 1.5f, 0.0f, *(f32 *)(velocity + 0x20), 2.0f,
                          0, 1, 0, 0, 0, 0, 0x10001, 0, 0x804020, 0x806040, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F804020, 0x28802020, 0xFF6020, 0);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L08_003AA300 */
