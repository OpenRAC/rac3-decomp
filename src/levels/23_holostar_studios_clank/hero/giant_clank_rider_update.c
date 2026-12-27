#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/hero_types.h"
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10;
} RiderAnimSequence;
typedef struct {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ RiderAnimSequence *unk_48[1];
} RiderAnimClass;
typedef struct {
    u8 unk_00[0x10];
    GiantClankWeaponsUpdateView unk_10;
    u8 unk_20[4];
    RiderAnimClass *unk_24;
    u8 unk_28[0xC];
    u16 unk_34;
    u8 unk_36[0xA];
    u8 keyframe2, keyframe, unk_42, sequence;
    f32 unk_44, unk_48, unk_4C;
    u8 unk_50[8];
    s32 unk_58;
    s32 unk_5C;
    u8 unk_60[0xF];
    u8 unk_6F;
    u8 unk_70[0x50];
    u8 unk_C0[0x30];
    u8 angles[0x10];
} GiantClankMoby;
typedef struct {
    GiantClankWeaponsUpdateView unk_00;
    u8 unk_10[0x80 - 0x10];
    GiantClankWeaponsUpdateView pos;
    GiantClankWeaponsUpdateView rot;
    u8 unk_A0[0x1E0 - 0xA0];
    s16 land_lockout;
    s16 melee_idle_frames;
    u8 unk_1E4[0x238 - 0x1E4];
    s32 look_lockout;
    u8 unk_23C[0x35C - 0x23C];
    s32 ground_moby;
    u8 unk_360[0x500 - 0x360];
    GiantClankWeaponsUpdateView ledge_hang;
    u8 unk_510[0xBF8 - 0x510];
    GiantClankMoby *own_moby;
    u8 unk_BFC[0x1420 - 0xBFC];
    GiantClankWeaponsUpdateView lockon_strafe_heading_vec;
    u8 unk_1430[4];
    s16 lockon_strafing;
    u8 lockon_strafe_back;
    u8 lockon_strafe_dir;
    f32 lockon_strafe_heading;
    u8 unk_143C[0x16B0 - 0x143C];
    s32 look_cam_mode;
    u8 unk_16B4[0x1A80 - 0x16B4];
    GiantClankArmLayer *unk_1A80;
    u8 unk_1A84[0x1A8C - 0x1A84];
    s32 unk_1A8C;
    s32 unk_1A90;
    s32 unk_1A94;
    s32 charge_shot_timer;
    u8 unk_1A9C[0x22C0 - 0x1A9C];
    GiantClankWeaponsUpdateView glow_pos;
    u8 unk_22D0[0x25C0 - 0x22D0];
    GiantClankMoby *body_moby;
    s32 state;
    u8 unk_25C8[0x25E4 - 0x25C8];
    u8 body_kind;
    u8 unk_25E5[0x25F8 - 0x25E5];
    s32 pending_item_0;
    u8 unk_25FC[0x2838 - 0x25FC];
    f32 stick_mag;
    u8 unk_283C[0x286C - 0x283C];
    u8 *clank_effect;
    u8 unk_2870[0x2888 - 0x2870];
    s16 unk_2888;
    s16 scale_step;
    s16 guise_timer;
    u8 unk_288E[0x28A8 - 0x288E];
    s16 unk_28A8;
    s16 type;
} GiantClankRiderUpdateGiantClankHeroState;

/* localdecomp:start func_L23_004C2CE8 */
extern struct Hero hero;
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 giant_clank_rider_keyframes[];
extern void moby_joint_matrix(void *, s32, GiantClankRiderUpdateView *);
extern void copy_matrix_rows3(void *, void *);
extern void matrix_to_angles(void *, void *);
extern s32 moby_anim_frame(GiantClankMoby *, s32, s32, void *);
extern void copy_memory_aligned(void *, void *, s32);
extern void moby_update_bounds(void *);

/* Outside level 23, seats the hero's own moby on joint 5 of the controlled body and advances its
   animation 0x65; hides it while that body is hidden. */
void giant_clank_rider_update(void)
{
    GiantClankRiderUpdateView matrix;
    GiantClankMoby *rider;

    if (level_current == 0x17) {
        return;
    }
    rider = (GiantClankMoby *)hero.own_moby;
    rider->unk_6F = 0;
    if ((*(u8 *)&((GiantClankMoby *)hero.body_moby)->unk_34 ^ 1) & 1) {
        moby_joint_matrix(hero.body_moby, 5, &matrix);
        rider->unk_10 = matrix.m[3];
        copy_matrix_rows3(rider->unk_C0, &matrix);
        matrix_to_angles(rider->unk_C0, rider->angles);
        rider->unk_34 &= ~0x41;
        if (rider->sequence != 0x65) {
            rider->unk_42 = 0x65;
            rider->sequence = 0x65;
            rider->keyframe2 = 1;
            rider->unk_58 = moby_anim_frame(rider, 0x65, 1, giant_clank_rider_keyframes);
            rider->unk_5C = moby_anim_frame(rider, rider->sequence, rider->keyframe, giant_clank_rider_keyframes + 0x600);
        } else if (rider->unk_42 == rider->sequence) {
            rider->unk_44 += rider->unk_48 * rider->unk_4C;
        } else {
            rider->unk_44 += rider->unk_4C;
        }
        if (rider->unk_44 >= 1.0f) {
            rider->keyframe2 = rider->keyframe;
            rider->unk_58 = (s32)giant_clank_rider_keyframes;
            copy_memory_aligned(giant_clank_rider_keyframes, giant_clank_rider_keyframes + 0x600, 0x600);
            rider->keyframe++;
            if (rider->keyframe >= rider->unk_24->unk_48[rider->sequence]->unk_10) {
                rider->keyframe = 0;
            }
            rider->unk_5C = moby_anim_frame(rider, rider->sequence, rider->keyframe, giant_clank_rider_keyframes + 0x600);
            rider->unk_44 = (rider->unk_44 - 1.0f) / rider->unk_4C;
            rider->unk_4C = *(f32 *)rider->unk_58;
            rider->unk_44 *= rider->unk_4C;
        }
        moby_update_bounds(rider);
    } else {
        rider->unk_34 |= 0x41;
    }
}
/* localdecomp:end func_L23_004C2CE8 */

/* localdecomp:start func_L23_004C2EF0 */
extern struct Pad *hero_pad;
extern s32 giant_clank_arm_layer_buffer;
__asm__(".extern D_L23_001DBD6C, 4");
extern f32 giant_clank_size_scale;
__asm__(".extern D_L23_001DBCCC, 4");
extern struct Moby *holostar_boss_moby;
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 charge_shot_exists(void *);
extern void hero_point_local(void *, s32, f32, f32, f32);
extern void charge_shot_hold(void *, GiantClankWeaponsUpdateView, s32);
extern f32 approach_float(f32 *, f32, f32);
extern void moby_anim_layer_free(void *, void *);
extern u8 *moby_anim_layer_new(void *, s32, s32, s32);
extern void moby_anim_layer_set(void *, u8 *, s32, s32, s32, s32);
extern void moby_anim_layer_update(void *, void *);
extern s32 timer_tick(void *);
extern void moby_point_position(void *, s32, void *);
extern void moby_add_local_offset(void *, void *, f32, f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern u8 *auto_l23_aim_find_target(void *, GiantClankWeaponsUpdateView *, GiantClankWeaponsUpdateView *, f32, f32, void *, void *, void *);
extern s32 hero_play_sound(s32, s32);
extern u8 *giant_clank_shot_spawn(void *src, GiantClankWeaponsUpdateView *pos, s32 arg);

/* Handles the weapons of body kind 2 (probably Giant Clank): triangle fires a special attack
   with a cooldown, and holding circle raises an arm animation layer and fires two shots at the
   auto-aim target every few frames. */
void giant_clank_weapons_update(void)
{
    GiantClankWeaponsUpdateView muzzle_pos;
    GiantClankWeaponsUpdateView aim_dir;
    s32 aim_out[3];
    s32 allow_fire;
    s32 i;
    f32 angle;

    if (hero.land_lockout != 0 || hero.state == 0x74) {
        return;
    }
    if (hero.state == 1 && (*(GiantClankRiderUpdateGiantClankHeroState *)&hero).charge_shot_timer == 0 && pad_pressed_within(0x10, 6, 0, 0) != 0 && charge_shot_exists(hero.body_moby) == 0) {
        (*(GiantClankRiderUpdateGiantClankHeroState *)&hero).charge_shot_timer = 0x96;
        hero_point_local(&muzzle_pos, 1, 2.0f, -2.1f, 8.7f);
        charge_shot_hold(hero.body_moby, muzzle_pos, 1);
    }
    allow_fire = 1;
    if (hero.state == 0x61 || hero.state == 0x62) {
        allow_fire = 0;
    }
    if ((*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A8C != 0) {
        if ((*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A80 != 0) {
            if ((*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A80->unk_05 & 2) {
                (*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A90 = 1;
            }
            if ((*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A90 != 0) {
                if ((*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A80->unk_08 == 0.0f) {
                    moby_anim_layer_free(hero.body_moby, &hero.unk_1A80);
                    (*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A8C = 0;
                    return;
                }
                approach_float(&(*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A80->unk_08, 0.0f, 0.084000006f);
            }
        } else {
            (*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A8C = 0;
        }
        if ((*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A8C != 0) {
            if (!(hero_pad->held & 0x20) || !allow_fire) {
                if ((*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A80 != 0) {
                    if ((*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A80->unk_05 & 2) {
                        (*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A90 = 1;
                    }
                    if ((*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A90 != 0) {
                        if ((*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A80->unk_08 == 0.0f) {
                            moby_anim_layer_free(hero.body_moby, &hero.unk_1A80);
                            (*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A8C = 0;
                            return;
                        }
                        approach_float(&(*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A80->unk_08, 0.0f, 0.084000006f);
                    }
                } else {
                    (*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A8C = 0;
                }
            } else {
                (*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A90 = 0;
            }
            if ((*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A8C != 0) {
                goto active;
            }
        }
    }
    if (allow_fire && pad_pressed_within(0x20, 7, 0, 0) != 0) {
        u8 *target = moby_anim_layer_new(hero.body_moby, 2, giant_clank_arm_layer_buffer, 0xFC0);
        (*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A90 = 0;
        (*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A80 = (GiantClankArmLayer *)target;
        if (target != 0) {
            (*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A8C = 1;
            moby_anim_layer_set(hero.body_moby, target, 0xD, 0, 7, 1);
        }
    }
    if ((*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A8C == 0) {
        return;
    }
active:
    if ((*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A80 == 0 || (*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A90 != 0) {
        return;
    }
    approach_float(&(*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A80->unk_08, 1.0f, 0.156f);
    (*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A80->unk_28 = 2.0f;
    moby_anim_layer_update(hero.body_moby, (*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A80);
    timer_tick(&hero.unk_1A94);
    if ((*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A80->unk_21 != 4 || (*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A94 != 0) {
        return;
    }
    (*(GiantClankRiderUpdateGiantClankHeroState *)&hero).unk_1A94 = 4;
    for (i = 0; i < 2; i++) {
        u8 *target = 0;
        moby_point_position(hero.body_moby, i + 3, &muzzle_pos);
        moby_add_local_offset(hero.body_moby, &muzzle_pos, giant_clank_size_scale * 1.4f, 0.0f, 0.0f);
        if (holostar_boss_moby != 0) {
            angle = fast_atan2(holostar_boss_moby->position.x - hero.pos.x, holostar_boss_moby->position.y - hero.pos.y);
            if (angle_between(hero.rot.z, angle) < 0.9599311f && vec_distance_xy(&hero.pos, &holostar_boss_moby->position) < 50.0f) {
                target = (u8 *)holostar_boss_moby;
            }
        }
        if (target == 0) {
            aim_dir = *(GiantClankWeaponsUpdateView *)&hero.facing_dir;
            target = auto_l23_aim_find_target(hero.body_moby, &muzzle_pos, &aim_dir, 0.34906584f, 10000.0f, &aim_out[0], &aim_out[1], &aim_out[2]);
        }
        hero_play_sound(5, 0);
        giant_clank_shot_spawn(hero.body_moby, &muzzle_pos, (s32)target);
    }
}
/* localdecomp:end func_L23_004C2EF0 */

/* localdecomp:start func_L23_004C3330 */
extern HeroFrameUpdateView hero_joint_springs;
extern f32 D_L23_002F671C[];
__asm__(".extern D_L23_002F671C, 16");
extern f32 D_L23_002F692C[];
__asm__(".extern D_L23_002F692C, 16");
extern s32 level_custom_gravity;
extern u8 cheat_big_clank;
__asm__(".extern D_001D5470, 16");
__asm__(".extern D_L23_001DBCCC, 4");
extern f32 D_L23_001DBCFC;
__asm__(".extern D_L23_001DBCFC, 4");
extern void hero_anim_update(void);
extern void hero_update(void);
extern void hero_floor_material(void);
extern s32 hero_detect_ledge(s8 *, s8 *, s8 *);
extern void hero_body_twist_clank(void);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern f32 hero_frame_yaw(void *, int);
extern f32 angle_sub(f32, f32);
extern void hero_joint2_attachment_update(void);
extern void hero_draw_callback_queue_if_set(void);
extern void hero_transitions_clank(void);
extern void hero_enemy_roster_swap(void);
extern void UpdateDelayedSounds(void);
extern void hero_joint_springs_update(void);
extern void hero_alt_body_moby_sync(void);
extern void camera_pulse_update(void);
extern void hero_camera_update(void);
extern void hero_scale_update(void);
extern void hero_glow_colour_get(void);
extern void update_hero_joint_effect(void);
extern void hero_joint5_attachment_update(void);
extern s32 moby_play_sound(s32, s32, void *);
extern void map_reveal_around(void *);
void giant_clank_weapons_update(void);
extern void hero_queue_glow_draw(void);
extern void hero_shadow_update(void);
extern void moby_env_transition_apply(void *);

/* Runs one frame of the hero in this level: the shared animation, movement and camera steps plus
   the extra work for the body being controlled (1 is Clank, 2 probably Giant Clank). */
void hero_frame_update(void)
{
    GiantClankWeaponsUpdateView pos;
    f32 frame_yaw;

    hero_anim_update();
    hero_update();
    hero_floor_material();
    if (hero.body_kind == 1) {
        hero_detect_ledge(&hero.pos, &hero.rot, &hero.ledge_hang);
        hero_body_twist_clank();
    }
    if (hero.body_kind == 2) {
        timer_tick(&hero.charge_shot_timer);
        if (hero.ground_moby != 0) {
            moby_add_local_offset(hero.body_moby, &pos, 0.0f, 0.0f, giant_clank_size_scale * 2.5f);
            vec_add_ab(&pos, &pos, &hero.pos);
            ball_damage_pushed((u8 *)hero.body_moby, (u8 *)&pos, 0x80000, 0, 1, 0, giant_clank_size_scale * 4.0f, 100.0f, 1.0f);
        }
        if (hero.lockon_strafing != 0 || (hero.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            if (0.15f < hero.stick_mag && hero.lockon_strafe_back == 0) {
                hero_joint_springs.unk_1498 = 0.38880002f;
                hero_joint_springs.unk_1494 = 0.053280003f;
                hero_joint_springs.unk_1334 = 0.036000002f;
                hero_joint_springs.unk_1338 = 0.38880002f;
                if (level_custom_gravity != 0) {
                    frame_yaw = hero_frame_yaw(&hero.lockon_strafe_heading_vec, 0);
                } else {
                    frame_yaw = angle_sub(hero.lockon_strafe_heading, hero.rot.z);
                }
                hero_joint_springs.unk_1458 = frame_yaw;
                hero_joint_springs.unk_12F8 = -frame_yaw;
            }
        }
    }
    if (hero.body_kind == 1) {
        hero_joint2_attachment_update();
        hero_draw_callback_queue_if_set();
    }
    hero.look_lockout = 3;
    hero_transitions_clank();
    hero_enemy_roster_swap();
    if (hero.body_kind == 0) {
        return;
    }
    UpdateDelayedSounds();
    hero_joint_springs_update();
    if (hero.body_kind == 0) {
        return;
    }
    hero_alt_body_moby_sync();
    camera_pulse_update();
    hero_camera_update();
    hero_scale_update();
    if (hero.body_kind == 1) {
        D_L23_002F671C[0] = D_L23_001DBCFC;
        hero_glow_colour_get();
        update_hero_joint_effect();
        hero_joint5_attachment_update();
        if (hero.clank_effect != 0) {
            moby_play_sound((s32)(hero.clank_effect + 0x10), 0, hero.body_moby);
            hero.unk_28A8 = 0x2F;
            hero.type = (s32)(*(GiantClankRiderUpdateGiantClankHeroState *)&hero).clank_effect;
        }
        hero.clank_effect = 0;
    }
    map_reveal_around(&hero.pos);
    if (hero.body_kind == 2) {
        if (cheat_big_clank != 0) {
            D_L23_002F692C[0] = D_L23_001DBCFC * 1.4f;
        }
        if (hero.melee_idle_frames < 10000) {
            hero.melee_idle_frames++;
        }
        hero_glow_colour_get();
        giant_clank_rider_update();
        giant_clank_weapons_update();
        if ((*(u8 *)&((GiantClankMoby *)hero.body_moby)->unk_34 ^ 1) & 1) {
            moby_point_position(hero.body_moby, 6, &pos);
            (*(GiantClankRiderUpdateGiantClankHeroState *)&hero).glow_pos = pos;
            hero_queue_glow_draw();
        }
    }
    if (hero.body_kind == 3) {
        if (hero.pending_item_0 != 0 && hero.pending_item_0 != 0x1E) {
            if (hero.guise_timer == 0) {
                hero.unk_2888 = 1;
                hero.guise_timer = 0x12;
                hero.scale_step = 1;
            }
        } else {
            hero.pending_item_0 = 0;
        }
    }
    hero_shadow_update();
    moby_env_transition_apply(hero.body_moby);
}
/* localdecomp:end func_L23_004C3330 */
