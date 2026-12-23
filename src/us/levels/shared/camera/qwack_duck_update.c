#include "names/us/levels/data_01.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003D3100 (src/levels/shared/L01_003D0D48.c). */
#include "common.h"
#include "structs/hero.h"

extern struct Hero hero_us;
extern u8 hero_position_us[];
#include "vu0.h"
#include "structs/hero.h"

/* localdecomp:start func_L01_003D1728 */
typedef struct {
    u8 p0[0xB0];
    s32 xB0;
    u8 pB4[0x168 - 0xB4];
    u8 x168[0x18];
    s32 x180;
    u8 p184[4];
    s32 x188;
} QwackDuckVars;
typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 p21[0x21];
    u8 x42;
    u8 p43[5];
    f32 x48;
    u8 p4C[0x14];
    u8 x60;
    u8 p61[7];
    QwackDuckVars *p68;
    u8 p6C[0x10];
    s16 x7C;
    u8 p7E[0x42];
    vu0_v4 xC0;
    u8 pD0[0x20];
    vu0_v4 xF0;
} QwackDuckMoby;
typedef struct { u8 p0[0x18]; void *w18; u8 p1C[4]; vu0_v4 v20; } T_003D3100;
typedef struct { u8 p0[1]; u8 b1; u8 p2[0xEE]; } R_003D3100;
extern T_003D3100 coll_result_us;
extern R_003D3100 weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern void *carry_platform_us;
extern s32 gravity_cylinder_mode;
extern s32 level_custom_gravity_us;
extern void func_00388E38(void *, void *);
extern void func_003BF360(void *, void *);
extern void moby_carry_pose(void *, s32, void *, void *, void *, void *);
extern void func_00388BD0(void *, void *);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 func_00388398(s32 *);
extern void qwack_duck_end_us(void *);
extern f32 func_00388A28(f32, f32);
extern void blob_shadow_add(void *, f32);
extern void moby_set_state(u8 *, s32, s32);
extern f32 func_0037E250(f32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 func_0039FE80(s32, s32, void *);
extern void qwack_duck_egg_lay_us(u8 *);
extern f32 func_00389380(f32, f32);
extern f32 func_00389468(f32, f32);
extern void moby_yaw_turn_towards(void *, f32, f32, void *, f32, f32);
extern f32 func_00388800(void *, void *);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern void func_00388830(vu0_v4 *, vu0_v4 *, f32);
extern s32 walker_step(void *, void *, f32);
extern void func_003BE860(void *, void *, s32, s32, f32);
extern s32 func_003D00C0(void);
extern void moby_gravity_up(void *, void *, s32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern f32 func_003BE7F0(void *, s32, s32, f32);
typedef struct { u8 p0[0x368]; s16 mode; } Hero_003D3100;

void qwack_duck_update_us(QwackDuckMoby *obj)
{
    QwackDuckVars *p = obj->p68;
    vu0_v4 a, b;
    f32 angle, r;
    s32 m;

    if (obj->state != 0 && carry_platform_us != 0) {
        f32 mtx[16];
        {
        func_00388E38(mtx, &obj->xC0);
        func_003BF360(mtx, &a);
        moby_carry_pose(obj, (s32)carry_platform_us, &obj->pos, &a, &obj->pos, &b);
        func_00388BD0(&obj->xC0, &b);
        obj->xF0 = b;
        }
    }
    m = damage_queue_get(obj, 0x8010000, 0);
    if (func_00388398(&p->x188) || m) {
        qwack_duck_end_us(obj);
    }
    if (((R_003D3100 *)((u8 *)weapon_table_l01_us + item_weapon_rows_us[0x8F] * 0xF0))->b1 >= 2) {
        obj->x7C = 3;
    }
    angle = func_00388A28(obj->pos.x - hero_us.pos.x, obj->pos.y - hero_us.pos.y);
    if (((Hero_003D3100 *)&hero_us)->mode == 0 && level_custom_gravity_us == 0) {
        blob_shadow_add(obj, 0.4f);
    }
    switch (obj->state) {
    case 0:
        moby_set_state((u8 *)obj, 1, -1);
        break;
    case 1:
        if (obj->x60 & 2) {
            r = func_0037E250(0.0f, 100.0f);
            if (0.0f <= r && r < 20.0f) func_003BE4F0(obj, 0, 0, 10);
            if (20.0f <= r && r < 40.0f) func_003BE4F0(obj, 1, 0, 10);
            if (40.0f <= r && r < 100.0f) func_003BE4F0(obj, 2, 0, 10);
        }
        if (anim_frame_reached_us(obj, 15.0f) && obj->x42 == 2) {
            u8 n = ((R_003D3100 *)((u8 *)weapon_table_l01_us + item_weapon_rows_us[0x8F] * 0xF0))->b1;
            if (n != 0) {
                if (n < 4) {
                    func_0039FE80(0, 0, obj);
                    qwack_duck_egg_lay_us((u8 *)obj);
                }
            }
        }
        if (obj->x42 == 2) {
            moby_yaw_turn_towards(obj, func_00389380(obj->xF0.z, 3.1415927f), 0.000339369581f, p->x168, 0.000436332339f, 0.0261799414f);
        }
        if (func_00388800(&obj->pos, hero_position_us) < 2.0f && gravity_cylinder_mode == 0 && level_custom_gravity_us == 0) {
            moby_set_state((u8 *)obj, 2, -1);
            func_003BE4F0(obj, 3, 0, 10);
            obj->x48 = 0.75f;
        }
        if (func_00388398(&p->x180) && gravity_cylinder_mode == 0 && level_custom_gravity_us == 0) {
            if (func_0037E1D8(2)) {
                moby_set_state((u8 *)obj, 5, -1);
                p->x180 = func_0037E208(400, 600);
                func_003BE4F0(obj, 3, 0, 10);
                obj->x48 = 0.75f;
            } else {
                moby_set_state((u8 *)obj, 6, -1);
                p->x180 = func_0037E208(180, 360);
                func_003BE4F0(obj, 4, 0, 10);
            }
        }
        break;
    case 6:
        if (obj->x60 & 2) {
            func_003BE4F0(obj, 4, 0, 10);
        }
        if (func_00388398(&p->x180)) {
            moby_set_state((u8 *)obj, 1, -1);
            p->x180 = func_0037E208(120, 600);
            func_003BE4F0(obj, func_0037E1D8(2), 0, 10);
        }
        break;
    case 5:
        if (obj->x60 & 2) {
            func_003BE4F0(obj, 3, 0, 10);
            obj->x48 = 0.75f;
        }
        if (func_00388800(&obj->pos, hero_position_us) < 2.0f) {
            moby_set_state((u8 *)obj, 2, -1);
            obj->x48 = 0.1f;
            func_003BE4F0(obj, 3, 0, 10);
        }
        if (func_00388398(&p->x180)) {
            moby_set_state((u8 *)obj, 1, -1);
            p->x180 = func_0037E208(400, 600);
        }
        {
            vu0_v4 c;
            moby_yaw_turn_towards(obj, func_00389380(obj->xF0.z, func_0037E250(-45.0f, 45.0f) * 0.017453292f), 0.000145444108f, p->x168, 0.000436332339f, 0.0130899707f);
            func_00388830(&b, &obj->xC0, 10.0f);
            vec_add_ba(&a, &obj->pos, &b);
            c = obj->pos;
            walker_step(obj, &a, obj->xF0.z);
            if (p->xB0 >= 10) {
                moby_yaw_turn_towards(obj, func_00389380(obj->xF0.z, 3.1415927f), 0.000387850945f, p->x168, 0.000436332339f, 0.0130899707f);
            }
        }
        break;
    case 2:
        if (func_00388800(&obj->pos, hero_position_us) < 2.0f) {
            vu0_v4 c;
            moby_yaw_turn_towards(obj, func_00389380(obj->xF0.z, func_0037E250(-30.0f, 30.0f) * 0.017453292f), 0.000145444108f, p->x168, 0.000436332339f, 0.0130899707f);
            func_00388830(&b, &obj->xC0, 10.0f);
            vec_add_ba(&a, &obj->pos, &b);
            c = obj->pos;
            walker_step(obj, &a, obj->xF0.z);
            if (p->xB0 >= 10) {
                moby_yaw_turn_towards(obj, func_00389380(obj->xF0.z, 3.1415927f), 5.8177644e-05f, p->x168, 0.000436332339f, 0.0130899707f);
            } else if (func_00389468(angle, obj->xF0.z) > 0.5235988f) {
                moby_yaw_turn_towards(obj, angle, 0.000387850945f, p->x168, 0.000436332339f, 0.0130899707f);
            }
        } else {
            obj->x48 = 1.0f;
            moby_set_state((u8 *)obj, 1, -1);
        }
        break;
    case 9:
        func_003BE860(&obj->pos, &obj->pos, 0, 0, 0.5f);
        {
            s32 mode = func_003D00C0();
            if (mode > 0 && mode != 10 && mode != 7 && gravity_cylinder_mode == 0) {
                qwack_duck_end_us(obj);
                return;
            }
        }
        moby_set_state((u8 *)obj, 8, -1);
        break;
    case 4:
        {
            vu0_v4 d, e, f;
            moby_gravity_up(obj, &d, 0);
            func_00388830(&d, &d, 4.0f);
            vec_add_ba(&e, &obj->pos, &d);
            func_00388830(&d, &d, -1.0f);
            vec_add_ba(&f, &obj->pos, &d);
            if (func_003CE740(&f, &e, 0, obj, 0) && coll_result_us.w18 != hero_us.body_moby) {
                obj->pos = coll_result_us.v20;
            }
        }
        {
            s32 mode = func_003D00C0();
            if (mode > 0 && mode != 10 && mode != 7 && gravity_cylinder_mode == 0) {
                qwack_duck_end_us(obj);
                return;
            }
        }
        if (level_custom_gravity_us != 0) {
            moby_set_state((u8 *)obj, 8, -1);
        } else {
            moby_set_state((u8 *)obj, 0, -1);
        }
        if (obj->x60 & 2) {
            r = func_0037E250(0.0f, 100.0f);
            if (0.0f <= r && r < 20.0f) func_003BE4F0(obj, 0, 0, 10);
            if (20.0f <= r && r < 40.0f) func_003BE4F0(obj, 1, 0, 10);
            if (40.0f <= r && r < 100.0f) func_003BE4F0(obj, 2, 0, 10);
        }
        if (anim_frame_reached_us(obj, 15.0f) && obj->x42 == 2) {
            u8 n = ((R_003D3100 *)((u8 *)weapon_table_l01_us + item_weapon_rows_us[0x8F] * 0xF0))->b1;
            if (n != 0) {
                if (n < 4) {
                    func_0039FE80(0, 0, obj);
                    qwack_duck_egg_lay_us((u8 *)obj);
                }
            }
        }
        if (func_00388398(&p->x188)) {
            qwack_duck_end_us(obj);
            return;
        }
        break;
    case 7:
    case 8:
        if (obj->x60 & 2) {
            r = func_0037E250(0.0f, 100.0f);
            if (0.0f <= r && r < 20.0f) func_003BE4F0(obj, 0, 0, 10);
            if (20.0f <= r && r < 40.0f) func_003BE4F0(obj, 1, 0, 10);
            if (40.0f <= r && r < 100.0f) func_003BE4F0(obj, 2, 0, 10);
        }
        if (anim_frame_reached_us(obj, 15.0f) && obj->x42 == 2) {
            u8 n = ((R_003D3100 *)((u8 *)weapon_table_l01_us + item_weapon_rows_us[0x8F] * 0xF0))->b1;
            if (n != 0) {
                if (n < 4) {
                    func_0039FE80(0, 0, obj);
                    qwack_duck_egg_lay_us((u8 *)obj);
                }
            }
        }
        if (func_00388398(&p->x188)) {
            qwack_duck_end_us(obj);
            return;
        }
        break;
    }
    if (gravity_cylinder_mode == 0 && level_custom_gravity_us == 0) {
        vu0_v4 t;
        s32 mode;
        t = obj->pos;
        t.z += 0.5f;
        obj->pos.z = func_003BE7F0(&t, 0, 0, 0.5f);
        mode = func_003D00C0();
        if (mode > 0 && mode != 10 && mode != 7 && mode != 2 && gravity_cylinder_mode == 0) {
            qwack_duck_end_us(obj);
        }
    }
}
/* localdecomp:end func_L01_003D1728 */
