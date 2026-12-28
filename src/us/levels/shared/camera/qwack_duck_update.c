#include "common.h"
#include "names/us/levels/data_01.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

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
    s32 idle_timer;
    u8 unk_184[4];
    s32 life_timer;
} QwackDuckVars;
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
void qwack_duck_update_us(struct Moby *obj)
{
    QwackDuckVars *p = obj->pvar;
    vu0_v4 a, b;
    f32 angle, r;
    s32 m;

    if (obj->state != 0 && carry_platform_us != 0) {
        f32 mtx[16];
        {
        mat4_from_mat3_us(mtx, &obj->matrix[0]);
        matrix_to_angles_us(mtx, &a);
        moby_carry_pose(obj, (s32)carry_platform_us, &obj->position, &a, &obj->position, &b);
        mat3_from_euler_vu0_us(&obj->matrix[0], &b);
        obj->rotation = b;
        }
    }
    m = damage_queue_get(obj, 0x8010000, 0);
    if (timer_tick_us(&p->life_timer) || m) {
        qwack_duck_end_us(obj);
    }
    if (((struct WeaponRow *)((u8 *)weapon_table_l01_us + item_weapon_rows_us[0x8F] * 0xF0))->level >= 2) {
        obj->bangles = 3;
    }
    angle = fast_atan2_us(obj->position.x - hero_us.pos.x, obj->position.y - hero_us.pos.y);
    if (hero_us.gravity_boots_on == 0 && level_custom_gravity_us == 0) {
        blob_shadow_add(obj, 0.4f);
    }
    switch (obj->state) {
    case 0:
        moby_set_state((u8 *)obj, 1, -1);
        break;
    case 1:
        if (obj->anim_flags & 2) {
            r = rand_range_us(0.0f, 100.0f);
            if (0.0f <= r && r < 20.0f) moby_anim_blend_us(obj, 0, 0, 10);
            if (20.0f <= r && r < 40.0f) moby_anim_blend_us(obj, 1, 0, 10);
            if (40.0f <= r && r < 100.0f) moby_anim_blend_us(obj, 2, 0, 10);
        }
        if (anim_frame_reached_us(obj, 15.0f) && obj->prev_seq == 2) {
            u8 n = ((struct WeaponRow *)((u8 *)weapon_table_l01_us + item_weapon_rows_us[0x8F] * 0xF0))->level;
            if (n != 0) {
                if (n < 4) {
                    moby_play_sound_us(0, 0, obj);
                    qwack_duck_egg_lay_us((u8 *)obj);
                }
            }
        }
        if (obj->prev_seq == 2) {
            moby_yaw_turn_towards(obj, angle_add_us(obj->rotation.z, DEG_TO_RAD(180.0f)), (DEG_TO_RAD(70.0f) * NTSC_FRAME_TIME_SQUARED), p->accel, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME);
        }
        if (vec_distance_xy_us(&obj->position, hero_position_us) < 2.0f && gravity_cylinder_mode == 0 && level_custom_gravity_us == 0) {
            moby_set_state((u8 *)obj, 2, -1);
            moby_anim_blend_us(obj, 3, 0, 10);
            obj->anim_speed = 0.75f;
        }
        if (timer_tick_us(&p->idle_timer) && gravity_cylinder_mode == 0 && level_custom_gravity_us == 0) {
            if (rand_below_us(2)) {
                moby_set_state((u8 *)obj, 5, -1);
                p->idle_timer = rand_int_us(400, 600);
                moby_anim_blend_us(obj, 3, 0, 10);
                obj->anim_speed = 0.75f;
            } else {
                moby_set_state((u8 *)obj, 6, -1);
                p->idle_timer = rand_int_us(180, 360);
                moby_anim_blend_us(obj, 4, 0, 10);
            }
        }
        break;
    case 6:
        if (obj->anim_flags & 2) {
            moby_anim_blend_us(obj, 4, 0, 10);
        }
        if (timer_tick_us(&p->idle_timer)) {
            moby_set_state((u8 *)obj, 1, -1);
            p->idle_timer = rand_int_us(120, 600);
            moby_anim_blend_us(obj, rand_below_us(2), 0, 10);
        }
        break;
    case 5:
        if (obj->anim_flags & 2) {
            moby_anim_blend_us(obj, 3, 0, 10);
            obj->anim_speed = 0.75f;
        }
        if (vec_distance_xy_us(&obj->position, hero_position_us) < 2.0f) {
            moby_set_state((u8 *)obj, 2, -1);
            obj->anim_speed = 0.1f;
            moby_anim_blend_us(obj, 3, 0, 10);
        }
        if (timer_tick_us(&p->idle_timer)) {
            moby_set_state((u8 *)obj, 1, -1);
            p->idle_timer = rand_int_us(400, 600);
        }
        {
            vu0_v4 c;
            moby_yaw_turn_towards(obj, angle_add_us(obj->rotation.z, rand_range_us(-45.0f, 45.0f) * DEG_TO_RAD(1.0f)), DEG_TO_RAD(0.5f) * NTSC_FRAME_TIME, p->accel, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(45.0f) * NTSC_FRAME_TIME);
            vec_set_length_us(&b, &obj->matrix[0], 10.0f);
            vec_add_ba(&a, &obj->position, &b);
            c = obj->position;
            walker_step(obj, &a, obj->rotation.z);
            if (p->unk_B0 >= 10) {
                moby_yaw_turn_towards(obj, angle_add_us(obj->rotation.z, DEG_TO_RAD(180.0f)), (DEG_TO_RAD(80.0f) * NTSC_FRAME_TIME_SQUARED), p->accel, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(45.0f) * NTSC_FRAME_TIME);
            }
        }
        break;
    case 2:
        if (vec_distance_xy_us(&obj->position, hero_position_us) < 2.0f) {
            vu0_v4 c;
            moby_yaw_turn_towards(obj, angle_add_us(obj->rotation.z, rand_range_us(-30.0f, 30.0f) * DEG_TO_RAD(1.0f)), DEG_TO_RAD(0.5f) * NTSC_FRAME_TIME, p->accel, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(45.0f) * NTSC_FRAME_TIME);
            vec_set_length_us(&b, &obj->matrix[0], 10.0f);
            vec_add_ba(&a, &obj->position, &b);
            c = obj->position;
            walker_step(obj, &a, obj->rotation.z);
            if (p->unk_B0 >= 10) {
                moby_yaw_turn_towards(obj, angle_add_us(obj->rotation.z, DEG_TO_RAD(180.0f)), (DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME_SQUARED), p->accel, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(45.0f) * NTSC_FRAME_TIME);
            } else if (angle_between_us(angle, obj->rotation.z) > DEG_TO_RAD(30.0f)) {
                moby_yaw_turn_towards(obj, angle, (DEG_TO_RAD(80.0f) * NTSC_FRAME_TIME_SQUARED), p->accel, DEG_TO_RAD(1.5f) * NTSC_FRAME_TIME, DEG_TO_RAD(45.0f) * NTSC_FRAME_TIME);
            }
        } else {
            obj->anim_speed = 1.0f;
            moby_set_state((u8 *)obj, 1, -1);
        }
        break;
    case 9:
        raycast_to_gravity_center_us(&obj->position, &obj->position, 0, 0, 0.5f);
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
            vec_add_ba(&e, &obj->position, &d);
            vec_set_length_us(&d, &d, -1.0f);
            vec_add_ba(&f, &obj->position, &d);
            if (coll_line_us(&f, &e, 0, obj, 0) && (void *)coll_result_us.moby != hero_us.body_moby) {
                obj->position = coll_result_us.pos;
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
        if (obj->anim_flags & 2) {
            r = rand_range_us(0.0f, 100.0f);
            if (0.0f <= r && r < 20.0f) moby_anim_blend_us(obj, 0, 0, 10);
            if (20.0f <= r && r < 40.0f) moby_anim_blend_us(obj, 1, 0, 10);
            if (40.0f <= r && r < 100.0f) moby_anim_blend_us(obj, 2, 0, 10);
        }
        if (anim_frame_reached_us(obj, 15.0f) && obj->prev_seq == 2) {
            u8 n = ((struct WeaponRow *)((u8 *)weapon_table_l01_us + item_weapon_rows_us[0x8F] * 0xF0))->level;
            if (n != 0) {
                if (n < 4) {
                    moby_play_sound_us(0, 0, obj);
                    qwack_duck_egg_lay_us((u8 *)obj);
                }
            }
        }
        if (timer_tick_us(&p->life_timer)) {
            qwack_duck_end_us(obj);
            return;
        }
        break;
    case 7:
    case 8:
        if (obj->anim_flags & 2) {
            r = rand_range_us(0.0f, 100.0f);
            if (0.0f <= r && r < 20.0f) moby_anim_blend_us(obj, 0, 0, 10);
            if (20.0f <= r && r < 40.0f) moby_anim_blend_us(obj, 1, 0, 10);
            if (40.0f <= r && r < 100.0f) moby_anim_blend_us(obj, 2, 0, 10);
        }
        if (anim_frame_reached_us(obj, 15.0f) && obj->prev_seq == 2) {
            u8 n = ((struct WeaponRow *)((u8 *)weapon_table_l01_us + item_weapon_rows_us[0x8F] * 0xF0))->level;
            if (n != 0) {
                if (n < 4) {
                    moby_play_sound_us(0, 0, obj);
                    qwack_duck_egg_lay_us((u8 *)obj);
                }
            }
        }
        if (timer_tick_us(&p->life_timer)) {
            qwack_duck_end_us(obj);
            return;
        }
        break;
    }
    if (gravity_cylinder_mode == 0 && level_custom_gravity_us == 0) {
        vu0_v4 t;
        s32 mode;
        t = obj->position;
        t.z += 0.5f;
        obj->position.z = raycast_down_height_us(&t, 0, 0, 0.5f);
        mode = collision_hit_material_us();
        if (mode > 0 && mode != 10 && mode != 7 && mode != 2 && gravity_cylinder_mode == 0) {
            qwack_duck_end_us(obj);
        }
    }
}
/* localdecomp:end func_L01_003D1728 */
