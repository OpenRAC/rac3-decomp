#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_U_L07_003AC710 */
extern u8 zero_vector_us[8];

extern void func_U_003ACBB8(struct Moby *);
extern void func_U_003ACDC0(struct Moby *);
extern s32 func_U_0040C3D0(u8 *);
extern void func_U_003AD248(s32, s32);
extern void func_U_003AD7B8(struct Moby *, void *, void *);
extern void func_U_003AD700();
extern void func_U_003AD720(struct Moby *, void *);
extern void func_U_003AD858(struct Moby *, void *, f32);
extern void func_U_003ADA40(struct Moby *, s32, f32);
extern s32 func_U_003AD4C8(struct Moby *);
extern void func_U_003AD528(struct Moby *);
extern s32 func_U_003308C8(u8 *, struct Moby *);
extern f32 func_U_0040C950(void *, void *);
extern void func_U_00333A40(void *, void *, f32, f32);
extern f32 func_U_0040D7D8(f32, f32);
extern s32 func_U_003FAA58(void *, s32, struct Moby *, f32);
extern s32 func_U_0032CC58(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_U_0044F2C8(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern void func_U_00330E70(void *);
extern s32 func_U_004A60E0(s32, s32, void *);

/* Update of the arena's hovering enemy. It runs the state machine: fly into the arena, circle the
   controller until it gets the group's attack token, line up, spin up its animation, charge the
   target, and explode after being knocked away. */
void arena_hover_enemy_update_us(struct Moby *obj) {
    struct ArenaHoverEnemyL07Vars *s;
    vu0_v4 tmp;
    vu0_v4 *q;

    if (obj->state == 0) {
        func_U_003ACBB8(obj);
    }
    func_U_003ACDC0(obj);
    s = obj->pvar;
    switch (obj->state) {
    case 1:
        break;
    case 2:
        if (func_U_0040C3D0(s->unk_24E) != 0) {
            func_U_003AD248((s32)obj, 3);
        }
        break;
    case 3:
        func_U_003AD248((s32)obj, 4);
        /* fall through */
    case 4:
        func_U_003AD7B8(obj, &s->goal, func_U_003AD700);
        if (func_U_0040C950(&obj->position, (u8 *)s->controller + 0x10) < 484.0f) {
            s->unk_25E = 1;
            func_U_003AD248((s32)obj, 6);
        }
        break;
    case 6:
        func_U_003AD528(obj);
        if (func_U_003308C8((u8 *)s->controller, obj) != 0) {
            func_U_003AD248((s32)obj, 7);
        }
        break;
    case 7:
        if (func_U_003AD4C8(obj) != 0) {
            func_U_00333A40(&tmp, &s->target_info.position, s->angle, 2.5f);
            func_U_003AD7B8(obj, &tmp, func_U_003AD720);
            if (func_U_0040C950(&obj->position, &s->target_info.position) < 9.0f) {
                func_U_003AD248((s32)obj, 8);
            }
        }
        break;
    case 8:
        func_U_003AD7B8(obj, &obj->position, func_U_003AD700);
        if (func_U_003AD4C8(obj) != 0) {
            if (obj->anim_flags & 2) {
                func_U_003AD248((s32)obj, 9);
            }
        }
        break;
    case 9:
        func_U_003AD7B8(obj, &obj->position, func_U_003AD700);
        obj->anim_speed = 1.0f - (f32) s->timer / 50.0f;
        if (func_U_003AD4C8(obj) != 0) {
            if (func_U_0040C3D0(&s->timer) != 0) {
                func_U_003AD248((s32)obj, 10);
            }
        }
        break;
    case 10:
        if (func_U_003AD4C8(obj) != 0) {
            func_U_003AD720(obj, &s->target_info.position);
            func_U_003AD858(obj, zero_vector_us, 0.0f);
            func_U_003ADA40(obj, 0, 0.0f);
            if (func_U_0040C950(&obj->position, &s->target_info.position) > 225.0f) {
                func_U_003AD248((s32)obj, 7);
            }
        }
        break;
    case 14: {
        u8 *position = &obj->position;
        obj->rotation.z = func_U_0040D7D8(obj->rotation.z, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
        q = &tmp;
        vec_add_ba(&obj->position, &obj->position, &s->velocity);
        tmp = obj->position;
        tmp.z = tmp.z + 0.8f;
        if (func_U_0040C3D0(&s->timer) != 0 || func_U_003FAA58(q, 0, obj, 0.9f) != 0) {
            func_U_0032CC58(position, 0, 5, 0xA, 0xA, 3, 0x14, 0, 0.3f, 0.0f, (f32)s->damage_record.damage2, 1.0f,
                              0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_U_0044F2C8(obj, 0x1F, zero_vector_us, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23,
                              1.0f, 1.0f, 0, 3);
            func_U_00330E70(obj);
            func_U_004A60E0(2, 0, obj);
        }
        break;
    }
    }
}
/* localdecomp:end func_U_L07_003AC710 */
