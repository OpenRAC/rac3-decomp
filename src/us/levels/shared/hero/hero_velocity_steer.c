#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L04_00500298 (src/levels/shared/L04_00500298.c). */
#include "common.h"
/* localdecomp:start func_L04_004FC178 */
#include "vu0.h"

typedef struct {
    u8 pad0[0xF0];
    vu0_v4 fF0;
    u8 pad100[0x74];
    f32 f174;
    f32 f178;
    u8 pad17C[0x14];
    vu0_v4 f190;
    f32 f1A0;
    u8 pad1A4[0xC];
    f32 f1B0;
    f32 f1B4;
    u8 pad1B8[0xEF];
    u8 f2A7;
    u8 pad2A8[0xC2];
    s16 f36A;
    u8 pad36C[0x188];
    s16 f4F4;
    u8 pad4F6[0x4EA];
    vu0_v4 f9E0;
    u8 pad9F0[0xA44];
    s16 f1434;
    u8 pad1436[0x27A];
    s32 f16B0;
    u8 pad16B4[0xF10];
    s32 f25C4;
    u8 pad25C8[0x4];
    s32 f25CC;
    u8 pad25D0[0x24];
    u8 f25F4;
} HeroSteerFields;

__asm__(".extern D_001A4BE0, 16");
extern HeroSteerFields hero_us;
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_003887A0(void *);
extern void func_00388880(void *, void *, f32);
extern f32 hero_forward_dot(void *);
extern void hero_set_up_component(void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388730(void *, void *);
extern f32 hero_frame_length_xy(void *);
extern void hero_frame_set_length_xy(void *, void *, f32);
extern s32 pad_pressed_within(s32, s32, s32, s32);

void hero_velocity_steer(f32 amount) {
    vu0_v4 v;
    vu0_v4 tmp;
    vu0_v4 v2;
    f32 angle;
    f32 speed;
    f32 dot;
    f32 l1;
    f32 l2;

    switch (hero_us.f25F4) {
    case 0:
        angle = hero_us.f1A0;
        speed = hero_us.f1B0;
        if (hero_us.f25CC == 4 && hero_us.f4F4 != 0 && hero_us.f2A7 != 0) {
            speed = 0.0833333358f;
        }
        if (hero_us.f36A != 0 && hero_us.f25C4 == 14 && 0.0166666675f < speed) {
            speed = 0.0166666675f;
        }
        v.x = func_00388960(angle) * speed;
        v.y = func_00388978(angle) * speed;
        v.z = hero_us.fF0.z;
        dot = -(hero_us.fF0.x * v.x + hero_us.fF0.y * v.y);
        l1 = func_003887A0(&v);
        l2 = func_003887A0(&hero_us.fF0);
        if (l1 == 0.0f || l2 == 0.0f) {
            dot = 0.0f;
        } else {
            dot /= l1;
            dot /= l2;
        }
        if (hero_us.f25C4 == 0xB0) {
            dot += 0.5f;
        } else {
            dot += 1.0f;
            dot *= 1.5f;
        }
        if (3.0f < dot) {
            dot = 3.0f;
        }
        if (dot < 1.0f) {
            dot = 1.0f;
        }
        vec_sub_ab(&v, &v, &hero_us.fF0);
        amount *= dot;
        if (amount < func_003887A0(&v)) {
            func_00388880(&v, &v, amount);
        }
        vec_add_ab(&hero_us.fF0, &hero_us.fF0, &v);
        *(vu0_q *)&tmp = *(vu0_q *)&hero_us.f9E0;
        hero_us.f1B4 = hero_us.f178 - hero_forward_dot(&tmp);
        if (hero_us.f1434 != 0 || (hero_us.f16B0 == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            hero_us.f1B4 = hero_us.f174;
        }
        break;
    case 1:
    case 2:
        *(vu0_q *)&tmp = *(vu0_q *)&hero_us.f190;
        speed = hero_us.f1B0;
        hero_set_up_component(&v, &tmp, 0.0f);
        func_00388830(&v, &v, speed);
        hero_set_up_component(&v2, &hero_us.fF0, 0.0f);
        dot = -func_00388730(&v2, &v);
        l1 = hero_frame_length_xy(&v);
        l2 = hero_frame_length_xy(&hero_us.fF0);
        if (l1 == 0.0f || l2 == 0.0f) {
            dot = 0.0f;
        } else {
            dot /= l1;
            dot /= l2;
        }
        dot += 1.0f;
        dot *= 1.5f;
        if (3.0f < dot) {
            dot = 3.0f;
        }
        if (dot < 1.0f) {
            dot = 1.0f;
        }
        vec_sub_ab(&v, &v, &hero_us.fF0);
        hero_set_up_component(&v, &v, 0.0f);
        amount *= dot;
        if (amount < hero_frame_length_xy(&v)) {
            hero_frame_set_length_xy(&v, &v, amount);
        }
        vec_add_ab(&hero_us.fF0, &hero_us.fF0, &v);
        hero_us.f1B4 = hero_us.f178;
        if (hero_us.f1434 != 0 || (hero_us.f16B0 == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            hero_us.f1B4 = hero_us.f174;
        }
        break;
    default:
        return;
    }
}
/* localdecomp:end func_L04_004FC178 */
