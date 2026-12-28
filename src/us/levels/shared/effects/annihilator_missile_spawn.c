#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/weapon.h"
#include "structs/effects_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_003965B0 */


extern s32 annihilator_missile_next_trail_us;
__asm__(".extern D_L01_001DE110, 4");
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern struct Hero hero_us;
extern u8 hero_aim_dir_us[];
extern s32 level_custom_gravity_us;
extern vu0_q coll_hit_point_us_l01;
extern u8 annihilator_missile_trails_us[];
extern u8 D_L01_001E01C0_003965B0[8];
extern void vec_set_length_us(void *, void *, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0xFC0];
    /* 0xFC0 */ s32 unk_FC0;
} AnnihilatorMissileSpawnCamera;


/* Spawns an Annihilator missile (class 0x1894) at position and returns it, or 0. Depending on the
   hero's state it is oriented by the owner's matrix, toward end when there is a target, or along
   the camera; takes its speed from the weapon row, marks the target's damage record, and starts
   its sound. If the way from the owner to the start point is blocked it is placed at the hit and
   marked to explode. */
struct Moby *annihilator_missile_spawn_us(struct Moby *owner, vu0_v4 *position, struct Moby *target, s32 unused, vu0_v4 *end) {
    extern struct Moby *moby_spawn_us(s32, s32);
    extern void vec_scale_us(f32 *, f32 *, f32);
    extern void vec3_cross_us(void *, void *, void *);
    extern void aim_bend_to_point(void *, void *, f32, f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern void gravity_direction_us(void *, void *, s32);
    extern f32 vec3_dot_us(void *, void *);
    extern struct DamageRecord *moby_damage_record_us(void *);
    extern s32 coll_line_us(Vec4 *, s32 *, s32, s32, s32);
    extern void annihilator_missile_tail_point(u8 *, u8 *);
    extern void moby_update_bounds_us(void *);
    extern void append_unique_moby_index(void *, void *, s32);
    extern s32 projectile_curve_acquire(void *, s32, f32, f32, f32);
    vu0_v4 destination;
    vu0_v4 normal;
    vu0_v4 projection;
    struct Moby *obj = moby_spawn_us(0x1894, 0x80);
    MissileSpawnVars *s;
    vu0_v4 *right;
    vu0_v4 *forward;
    vu0_v4 *velocity;
    f32 speed;

    if (obj != 0) {
        obj->update_dist = 0xFF;
        obj->in_view = 1;
        obj->state = 0;
        obj->draw_dist = 0xFF;
        obj->mode_flags |= 0x100;
        s = obj->pvar;
        if ((u32)annihilator_missile_next_trail_us >= 9) {
            annihilator_missile_next_trail_us = 0;
        }
        s->trail = annihilator_missile_next_trail_us;
        annihilator_missile_next_trail_us = (annihilator_missile_next_trail_us + 1) % 8;
        speed = (weapon_table_l01_us + item_weapon_rows_us[0x3F])->shot_speed * NTSC_FRAME_TIME;
        *(vu0_q *)&obj->position = *(vu0_q *)position;
        destination = *end;
        if (hero_us.gun_points_up != 0 && hero_us.look_cam_mode != 2) {
            vec_set_length_us(&obj->matrix[0], &owner->matrix[1], -1.0f);
            vec_scale_us((f32 *)&obj->matrix[1], (f32 *)&owner->matrix[0], -1.0f);
            obj->matrix[2] = owner->matrix[2];
        } else if (target != 0) {
            vec_sub_ab(&obj->matrix[0], &destination, &obj->position);
            vec_set_length_us(&obj->matrix[0], &obj->matrix[0], 1.0f);
            vec3_cross_us(&obj->matrix[1], &obj->matrix[0], &hero_us.body_moby->matrix[2]);
            vec_set_length_us(&obj->matrix[1], &obj->matrix[1], 1.0f);
            vec3_cross_us(&obj->matrix[2], &obj->matrix[1], &obj->matrix[0]);
        } else {
            u8 *camera = hero_aim_dir_us;
            *(vu0_q *)&obj->matrix[0] = *(vu0_q *)camera;
            if (((AnnihilatorMissileSpawnCamera *)camera)->unk_FC0 != 0) {
                aim_bend_to_point(&obj->matrix[0], position, 1.0f, 75.0f, DEG_TO_RAD(80.0f));
            }
            vec3_cross_us(&obj->matrix[1], &obj->matrix[0], camera - 0x10);
            vec_set_length_us(&obj->matrix[1], &obj->matrix[1], 1.0f);
            vec3_cross_us(&obj->matrix[2], &obj->matrix[1], &obj->matrix[0]);
        }
        obj->matrix[0].w = obj->matrix[1].w = obj->matrix[2].w = 0.0f;
        velocity = &s->dir;
        s->owner = owner;
        s->unk_20 = rand_range_signed_us(6.0f, 10.0f);
        s->speed = speed;
        s->angle = rand_angle_us();
        s->armed = 0;
        s->frames = 1;
        s->target = target;
        *(vu0_q *)velocity = *(vu0_q *)&obj->matrix[0];
        if (level_custom_gravity_us != 0) {
            f32 d;
            gravity_direction_us(&obj->position, &normal, 1);
            d = vec3_dot_us(&normal, velocity);
            vec_scale_us((f32 *)&projection, (f32 *)&normal, d);
            vec_sub_ab(velocity, velocity, &projection);
        }
        if (target != 0) {
            struct DamageRecord *damage = moby_damage_record_us(target);
            if (damage != 0) {
                damage->target_flags |= 0x80;
                if (damage->no_homing != 0) {
                    s->armed = 0;
                }
            }
        }
        s->timer = (s32)(75.0f / speed);
        normal = owner->position;
        normal.z = position->z;
        if (coll_line_us((Vec4 *)&normal, (s32 *)position, 0, (s32)(struct Moby *)hero_us.body_moby, 0)) {
            obj->class_byte = 1;
            *(vu0_q *)&obj->position = coll_hit_point_us_l01;
        }
        annihilator_missile_tail_point((u8 *)obj, annihilator_missile_trails_us + (s->trail << 6));
        moby_update_bounds_us(obj);
        append_unique_moby_index(obj, D_L01_001E01C0_003965B0, 31);
        if ((weapon_table_l01_us + item_weapon_rows_us[0x3F])->level >= 4) {
            obj->scale *= 4.0f;
        } else {
            obj->scale *= 2.5f;
        }
        s->sound = projectile_curve_acquire(obj, 0, 1.0f, 1.0f, 1.0f);
    }
    return obj;
}
/* localdecomp:end func_L01_003965B0 */
