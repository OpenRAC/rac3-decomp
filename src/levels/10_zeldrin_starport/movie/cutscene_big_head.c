#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_10.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "names/variants/levels/10_zeldrin_starport/movie/cutscene_big_head.h"
#include "pvars/zeldrin_starport.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_movie.h"
#include "structs/movie_types.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L10_0035AEA8 */
typedef struct L19Thing {
    u8 pad[0xAA];
    s16 moby_class;
} L19Thing;
extern CutscenePlayback cutscene_scene;
extern s32 game_mode_starport[] __attribute__((section(".sdata")));
extern u8 cutscene_joint_scale_enabled[] __attribute__((section(".sdata")));
extern u8 big_head_joint_layer[] __attribute__((section(".sdata")));
extern f32 big_head_joint_scale_starport[] __attribute__((section(".sdata")));
extern void joint_layer_hook(u8 *, u32, u8 *);

/* from rac2-decomp's func_L19_0042AF70 */
void cutscene_big_head(struct Moby *moby)
{
    L19Thing *actor;
    s32 i;
    /* Cutscenes only: with the flag at `cutscene_joint_scale_enabled` set, hooks a joint layer scaled by 2.3 onto
       joint point 1 of each listed actor of this moby's class (probably the big head cheat). */
    if (game_mode_starport[0] != 2)
        return;
    if (cutscene_joint_scale_enabled[0] == 0)
        return;
    for (i = 0; i < cutscene_scene.actor_count; i++) {
        actor = ((struct L19Thing **)&cutscene_scene.actors[0])[i];
        if (actor->moby_class != moby->oclass)
            continue;
        if (big_head_joint_layer[1] != 0)
            continue;
        joint_layer_hook((u8 *)actor, 1, big_head_joint_layer);
        big_head_joint_scale_starport[0] = 2.3f;
        big_head_joint_scale_starport[1] = 2.3f;
        big_head_joint_scale_starport[2] = 2.3f;
    }
}
/* localdecomp:end func_L10_0035AEA8 */

/* localdecomp:start func_L10_0035AF90 */
extern s32 game_mode_starport_0035AF90;
__asm__(".extern D_L10_001D6694_0035AF90, 16");
extern u8 cheat_big_clank;
__asm__(".extern D_001D5470, 16");
extern CutsceneBigHeadView D_L10_001DF034;
__asm__(".extern D_L10_001DF034, 16");
extern u8 D_00142C38[];
extern u8 hero_pickup_point[];
extern u8 popup_queue[];
extern u8 *moby_table_info_starport[2];
__asm__(".extern D_L10_001DF298, 16");
extern u8 *cuboids[] __attribute__((section(".sdata")));
extern void moby_point_position(void *, s32, void *);
extern void func_L10_0042A4D0(struct Moby *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_hero_interact_ready(void *, s32, f32);
extern void pause_menu_open_weapons(void *);
extern s32 popup_queue_push(void *, s32);
extern s32 popup_queue_show_next(void *);
extern s32 game_mode_in_cutscene(void);
extern void hero_teleport(void *, void *, s32, s32);
extern void moby_remove(void *);
extern s32 timer_tick(void *);
extern f32 rand_range(f32, f32);
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 vec_length_xy(f32 *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Update for a character who, when the hero comes within 2.5 units, queues the weapon menu
   screen and popup 0x9A, hides during the cutscene that follows, then teleports the hero to a
   cuboid and is removed. It is removed at once if bit 26 of the word at D_00142C38 is set. While
   present it sometimes plays a second animation and turns two of its joints towards random
   points. */
void starport_weapon_character_update(struct Moby *moby) {
    struct StarportWeaponCharacterVars *pvars = moby->pvar;
    vu0_v4 joint_position;
    vu0_v4 look_target;
    vu0_v4 eye_position;
    vu0_v4 to_target;
    s32 one;
    s32 looking;
    u8 *cuboid;
    u8 *moby_table;
    f32 response_scale, damping;
    f32 look_yaw;
    f32 gain;
    f32 look_pitch;

    /* States: 0 set up, 1 waiting for the hero, 2 waiting for the cutscene to end, 7 remove this
       moby and its partner (index at pvars+0x24C). */
    cutscene_big_head((void *)moby);
    moby_point_position(moby, 2, &joint_position);
    switch (moby->state) {
    case 0:
        func_L10_0042A4D0(moby);
        if (*(u32 *)D_00142C38 & 0x4000000) {
            moby_set_state(moby, 7, -1);
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (moby_hero_interact_ready(moby, 0xA, 2.5f) != 0) {
            pause_menu_open_weapons(moby);
            if (popup_queue_push(popup_queue, 0x9A) != 0) {
                popup_queue_show_next(popup_queue);
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        if (game_mode_starport_0035AF90 == 2) {
            moby->in_view = 0;
            moby->mode_flags |= 1;
            if (game_mode_starport_0035AF90 == 2) {
                moby_table = moby_table_info_starport[1];
                ((struct Moby *)(moby_table + pvars->moby_index * 256))->mode_flags |= 1;
                (moby_table + pvars->moby_index * 256)[0x31] = 0;
            }
        }
        one = 1;
        D_L10_001DF034.unk_04 = one;
        if (game_mode_in_cutscene() == 0) {
            cuboid = cuboids[0] + (pvars->unk_248 << 7);
            hero_teleport(cuboid + 0x30, cuboid + 0x70, 0, 1);
            D_L10_001DF034.unk_04 = 0;
            moby->in_view = one;
            moby->mode_flags &= 0xFFFE;
            moby_set_state(moby, 7, -1);
        }
        break;
    case 7:
        moby_remove(moby_table_info_starport[1] + (pvars->moby_index << 8));
        moby_remove(moby);
        return;
    }
    if (moby->state != 0 && moby->state != 6) {
        if (moby->cur_seq == 0 && timer_tick(&pvars->timer_23C) != 0) {
            pvars->timer_23C = (rand_range(1200.0f, 2400.0f) * 5.0f + 2.0f) / 6.0f;
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
        } else if (moby->cur_seq == 1 && (moby->anim_flags & 2)) {
            moby_anim_blend(moby, 0, 0, 8);
        }
    }
    gain = 0.019999999f;
    looking = 0;
    if (moby->cur_seq == 0 && moby->state != 6) {
        looking = 1;
        if (pvars->unk_234 != 0) {
            pvars->unk_234 = 0;
            *(vu0_v4 *)&pvars->look_target = *(vu0_v4 *)hero_pickup_point;
        }
        if (timer_tick(&pvars->timer_238) != 0) {
            pvars->timer_238 = (rand_range(180.0f, 300.0f) * 5.0f + 2.0f) / 6.0f;
            look_yaw = angle_add(moby->rotation.z, rand_range(-90.0f, 90.0f) * 0.017453292f);
            look_pitch = rand_range(0.0f, 30.0f) * 0.017453292f;
            dir_from_angles(&pvars->look_target, 6.0f, look_yaw, look_pitch);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                    : "=m"(*(vu0_v4 *)&pvars->look_target)
                    : "m"(*(vu0_v4 *)&pvars->look_target), "m"(*(vu0_v4 *)&moby->position)
                    : "vf1", "vf2");
        }
        if (pvars->unk_234 != 0) {
            gain = 0.039999999f;
            look_target = *(vu0_v4 *)hero_pickup_point;
        } else {
            look_target = *(vu0_v4 *)&pvars->look_target;
        }
    }
    damping = 0.3f;
    if (looking != 0) {
        f32 yaw, pitch;
        eye_position = *(vu0_v4 *)&moby->position;
        eye_position.z += 2.0f;
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(to_target) : "m"(look_target), "m"(eye_position) : "vf1", "vf2");
        yaw = angle_sub(fast_atan2(to_target.x, to_target.y), moby->rotation.z);
        pitch = -fast_atan2(vec_length_xy((f32 *)&to_target), to_target.z);
        if (1.5707964f < yaw) {
            yaw = 1.5707964f;
        } else if (yaw < -1.5707964f) {
            yaw = -1.5707964f;
        }
        if (0.5235988f < pitch) {
            pitch = 0.5235988f;
        } else if (pitch < -0.5235988f) {
            pitch = -0.5235988f;
        }
        pvars->layer_120.target.y = pitch;
        pvars->layer_120.target.z = yaw * 0.6f;
        pvars->layer_1A0.target.z = yaw * 0.4f;
    }
    if ((&cheat_big_clank)[1] != 0) {
        pvars->layer_120.factor = 2.75f;
    }
    response_scale = 1.44f;
    joint_layer_drive(moby, &pvars->layer_120, 1, gain * response_scale, damping * response_scale);
    joint_layer_drive(moby, &pvars->layer_1A0, 0, gain * response_scale, damping * response_scale);
}
/* localdecomp:end func_L10_0035AF90 */
