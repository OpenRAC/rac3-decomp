#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/variants/levels/shared/hero/hero_joint_and_point_effects.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    u8 pad[9668];
    s32 a;
    s32 pad2;
    s32 b;
} S_004E5540;
typedef struct {
    u8 pad0[9836];
    f32 arr[32];
    s32 f26EC;
    s32 f26F0;
} G_4E5630;
typedef struct S_4E56A8vec {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} S_4E56A8vec __attribute__((aligned(16)));
typedef struct S_4E56A8c {
    u8 pad0[0x46];
    u8 x46;
} S_4E56A8c;
typedef struct S_4E56A8m {
    u8 pad0[0x10];
    S_4E56A8vec x10;
    u8 pad20[4];
    S_4E56A8c *x24;
} S_4E56A8m;
typedef struct S_4E56A8g {
    u8 pad0[0x80];
    S_4E56A8vec x80;
    u8 pad90[0x2A8];
    f32 x338;
    u8 pad33c[0x2288];
    s32 x25C4;
} S_4E56A8g;
typedef struct S_4E56A8q {
    S_4E56A8vec x0;
    f32 x10;
    f32 x14;
    f32 x18;
} S_4E56A8q;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x64 - 0x21];
    void (*fn64)(void);
} S_4E8698o;
typedef struct {
    u8 pad0[0x1200];
    S_4E8698o *p0;
    S_4E8698o *p4;
    u8 pad8[0x14 - 0x8];
    s32 w14;
    u8 pad18[0x24 - 0x18];
    s32 w24;
    s32 w28;
} S_4E8698e;
typedef struct {
    u8 pad0[9664];
    s32 unk25C0;
    s32 unk25C4;
    s32 pad25C8;
    s32 unk25CC;
    u8 pad25D0[24];
    u8 unk25E8;
    u8 pad25E9[4];
    u8 unk25ED;
    u8 pad25EE;
    u8 unk25EF;
} S_001A4BE0;
typedef struct M004E9888 {
    u8 pad0[16];
    s128 pos;
    u8 pad20[52 - 32];
    u16 h52;
    u8 pad36[64 - 54];
    u8 b64;
    u8 b65;
    u8 b66;
    u8 b67;
    u8 pad44[88 - 68];
    s32 w88;
    s32 w92;
    u8 pad60[156 - 96];
    s32 w156;
} M004E9888;
typedef struct {
    u8 pad0[128];
    s128 q128;
    u8 pad90[3060 - 144];
    M004E9888 *m3060;
    M004E9888 *m3064;
    M004E9888 *m3068;
    u8 padC00[3076 - 3072];
    f32 f3076;
    u8 padC08[6672 - 3080];
    s32 w6672;
    u8 pad1A14[6688 - 6676];
    M004E9888 *m6688;
    M004E9888 *m6692;
    u8 pad1A28[6736 - 6696];
    M004E9888 *m6736;
    u8 pad1A54[6744 - 6740];
    M004E9888 *m6744;
    u8 pad1A5C[9664 - 6748];
    M004E9888 *m9664;
    s32 w9668;
    u8 pad25C8[9700 - 9672];
    u8 b9700;
    u8 pad25E5[10320 - 9701];
    s32 w10320;
    s32 w10324;
    s16 h10328;
} P004E9888;
typedef struct { u8 pad[0xAA]; s16 t; } S4EA;
typedef struct {
    /* 0x0000 */ u8 pad0[64];
    /* 0x0040 */ u8 v64[64];
    /* 0x0080 */ s128 v128;
    /* 0x0090 */ u8 v144[8];
    /* 0x0098 */ f32 f152;
    /* 0x009C */ u8 pad9c[656 - 156];
    /* 0x0290 */ s32 w656;
    /* 0x0294 */ u8 pad294[5172 - 660];
    /* 0x1434 */ s16 h5172;
    /* 0x1436 */ u8 pad1436[8256 - 5174];
    /* 0x2040 */ s128 hist[32];
    /* 0x2240 */ u8 pad2240[8800 - 8768];
    /* 0x2260 */ f32 f8800;
    /* 0x2264 */ f32 f8804;
    /* 0x2268 */ u8 pad2268[9668 - 8808];
    /* 0x25C4 */ s32 w9668;
    /* 0x25C8 */ u8 pad25c8[9716 - 9672];
    /* 0x25F4 */ u8 b9716;
    /* 0x25F5 */ u8 pad25f5[9836 - 9717];
    /* 0x266C */ f32 fhist[32];
    /* 0x26EC */ s32 w9964;
    /* 0x26F0 */ s32 w9968;
    /* 0x26F4 */ s32 w9972;
    /* 0x26F8 */ s32 w9976;
    /* 0x26FC */ u8 pad26fc[10296 - 9980];
    /* 0x2838 */ f32 f10296;
    /* 0x283C */ f32 f10300;
    /* 0x2840 */ f32 f10304;
} func_004EA708_P;
typedef struct { u8 pad[432]; s32 a; s32 b; } S_004EAA60;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    u8 pad0[152];
    u8 f98[264];
    f32 f1A0;
    u8 f1A4[4];
    f32 f1A8;
    u8 pad1AC[5380];
    s32 f16B0;
    u8 pad16B4[3893];
    u8 f25E9;
    u8 pad25EA[10];
    u8 f25F4;
} G_004EAFF8;

typedef union {
    s128 q;
    f32 f[4];
} Vec_004E5300;
typedef struct {
    u8 pad0[516];
    s16 f516;
    u8 pad518[616];
    u8 f1134;
    u8 pad1135[545];
    s32 f1680;
    s32 f1684;
    f32 f1688;
    s32 f1692;
    u8 pad1696[12];
    s32 f1708;
    u8 pad1712[7964];
    s32 f9676;
} Game_004E5300;

typedef struct {
    u8 pad0[0xE78];
    u8 *objects[2];
    u32 padp;
    u32 pending;
    u8 pad1[0x25C0 - 0xE88];
    void *resource;
    u8 pad2[0x25E4 - 0x25C4];
    u8 disabled;
    u8 pad3[4];
    u8 enabled;
    u8 pad4;
    u8 active;
    u8 mode;
} S_004EA638;

typedef struct Cap_004EE068 {
    /* 0x000 */ u8 pad0[0x80];
    /* 0x080 */ S_4E56A8vec v80;
    /* 0x090 */ u8 pad90[0x1B8 - 0x90];
    /* 0x1B8 */ s32 f1B8;
    /* 0x1BC */ u8 pad1BC[0x260 - 0x1BC];
    /* 0x260 */ S_4E56A8vec v260;
    /* 0x270 */ f32 top;
    /* 0x274 */ f32 bottom;
    /* 0x278 */ f32 top_target;
    /* 0x27C */ f32 bottom_target;
    /* 0x280 */ f32 radius_target;
    /* 0x284 */ f32 radius;
    /* 0x288 */ f32 radius_vel;
    /* 0x28C */ u8 pad28C[0x2A7 - 0x28C];
    /* 0x2A7 */ u8 wall_hit;
    /* 0x2A8 */ u8 pad2A8[0x360 - 0x2A8];
    /* 0x360 */ s32 f360;
    /* 0x364 */ u8 pad364[0x46E - 0x364];
    /* 0x46E */ u8 f46E;
    /* 0x46F */ u8 pad46F[0x47C - 0x46F];
    /* 0x47C */ s16 f47C;
    /* 0x47E */ u8 pad47E[0x488 - 0x47E];
    /* 0x488 */ f32 f488;
    /* 0x48C */ u8 pad48C[0x1474 - 0x48C];
    /* 0x1474 */ u8 f1474;
    /* 0x1475 */ u8 pad1475;
    /* 0x1476 */ u8 f1476;
    /* 0x1477 */ u8 pad1477[0x25C4 - 0x1477];
    /* 0x25C4 */ s32 move_state;
    /* 0x25C8 */ s32 pad25C8;
    /* 0x25CC */ s32 control_mode;
    /* 0x25D0 */ s32 pad25D0;
    /* 0x25D4 */ s32 prev_control_mode;
    /* 0x25D8 */ u8 pad25D8[0x25E0 - 0x25D8];
    /* 0x25E0 */ s32 f25E0;
    /* 0x25E4 */ u8 vehicle_mode;
} Cap_004EE068;

typedef struct {
    u8 pad0[0xC18];
    f32 plane;
    f32 depth;
} Interval_004EE7F8;

typedef struct MovementView_004EEEC0 {
    u8 pad0[0x3EF];
    u8 alternate;
    u8 pad1[0x25E9 - 0x3F0];
    u8 special;
    u8 pad2[0x2838 - 0x25EA];
    f32 speed;
} MovementView_004EEEC0;

typedef struct {
    u8 pad0[0x1FC];
    s16 h1FC;
    u8 pad1FE[0xC0C - 0x1FE];
    s32 wC0C;
    u8 padC10[0xE80 - 0xC10];
    u8 *overlayE80;
    u8 padE84[0x25C0 - 0xE84];
    u8 *res25C0;
    u8 pad25C4[0x25CC - 0x25C4];
    s32 w25CC;
    u8 pad25D0[0x25E9 - 0x25D0];
    u8 b25E9;
    u8 pad25EA[0x27FC - 0x25EA];
    void *obj27FC;
    u8 pad2800[0x287C - 0x2800];
    s16 h287C;
} G_004E9D40;

typedef struct {
    u8 pad0[0x18];
    s32 category;
    u8 pad1C[0x24 - 0x1C];
    s32 primary;
    s32 held;
    s32 alternate;
    s32 flags;
    u8 pad34[0xF0 - 0x34];
    /* size 0xF0 */
} Def_004EA7D8;
typedef struct {
    u8 first[0x600];
    u8 second[0x600];
} Buf_004EA7D8;

typedef struct {
    u8 pad0[0xE78];
    s32 slots[2];
    s32 padE80;
    s32 cancel;
    u8 padE88[0x1180 - 0xE88];
    s32 idleTimer;
    u8 pad1184[0x15A0 - 0x1184];
    f32 stick;
    u8 pad15A4[0x25C0 - 0x15A4];
    s32 moby;
    s32 pad25C4;
    s32 pad25C8;
    s32 controlMode;
    u8 pad25D0[0x25E9 - 0x25D0];
    u8 active;
    u8 pad25EA;
    u8 flags;
    u8 dual;
    u8 pad25ED[0x2830 - 0x25ED];
    s32 animation;
    s32 item;
    u8 pad2838[0x2874 - 0x2838];
    s16 suppressed;
} Anim_004EA7D8;
typedef struct {
    u8 pad0[8];
    f32 weight;
    u8 pad0C[0x38 - 0xC];
    u8 *first;
    u8 *second;
} Slot_004EA7D8;

/* localdecomp:start func_L01_004E7338 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x320];
    f32 x,y,rx,ry,vx,vy;
    u8 pad338[0x368-0x338]; s16 mode;
    u8 pad36A[0x46C-0x36A]; u8 phase;
    u8 pad46D[0x1250-0x46D]; u8 *slot_moby,*slot_moby2;
    u8 pad1258[0x1410-0x1258];
    f32 spread,random;
    s32 bursts; s16 count; u16 flags;
    u8 pad1420[0x25C0-0x1420]; u8 *moby;
    s32 state,pad25C8,state_type;
} HeroEffectsView;
typedef struct { u8 pad[0x320]; f32 outx,outy; u8 p328[0x36C-0x328]; f32 time0;
    u8 p370[0x3D0-0x370]; f32 outx1,outy1; u8 p3D8[0x41C-0x3D8]; f32 time1;
    u8 p420[0x480-0x420]; f32 target0; u8 p484[0x530-0x484]; f32 target1;
} HeroJointSprings;
extern u8 hero[];
extern HeroJointSprings hero_joint_springs;
/* Per-frame extras for the hero: hides joint springs 4 and 5 while something is in item slot 1,
   turns springs 4 to 7 from the values at +0x320 to +0x334 when any is noticeably nonzero, and
   emits the pending bursts of particles from two points (22 and 23) of his moby. */
void hero_joint_and_point_effects(void)
{
    extern s32 hero_hand_blocks_firing(void);
    extern f32 fast_atan2(f32,f32);
    extern f32 angle_sub(f32,f32);
    extern void configure_hero_point_effect_emission(f32,s32,f32,s32,s32,s32);
    extern void moby_point_position(void *,s32,void *);
    extern f32 rand_range(f32,f32);
    extern void particle_spawn_warm_spark(void *,void *,f32);
    vu0_q pos;
    f32 tilt_a,tilt_b;
    void *orientation;
    s32 i;
    u8 *item;
    if((*(HeroEffectsView *)&hero).slot_moby) {
        hero_joint_springs.time0=0.01f;
        hero_joint_springs.time1=0.01f;
    }
    item=(*(HeroEffectsView *)&hero).slot_moby;
    if(item && *(s16 *)(item+0xAA)==0xAD) *(f32 *)(item+0x2C)=*(f32 *)(*(u8 **)(item+0x24)+0x24)*0.9f;
    item=(*(HeroEffectsView *)&hero).slot_moby2;
    if(item && *(s16 *)(item+0xAA)==0xAD) *(f32 *)(item+0x2C)=*(f32 *)(*(u8 **)(item+0x24)+0x24)*0.9f;
    if(hero_hand_blocks_firing()) return;
    if(fabs_asm((*(HeroEffectsView *)&hero).x)>0.015f || fabs_asm((*(HeroEffectsView *)&hero).y)>0.015f || fabs_asm((*(HeroEffectsView *)&hero).rx)>0.017453292f ||
       fabs_asm((*(HeroEffectsView *)&hero).ry)>0.017453292f || fabs_asm((*(HeroEffectsView *)&hero).vx)>0.017453292f || fabs_asm((*(HeroEffectsView *)&hero).vy)>0.017453292f) {
        if((*(HeroEffectsView *)&hero).mode!=1) {
            HeroJointSprings *springs=&hero_joint_springs;
            springs->outy=-(*(HeroEffectsView *)&hero).rx;
            springs->outy1=-(*(HeroEffectsView *)&hero).ry;
            tilt_a=fast_atan2(0.2f,(*(HeroEffectsView *)&hero).x)*1.2f;
            tilt_b=-fast_atan2(0.2f,(*(HeroEffectsView *)&hero).y)*1.2f;
            if(tilt_a>0.7853982f)tilt_a=0.7853982f;
            if(tilt_a<-0.17453292f)tilt_a=-0.17453292f;
            if(tilt_b>0.17453292f)tilt_b=0.17453292f;
            if(tilt_b<-0.7853982f)tilt_b=-0.7853982f;
            springs->target0=tilt_a;
            springs->target1=tilt_b;
            springs->outx=-angle_sub((*(HeroEffectsView *)&hero).vx,-tilt_a);
            springs->outx1=-angle_sub((*(HeroEffectsView *)&hero).vy,-tilt_b);
        }
    }
    if(!((*(HeroEffectsView *)&hero).flags&0x80)) {
    if((*(HeroEffectsView *)&hero).state==3) configure_hero_point_effect_emission(0.021f,1,0.002f,2,1,0);
    if((*(HeroEffectsView *)&hero).state_type==4 && (*(HeroEffectsView *)&hero).phase && (*(HeroEffectsView *)&hero).phase<10) configure_hero_point_effect_emission(0.016f,1,0.002f,2,0,1);
    if((*(HeroEffectsView *)&hero).bursts>0 && (*(HeroEffectsView *)&hero).count) {
        orientation=0;
        if((*(HeroEffectsView *)&hero).flags&1)orientation=(*(HeroEffectsView *)&hero).moby+0xC0;
        (*(HeroEffectsView *)&hero).bursts--;
        moby_point_position((*(HeroEffectsView *)&hero).moby,22,&pos);
        for(i=0;i<(*(HeroEffectsView *)&hero).count;i++) {
            f32 jitter=rand_range(-(*(HeroEffectsView *)&hero).random,(*(HeroEffectsView *)&hero).random);
            particle_spawn_warm_spark(&pos,orientation,(*(HeroEffectsView *)&hero).spread+jitter);
        }
        moby_point_position((*(HeroEffectsView *)&hero).moby,23,&pos);
        for(i=0;i<(*(HeroEffectsView *)&hero).count;i++) {
            f32 jitter=rand_range(-(*(HeroEffectsView *)&hero).random,(*(HeroEffectsView *)&hero).random);
            particle_spawn_warm_spark(&pos,orientation,(*(HeroEffectsView *)&hero).spread+jitter);
        }
    }
    } else {(*(HeroEffectsView *)&hero).bursts=0;}
}
/* localdecomp:end func_L01_004E7338 */

/* localdecomp:start func_L01_004E7780 */
#include "vu0.h"
extern u8 hero[];
extern s32 level_current;
typedef struct {
    u8 p0[0x40]; u8 matrix[0x40]; vu0_v4 position; vu0_v4 rotation;
    u8 pA0[0xF0-0xA0]; vu0_v4 velocity;
    u8 p100[0x110-0x100]; vu0_v4 motion;
    u8 p120[0x1D4-0x120]; s32 next_state;
    u8 p1D8[0x210-0x1D8]; s16 timer;
    u8 p212[0x260-0x212]; vu0_v4 capsule;
    u8 p270[0x284-0x270]; f32 radius;
    u8 p288[0x2A4-0x288]; u8 contactA,contactB;
    u8 p2A6[0x2B4-0x2A6]; void *hit_moby;
    u8 p2B8[0x33C-0x2B8]; f32 f33C;
    u8 p340[0x4B0-0x340]; vu0_v4 normal;
    u8 p4C0[0x4CC-0x4C0]; f32 old_heading;
    u8 p4D0[0x4F0-0x4D0]; f32 gravity;
    u8 p4F4[0x528-0x4F4]; s32 disabled;
    u8 p52C[0x25C4-0x52C]; s32 state;
    u8 p25C8[4]; s32 mode;
    u8 p25D0[4]; s32 previous_mode;
    u8 p25D8[8]; s32 third_mode;
    u8 p25E4[0x25F4-0x25E4]; u8 special;
    u8 p25F5[0x285C-0x25F5]; s16 attached;
    u8 kind, blocked; f32 reach;
} HeroWallProbeView;
typedef struct { u8 p0[0x18]; void *moby; s32 count; S_4E56A8vec position; u8 p30[16]; S_4E56A8vec normal; } CollisionResult;
extern CollisionResult coll_result;
/* hero_detect_wall: opens the wall window: probes along the facing at 3.0 u (1.7 in a wall jump,
 * 0.5 on a material with flag 0x20) and 0.2 u above the feet for a wall steeper than 75 degrees
 * facing the hero within 50 degrees, at most 0.72 u (0.95 in state 17) from the axis; material 15
 * marks wall-jump surfaces. */
void hero_detect_wall(void) {
    extern f32 hero_up_component(void *);
    extern void hero_set_up_component(Vec4 *, Vec4 *, f32);
    extern void hero_frame_set_length_xy(f32 *, f32 *, f32);
    extern void hero_raise_along_up(void *,void *,f32);
    /* levels 02 and 09 call their own variant of `hero_detect_ledge` here */
    extern s32 hero_detect_ledge_004E7780(void *,void *,s32);
    extern s32 hero_wall_probe(s32,f32,f32);
    extern u8 *moby_moving_collision(void *);
    extern void hero_point_in_front(char *target, f32 magnitude, f32 angle, f32 height, s32 add_position);
    extern s32 coll_line(void *,void *,s32,s32,s32);
    extern s32 collision_hit_material(void);
    extern f32 hero_frame_angle_from_up(void *);
    extern void vec4_transform(Vec4 *,void *,void *);
    extern f32 fast_atan2(f32,f32);
    extern f32 angle_between(f32,f32);
    extern f32 vec_distance_xy(S_4E56A8vec *,S_4E56A8vec *);
    extern void vec_set_length(void *,s32,float);
    vu0_v4 pos;
    vu0_v4 delta;
    Vec4 local_normal;
    u8 *material;
    f32 distance, limit;
    s32 type;
    f32 k17;
    if ((*(HeroWallProbeView *)hero).f33C < 0.4f) return;
    if (hero_up_component(&(*(HeroWallProbeView *)hero).velocity) < -0.40000004f) return;
    if ((*(HeroWallProbeView *)hero).special || level_current == 28) return;
    if ((*(HeroWallProbeView *)hero).disabled) { (*(HeroWallProbeView *)hero).next_state=0; return; }
    *(vu0_q *)&pos=*(vu0_q *)&(*(HeroWallProbeView *)hero).position;
    *(vu0_q *)&delta=*(vu0_q *)&(*(HeroWallProbeView *)hero).motion;
    k17 = 17.0f;
    hero_set_up_component((Vec4 *)&delta,(Vec4 *)&delta,0.0f);
    hero_frame_set_length_xy((f32 *)&delta,(f32 *)&delta,k17);
    vec_add_ab(&pos, &pos, &delta);
    hero_raise_along_up(&pos,&pos,hero_up_component(&(*(HeroWallProbeView *)hero).velocity)*k17-(*(HeroWallProbeView *)hero).gravity*k17*k17*0.5f);
    if (hero_detect_ledge_004E7780(&pos,&(*(HeroWallProbeView *)hero).rotation,0)) { (*(HeroWallProbeView *)hero).next_state=0;(*(HeroWallProbeView *)hero).timer=19;return; }
    if (!hero_wall_probe(0,0.3f,1.0f)) return;
    material=0;
    if (coll_result.moby) material=moby_moving_collision(coll_result.moby);
    distance=1.7f;
    if (material && (*(s32 *)(material+0x3C)&0x20)) distance=0.5f;
    else if ((*(HeroWallProbeView *)hero).state!=17 && (!(*(HeroWallProbeView *)hero).contactB || (*(HeroWallProbeView *)hero).contactA)) distance=3.0f;
    hero_point_in_front((char *)&pos,0.0f,0.0f,distance,1);
    hero_point_in_front((char *)&delta,(*(HeroWallProbeView *)hero).radius+1.4f,0.0f,distance,1);
    if (!coll_line(&pos,&delta,2,0,0)) return;
    type=collision_hit_material();
    if (type==10 || type==12) return;
    (*(HeroWallProbeView *)hero).hit_moby=coll_result.moby;
    if (hero_frame_angle_from_up(&coll_result.normal)<1.3089969f /* 75 degrees */) return;
    vec4_transform(&local_normal,&coll_result.normal,(*(HeroWallProbeView *)hero).matrix);
    if (angle_between(fast_atan2(local_normal.f[0],local_normal.f[1]),3.1415927f)>0.87266463f /* 50 degrees */) return;
    limit=0.72f;
    if ((*(HeroWallProbeView *)hero).state==17) limit=0.95f;
    hero_point_in_front((char *)&pos,0.0f,0.0f,0.2f,1);
    hero_point_in_front((char *)&delta,(*(HeroWallProbeView *)hero).radius+1.4f,0.0f,0.2f,1);
    if (!coll_line(&pos,&delta,2,0,0)) return;
    if (vec_distance_xy(&coll_result.position,(S_4E56A8vec *)&pos)>limit) return;
    *(vu0_q *)&(*(HeroWallProbeView *)hero).normal=*(vu0_q *)&coll_result.normal;
    (*(HeroWallProbeView *)hero).normal.w=fast_atan2(coll_result.normal.x,coll_result.normal.y);
    (*(HeroWallProbeView *)hero).reach=5.0f;
    *(vu0_q *)&pos=*(vu0_q *)&(*(HeroWallProbeView *)hero).capsule;
    vec_set_length(&delta,(s32)&coll_result.normal,10.0f);
    vec_add_ab(&delta, &delta, &pos);
    if (coll_line(&pos,&delta,2,0,0)) (*(HeroWallProbeView *)hero).reach=vec_distance_xy((S_4E56A8vec *)&pos,(S_4E56A8vec *)&delta);
    if ((*(HeroWallProbeView *)hero).mode==4 || (*(HeroWallProbeView *)hero).previous_mode==4 || (*(HeroWallProbeView *)hero).third_mode==4) {
        if ((*(HeroWallProbeView *)hero).attached && angle_between((*(HeroWallProbeView *)hero).old_heading,(*(HeroWallProbeView *)hero).normal.w)<2.9670596f /* 170 degrees */) return;
        (*(HeroWallProbeView *)hero).kind=0;
        if(type==15) (*(HeroWallProbeView *)hero).kind=1;
        else if((*(HeroWallProbeView *)hero).blocked) return;
        if ((*(HeroWallProbeView *)hero).state==17) (*(HeroWallProbeView *)hero).next_state=6;
        else (*(HeroWallProbeView *)hero).next_state=5;
    }
}
/* localdecomp:end func_L01_004E7780 */

/* localdecomp:start func_L01_004E7C88 */
extern void hero_restore_character(void);
extern u8 hero_body_kind[];

/* Ends the disguise: if the body kind is 3, puts Ratchet's own moby back. */
void hero_guise_end(void) {
    if (hero_body_kind[0] == 3) {
        ((void (*)(s32))hero_restore_character)(0);
    }
}
/* localdecomp:end func_L01_004E7C88 */

/* localdecomp:start func_L01_004E7CB8 */
extern u8 hero[];
extern s32 hero_max_health[];
extern u8 gravity_boots_owned[];
extern void zero_qwords(void *p, s32 n);
extern void hero_guise_end(void);
extern void hero_damage(s32 damage);
extern void hero_change_state(s32 state, s32 flag);

/* hero_floor_material: reacts to the ground's collision material (the ground probe's
   s16 at hero+0x1470): 1 lava, 3 quicksand, 4 slide, 7, 11, 13, 14 puddle, 0 water, 17
   hazard; sets the surface flags the hero's states read, and changes state when the
   material says so. */
void hero_floor_material(void) {
    u8 *ratchet = hero;
    s32 material = *(s16 *)(ratchet + 0x1470);
    u8 keep = ratchet[0x147F];
    s32 landed;
    s32 state;
    f32 pz;
    f32 water;
    f32 depth;

    /* clear the material's flags; the material and the byte at 0x147F are kept */
    zero_qwords(ratchet + 0x1470, 16);
    ratchet[0x147F] = keep;
    *(s16 *)(ratchet + 0x1470) = material;
    ratchet[0x25EA] = 0; /* wading */
    *(s16 *)(ratchet + 0x368) = 0;
    if (ratchet[0x25EE] != 0) {
        return;
    }
    /* landed: on the ground this frame, or a landing from state 128 */
    landed = 0;
    if (*(s32 *)(ratchet + 0x360) != 0 || (*(s32 *)(ratchet + 0x25C4) == 0x80 && *(f32 *)(ratchet + 0x33C) < 0.4f)) {
        landed = 1;
    }
    if (material == -1) {
        return;
    }

    /* materials 2, 0x11, 0x12: walking slow in some cases */
    if (material == 2 || material == 0x11 || material == 0x12) {
        u8 *h = hero;
        if (*(s16 *)(h + 0x1DE) == 0 && (*(s16 *)(h + 0x36C) == 0 || *(f32 *)(h + 0x33C) < 2.5f)) {
            h[0x1479] = 1;
            if (h[0x25E4] == 0 && gravity_boots_owned[0] != 0) {
                *(s16 *)(h + 0x368) = 1;
            }
        }
    }

    /* material 17: a hazard hurts him, once per 75 frames, and holds him (state 177) */
    if (material == 0x11) {
        u8 *h = hero;
        if (*(s16 *)(h + 0x1DC) == 0 && *(s16 *)(h + 0x36C) == 0 && *(s32 *)(h + 0x25CC) != 7) {
            hero_damage(hero_max_health[0] / 8);
            *(s16 *)(h + 0x1DC) = 75;
            hero_change_state(0xB1, 1);
        }
    }

    /* material 14: a puddle, 0.2 u deep */
    if (material == 0xE) {
        u8 *h = hero;
        h[0x1476] = 1;
        *(f32 *)(h + 0x2848) = 0.2f;
        *(f32 *)(h + 0x350) = *(f32 *)(h + 0x338) + 0.2f;
    }

    /* material 0: water; wading when it is 0.25 to 0.85 u deep */
    if (material == 0) {
        u8 *h = hero;
        depth = *(f32 *)(h + 0x350) - *(f32 *)(h + 0x338);
        *(f32 *)(h + 0x2848) = depth;
        if (depth < 0.85f && 0.25f < depth) {
            h[0x25EA] = 1;
        }
        hero[0x1476] = 1;
    }

    if (material == 3) {
        u8 *h = hero;
        h[0x1478] = 1;
    }
    if (material == 0xB) {
        u8 *h = hero;
        h[0x147D] = 1;
    }
    if (material == 4) {
        u8 *h = hero;
        h[0x1475] = 1;
    }
    if (material == 7) {
        u8 *h = hero;
        h[0x1474] = 1;
    }
    if (material == 0xD) {
        u8 *h = hero;
        h[0x147E] = 1;
    }
    if (material == 1) {
        u8 *h = hero;
        h[0x1477] = material;
    }
    if (material == 8 || material == 0x12) {
        u8 *h = hero;
        h[0x147C] = 1;
    }
    if (material == 0xC) {
        u8 *h = hero;
        h[0x147C] = 1;
    }

    /* material 4: the slide, unless he is in a state that can't slide */
    if (hero[0x1475] != 0 && landed) {
        s32 type = *(s32 *)(hero + 0x25CC);
        if (type != 0x10 && type != 0x14 && type != 7) {
            hero_change_state(0x30, 1);
            return;
        }
    }

    /* lava */
    if (hero[0x1477] != 0 && landed) {
        u8 *h = hero;
        if (h[0x25E4] == 1 && *(s32 *)(h + 0x25C4) != 0x7F) {
            hero_change_state(0x7F, 1);
            return;
        }
    }
    if (hero[0x1477] != 0 && landed) {
        u8 *h = hero;
        if (*(s32 *)(h + 0x25C4) != 0x38 || h[0x46E] != 0) {
            hero_guise_end();
            if (*(s32 *)(h + 0x2850) != 0) {
                hero_change_state(0x38, 1);
                return;
            }
            if (*(s32 *)(*(u8 **)(*(u8 **)(h + 0x25C0) + 0x24) + 0x1A8) != 0) {
                hero_change_state(0x7E, 1);
                return;
            }
            hero_change_state(0x39, 1);
            return;
        }
    }

    if (hero[0x25E4] == 1) {
        /* critter mode: 0x50 */
        u8 *h = hero;
        if (h[0x147E] != 0 && *(s32 *)(h + 0x25C4) != 0x50) {
            pz = *(f32 *)(h + 0x88);
            water = *(f32 *)(h + 0x350);
            if (fabs_asm(water - (pz + 0.15f)) < 0.5f && 0.0f < water - pz) {
                if (*(f32 *)(h + 0x118) < 0.0f || *(s32 *)(h + 0x25C4) == 0x80) {
                    hero_change_state(0x50, 1);
                    return;
                }
            }
        }
    } else {
        /* other: 0x81 */
        u8 *h = hero;
        if (h[0x147E] != 0 && *(s32 *)(h + 0x25C4) != 0x81) {
            pz = *(f32 *)(h + 0x88);
            water = *(f32 *)(h + 0x350);
            if (fabs_asm(water - (pz + 0.25f)) < 1.0f && 0.0f < water - pz) {
                if (*(f32 *)(h + 0x118) < 0.0f || *(s32 *)(h + 0x25C4) == 0x80) {
                    hero_guise_end();
                    hero_change_state(0x81, 1);
                    return;
                }
            }
        }
    }

    /* quicksand: state 106, or 125 when health is gone (two whole calls: retail merges their
       tails and keeps one `jal`) */
    if (hero[0x1478] != 0 && *(s32 *)(hero + 0x25C4) != 0x6A && *(s32 *)(hero + 0x25C4) != 0x7D) {
        u8 *h = hero;
        pz = *(f32 *)(h + 0x88);
        water = *(f32 *)(h + 0x354);
        if (fabs_asm(water - (pz + 0.25f)) < 1.0f && 0.0f < water - pz) {
            if (*(s32 *)(h + 0x25C4) != 0x6B || h[0x46E] != 0) {
                if (*(f32 *)(h + 0x118) < 0.0f || *(s32 *)(h + 0x25C4) == 0x80) {
                    hero_guise_end();
                    if (*(s32 *)(h + 0x2850) == 0) {
                        hero_change_state(0x7D, 1);
                    } else {
                        hero_change_state(0x6A, 1);
                    }
                    return;
                }
            }
        }
    }

    /* material 11: sink in quicksand */
    if (hero[0x147D] != 0) {
        u8 *h = hero;
        state = *(s32 *)(h + 0x25C4);
        if (state != 0x7D && state != 0x79) {
            pz = *(f32 *)(h + 0x88);
            water = *(f32 *)(h + 0x354);
            if (fabs_asm(water - (pz + 0.25f)) < 1.0f && 0.0f < water - pz) {
                if (*(f32 *)(h + 0x118) < 0.0f || state == 0x80) {
                    hero_guise_end();
                    hero_change_state(0x7D, 1);
                }
            }
        }
    }
}
/* localdecomp:end func_L01_004E7CB8 */

/* localdecomp:start func_L01_004E8318 */
/* `hero_ledge_search` with the second hero mode (0x25E4 == 1) */

typedef struct {
    vu0_v4 hang_point;
    vu0_v4 lip_point;
    u8 pad20[4];
    f32 wall_yaw;
    s32 found;
    u8 pad2C[8];
    s32 flags;
    void *moby;
} HeroLedge;

typedef struct {
    vu0_v4 forward;
    u8 pad10[0x10];
    vu0_v4 up;
    u8 pad30[0xF0 - 0x30];
    vu0_v4 intended_vel;
    u8 pad100[0x1D0 - 0x100];
    s16 no_grab_timer;
    u8 pad1D2[0x284 - 0x1D2];
    f32 radius;
    u8 pad288[0x2E0 - 0x288];
    vu0_v4 down;
    u8 pad2F0[0x33C - 0x2F0];
    f32 f33C;
    u8 pad340[0x46E - 0x340];
    u8 past_apex;
    u8 pad46F[0x500 - 0x46F];
    HeroLedge ledge;
    u8 pad540[0xC18 - 0x540];
    f32 anim_frame;
    u8 padC1C[0x25C0 - 0xC1C];
    void *moby;
    s32 state;
    u8 pad25C8[4];
    s32 state_type;
    u8 pad25D0[0x25E4 - 0x25D0];
    u8 body_kind;
} HeroLedgeSearchView;

typedef struct {
    u8 pad0[0x18];
    void *f18;
    u8 pad1C[4];
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
} H_004E8318;

extern HeroLedgeSearchView hero_004E8318;
extern H_004E8318 coll_result_004E8318;
extern f32 hero_up_component(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_atan2(f32, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 collision_hit_material(void);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void hero_set_up_component(void *, void *, f32);
extern f32 hero_frame_angle_from_up(void *);
extern u8 *moby_damage_record(void *);
extern u8 *moby_moving_collision(void *);

/* a += b through VU0 with the sum in a's register, loading a then b */
static __inline__ void addi_ab_004E8318(void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)a) : "j"(qa));
}

/* d = s, a quadword copy */
static __inline__ void vcopy_004E8318(vu0_v4 *d, vu0_v4 *s) {
    *d = *s;
}

/* a -= b through VU0 with the difference in a's register, loading a then b */
static __inline__ void subi_ab_004E8318(void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)a) : "j"(qa));
}

/* Looks for a ledge the hero can grab in front of pos: probes down for a flat enough top, checks
   its height and that the way up is clear, finds the wall face below it, then slides sideways
   until there is room. Returns 1 and fills out (hang point, lip point, wall yaw) when found;
   moving objects count only if marked grabbable. */
s32 hero_detect_ledge(vu0_v4 *pos, void *rotation, HeroLedge *out) {
    HeroLedgeSearchView *ratchet;
    s32 can_grab;
    s32 i;
    s32 j;
    s32 hit;
    s32 material;
    s32 grabbable;
    void *found_moby;
    u8 *damage_record;
    u8 *collision;
    f32 wall_probe_drop;
    f32 reach_up;
    f32 reach_down;
    f32 min_height;
    f32 hang_offset;
    f32 step;
    f32 slide_limit;
    f32 forward_reach;
    f32 wall_offset;
    f32 ang;

    if (out != 0) {
        out->found = 0;
    }
    if (hero_004E8318.no_grab_timer != 0) {
        return 0;
    }
    can_grab = 0;
    if (hero_004E8318.body_kind == 0) {
        if ((hero_004E8318.state_type == 4 &&
             (hero_004E8318.past_apex != 0 || hero_up_component(&hero_004E8318.intended_vel) < 0.0700000077f)) ||
            hero_004E8318.state_type == 2 || hero_004E8318.state == 8 || hero_004E8318.state == 0x19 ||
            hero_004E8318.state == 0x1A) {
            can_grab = 1;
        }
        if (hero_004E8318.state == 0xE && hero_004E8318.anim_frame < 37.0f) {
            can_grab = 0;
        }
    }
    if (hero_004E8318.body_kind == 1) {
        if ((hero_004E8318.state_type == 4 && hero_004E8318.past_apex != 0) || hero_004E8318.state_type == 2 ||
            hero_004E8318.state == 0x4B || hero_004E8318.state == 0x49 || hero_004E8318.state == 0x4A) {
            can_grab = 1;
        }
    }
    if (out != &hero_004E8318.ledge) {
        can_grab = 1;
    }
    if (can_grab != 0) {
        ratchet = &hero_004E8318;
        wall_probe_drop = -0.7f;
        forward_reach = 0.3f;
        reach_up = 1.5f;
        reach_down = 1.15f;
        hang_offset = -1.43f;
        min_height = 1.8f;
        wall_offset = 0.5f;
        if (ratchet->body_kind == 1) {
            reach_down = 0.7f;
            wall_probe_drop = -0.4f;
            forward_reach = 0.25f;
            min_height = reach_down;
            reach_up = 0.725f;
            hang_offset = -0.71f;
            wall_offset = 0.32f;
        }
        {
            vu0_v4 start;
            vu0_v4 probe_top;
            vu0_v4 probe_bottom;
            vu0_v4 forward_step;
            vu0_v4 tmp;
            vu0_v4 to_lip;
            vu0_v4 lip;
            vu0_v4 above_lip;
            vu0_v4 behind_lip;
            vu0_v4 wall_from;
            vu0_v4 rise_step;

            vcopy_004E8318(&start, pos);
            vec_set_length(&tmp, &ratchet->forward, ratchet->radius);
            vec_add_ba(&start, &start, &tmp);
            vec_set_length(&tmp, &ratchet->up, reach_up + 0.15f);
            vec_add_ba(&probe_top, &start, &tmp);
            vec_set_length(&tmp, &ratchet->up, -reach_down);
            vec_add_ab(&probe_bottom, &start, &tmp);
            hit = 0;
            vec_set_length(&forward_step, &ratchet->forward, forward_reach * 0.25f);
            for (i = 0; i < 4; i++) {
                addi_ab_004E8318(&probe_top, &forward_step);
                addi_ab_004E8318(&probe_bottom, &forward_step);
                if (coll_line(&probe_top, &probe_bottom, 4, hero_004E8318.moby, 0) != 0) {
                    material = collision_hit_material();
                    if (material != 9 && material != 12 && material != 0 &&
                        hero_frame_angle_from_up(&coll_result_004E8318.v40) < 0.349065840f) {
                        hit = 1;
                    }
                }
                if (hit) {
                    break;
                }
            }
            found_moby = 0;
            if (hit) {
                f32 rise;

                if (coll_result_004E8318.f18 != 0) {
                    grabbable = 0;
                    damage_record = moby_damage_record(coll_result_004E8318.f18);
                    collision = moby_moving_collision(coll_result_004E8318.f18);
                    if (damage_record != 0 && (*(u16 *)(damage_record + 0x1E) & 1)) {
                        grabbable = 1;
                    } else if (collision != 0) {
                        grabbable = *(s32 *)(collision + 0x3C) & 1;
                    }
                    if (!grabbable) {
                        return 0;
                    }
                    found_moby = coll_result_004E8318.f18;
                }
                if (out != 0) {
                    out->moby = coll_result_004E8318.f18;
                }
                vcopy_004E8318(&lip, &coll_result_004E8318.v20);
                vec_sub_ba(&to_lip, &lip, pos);
                if (reach_up < hero_up_component(&to_lip)) {
                    return 0;
                }
                vec_set_length(&above_lip, &hero_004E8318.up, 0.005f);
                addi_ab_004E8318(&above_lip, &lip);
                vec_set_length(&behind_lip, &hero_004E8318.forward, -1.0f);
                addi_ab_004E8318(&behind_lip, &above_lip);
                if (coll_line(&behind_lip, &above_lip, 2, hero_004E8318.moby, 0) != 0 &&
                    (coll_result_004E8318.f18 == 0 || coll_result_004E8318.f18 != found_moby)) {
                    return 0;
                }
                if (out != 0) {
                    vec_set_length(&wall_from, &hero_004E8318.up, 0.6f);
                    addi_ab_004E8318(&wall_from, &lip);
                    if (coll_sphere_push(&wall_from, 4, hero_004E8318.moby, 0.45f) != 0) {
                        out->flags |= 1;
                    } else {
                        out->flags &= ~1;
                    }
                }
                rise = hero_up_component(&to_lip);
                if (rise + hero_004E8318.f33C < min_height) {
                    return 0;
                }
                if (rise < 0.5f) {
                    return 0;
                }
                {
                    vu0_v4 wall_to = {1.0f, 0.0f, wall_probe_drop};
                    vu0_v4 wall_normal;
                    vu0_v4 line_to;
                    vu0_v4 line_from;
                    vu0_v4 from_offset;
                    vu0_v4 to_offset;
                    vu0_v4 side;
                    vu0_v4 lip_point;
                    vu0_v4 wall_step;
                    s32 found;
                    f32 slid;

                    vec_rotate_by_matrix(&wall_to, &wall_to, &hero_004E8318.forward);
                    found = 0;
                    vec_add_ba(&wall_to, &wall_to, &lip);
                    vec_sub_ab(&wall_from, pos, &wall_to);
                    hero_set_up_component(&wall_from, &wall_from, 0.0f);
                    addi_ab_004E8318(&wall_from, &wall_to);
                    vec_set_length(&rise_step, &hero_004E8318.up, -wall_probe_drop / 5.0f);
                    for (j = 0; j < 5; j++) {
                        if (coll_line(&wall_from, &wall_to, 2, 0, 0) != 0) {
                            vec_set_length(&wall_normal, &coll_result_004E8318.v40, 1.0f);
                            found = 1;
                            hero_set_up_component(&wall_normal, &wall_normal, 0.0f);
                            break;
                        }
                        addi_ab_004E8318(&wall_from, &rise_step);
                        addi_ab_004E8318(&wall_to, &rise_step);
                    }
                    if (!found) {
                        return 0;
                    }
                    if (!(vec3_dot(&hero_004E8318.forward, &wall_normal) < fast_cos(1.13446403f))) {
                        return 0;
                    }
                    vcopy_004E8318(&lip_point, &lip);
                    step = 0.03f;
                    vec_set_length(&side, &hero_004E8318.down, -0.05f);
                    vec_set_length(&to_offset, &wall_normal, step);
                    slide_limit = 2.4f;
                    slid = 0.0f;
                    vec_add_ba(&from_offset, &to_offset, &side);
                    subi_ab_004E8318(&to_offset, &side);
                    vec_add_ab(&line_to, &lip_point, &to_offset);
                    vec_add_ab(&line_from, &lip_point, &from_offset);
                    do {
                        if (coll_line(&line_from, &line_to, 4, hero_004E8318.moby, 0) == 0) {
                            if (out != 0) {
                                vcopy_004E8318(&out->lip_point, &lip_point);
                                vec_set_length(&wall_step, &wall_normal, wall_offset);
                                vec_set_length(&out->hang_point, &hero_004E8318.down, -hang_offset);
                                vec_add_ba(&out->hang_point, &wall_step, &out->hang_point);
                                vec_add_ab(&out->hang_point, &out->lip_point, &out->hang_point);
                                out->wall_yaw = fast_atan2(wall_normal.x, wall_normal.y);
                                out->found = 1;
                            }
                            return 1;
                        }
                        slid += step;
                        vcopy_004E8318(&lip_point, &coll_result_004E8318.v20);
                        vec_add_ab(&line_from, &lip_point, &from_offset);
                        vec_add_ab(&line_to, &lip_point, &to_offset);
                    } while (slid < slide_limit);
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L01_004E8318 */
