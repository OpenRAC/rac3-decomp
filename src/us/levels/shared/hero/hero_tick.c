#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
extern struct Hero hero_us;
extern s32 level_current_us;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L01_004DE348 */
#include "vu0.h"
extern s32 level_custom_gravity_us;
extern s32 game_mode_current_us;
extern u8 item_owned_11[];
extern struct CameraTransform camera_transform_us;
/* The hero's per-frame driver in normal play: input and movement, ledge and target searches,
   state transitions, animation, camera and effects. Bodies other than 0 take the shorter path
   through `hero_tick_other_body`. */
void hero_tick_us(void) {
    extern void vec_scale_us(void *,void *,f32);
    extern f32 vec_distance_xy_us(void *,void *);
    extern f32 fast_atan2_us(f32,f32);
    extern f32 angle_between_us(f32,f32);
    extern int coll_line_us(char *,char *,int,int,int);
    extern void map_reveal_around(void *);
    extern void moby_env_transition_apply(s32);
    extern s32 pad_pressed_within(s32,s32,s32,s32);
    extern void hero_joint_springs_update(void);
    extern void hero_eyes_follow(void);
    extern void hero_glow_colour_get_us(void);
    extern void hero_footsteps_update_us(void);
    extern void func_L01_004DD690_004DE348(void);
    extern void hero_help_track_us(void);
    extern void camera_hero_copy(s32);
    extern void hero_tick_us(void);
    extern s32 hero_in_level_vehicle(void);
    extern void hero_damage_flash_us(void);
    extern void hero_scale_update(void);
    extern void camera_pulse_update(void);
    extern void hero_body_moby_sync(void);
    extern void hero_shadow_update(void);
    extern void hero_attach_matrices();
    extern void hero_gun_arm_raise_us(void);
    extern void hero_idle_glance_us(void);
    extern void func_L01_004E2F48_004DE348(void);
    extern void hero_head_look_us(void);
    extern void hero_joint_and_point_effects_us(void);
    extern void func_L01_004E3EF0_004DE348(void);
    extern void hero_detect_ledge_us(void *,void *,void *);
    extern void hero_find_rail(void);
    extern void hero_find_zipline(void);
    extern void hero_enemy_roster_swap(void);
    extern void hero_hand_update(void);
    extern void hero_items_frame(void);
    extern void func_L01_004EA708_004DE348(void);
    extern void hero_slope_lean_us(void);
    extern void UpdateDelayedSounds(void);
    extern void hero_find_swingshot_node(void);
    extern void hero_find_active_swingshot_node(void);
    extern void hero_find_blue_swingshot_target(void);
    extern s32 hero_find_visible_target(void);
    extern void func_L01_00503B68_004DE348(void);
    extern void hero_anim_update_us(void);
    extern void set_hero_item_moby_flag_bit0(s32);
    extern void hero_update_item_visibility(void);
    extern void hero_model_color_pulse_us(s32);
    extern void hero_camera_update_us(void);
    extern void xp_level_check_us(void);
    extern s32 hero_camera_allowed(void);
    vu0_v4 point,top,bottom;
    s32 allow;
    s32 eligible;
    hero_us.glow_draw_queued=0;
    (*(HeroFrameState *)&(*(struct Hero *)&hero_us)).draw_queue_count=0;
    if (hero_us.body_kind) {
        func_L01_004DD690_004DE348();
        camera_hero_copy(0);
        if (hero_us.body_kind==5) hero_help_track_us();
        return;
    }
    allow=0;
    hero_anim_update_us();
    func_L01_004EA708_004DE348();
    func_L01_004E3EF0_004DE348();
    hero_detect_ledge_us(&hero_us.pos,&hero_us.rot,&hero_us.ledge_hang);
    hero_find_rail();
    hero_find_zipline();
    if (hero_us.ground_z==0.0f || hero_us.last_ground.z-hero_us.ground_z>2.0f || hero_us.on_material_11 || hero_us.in_puddle || hero_us.on_material_13 || hero_us.on_material_1 || hero_us.on_material_3) allow=1;
    if (pad_pressed_within(0x20,0x14,0,0)) {
        if (hero_us.ground_clearance>0.7f && (*(HeroFrameState *)&(*(struct Hero *)&hero_us)).forward_speed>0.0833333358f) {
            vec_scale_us(&point,&hero_us.vel,20.0f);
            point.z=0.0f;
            {
                vu0_q a, b;
                __asm__("lqc2 %0, %1" : "=j"(a) : "m"(hero_us.pos));
                __asm__("lqc2 %0, %1" : "=j"(b) : "m"(point));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(b) : "j"(b), "j"(a));
                __asm__("sqc2 %1, %0" : "=m"(point) : "j"(b));
            }
            top=point;
            bottom=point;
            top.z+=1.0f;
            bottom.z-=1.5f;
            if (!coll_line_us((char *)&top,(char *)&bottom,2,0,0)) allow=1;
        }
    }
    if (level_custom_gravity_us) allow=0;
    if (pad_pressed_within(0x20,5,0,0)) {
        if ((*(HeroFrameState *)&(*(struct Hero *)&hero_us)).unk_1228==11) goto update;
        eligible=level_current_us==5;
        if (level_current_us==17) {
            *(vu0_q *)&point=0;
            point.x=424.5f;
            point.y=455.70001220703125f;
            point.z=120.2699966430664f;
            if (vec_distance_xy_us(&hero_us.pos,&point)<11.5f) {
                f32 angle=fast_atan2_us(point.x-hero_us.pos.x,point.y-hero_us.pos.y);
                if (angle_between_us(hero_us.rot.z,angle)<30.0f) eligible=1;
            }
        }
        if (eligible) {
            hero_find_visible_target();
            if ((*(HeroFrameState *)&(*(struct Hero *)&hero_us)).unk_AC4) allow=1;
        }
    }
    if ((*(HeroFrameState *)&(*(struct Hero *)&hero_us)).unk_1228==11 || allow) {
update:
        hero_find_swingshot_node();
        hero_find_active_swingshot_node();
        hero_find_blue_swingshot_target();
        hero_find_visible_target();
        if (((*(HeroFrameState *)&(*(struct Hero *)&hero_us)).grapple_target_in_sight || hero_us.swing_target_in_sight || (*(HeroFrameState *)&(*(struct Hero *)&hero_us)).unk_AC4) && allow && hero_us.item_select_blocked==0 && hero_us.no_hold==0 && item_owned_11[0]) hero_us.was_flag=1;
    }
    func_L01_00503B68_004DE348();
    if (game_mode_current_us==2 || game_mode_current_us==6) {
        if (hero_us.look_cam_ready) set_hero_item_moby_flag_bit0(0);
        else hero_update_item_visibility();
        camera_hero_copy(0);
        return;
    }
    hero_model_color_pulse_us((s32)hero_us.body_moby);
    hero_enemy_roster_swap();
    if (hero_us.body_kind) {
        camera_hero_copy(0);
        return;
    }
    UpdateDelayedSounds();
    hero_joint_and_point_effects_us();
    hero_gun_arm_raise_us();
    hero_idle_glance_us();
    hero_head_look_us();
    func_L01_004E2F48_004DE348();
    hero_eyes_follow();
    hero_glow_colour_get_us();
    hero_slope_lean_us();
    hero_joint_springs_update();
    hero_body_moby_sync();
    hero_attach_matrices(0);
    hero_items_frame();
    hero_hand_update();
    if (hero_us.look_cam_ready || hero_camera_allowed()==2) {
        if (hero_camera_allowed()==2 && (camera_transform_us.counter || ((u8 *)camera_transform_us.object && camera_transform_us.object->unk_86==0))) hero_update_item_visibility();
        else set_hero_item_moby_flag_bit0(0);
    } else hero_update_item_visibility();
    camera_pulse_update();
    hero_scale_update();
    hero_help_track_us();
    xp_level_check_us();
    hero_footsteps_update_us();
    hero_camera_update_us();
    if (hero_us.state!=0x31 || hero_in_level_vehicle()) map_reveal_around(&hero_us.pos);
    moby_env_transition_apply((s32)hero_us.body_moby);
    hero_damage_flash_us();
    hero_shadow_update();
    if (hero_camera_allowed() && hero_us.camera_request!=4 && hero_us.camera_request!=0x51) hero_us.camera_request=0x20;
    camera_hero_copy(0);
}
/* localdecomp:end func_L01_004DE348 */
