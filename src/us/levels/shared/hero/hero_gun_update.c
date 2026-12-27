#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
extern struct Hero hero_us;
extern s32 hero_item_in_slot();
extern f32 fast_atan2_us(f32 a, f32 b);
#include "vu0.h"
#include "vu0.h"
extern f32 approach_float_us(f32 *, f32, f32);
extern void moby_anim_layer_free(struct Moby *, s32 *);
extern void moby_anim_layer_update(u8 *, u8 *);
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern struct HeroFireLayerPoseBuffers hero_fire_layer_pose_buffers_us[];
extern void moby_anim_layer_set(void *, u8 *, s32, s32, s32, s32);
#include "vu0.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_hero.h"
#include "structs/weapon.h"
#include "structs/hero_types.h"


/* localdecomp:start func_L01_004E6D40 */
#include "vu0.h"
extern u8 hero_joint_springs_us[];
extern s32 ammo_get(s32);
extern void hero_fire_stop(void);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void matrix_multiply_us(void *, void *, void *);
extern s32 pad_pressed_within(s32, s32, s32, s32);
/*
 * Runs the two arm layers of the firing animation (fading in at 0.24 a frame, out at 0.084, or 0.3
 * when cut), stops firing when the held gun is done, and sets the fire direction (gun_matrix,
 * gun_rot) from the hero's matrix and angles: toward the target in mode 15, else with the yaw
 * turned by the camera's unless in first person.
 */
void hero_gun_update_us(void) {
    vu0_q matrix[3];
    GatlingVec4 v;
    HeroGunState *hero;
    s32 i;
    f32 angle;

    if (hero_us.firing && hero_us.firing_held && !ammo_get(-1)) {
        hero_fire_stop();
    }
    for (i = 0; i < 2; i++) {
        s32 item;
        if (!((HeroGunState *)(&hero_us))->hands[i]) continue;
        ((struct HeroGunHands *)((HeroGunState *)(&hero_us))->hands[i])->unk_38 = hero_fire_layer_pose_buffers_us[i].first;
        ((struct HeroGunHands *)((HeroGunState *)(&hero_us))->hands[i])->unk_3C = hero_fire_layer_pose_buffers_us[i].second;
        item = hero_item_in_slot(0);
        if (item == hero_us.unk_2834) {
            struct WeaponRow *def = &weapon_table_l01_us[item_weapon_rows_us[item]];
            s32 anim = def->fire_anim_arms;
            if (hero_us.state_type == 12) anim = def->fire_anim_arms_crouch;
            if (anim != -1 && ((HeroGunState *)(&hero_us))->hands[i][0x23] != anim) {
                hero_us.rest_sequence = anim;
                moby_anim_layer_set(hero_us.body_moby, ((HeroGunState *)(&hero_us))->hands[i], anim, 0, 8, 1);
            }
        }
        moby_anim_layer_update(&hero_us.body_moby->bsphere, ((HeroGunState *)(&hero_us))->hands[i]);
        if (hero_us.fire_layers_fade) {
            if (hero_us.fire_layers_fade == 2) {
                approach_float_us((f32 *)(((HeroGunState *)(&hero_us))->hands[i] + 8), 0.0f, 0.25f);
            } else {
                approach_float_us((f32 *)(((HeroGunState *)(&hero_us))->hands[i] + 8), 0.0f, 0.0700000003f);
            }
            if (((struct HeroGunHands *)((HeroGunState *)(&hero_us))->hands[i])->unk_08 == 0.0f) {
                moby_anim_layer_free(&hero_us.body_moby->bsphere, (s32 *)&((HeroGunState *)((u8 *)&hero_us))->hands[i]);
                return;
            }
        } else {
            approach_float_us((f32 *)(((HeroGunState *)((u8 *)&hero_us))->hands[i] + 8), 1.0f, 0.200000003f);
            if ((((HeroGunState *)((u8 *)&hero_us))->hands[i][5] & 2) && !hero_us.firing_held) {
                hero_us.fire_layers_fade = 1;
                ((struct HeroGunHands *)((HeroGunState *)((u8 *)&hero_us))->hands[i])->unk_28 = 0;
                hero_us.firing = 0;
                return;
            }
        }
    }
    hero = (HeroGunState *)((u8 *)&hero_us);
    if (hero->mode == 15) {
        struct Moby *target = hero->target;
        vu0_q *m;
        if (target) {
            f32 x = hero->x;
            f32 y = hero->y;
            hero->gun_rot = hero->rot;
            ((vu0_v4 *) &hero->gun_rot)->z = fast_atan2_us(target->position.x - x, target->position.y - y);
            ((vu0_v4 *) &hero->gun_rot)->y = -hero->pitch;
        } else {
            hero->gun_rot = hero->rot;
            ((vu0_v4 *) &hero->gun_rot)->z = angle_add_us(hero->yaw, hero->target_yaw);
            ((vu0_v4 *) &hero->gun_rot)->y = -hero->pitch;
        }
        m = ((HeroGunState *)((u8 *)&hero_us))->gun_matrix;
        mat3_from_euler_vu0_us(m, m + 4);
        qzero(m + 3);
        *(f32 *)&m[3] = 1.0f;
        vec_rotate_by_matrix_us(m + 3, m + 3, m);
        return;
    }
    angle = 0.0f;
    if (hero->lock == 0 && (hero->camera_mode != 1 || !pad_pressed_within(40, 2, 0, 0))) {
        struct HeroGunCamera *camera = hero_joint_springs_us;
        f32 yaw = camera->yaw;
        angle = angle_add_us(camera->angle, yaw);
    }
    qzero(&v);
    v.f[2] = angle;
    mat3_from_euler_vu0_us(matrix, &v);
    {
        vu0_q *m = ((HeroGunState *)((u8 *)&hero_us))->gun_matrix;
        struct Moby *moby;
        matrix_multiply_us(m, m, matrix);
        moby = hero_us.body_moby;
        m[0] = *(vu0_q *)&moby->matrix[0];
        m[1] = *(vu0_q *)&moby->matrix[1];
        m[2] = *(vu0_q *)&moby->matrix[2];
        qzero(&*(vu0_q *)&hero_us.aim_matrix[3]);
        *(f32 *)&*(vu0_q *)&hero_us.aim_matrix[3] = 1.0f;
        vec_rotate_by_matrix_us(&*(vu0_q *)&hero_us.aim_matrix[3], &*(vu0_q *)&hero_us.aim_matrix[3], ((HeroGunState *)((u8 *)&hero_us))->gun_matrix);
        hero_us.aim_angles = hero_us.rot;
        if (!hero_us.gravity_mode) {
            ((f32 *)&*(vu0_q *)&hero_us.aim_angles)[2] = angle_add_us(((f32 *)&*(vu0_q *)&hero_us.aim_angles)[2], angle);
        }
    }
}
/* localdecomp:end func_L01_004E6D40 */
