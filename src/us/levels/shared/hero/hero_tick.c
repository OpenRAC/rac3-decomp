#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004E20E8 (src/levels/shared/L01_004DF428.c). */
#include "common.h"
typedef struct {
    u8 pad0[4688];
    s32 f1250;
    u8 pad1254[36];
    s32 f1278;
    u8 pad127C[4932];
    s32 f25C0;
} HeroBlock;
#include "vu0.h"
extern HeroBlock hero_us;
extern s32 level_current_us;
#include "vu0.h"
#include "vu0.h"
extern HeroBlock hero_us;
#include "vu0.h"
extern HeroBlock hero_us;
extern HeroBlock hero_us;
extern HeroBlock hero_us;
extern HeroBlock hero_us;

/* localdecomp:start func_L01_004DE348 */
#include "vu0.h"
extern s32 level_custom_gravity_us;
extern s32 game_mode_current_us;
extern u8 item_owned_11[];
typedef struct { u8 pad0[0x50]; u8 *object; u8 pad54[0x2A0-0x54]; s16 counter; } HeroCameraState;
extern HeroCameraState camera_transform_us;
typedef struct {
    u8 p0[0x80];
    vu0_v4 f80;
    vu0_v4 f90;
    u8 pA0[0x70];
    vu0_v4 f110;
    u8 p120[0x58];
    f32 f178;
    u8 p17C[0x18C];
    f32 f308;
    u8 p30C[0x2C];
    f32 f338;
    f32 f33C;
    u8 p340[0x1C0];
    vu0_v4 f500;
    u8 p510[0x518];
    s32 fA28;
    u8 pA2C[0x32];
    s16 fA5E;
    u8 pA60[0x64];
    s32 fAC4;
    u8 pAC8[0x760];
    s32 f1228;
    u8 p122C[0x24A];
    u8 f1476;
    u8 f1477;
    u8 f1478;
    u8 p1479[0x4];
    u8 f147D;
    u8 f147E;
    u8 p147F[0xF51];
    s16 f23D0;
    s16 f23D2;
    u8 p23D4[0x1EC];
    s32 f25C0;
    s32 f25C4;
    u8 p25C8[0x1C];
    u8 f25E4;
    u8 f25E5;
    u8 p25E6[0x1];
    u8 f25E7;
    u8 f25E8;
    u8 p25E9[0x7];
    u8 f25F0;
    u8 p25F1[0x21B];
    s32 f280C;
} HeroFrameState;
void hero_tick_us(void) {
    extern void func_003886E8(void *,void *,f32);
    extern f32 func_00388800(void *,void *);
    extern f32 func_00388A28(f32,f32);
    extern f32 func_00389468(f32,f32);
    extern int func_003CE740(char *,char *,int,int,int);
    extern void map_reveal_around(void *);
    extern void moby_env_transition_apply(s32);
    extern s32 pad_pressed_within(s32,s32,s32,s32);
    extern void hero_joint_springs_update(void);
    extern void hero_eyes_follow(void);
    extern void func_L01_004DCC10(void);
    extern void hero_footsteps_update_us(void);
    extern void func_L01_004DD690_004DE348(void);
    extern void hero_help_track(void);
    extern void camera_hero_copy(s32);
    extern void hero_tick_us(void);
    extern s32 hero_in_level_vehicle(void);
    extern void hero_damage_flash(void);
    extern void hero_scale_update(void);
    extern void camera_pulse_update(void);
    extern void hero_body_moby_sync(void);
    extern void hero_shadow_update(void);
    extern void hero_attach_matrices();
    extern void hero_gun_arm_raise_us(void);
    extern void hero_idle_glance_us(void);
    extern void func_L01_004E2F48_004DE348(void);
    extern void hero_head_look_us(void);
    extern void hero_joint_and_point_effects(void);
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
    (*(HeroFrameState *)&hero_us).f23D2=0;
    (*(HeroFrameState *)&hero_us).f23D0=0;
    if ((*(HeroFrameState *)&hero_us).f25E4) {
        func_L01_004DD690_004DE348();
        camera_hero_copy(0);
        if ((*(HeroFrameState *)&hero_us).f25E4==5) hero_help_track();
        return;
    }
    allow=0;
    hero_anim_update_us();
    func_L01_004EA708_004DE348();
    func_L01_004E3EF0_004DE348();
    hero_detect_ledge_us(&(*(HeroFrameState *)&hero_us).f80,&(*(HeroFrameState *)&hero_us).f90,&(*(HeroFrameState *)&hero_us).f500);
    hero_find_rail();
    hero_find_zipline();
    if ((*(HeroFrameState *)&hero_us).f338==0.0f || (*(HeroFrameState *)&hero_us).f308-(*(HeroFrameState *)&hero_us).f338>2.0f || (*(HeroFrameState *)&hero_us).f147D || (*(HeroFrameState *)&hero_us).f1476 || (*(HeroFrameState *)&hero_us).f147E || (*(HeroFrameState *)&hero_us).f1477 || (*(HeroFrameState *)&hero_us).f1478) allow=1;
    if (pad_pressed_within(0x20,0x14,0,0)) {
        if ((*(HeroFrameState *)&hero_us).f33C>0.7f && (*(HeroFrameState *)&hero_us).f178>0.0833333358f) {
            func_003886E8(&point,&(*(HeroFrameState *)&hero_us).f110,20.0f);
            point.z=0.0f;
            {
                vu0_q a, b;
                __asm__("lqc2 %0, %1" : "=j"(a) : "m"((*(HeroFrameState *)&hero_us).f80));
                __asm__("lqc2 %0, %1" : "=j"(b) : "m"(point));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(b) : "j"(b), "j"(a));
                __asm__("sqc2 %1, %0" : "=m"(point) : "j"(b));
            }
            *(vu0_q *)&top=*(vu0_q *)&point;
            *(vu0_q *)&bottom=*(vu0_q *)&point;
            top.z+=1.0f;
            bottom.z-=1.5f;
            if (!func_003CE740((char *)&top,(char *)&bottom,2,0,0)) allow=1;
        }
    }
    if (level_custom_gravity_us) allow=0;
    if (pad_pressed_within(0x20,5,0,0)) {
        if ((*(HeroFrameState *)&hero_us).f1228==11) goto update;
        eligible=level_current_us==5;
        if (level_current_us==17) {
            *(vu0_q *)&point=0;
            point.x=424.5f;
            point.y=455.70001220703125f;
            point.z=120.2699966430664f;
            if (func_00388800(&(*(HeroFrameState *)&hero_us).f80,&point)<11.5f) {
                f32 angle=func_00388A28(point.x-(*(HeroFrameState *)&hero_us).f80.x,point.y-(*(HeroFrameState *)&hero_us).f80.y);
                if (func_00389468((*(HeroFrameState *)&hero_us).f90.z,angle)<30.0f) eligible=1;
            }
        }
        if (eligible) {
            hero_find_visible_target();
            if ((*(HeroFrameState *)&hero_us).fAC4) allow=1;
        }
    }
    if ((*(HeroFrameState *)&hero_us).f1228==11 || allow) {
update:
        hero_find_swingshot_node();
        hero_find_active_swingshot_node();
        hero_find_blue_swingshot_target();
        hero_find_visible_target();
        if (((*(HeroFrameState *)&hero_us).fA28 || (*(HeroFrameState *)&hero_us).fA5E || (*(HeroFrameState *)&hero_us).fAC4) && allow && (*(HeroFrameState *)&hero_us).f25E8==0 && (*(HeroFrameState *)&hero_us).f25F0==0 && item_owned_11[0]) (*(HeroFrameState *)&hero_us).f25E7=1;
    }
    func_L01_00503B68_004DE348();
    if (game_mode_current_us==2 || game_mode_current_us==6) {
        if ((*(HeroFrameState *)&hero_us).f25E5) set_hero_item_moby_flag_bit0(0);
        else hero_update_item_visibility();
        camera_hero_copy(0);
        return;
    }
    hero_model_color_pulse_us((*(HeroFrameState *)&hero_us).f25C0);
    hero_enemy_roster_swap();
    if ((*(HeroFrameState *)&hero_us).f25E4) {
        camera_hero_copy(0);
        return;
    }
    UpdateDelayedSounds();
    hero_joint_and_point_effects();
    hero_gun_arm_raise_us();
    hero_idle_glance_us();
    hero_head_look_us();
    func_L01_004E2F48_004DE348();
    hero_eyes_follow();
    func_L01_004DCC10();
    hero_slope_lean_us();
    hero_joint_springs_update();
    hero_body_moby_sync();
    hero_attach_matrices(0);
    hero_items_frame();
    hero_hand_update();
    if ((*(HeroFrameState *)&hero_us).f25E5 || hero_camera_allowed()==2) {
        if (hero_camera_allowed()==2 && (camera_transform_us.counter || (camera_transform_us.object && *(s16 *)(camera_transform_us.object+0x86)==0))) hero_update_item_visibility();
        else set_hero_item_moby_flag_bit0(0);
    } else hero_update_item_visibility();
    camera_pulse_update();
    hero_scale_update();
    hero_help_track();
    xp_level_check_us();
    hero_footsteps_update_us();
    hero_camera_update_us();
    if ((*(HeroFrameState *)&hero_us).f25C4!=0x31 || hero_in_level_vehicle()) map_reveal_around(&(*(HeroFrameState *)&hero_us).f80);
    moby_env_transition_apply((*(HeroFrameState *)&hero_us).f25C0);
    hero_damage_flash();
    hero_shadow_update();
    if (hero_camera_allowed() && (*(HeroFrameState *)&hero_us).f280C!=4 && (*(HeroFrameState *)&hero_us).f280C!=0x51) (*(HeroFrameState *)&hero_us).f280C=0x20;
    camera_hero_copy(0);
}
/* localdecomp:end func_L01_004DE348 */
