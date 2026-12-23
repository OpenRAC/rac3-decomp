#include "common.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L18_00351068 (src/levels/shared/L18_00351068.c): f108 = 1/6 (PAL 0.2f = 1/6 * 1.2) */
/* localdecomp:start func_L18_00350468 */
typedef int Quad_00350468 __attribute__((mode(TI)));
typedef union DismountQuadFloat {
    Quad_00350468 q;
    f32 f[4];
} DismountQuadFloat;
typedef struct DismountVehicleMoby {
    u8 pad00[0x10];
    DismountQuadFloat pos;
    u8 pad20[4];
    u8 *def;
    u8 pad28[0x68 - 0x28];
    u8 *vars;
    u8 pad6C[0x98 - 0x6C];
    s32 w98;
    s32 w9C;
} DismountVehicleMoby;
typedef struct DismountHeroView {
    u8 pad00[0x80];
    DismountQuadFloat q80;
    u8 pad90[0x108 - 0x90];
    f32 f108;
    u8 pad10C[0x19E0 - 0x10C];
    s32 w19E0;
    s16 h19E4;
    u8 pad19E6[0x25C0 - 0x19E6];
    DismountVehicleMoby *x25C0;
    s32 x25C4;
    u8 pad25C8[0x25E5 - 0x25C8];
    u8 b25E5;
} DismountHeroView;
typedef struct DismountClassHooks {
    s32 w0;
    void (*f4)(void);
    void (*f8)(void);
} DismountClassHooks;

extern DismountHeroView hero_us;
extern Quad_00350468 vehicle_dismount_direction_us;
extern Quad_00350468 collision_hit_point_l18_us;
extern s32 level_current_us;
extern void hero_change_state_us(s32, s32);
extern void func_00388830(void *, void *, f32);
extern DismountClassHooks *class_vtable_get(s32, s32, s32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void camera_reset_follow(s32, s32);

void vehicle_hero_dismount_us(DismountVehicleMoby *self) {
    u8 *vars = self->vars;
    DismountClassHooks *h;
    DismountQuadFloat v;
    DismountQuadFloat *q;

    vars[0x382] = 1;
    hero_us.b25E5 = 0;
    if (hero_us.x25C4 == 0x31) {
        hero_change_state_us(0, 1);
    }
    hero_us.h19E4 = -1;
    v.q = vehicle_dismount_direction_us;
    hero_us.f108 = 0.16666667f;
    v.f[2] = 0.0f;
    hero_us.w19E0 = 0;
    func_00388830(&v, &v, 2.5f);
    v.f[2] = 0.7f;
    vec_add_ab(&v, &self->pos, &v);
    self->w98 = 0;
    h = class_vtable_get(0x1E6F, 0, 0xC);
    if (h != 0) {
        h->f4();
    }
    if (func_003CE740(&hero_us.q80, &v, 2, hero_us.x25C0, 0) != 0) {
        v.q = collision_hit_point_l18_us;
        if (coll_sphere_push(&v, 2, hero_us.x25C0, 0.4f) != 0) {
            v.q = collision_hit_point_l18_us;
        }
    }
    q = &hero_us.q80;
    q->q = v.q;
    if (level_current_us == 0xB || level_current_us == 0x44C) {
        hero_us.q80.f[0] = 524.33f;
        hero_us.q80.f[1] = 151.41f;
        hero_us.q80.f[2] = 825.34f;
        self->pos.f[0] = 522.42f;
        self->pos.f[1] = 151.61f;
        self->pos.f[2] = 828.06f;
        *(Quad_00350468 *)(vars + 0x420) = self->pos.q;
        camera_reset_follow(0, 1);
    }
    self->w98 = *(s32 *)(self->def + 0x10);
    hero_us.x25C0->w9C = 0;
    if (h != 0) {
        h->f8();
    }
}
/* localdecomp:end func_L18_00350468 */
