#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_update_vidcomic.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L30_004AEF20 */


extern struct Hero hero;
extern HeroUpdateVidcomicElem vidcomic_fidget_slot_timers[6];
extern f32 D_L30_002F40BC __attribute__((section(".data")));
extern f32 D_L30_001DBBBC;
__asm__(".extern D_L30_001DBBBC, 4");
extern f32 camera_yaw_vidcomic __attribute__((section(".data")));
extern s32 frame_counter;

extern void hero_anim_update(void);
extern void hero_update_l30(void);
extern void hero_floor_material(void);
extern s32 hero_detect_ledge(s32, s32, s32);
extern void hero_body_twist_clank(void);
extern void hero_joint2_attachment_update(void);
extern void hero_draw_callback_queue_if_set(void);
extern void hero_anim_layers_update(void *, s32);
extern void vidcomic_weapon_update(void);
extern void vidcomic_end_firing(void);
extern void vidcomic_swing_update(void);
extern s32 vidcomic_find_ledge(s8 *, s8 *, s8 *);
extern s32 vidcomic_check_costume_code(void);
extern s32 vidcomic_find_climb_path(void);
extern void hero_change_state_vidcomic(s32, s32);
extern void vidcomic_find_zipline(void);
extern s32 timer_tick(void *);
extern void hero_transitions_vidcomic(void);
extern void level_gui_behavior_destroy_b(void);
extern void UpdateDelayedSounds(void);
extern void hero_joint_springs_update(void);
extern void hero_alt_body_moby_sync(void);
extern void camera_pulse_update(void);
extern void hero_camera_update(void);
extern void hero_scale_update(void);
extern void hero_glow_colour_get(void);
extern void update_hero_joint_effect(void);
extern void hero_joint5_attachment_update(void);
extern void moby_play_sound(s32, s32, void *);
extern s32 timer_tick_short(void *);
extern f32 angle_add(f32, f32);
extern void map_reveal_around(void *);
extern void hero_shadow_update(void);
extern void moby_env_transition_apply(void *);

/* Per-frame hero update of the vid-comic levels: runs the shared hero systems and, for body kind
   5 (probably the vid-comic Qwark), keeps him in the depth plane, handles hits and landing,
   flashes him while invulnerable and turns him to face left or right from the stick. */
void hero_update_vidcomic(void)
{
    u8 body_kind_now;
    s32 facing;
    s32 touched;
    s32 i;

    hero_anim_update();
    hero_update_l30();
    hero_floor_material();
    body_kind_now = hero.body_kind;
    if (body_kind_now == 1) {
        hero_detect_ledge((s32)&hero.pos.x, (s32)&hero.rot.x, (s32)&hero.ledge_hang.x);
        hero_body_twist_clank();
        if (hero.body_kind == body_kind_now) {
            hero_joint2_attachment_update();
            hero_draw_callback_queue_if_set();
        }
    }
    hero.look_lockout = 3;
    body_kind_now = hero.body_kind;
    if (body_kind_now == 5) {
        hero.pos.y = hero.pos_y;
        hero_anim_layers_update(&hero.anim_layers[0], 3);
        vidcomic_weapon_update();
        if (hero.body_kind == body_kind_now) {
            hero.unk_226 = 4;
        }
        vidcomic_end_firing();
        vidcomic_swing_update();
        vidcomic_find_ledge(&hero.pos, &hero.rot, &hero.ledge_hang);
        if (vidcomic_check_costume_code() != 0) {
            return;
        }
        touched = vidcomic_find_climb_path();
        if (touched != 0 && hero.state_type != 0x24) {
            hero.unk_1B30 = touched;
            hero_change_state_vidcomic(0xAB, 1);
        }
        if (hero.state != 0x74 && hero.state_type != 0x14) {
            if (hero.invulnerable_frames != 0) {
                if (frame_counter % 8 < 4) {
                    hero.body_moby->opacity = 0x10;
                } else {
                    hero.body_moby->opacity = 0x40;
                }
                hero.body_moby->mode_flags |= 8;
            } else {
                hero.body_moby->opacity = 0x80;
                hero.body_moby->mode_flags &= ~8;
            }
        }
        if (hero.state_type == 0x14) {
            hero.body_moby->opacity = 0x80;
            hero.body_moby->mode_flags &= ~8;
        }
        vidcomic_find_zipline();
        for (i = 0; i < 6; i++) {
            timer_tick(&vidcomic_fidget_slot_timers[i]);
        }
    }
    hero_transitions_vidcomic();
    level_gui_behavior_destroy_b();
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
        D_L30_002F40BC = D_L30_001DBBBC;
        hero_glow_colour_get();
        update_hero_joint_effect();
        hero_joint5_attachment_update();
        if (hero.clank_effect != 0) {
            moby_play_sound(hero.clank_effect + 0x10, 0, hero.body_moby);
            hero.unk_28A8 = 0x2F;
            hero.type = hero.clank_effect;
        }
        hero.clank_effect = 0;
    }
    if (hero.body_kind == 5) {
        timer_tick_short(&hero.vidcomic_turn_timer);
        facing = 2;
        if (hero.state == 0x9D && hero.state_timer >= 6) {
        } else {
            if (hero.state_type != 0x14 && hero.state_type != 0x1A && hero.state_type != 7
                && hero.state_type != 9 && hero.state != 0xAB
                && hero.body_moby->cur_seq != 0x3A && hero.state != 0xA6) {
                if (hero.stick_mag > 0.2f) {
                    if (hero.stick_x > 0.01f) {
                        facing = 1;
                    } else if (hero.stick_x < -0.01f) {
                        facing = 0;
                    }
                }
                if (hero.vidcomic_turn_timer != 0) {
                    facing = hero.vidcomic_turn_facing;
                }
                if (facing == 1) {
                    hero.rot.z = angle_add(camera_yaw_vidcomic, -1.5707964f);
                    hero.body_moby->mode_flags &= 0x7FFF;
                } else if (facing == 0) {
                    hero.rot.z = angle_add(camera_yaw_vidcomic, 1.5707964f);
                    hero.body_moby->mode_flags |= 0x8000;
                }
                if (facing != 2) {
                    hero.vidcomic_facing = facing;
                }
            }
        }
    }
    map_reveal_around(&hero.pos.x);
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
/* localdecomp:end func_L30_004AEF20 */
