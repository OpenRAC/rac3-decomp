#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_004E7338 (src/levels/shared/L01_004E7338.c): the control-4 phase limit is 12, not 10; NTSC-U addresses */
/* localdecomp:start func_L01_004E3570 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x320];
    f32 x,y,rx,ry,vx,vy;
    u8 pad338[0x368-0x338]; s16 mode;
    u8 pad36A[0x46C-0x36A]; u8 phase;
    u8 pad46D[0x1250-0x46D]; u8 *hand0,*hand1;
    u8 pad1258[0x1410-0x1258];
    f32 spread,random;
    s32 bursts; s16 count; u16 flags;
    u8 pad1420[0x25C0-0x1420]; u8 *body;
    s32 state,pad25C8,control;
} HeroEffectsView;
typedef struct { u8 pad[0x320]; f32 outx,outy; u8 p328[0x36C-0x328]; f32 time0;
    u8 p370[0x3D0-0x370]; f32 outx1,outy1; u8 p3D8[0x41C-0x3D8]; f32 time1;
    u8 p420[0x480-0x420]; f32 target0; u8 p484[0x530-0x484]; f32 target1;
} HeroJointSprings;
extern u8 hero_us[];
extern HeroJointSprings hero_joint_springs_us;
extern s32 hero_hand_blocks_firing(void);
extern f32 func_00388A28(f32, f32);
extern f32 func_003893C8(f32, f32);
extern void configure_hero_point_effect_emission(f32, s32, f32, s32, s32, s32);
extern void func_003BDA38(void *, s32, void *);
extern f32 func_0037E250(f32, f32);
extern void particle_spawn_warm_spark_us(void *, void *, f32);
void hero_joint_and_point_effects(void)
{
    vu0_q pos;
    f32 x,y;
    void *orient;
    s32 i;
    u8 *m;
    if((*(HeroEffectsView *)&hero_us).hand0) {
        hero_joint_springs_us.time0=0.01f;
        hero_joint_springs_us.time1=0.01f;
    }
    m=(*(HeroEffectsView *)&hero_us).hand0;
    if(m && *(s16 *)(m+0xAA)==0xAD) *(f32 *)(m+0x2C)=*(f32 *)(*(u8 **)(m+0x24)+0x24)*0.9f;
    m=(*(HeroEffectsView *)&hero_us).hand1;
    if(m && *(s16 *)(m+0xAA)==0xAD) *(f32 *)(m+0x2C)=*(f32 *)(*(u8 **)(m+0x24)+0x24)*0.9f;
    if(hero_hand_blocks_firing()) return;
    if(fabs_asm((*(HeroEffectsView *)&hero_us).x)>0.015f || fabs_asm((*(HeroEffectsView *)&hero_us).y)>0.015f || fabs_asm((*(HeroEffectsView *)&hero_us).rx)>0.017453292f ||
       fabs_asm((*(HeroEffectsView *)&hero_us).ry)>0.017453292f || fabs_asm((*(HeroEffectsView *)&hero_us).vx)>0.017453292f || fabs_asm((*(HeroEffectsView *)&hero_us).vy)>0.017453292f) {
        if((*(HeroEffectsView *)&hero_us).mode!=1) {
            HeroJointSprings *d=&hero_joint_springs_us;
            d->outy=-(*(HeroEffectsView *)&hero_us).rx;
            d->outy1=-(*(HeroEffectsView *)&hero_us).ry;
            x=func_00388A28(0.2f,(*(HeroEffectsView *)&hero_us).x)*1.2f;
            y=-func_00388A28(0.2f,(*(HeroEffectsView *)&hero_us).y)*1.2f;
            if(x>0.7853982f)x=0.7853982f;
            if(x<-0.17453292f)x=-0.17453292f;
            if(y>0.17453292f)y=0.17453292f;
            if(y<-0.7853982f)y=-0.7853982f;
            d->target0=x;
            d->target1=y;
            d->outx=-func_003893C8((*(HeroEffectsView *)&hero_us).vx,-x);
            d->outx1=-func_003893C8((*(HeroEffectsView *)&hero_us).vy,-y);
        }
    }
    if(!((*(HeroEffectsView *)&hero_us).flags&0x80)) {
    if((*(HeroEffectsView *)&hero_us).state==3) configure_hero_point_effect_emission(0.021f,1,0.002f,2,1,0);
    if((*(HeroEffectsView *)&hero_us).control==4 && (*(HeroEffectsView *)&hero_us).phase && (*(HeroEffectsView *)&hero_us).phase<12) configure_hero_point_effect_emission(0.016f,1,0.002f,2,0,1);
    if((*(HeroEffectsView *)&hero_us).bursts>0 && (*(HeroEffectsView *)&hero_us).count) {
        orient=0;
        if((*(HeroEffectsView *)&hero_us).flags&1)orient=(*(HeroEffectsView *)&hero_us).body+0xC0;
        (*(HeroEffectsView *)&hero_us).bursts--;
        func_003BDA38((*(HeroEffectsView *)&hero_us).body,22,&pos);
        for(i=0;i<(*(HeroEffectsView *)&hero_us).count;i++) {
            f32 r=func_0037E250(-(*(HeroEffectsView *)&hero_us).random,(*(HeroEffectsView *)&hero_us).random);
            particle_spawn_warm_spark_us(&pos,orient,(*(HeroEffectsView *)&hero_us).spread+r);
        }
        func_003BDA38((*(HeroEffectsView *)&hero_us).body,23,&pos);
        for(i=0;i<(*(HeroEffectsView *)&hero_us).count;i++) {
            f32 r=func_0037E250(-(*(HeroEffectsView *)&hero_us).random,(*(HeroEffectsView *)&hero_us).random);
            particle_spawn_warm_spark_us(&pos,orient,(*(HeroEffectsView *)&hero_us).spread+r);
        }
    }
    } else {(*(HeroEffectsView *)&hero_us).bursts=0;}
}
/* localdecomp:end func_L01_004E3570 */
