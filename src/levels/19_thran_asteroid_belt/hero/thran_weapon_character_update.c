#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l19_001df800.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/globals_movie.h"
#include "structs/hero_types.h"
#include "structs/cuboid.h"
#include "structs/cutscene.h"


/* localdecomp:start func_L19_003A96A8 */
extern s32 game_mode_thran;
extern u8 cutscene_joint_scale_enabled;
extern CutscenePlayback cutscene_scene;
extern u8 big_head_joint_layer;
extern u8 D_L19_001E0BA1;
extern f32 big_head_joint_scale_x_thran;
extern f32 big_head_joint_scale_y_thran;
extern f32 big_head_joint_scale_z_thran;
extern void joint_layer_hook(struct Moby *m, s32 arg, u8 *e);

/* In phase 2 with the cheat byte `cutscene_joint_scale_enabled` set (probably big heads), attaches a joint layer
   scaled 2.75 on joint 1 to a listed moby of the same class as this one, using one static layer
   record. */
void thran_weapon_character_big_head(struct Moby *moby) {
    struct Moby *other;
    s32 i;

    if (game_mode_thran == 2) {
        if (cutscene_joint_scale_enabled != 0) {
            for (i = 0; i < cutscene_scene.actor_count; i++) {
                other = ((u8 **)&cutscene_scene.actors[0])[i];
                if (other->oclass == moby->oclass) {
                    if (D_L19_001E0BA1 == 0) {
                        joint_layer_hook(other, 1, &big_head_joint_layer);
                        big_head_joint_scale_x_thran = 2.75f;
                        big_head_joint_scale_y_thran = 2.75f;
                        big_head_joint_scale_z_thran = 2.75f;
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L19_003A96A8 */

/* localdecomp:start func_L19_003A9788 */
#include "vu0.h"
extern struct Hero hero;
extern u8 cheat_big_clank;
extern u32 D_00142C54[];
__asm__(".extern D_L19_001DF434, 16");
extern ThranWeaponCharacterUpdateView D_L19_001DF434;
extern u8 *cuboids;
extern u8 popup_queue[];
extern void thran_weapon_character_big_head(struct Moby *);
extern void moby_remove(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern s32 moby_hero_interact_ready(struct Moby *, s32, f32);
extern void pause_menu_open_weapons(void *);
extern s32 popup_queue_push(void *, s32);
extern s32 popup_queue_show_next(void *);
extern s32 game_mode_in_cutscene(void);
extern void hero_teleport(void *, void *, s32, s32);
extern void checkpoint_save(void *, void *);
extern s32 timer_tick(void *);
extern f32 rand_range(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec_length(void *);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 vec_length_xy(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* hb is the hero base, passed in so that it stays one short-lived temp (retail rebuilds it as the position pointer
   minus 0x80) instead of folding into the position pointer's offsets. */
static __inline__ f32 aim_3A9788(struct Moby *obj, struct Aim3A9788Record *hb) {
    return angle_between(obj->rotation.z, fast_atan2(hb->unk_E0 - obj->position.x,
                                                              hb->unk_E4 - obj->position.y));
}

/* Update for a character the hero can talk to: interacting opens the weapon screen, a cutscene
   wait ends with the hero and the character moved to set points, and while idle it turns its
   head to the hero or to random points. */
void thran_weapon_character_update(struct Moby *obj) {
    struct ThranWeaponCharacterVars *pvars = obj->pvar;
    s32 one = 1;
    s32 tracking;
    f32 spring_gain, spring_damping, spring_scale;
    f32 head_yaw, head_pitch;
    f32 random_yaw;
    f32 random_pitch;
    vu0_v4 look_target;
    vu0_v4 eye;
    vu0_v4 to_target;

    thran_weapon_character_big_head(obj);
    switch (obj->state) {
    case 0:
        if (D_00142C54[0] & 0x400000) {
            moby_remove(obj);
            return;
        }
        if (D_00142C54[0] & 0x200000) {
            moby_set_state(obj, 3, -1);
            if (obj->cur_seq != 0)
                moby_anim_blend(obj, 0, 0, 0);
            *(vu0_q *)&obj->position = *(vu0_q *)&((Cuboid *)cuboids)[pvars->cuboid_index].position;
            *(vu0_q *)&obj->rotation = *(vu0_q *)&((Cuboid *)cuboids)[pvars->cuboid_index].angles;
        } else {
            moby_set_state(obj, 1, -1);
            if (obj->cur_seq != 2)
                moby_anim_blend(obj, 2, 0, 0);
        }
        break;
    case 1:
        if (moby_hero_interact_ready(obj, 0xA, 2.5f) != 0) {
            pause_menu_open_weapons(obj);
            if (!(D_00142C54[0] & 0x200000) && popup_queue_push(popup_queue, 0xB5) != 0) {
                popup_queue_show_next(popup_queue);
                moby_set_state(obj, 2, -1);
            }
        }
        break;
    case 2:
        if (game_mode_thran == 2) {
            obj->in_view = 0;
            obj->mode_flags |= 1;
        }
        D_L19_001DF434.unk_04 = one;
        if (game_mode_in_cutscene() == 0) {
            if (pvars->cuboid_index2 >= 0)
                hero_teleport(cuboids + pvars->cuboid_index2 * 0x80 + 0x30,
                                  cuboids + pvars->cuboid_index2 * 0x80 + 0x70, 0, 1);
            checkpoint_save(&hero.pos, &hero.rot);
            if (obj->cur_seq != 0)
                moby_anim_blend(obj, 0, 0, 0);
            *(vu0_q *)&obj->position = *(vu0_q *)&((Cuboid *)cuboids)[pvars->cuboid_index].position;
            *(vu0_q *)&obj->rotation = *(vu0_q *)&((Cuboid *)cuboids)[pvars->cuboid_index].angles;
            D_L19_001DF434.unk_04 = 0;
            obj->in_view = one;
            obj->mode_flags &= 0xFFFE;
            moby_set_state(obj, 3, -1);
        }
        break;
    }
    if (obj->state == 3) {
        if (obj->cur_seq == 0 && timer_tick(&pvars->timer_11C) != 0) {
            pvars->timer_11C = (s32)((rand_range(1200.0f, 2400.0f) * 5.0f + 2.0f) / 6.0f);
            if (obj->cur_seq != 1)
                moby_anim_blend(obj, 1, 0, 8);
        } else if ((obj->anim_flags & 2) && obj->cur_seq != 0) {
            moby_anim_blend(obj, 0, 0, 8);
        }
    }
    spring_gain = 0.02f;
    spring_damping = 0.3f;
    tracking = 0;
    if (obj->cur_seq == 0) {
        u8 *hero_pos = &hero.pos;
        tracking = 1;
        if (vec_distance_xy(&obj->position, hero_pos) < 8.0f &&
            aim_3A9788(obj, hero_pos - 0x80) < 1.5707964f &&
            (D_00142C54[0] & 0x200000)) {
            if (0.01f < vec_length(&hero.vel))
                pvars->timer_114 = 0x64;
            else
                timer_tick(&pvars->timer_114);
        } else if (pvars->timer_114 != 0) {
            pvars->timer_114 = 0;
            *(vu0_q *)&pvars->look_target = *(vu0_q *)&hero.pickup_point;
        }
        if (timer_tick(&pvars->timer_118) != 0) {
            pvars->timer_118 = (s32)((rand_range(180.0f, 300.0f) * 5.0f + 2.0f) / 6.0f);
            random_yaw = angle_add(obj->rotation.z, rand_range(-90.0f, 90.0f) * 0.017453292f);
            random_pitch = rand_range(0.0f, 30.0f) * 0.017453292f;
            dir_from_angles(&pvars->look_target, 6.0f, random_yaw, random_pitch);
            {
                vu0_q qa, qb, qr;
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pvars->look_target));
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(obj->position));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
                __asm__("sqc2 %1, %0" : "=m"(pvars->look_target) : "j"(qr));
            }
        }
        if (pvars->timer_114 != 0) {
            spring_gain = 0.04f;
            spring_damping = 0.3f;
            look_target = *(vu0_v4 *)&hero.pickup_point;
        } else {
            look_target = *(vu0_v4 *)&pvars->look_target;
        }
    }
    if (tracking) {
        eye = *(vu0_v4 *)&obj->position;
        eye.z = eye.z + 2.0f;
        vec_sub_ab(&to_target, &look_target, &eye);
        head_yaw = angle_sub(fast_atan2(to_target.x, to_target.y), obj->rotation.z);
        head_pitch = -fast_atan2(vec_length_xy(&to_target), to_target.z);
        if (1.5707964f < head_yaw)
            head_yaw = 1.5707964f;
        else if (head_yaw < -1.5707964f)
            head_yaw = -1.5707964f;
        if (0.5235988f < head_pitch)
            head_pitch = 0.5235988f;
        else if (head_pitch < -0.5235988f)
            head_pitch = -0.5235988f;
        pvars->layer_80.target.y = head_pitch;
        pvars->layer_80.target.z = head_yaw * 0.6f;
        pvars->layer_0.target.z = head_yaw * 0.4f;
    }
    if ((&cheat_big_clank)[1] != 0)
        pvars->layer_0.factor = 2.75f;
    if (obj->state != 3)
        pvars->layer_80.target.y = 0.2f;
    spring_scale = 1.44f;
    joint_layer_drive(obj, pvars, 1, spring_gain * spring_scale, spring_damping * spring_scale);
    joint_layer_drive(obj, &pvars->layer_80, 0, spring_gain * spring_scale, spring_damping * spring_scale);
}
/* localdecomp:end func_L19_003A9788 */
