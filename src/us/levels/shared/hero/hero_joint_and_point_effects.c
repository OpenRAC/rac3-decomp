#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/hero_types.h"

/*
 * NTSC-U version of `hero_joint_and_point_effects`: the control-4 phase limit is 12, not 10;
 * NTSC-U addresses.
 */
/* localdecomp:start func_L01_004E3570 */
#include "vu0.h"
typedef struct {
    /* 0x0000 */ u8 pad0[0x320];
    /* 0x0320 */ f32 x;
    /* 0x0324 */ f32 y;
    /* 0x0328 */ f32 rx;
    /* 0x032C */ f32 ry;
    /* 0x0330 */ f32 vx;
    /* 0x0334 */ f32 vy;
    /* 0x0338 */ u8 pad338[0x368-0x338];
    /* 0x0368 */ s16 mode;
    /* 0x036A */ u8 pad36A[0x46C-0x36A];
    /* 0x046C */ u8 phase;
    /* 0x046D */ u8 pad46D[0x1250-0x46D];
    /* 0x1250 */ u8 *hand0;
    /* 0x1254 */ u8 *hand1;
    /* 0x1258 */ u8 pad1258[0x1410-0x1258];
    /* 0x1410 */ f32 spread;
    /* 0x1414 */ f32 random;
    /* 0x1418 */ s32 bursts;
    /* 0x141C */ s16 count;
    /* 0x141E */ u16 flags;
    /* 0x1420 */ u8 pad1420[0x25C0-0x1420];
    /* 0x25C0 */ u8 *body;
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ s32 pad25C8;
    /* 0x25CC */ s32 control;
} HeroEffectsView;
extern struct Hero hero_us;
extern HeroJointAndPointEffectsHeroJointSprings hero_joint_springs_us;
extern s32 hero_hand_blocks_firing(void);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern void configure_hero_point_effect_emission(f32, s32, f32, s32, s32, s32);
extern void moby_point_position_us(void *, s32, void *);
extern f32 rand_range_us(f32, f32);
extern void particle_spawn_warm_spark_us(void *, void *, f32);
/*
 * Per-frame extras for the hero: hides joint springs 4 and 5 while something is in item slot 1,
 * turns springs 4 to 7 from the values when any is noticeably nonzero, and emits the pending
 * bursts of particles from two points (22 and 23) of his moby.
 */
void hero_joint_and_point_effects_us(void)
{
    vu0_q pos;
    f32 x,y;
    void *orient;
    s32 i;
    struct Moby *m;
    if(hero_us.item_slots[1].moby) {
        hero_joint_springs_us.time0=0.01f;
        hero_joint_springs_us.time1=0.01f;
    }
    m=hero_us.item_slots[1].moby;
    if(m && m->oclass==0xAD) m->scale=m->pclass->scale*0.9f;
    m=hero_us.item_slots[1].moby2;
    if(m && m->oclass==0xAD) m->scale=m->pclass->scale*0.9f;
    if(hero_hand_blocks_firing()) return;
    if(fabs_asm(hero_us.foot_height_left)>0.015f || fabs_asm(hero_us.foot_height_right)>0.015f || fabs_asm(hero_us.foot_pitch_left)>DEG_TO_RAD(1.0f) ||
       fabs_asm(hero_us.foot_pitch_right)>DEG_TO_RAD(1.0f) || fabs_asm(hero_us.foot_roll_left)>DEG_TO_RAD(1.0f) || fabs_asm(hero_us.foot_roll_right)>DEG_TO_RAD(1.0f)) {
        if(hero_us.gravity_boots_on!=1) {
            HeroJointAndPointEffectsHeroJointSprings *d=&hero_joint_springs_us;
            d->outy=-hero_us.foot_pitch_left;
            d->outy1=-hero_us.foot_pitch_right;
            x=fast_atan2_us(0.2f,hero_us.foot_height_left)*1.2f;
            y=-fast_atan2_us(0.2f,hero_us.foot_height_right)*1.2f;
            if(x>DEG_TO_RAD(45.0f))x=DEG_TO_RAD(45.0f);
            if(x<-DEG_TO_RAD(10.0f))x=-DEG_TO_RAD(10.0f);
            if(y>DEG_TO_RAD(10.0f))y=DEG_TO_RAD(10.0f);
            if(y<-DEG_TO_RAD(45.0f))y=-DEG_TO_RAD(45.0f);
            d->target0=x;
            d->target1=y;
            d->outx=-angle_sub_us(hero_us.foot_roll_left,-x);
            d->outx1=-angle_sub_us(hero_us.foot_roll_right,-y);
        }
    }
    if(!(hero_us.spark_flags&0x80)) {
    if(hero_us.state==3) configure_hero_point_effect_emission(0.021f,1,0.002f,2,1,0);
    if(hero_us.state_type==4 && hero_us.landed_frames && hero_us.landed_frames<12) configure_hero_point_effect_emission(0.016f,1,0.002f,2,0,1);
    if(hero_us.spark_frames>0 && hero_us.sparks_per_frame) {
        orient=0;
        if(hero_us.spark_flags&1)orient=(*(HeroEffectsView *)&hero_us).body+0xC0;
        hero_us.spark_frames--;
        moby_point_position_us(hero_us.body_moby,22,&pos);
        for(i=0;i<hero_us.sparks_per_frame;i++) {
            f32 r=rand_range_us(-hero_us.spark_speed_jitter,hero_us.spark_speed_jitter);
            particle_spawn_warm_spark_us(&pos,orient,hero_us.spark_speed+r);
        }
        moby_point_position_us(hero_us.body_moby,23,&pos);
        for(i=0;i<hero_us.sparks_per_frame;i++) {
            f32 r=rand_range_us(-hero_us.spark_speed_jitter,hero_us.spark_speed_jitter);
            particle_spawn_warm_spark_us(&pos,orient,hero_us.spark_speed+r);
        }
    }
    } else {hero_us.spark_frames=0;}
}
/* localdecomp:end func_L01_004E3570 */
