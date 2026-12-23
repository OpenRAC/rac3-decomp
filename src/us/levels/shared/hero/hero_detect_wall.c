#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004E7780 (src/levels/shared/L01_004E7338.c). */
#include "common.h"
typedef struct S_4E56A8vec {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} S_4E56A8vec __attribute__((aligned(16)));
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
#include "vu0.h"
extern u8 hero_us[];

/* localdecomp:start func_L01_004E39B8 */
#include "vu0.h"
extern u8 hero_us[];
extern s32 level_current_us;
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
extern CollisionResult coll_result_us;
/* hero_detect_wall: opens the wall window: probes along the facing at 3.0 u (1.7 in a wall jump,
 * 0.5 on a material with flag 0x20) and 0.2 u above the feet for a wall steeper than 75 degrees
 * facing the hero within 50 degrees, at most 0.72 u (0.95 in state 17) from the axis; material 15
 * marks wall-jump surfaces. */
void hero_detect_wall_us(void) {
    extern f32 hero_up_component(void *);
    extern void hero_set_up_component(Vec4 *, Vec4 *, f32);
    extern void hero_frame_set_length_xy(f32 *, f32 *, f32);
    extern void hero_raise_along_up(void *,void *,f32);
    /* levels 02 and 09 call their own variant of func_L01_004E8318 here */
    extern s32 func_L01_004E4550_004E39B8(void *,void *,s32);
    extern s32 hero_wall_probe(s32,f32,f32);
    extern u8 *func_003BF7E8(void *);
    extern void hero_point_in_front(char *target, f32 magnitude, f32 angle, f32 height, s32 add_position);
    extern s32 func_003CE740(void *,void *,s32,s32,s32);
    extern s32 func_003D00C0(void);
    extern f32 hero_frame_angle_from_up(void *);
    extern void func_003888F0(Vec4 *,void *,void *);
    extern f32 func_00388A28(f32,f32);
    extern f32 func_00389468(f32,f32);
    extern f32 func_00388800(S_4E56A8vec *,S_4E56A8vec *);
    extern void func_00388830(void *,s32,float);
    vu0_v4 pos;
    vu0_v4 delta;
    Vec4 local_normal;
    u8 *material;
    f32 distance, limit;
    s32 type;
    f32 k17;
    if ((*(HeroWallProbeView *)hero_us).f33C < 0.4f) return;
    if (hero_up_component(&(*(HeroWallProbeView *)hero_us).velocity) < -0.333333343f) return;
    if ((*(HeroWallProbeView *)hero_us).special || level_current_us == 28) return;
    if ((*(HeroWallProbeView *)hero_us).disabled) { (*(HeroWallProbeView *)hero_us).next_state=0; return; }
    *(vu0_q *)&pos=*(vu0_q *)&(*(HeroWallProbeView *)hero_us).position;
    *(vu0_q *)&delta=*(vu0_q *)&(*(HeroWallProbeView *)hero_us).motion;
    k17 = 20.0f;
    hero_set_up_component((Vec4 *)&delta,(Vec4 *)&delta,0.0f);
    hero_frame_set_length_xy((f32 *)&delta,(f32 *)&delta,k17);
    vec_add_ab(&pos, &pos, &delta);
    hero_raise_along_up(&pos,&pos,hero_up_component(&(*(HeroWallProbeView *)hero_us).velocity)*k17-(*(HeroWallProbeView *)hero_us).gravity*k17*k17*0.5f);
    if (func_L01_004E4550_004E39B8(&pos,&(*(HeroWallProbeView *)hero_us).rotation,0)) { (*(HeroWallProbeView *)hero_us).next_state=0;(*(HeroWallProbeView *)hero_us).timer=22;return; }
    if (!hero_wall_probe(0,0.3f,1.0f)) return;
    material=0;
    if (coll_result_us.moby) material=func_003BF7E8(coll_result_us.moby);
    distance=1.7f;
    if (material && (*(s32 *)(material+0x3C)&0x20)) distance=0.5f;
    else if ((*(HeroWallProbeView *)hero_us).state!=17 && (!(*(HeroWallProbeView *)hero_us).contactB || (*(HeroWallProbeView *)hero_us).contactA)) distance=3.0f;
    hero_point_in_front((char *)&pos,0.0f,0.0f,distance,1);
    hero_point_in_front((char *)&delta,(*(HeroWallProbeView *)hero_us).radius+1.4f,0.0f,distance,1);
    if (!func_003CE740(&pos,&delta,2,0,0)) return;
    type=func_003D00C0();
    if (type==10 || type==12) return;
    (*(HeroWallProbeView *)hero_us).hit_moby=coll_result_us.moby;
    if (hero_frame_angle_from_up(&coll_result_us.normal)<1.3089969f /* 75 degrees */) return;
    func_003888F0(&local_normal,&coll_result_us.normal,(*(HeroWallProbeView *)hero_us).matrix);
    if (func_00389468(func_00388A28(local_normal.f[0],local_normal.f[1]),3.1415927f)>0.87266463f /* 50 degrees */) return;
    limit=0.72f;
    if ((*(HeroWallProbeView *)hero_us).state==17) limit=0.95f;
    hero_point_in_front((char *)&pos,0.0f,0.0f,0.2f,1);
    hero_point_in_front((char *)&delta,(*(HeroWallProbeView *)hero_us).radius+1.4f,0.0f,0.2f,1);
    if (!func_003CE740(&pos,&delta,2,0,0)) return;
    if (func_00388800(&coll_result_us.position,(S_4E56A8vec *)&pos)>limit) return;
    *(vu0_q *)&(*(HeroWallProbeView *)hero_us).normal=*(vu0_q *)&coll_result_us.normal;
    (*(HeroWallProbeView *)hero_us).normal.w=func_00388A28(coll_result_us.normal.x,coll_result_us.normal.y);
    (*(HeroWallProbeView *)hero_us).reach=5.0f;
    *(vu0_q *)&pos=*(vu0_q *)&(*(HeroWallProbeView *)hero_us).capsule;
    func_00388830(&delta,(s32)&coll_result_us.normal,10.0f);
    vec_add_ab(&delta, &delta, &pos);
    if (func_003CE740(&pos,&delta,2,0,0)) (*(HeroWallProbeView *)hero_us).reach=func_00388800((S_4E56A8vec *)&pos,(S_4E56A8vec *)&delta);
    if ((*(HeroWallProbeView *)hero_us).mode==4 || (*(HeroWallProbeView *)hero_us).previous_mode==4 || (*(HeroWallProbeView *)hero_us).third_mode==4) {
        if ((*(HeroWallProbeView *)hero_us).attached && func_00389468((*(HeroWallProbeView *)hero_us).old_heading,(*(HeroWallProbeView *)hero_us).normal.w)<2.9670596f /* 170 degrees */) return;
        (*(HeroWallProbeView *)hero_us).kind=0;
        if(type==15) (*(HeroWallProbeView *)hero_us).kind=1;
        else if((*(HeroWallProbeView *)hero_us).blocked) return;
        if ((*(HeroWallProbeView *)hero_us).state==17) (*(HeroWallProbeView *)hero_us).next_state=7;
        else (*(HeroWallProbeView *)hero_us).next_state=6;
    }
}
/* localdecomp:end func_L01_004E39B8 */
