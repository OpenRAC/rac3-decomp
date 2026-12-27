#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"

typedef struct {
    u8 pad0[0x18];
    u8 unk_18;
    u8 unk_19;
    s16 unk_1A;
    u8 pad1C[0x14];
} BouncingBombMoveShotDamageHeaderView;
extern s32 timer_tick_us(s32);
extern void moby_remove_us(struct Moby *);
#include "vu0.h"
void func_L01_0031C770(u8 *a0, u8 *a1, s8 *a2, s32 a3);
#define CHK(m) ((m) != 0 && ((struct Moby *)(m))->pclass != 0 && ((struct Moby *)(m))->pclass->kind == 18)
extern void func_L01_0031C770(u8 *a0, u8 *a1, s8 *a2, s32 a3);
#include "vu0.h"
extern u8 item_weapon_rows_us[],item_flags_us[];
#include "vu0.h"
extern void vec_set_length_us(f32 *, s32, f32);
extern void explosion_spawn_us(float, u8 *,
                              s32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32,
                              s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                              float, float, float);
extern struct CollResult coll_result_us[];
extern s32 coll_line_us(void *, void *, s32, struct Moby *, s32);
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_render.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"
typedef struct {
    /* 0x000 */ vu0_v4 pos;
    /* 0x010 */ u8 unk_10[0x1C0];
    /* 0x1D0 */ vu0_v4 up;
    /* 0x1E0 */ u8 unk_1E0[0x460 - 0x1E0];
} CameraTransformView;
extern void vec_scale_us(void *, void *, f32);
extern void bouncing_bomb_move_us(struct Moby *a0);


/* localdecomp:start func_L01_0031F858 */
/* Moves a bouncing bomb under gravity and bounces it off walls and mobys, ignoring its owner and
   classes 0x109E and 0x109F. It explodes and is removed when its fuse ends or it has nearly
   stopped. */
void bouncing_bomb_move_us(struct Moby *obj) {
    extern s32 coll_sphere_push(void *, f32, s32, void *);
    extern s32 class_sound_play(s32, s32, void *, s32);
    extern void vec_reflect(void *, void *, void *);
    extern f32 vec_length_us(void *);
    BouncerBombletSpawnView old, drag, correction;
    vu0_q p, z, a, r;
    struct BouncingBombVars *vars = obj->pvar;
    struct CollResult *collision;
    struct LobbedItem11ShotHit *hit;
    BouncerBombletSpawnView *prev;

    if (vars == 0) {
        return;
    }
    prev = &old;
    old.q = *(vu0_q *)&obj->position;
    __asm__("lqc2 %0, %1" : "=j"(p) : "m"(obj->position));
    __asm__("vmr32.xyzw %0, vf0" : "=j"(z));
    __asm__("lqc2 %0, %1" : "=j"(a) : "m"(vars->unk_00));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(a), "j"(p));
    __asm__("sqc2 %1, %0" : "=m"(obj->position) : "j"(r));
    __asm__("sqc2 %1, %0" : "=m"(drag) : "j"(z));
    vec_scale_us(&drag, &drag, 0.00305555575f);
    vec_sub_ab(vars, vars, &drag);
    if (coll_sphere_push(&obj->position, 0.1f, 0, obj)) {
        class_sound_play(2, 0, obj, obj->oclass);
        collision = (struct CollResult *)coll_result_us;
        hit = collision->moby;
        if (hit != 0) {
            goto hit_test;
        }
        goto reflect;
    } else if (coll_line_us(prev, &obj->position, 0x10, obj, 0)) {
        class_sound_play(2, 0, obj, obj->oclass);
        collision = (struct CollResult *)coll_result_us;
        hit = collision->moby;
        if (hit != 0) {
        hit_test:
            if ((u32)(hit->unk_AA - 0x109E) < 2) {
                goto finish;
            }
            if (hit == obj->parent) {
                goto finish;
            }
        reflect:
            obj->position = collision->corrected;
            vec_reflect(vars, vars, &collision->normal);
            vars->unk_00.z += vars->unk_00.z;
            vec_scale_us(vars, vars, 0.208333343f);
        } else {
            obj->position = collision->pos;
            vec_set_length_us(correction.f, (s32)(&collision->normal), 0.1f);
            vec_add_ab(&obj->position, &obj->position, &correction);
            vec_reflect(vars, vars, &collision->normal);
            vars->unk_00.z += vars->unk_00.z;
            vec_scale_us(vars, vars, 0.208333343f);
        }
    }
finish:
    if (timer_tick_us((s32)(&vars->unk_10[8])) || vec_length_us(vars) < 0.00833333377f) {
        class_sound_play(1, 0, obj, obj->oclass);
        explosion_spawn_us(1.5f, &obj->position, 1, 10, 10, 10, 10, 30, 0,
                          0, 1, 0, 0, 0, 0, 0x10001, 0, 0x804020, 0x806040, 0x407FFF, 0x20FF,
                          0x8FFF, 0x3064FF, 0x7F804020, 0x28802020, 0xFF6020, 0,
                          0.0f, vars->burst_color, 2.0f);
        moby_remove_us(obj);
    }
}
/* localdecomp:end func_L01_0031F858 */
