#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/hero_types.h"

extern struct Hero hero_us;
extern f32 giant_clank_size_scale_us;
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 timer_tick_us(void *);
extern void moby_point_position_us(void *, s32, void *);
extern void moby_add_local_offset(void *, void *, f32, f32, f32);


/* localdecomp:start func_L23_004BF658 */
extern HeroFrameUpdateView hero_joint_springs_holostar_us;
extern f32 D_L23_002F679C[];
__asm__(".extern D_L23_002F679C, 16");
extern f32 D_L23_002F69AC[];
__asm__(".extern D_L23_002F69AC, 16");
extern s32 level_custom_gravity_l23_us;
extern u8 cheat_big_clank_us;
__asm__(".extern D_001D5470, 16");
__asm__(".extern D_L23_001DBD0C, 4");
extern f32 D_L23_001DBD3C;
__asm__(".extern D_L23_001DBD3C, 4");
extern void hero_anim_update_us(void);
extern void hero_update(void);
extern void hero_floor_material_us(void);
extern s32 hero_detect_ledge_us(s8 *, s8 *, s8 *);
extern void hero_body_twist_clank_us(void);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern f32 hero_frame_yaw(void *, int);
extern f32 angle_sub_us(f32, f32);
extern void hero_joint2_attachment_update(void);
extern void hero_draw_callback_queue_if_set(void);
extern void hero_transitions_clank_us(void);
extern void hero_enemy_roster_swap(void);
extern void UpdateDelayedSounds(void);
extern void hero_joint_springs_update(void);
extern void hero_alt_body_moby_sync(void);
extern void camera_pulse_update(void);
extern void hero_camera_update_us(void);
extern void hero_scale_update(void);
extern void hero_glow_colour_get_us(void);
extern void update_hero_joint_effect_us(void);
extern void hero_joint5_attachment_update_us(void);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void map_reveal_around(void *);
void giant_clank_weapons_update_us(void);
extern void hero_queue_glow_draw(void);
extern void hero_shadow_update(void);
extern void moby_env_transition_apply(void *);

/* Runs one frame of the hero in this level: the shared animation, movement and camera steps plus
   the extra work for the body being controlled (1 is Clank, 2 probably Giant Clank). */
void hero_frame_update_us(void)
{
    GiantClankWeaponsUpdateView v;
    f32 f;

    hero_anim_update_us();
    hero_update();
    hero_floor_material_us();
    if (hero_us.body_kind == 1) {
        hero_detect_ledge_us(&hero_us.pos, &hero_us.rot, &hero_us.ledge_hang);
        hero_body_twist_clank_us();
    }
    if (hero_us.body_kind == 2) {
        timer_tick_us(&hero_us.charge_shot_timer);
        if (hero_us.ground_moby != 0) {
            moby_add_local_offset(hero_us.body_moby, &v, 0.0f, 0.0f, giant_clank_size_scale_us * 2.5f);
            vec_add_ab(&v, &v, &hero_us.pos);
            ball_damage_pushed((u8 *)hero_us.body_moby, (u8 *)&v, 0x80000, 0, 1, 0, giant_clank_size_scale_us * 4.0f, 100.0f, 1.0f);
        }
        if (hero_us.lockon_strafing != 0 || (hero_us.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            if (0.15f < hero_us.stick_mag && hero_us.lockon_strafe_back == 0) {
                hero_joint_springs_holostar_us.unk_1498 = 0.270000011f;
                hero_joint_springs_holostar_us.unk_1494 = 0.0370000005f;
                hero_joint_springs_holostar_us.unk_1334 = 0.0250000004f;
                hero_joint_springs_holostar_us.unk_1338 = 0.270000011f;
                if (level_custom_gravity_l23_us != 0) {
                    f = hero_frame_yaw(&hero_us.lockon_strafe_heading_vec, 0);
                } else {
                    f = angle_sub_us(hero_us.lockon_strafe_heading, hero_us.rot.z);
                }
                hero_joint_springs_holostar_us.unk_1458 = f;
                hero_joint_springs_holostar_us.unk_12F8 = -f;
            }
        }
    }
    if (hero_us.body_kind == 1) {
        hero_joint2_attachment_update();
        hero_draw_callback_queue_if_set();
    }
    hero_us.look_lockout = 4;
    hero_transitions_clank_us();
    hero_enemy_roster_swap();
    if (hero_us.body_kind == 0) {
        return;
    }
    UpdateDelayedSounds();
    hero_joint_springs_update();
    if (hero_us.body_kind == 0) {
        return;
    }
    hero_alt_body_moby_sync();
    camera_pulse_update();
    hero_camera_update_us();
    hero_scale_update();
    if (hero_us.body_kind == 1) {
        D_L23_002F679C[0] = D_L23_001DBD3C;
        hero_glow_colour_get_us();
        update_hero_joint_effect_us();
        hero_joint5_attachment_update_us();
        if (hero_us.clank_effect != 0) {
            moby_play_sound_us((s32)(hero_us.clank_effect + 0x10), 0, hero_us.body_moby);
            hero_us.unk_28A8 = 0x39;
            hero_us.type = (s32)((struct Hero *)&hero_us)->clank_effect;
        }
        hero_us.clank_effect = 0;
    }
    map_reveal_around(&hero_us.pos);
    if (hero_us.body_kind == 2) {
        if (cheat_big_clank_us != 0) {
            D_L23_002F69AC[0] = D_L23_001DBD3C * 1.4f;
        }
        if (hero_us.melee_idle_frames < 10000) {
            hero_us.melee_idle_frames++;
        }
        hero_glow_colour_get_us();
        giant_clank_rider_update();
        giant_clank_weapons_update_us();
        if ((*(u8 *)&hero_us.body_moby->mode_flags ^ 1) & 1) {
            moby_point_position_us(hero_us.body_moby, 6, &v);
            *(GiantClankWeaponsUpdateView *)&((struct Hero *)&hero_us)->glow_pos = v;
            hero_queue_glow_draw();
        }
    }
    if (hero_us.body_kind == 3) {
        if (hero_us.pending_item_0 != 0 && hero_us.pending_item_0 != 0x1E) {
            if (hero_us.guise_timer == 0) {
                hero_us.unk_2888 = 1;
                hero_us.guise_timer = 0x12;
                hero_us.scale_step = 1;
            }
        } else {
            hero_us.pending_item_0 = 0;
        }
    }
    hero_shadow_update();
    moby_env_transition_apply(hero_us.body_moby);
}
/* localdecomp:end func_L23_004BF658 */
