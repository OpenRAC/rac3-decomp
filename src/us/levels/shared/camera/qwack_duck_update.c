#include "common.h"
#include "names/us/levels/data_01.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

extern struct Hero hero_us;
extern u8 hero_position_us[];
#include "vu0.h"
#include "structs/hero.h"
#include "structs/globals_gameplay.h"
#include "structs/weapon.h"

/* localdecomp:start func_L01_003D1728 */
typedef struct {
    u8 unk_00[0xB0];
    s32 unk_B0;
    u8 unk_B4[0x168 - 0xB4];
    u8 accel[0x18];
    s32 unk_180;
    u8 unk_184[4];
    s32 unk_188;
} QwackDuckVars;
typedef struct {
    u8 unk_00[0x10];
    vu0_v4 pos;
    u8 state;
    u8 unk_21[0x21];
    u8 unk_42;
    u8 unk_43[5];
    f32 unk_48;
    u8 unk_4C[0x14];
    u8 unk_60;
    u8 unk_61[7];
    QwackDuckVars *unk_68;
    u8 unk_6C[0x10];
    s16 unk_7C;
    u8 unk_7E[0x42];
    vu0_v4 unk_C0;
    u8 unk_D0[0x20];
    vu0_v4 unk_F0;
} QwackDuckMoby;
extern struct CollResult coll_result_us;
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern void *carry_platform_us;
extern s32 gravity_cylinder_mode;
extern s32 level_custom_gravity_us;
extern void mat4_from_mat3_us(void *, void *);
extern void matrix_to_angles_us(void *, void *);
extern void moby_carry_pose(void *, s32, void *, void *, void *, void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 timer_tick_us(s32 *);
extern void qwack_duck_end_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern void blob_shadow_add(void *, f32);
extern void moby_set_state(u8 *, s32, s32);
extern f32 rand_range_us(f32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void qwack_duck_egg_lay_us(u8 *);
extern f32 angle_add_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void moby_yaw_turn_towards(void *, f32, f32, void *, f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern void vec_set_length_us(vu0_v4 *, vu0_v4 *, f32);
extern s32 walker_step(void *, void *, f32);
extern void raycast_to_gravity_center_us(void *, void *, s32, s32, f32);
extern s32 collision_hit_material_us(void);
extern void moby_gravity_up(void *, void *, s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);

/* Updates a duck: rides moving platforms and reacts to hits, then by state waddles, idles, turns
   away from the hero, lays eggs (gun level 1 to 3) and checks the ground, ending in a puff of
   feathers when its timer runs out, the hero hurts it or it touches bad ground. */
void qwack_duck_update_us(QwackDuckMoby *obj)
{
    QwackDuckVars *p = obj->unk_68;
    vu0_v4 a, b;
    f32 angle, r;
    s32 m;

    if (obj->state != 0 && carry_platform_us != 0) {
        f32 mtx[16];
        {
        mat4_from_mat3_us(mtx, &obj->unk_C0);
        matrix_to_angles_us(mtx, &a);
        moby_carry_pose(obj, (s32)carry_platform_us, &obj->pos, &a, &obj->pos, &b);
        mat3_from_euler_vu0_us(&obj->unk_C0, &b);
        obj->unk_F0 = b;
        }
    }
    m = damage_queue_get(obj, 0x8010000, 0);
    if (timer_tick_us(&p->unk_188) || m) {
        qwack_duck_end_us(obj);
    }
    if (((struct WeaponRow *)((u8 *)weapon_table_l01_us + item_weapon_rows_us[0x8F] * 0xF0))->level >= 2) {
        obj->unk_7C = 3;
    }
    angle = fast_atan2_us(obj->pos.x - hero_us.pos.x, obj->pos.y - hero_us.pos.y);
    if (hero_us.gravity_boots_on == 0 && level_custom_gravity_us == 0) {
        blob_shadow_add(obj, 0.4f);
    }
    switch (obj->state) {
    case 0:
        moby_set_state((u8 *)obj, 1, -1);
        break;
    case 1:
        if (obj->unk_60 & 2) {
            r = rand_range_us(0.0f, 100.0f);
            if (0.0f <= r && r < 20.0f) moby_anim_blend_us(obj, 0, 0, 10);
            if (20.0f <= r && r < 40.0f) moby_anim_blend_us(obj, 1, 0, 10);
            if (40.0f <= r && r < 100.0f) moby_anim_blend_us(obj, 2, 0, 10);
        }
        if (anim_frame_reached_us(obj, 15.0f) && obj->unk_42 == 2) {
            u8 n = ((struct WeaponRow *)((u8 *)weapon_table_l01_us + item_weapon_rows_us[0x8F] * 0xF0))->level;
            if (n != 0) {
                if (n < 4) {
                    moby_play_sound_us(0, 0, obj);
                    qwack_duck_egg_lay_us((u8 *)obj);
                }
            }
        }
        if (obj->unk_42 == 2) {
            moby_yaw_turn_towards(obj, angle_add_us(obj->unk_F0.z, 3.1415927f), 0.000339369581f, p->accel, 0.000436332339f, 0.0261799414f);
        }
        if (vec_distance_xy_us(&obj->pos, hero_position_us) < 2.0f && gravity_cylinder_mode == 0 && level_custom_gravity_us == 0) {
            moby_set_state((u8 *)obj, 2, -1);
            moby_anim_blend_us(obj, 3, 0, 10);
            obj->unk_48 = 0.75f;
        }
        if (timer_tick_us(&p->unk_180) && gravity_cylinder_mode == 0 && level_custom_gravity_us == 0) {
            if (rand_below_us(2)) {
                moby_set_state((u8 *)obj, 5, -1);
                p->unk_180 = rand_int_us(400, 600);
                moby_anim_blend_us(obj, 3, 0, 10);
                obj->unk_48 = 0.75f;
            } else {
                moby_set_state((u8 *)obj, 6, -1);
                p->unk_180 = rand_int_us(180, 360);
                moby_anim_blend_us(obj, 4, 0, 10);
            }
        }
        break;
    case 6:
        if (obj->unk_60 & 2) {
            moby_anim_blend_us(obj, 4, 0, 10);
        }
        if (timer_tick_us(&p->unk_180)) {
            moby_set_state((u8 *)obj, 1, -1);
            p->unk_180 = rand_int_us(120, 600);
            moby_anim_blend_us(obj, rand_below_us(2), 0, 10);
        }
        break;
    case 5:
        if (obj->unk_60 & 2) {
            moby_anim_blend_us(obj, 3, 0, 10);
            obj->unk_48 = 0.75f;
        }
        if (vec_distance_xy_us(&obj->pos, hero_position_us) < 2.0f) {
            moby_set_state((u8 *)obj, 2, -1);
            obj->unk_48 = 0.1f;
            moby_anim_blend_us(obj, 3, 0, 10);
        }
        if (timer_tick_us(&p->unk_180)) {
            moby_set_state((u8 *)obj, 1, -1);
            p->unk_180 = rand_int_us(400, 600);
        }
        {
            vu0_v4 c;
            moby_yaw_turn_towards(obj, angle_add_us(obj->unk_F0.z, rand_range_us(-45.0f, 45.0f) * 0.017453292f), 0.000145444108f, p->accel, 0.000436332339f, 0.0130899707f);
            vec_set_length_us(&b, &obj->unk_C0, 10.0f);
            vec_add_ba(&a, &obj->pos, &b);
            c = obj->pos;
            walker_step(obj, &a, obj->unk_F0.z);
            if (p->unk_B0 >= 10) {
                moby_yaw_turn_towards(obj, angle_add_us(obj->unk_F0.z, 3.1415927f), 0.000387850945f, p->accel, 0.000436332339f, 0.0130899707f);
            }
        }
        break;
    case 2:
        if (vec_distance_xy_us(&obj->pos, hero_position_us) < 2.0f) {
            vu0_v4 c;
            moby_yaw_turn_towards(obj, angle_add_us(obj->unk_F0.z, rand_range_us(-30.0f, 30.0f) * 0.017453292f), 0.000145444108f, p->accel, 0.000436332339f, 0.0130899707f);
            vec_set_length_us(&b, &obj->unk_C0, 10.0f);
            vec_add_ba(&a, &obj->pos, &b);
            c = obj->pos;
            walker_step(obj, &a, obj->unk_F0.z);
            if (p->unk_B0 >= 10) {
                moby_yaw_turn_towards(obj, angle_add_us(obj->unk_F0.z, 3.1415927f), 5.8177644e-05f, p->accel, 0.000436332339f, 0.0130899707f);
            } else if (angle_between_us(angle, obj->unk_F0.z) > 0.5235988f) {
                moby_yaw_turn_towards(obj, angle, 0.000387850945f, p->accel, 0.000436332339f, 0.0130899707f);
            }
        } else {
            obj->unk_48 = 1.0f;
            moby_set_state((u8 *)obj, 1, -1);
        }
        break;
    case 9:
        raycast_to_gravity_center_us(&obj->pos, &obj->pos, 0, 0, 0.5f);
        {
            s32 mode = collision_hit_material_us();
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
            vec_set_length_us(&d, &d, 4.0f);
            vec_add_ba(&e, &obj->pos, &d);
            vec_set_length_us(&d, &d, -1.0f);
            vec_add_ba(&f, &obj->pos, &d);
            if (coll_line_us(&f, &e, 0, obj, 0) && (void *)coll_result_us.moby != hero_us.body_moby) {
                obj->pos = coll_result_us.pos;
            }
        }
        {
            s32 mode = collision_hit_material_us();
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
        if (obj->unk_60 & 2) {
            r = rand_range_us(0.0f, 100.0f);
            if (0.0f <= r && r < 20.0f) moby_anim_blend_us(obj, 0, 0, 10);
            if (20.0f <= r && r < 40.0f) moby_anim_blend_us(obj, 1, 0, 10);
            if (40.0f <= r && r < 100.0f) moby_anim_blend_us(obj, 2, 0, 10);
        }
        if (anim_frame_reached_us(obj, 15.0f) && obj->unk_42 == 2) {
            u8 n = ((struct WeaponRow *)((u8 *)weapon_table_l01_us + item_weapon_rows_us[0x8F] * 0xF0))->level;
            if (n != 0) {
                if (n < 4) {
                    moby_play_sound_us(0, 0, obj);
                    qwack_duck_egg_lay_us((u8 *)obj);
                }
            }
        }
        if (timer_tick_us(&p->unk_188)) {
            qwack_duck_end_us(obj);
            return;
        }
        break;
    case 7:
    case 8:
        if (obj->unk_60 & 2) {
            r = rand_range_us(0.0f, 100.0f);
            if (0.0f <= r && r < 20.0f) moby_anim_blend_us(obj, 0, 0, 10);
            if (20.0f <= r && r < 40.0f) moby_anim_blend_us(obj, 1, 0, 10);
            if (40.0f <= r && r < 100.0f) moby_anim_blend_us(obj, 2, 0, 10);
        }
        if (anim_frame_reached_us(obj, 15.0f) && obj->unk_42 == 2) {
            u8 n = ((struct WeaponRow *)((u8 *)weapon_table_l01_us + item_weapon_rows_us[0x8F] * 0xF0))->level;
            if (n != 0) {
                if (n < 4) {
                    moby_play_sound_us(0, 0, obj);
                    qwack_duck_egg_lay_us((u8 *)obj);
                }
            }
        }
        if (timer_tick_us(&p->unk_188)) {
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
        obj->pos.z = raycast_down_height_us(&t, 0, 0, 0.5f);
        mode = collision_hit_material_us();
        if (mode > 0 && mode != 10 && mode != 7 && mode != 2 && gravity_cylinder_mode == 0) {
            qwack_duck_end_us(obj);
        }
    }
}
/* localdecomp:end func_L01_003D1728 */
