#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_003D25D8 (src/levels/shared/L01_003D0D48.c): launch speed 0.3f (60 Hz) for PAL's 0.36f; level data at its NTSC-U addresses */
/* localdecomp:start func_L01_003D0C28 */
typedef int u128_t __attribute__((mode(TI)));
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero_us;
extern s32 level_cuboids_l01_us;
extern f32 camera_transform_us[];
extern f32 ride_stray_forward_min_us;
__asm__(".extern D_L01_001DF3C0, 4");
extern f32 ride_stray_forward_max_us;
__asm__(".extern D_L01_001DF3C4, 4");
extern f32 ride_stray_side_min_us;
__asm__(".extern D_L01_001DF3C8, 4");
extern f32 ride_stray_side_max_us;
__asm__(".extern D_L01_001DF3CC, 4");
extern f32 ride_stray_drop_min_us;
__asm__(".extern D_L01_001DF3D0, 4");
extern f32 ride_stray_drop_max_us;
__asm__(".extern D_L01_001DF3D4, 4");
extern f32 ride_aimed_shot_distance_us;
__asm__(".extern D_L01_001DF3D8, 4");
extern f32 ride_aimed_shot_pitch_limit_us;
__asm__(".extern D_L01_001DF3DC, 4");
extern f32 ride_aimed_spread_min_us;
__asm__(".extern D_L01_001DF3E0, 4");
extern f32 ride_aimed_spread_max_us;
__asm__(".extern D_L01_001DF3E4, 4");
extern f32 ride_stray_spread_min_us;
__asm__(".extern D_L01_001DF3E8, 4");
extern f32 ride_stray_spread_max_us;
__asm__(".extern D_L01_001DF3EC, 4");
extern f32 ride_shot_yaw_spread_min_us;
__asm__(".extern D_L01_001DF3F0, 4");
extern f32 ride_shot_yaw_spread_max_us;
__asm__(".extern D_L01_001DF3F4, 4");

void ride_fire_shot(u8 *obj,u8 *state,void *target)
{
    extern f32 func_003887A0(void *);
    extern f32 func_00388A28(f32,f32);
    extern f32 func_00389468(f32,f32);
    extern f32 func_00389380(f32,f32);
    extern void func_00388BD0(void *,void *);
    extern void func_00388830(void *,void *,f32);
    extern void func_003886E8(f32 *,f32 *,f32);
    extern f32 func_0037E250(f32,f32);
    extern f32 rand_range_signed(f32,f32);
    extern void *class_vtable_get(s32,s32,s32);
    vu0_v4 pos,rot,vel,matrix[3],delta,angles,hero;
    f32 floor,angle,pitch,spread,limit;
    floor=*(f32 *)((*(s32 *)(state+4)<<7)+level_cuboids_l01_us+0x38)+*(f32 *)(state+0x3C);
    if(target==hero_us.body_moby && *(s32 *)(state+0x5C)!=-1) {
        vec_sub_ba(&delta,(void *)((*(s32 *)(state+0x5C)<<7)+level_cuboids_l01_us+0x30),&hero_us.pos);
        pitch=func_00388A28(func_003887A0(&delta),delta.z);
        angle=func_00389468(camera_transform_us[5],-pitch);
        if(ride_aimed_shot_pitch_limit_us*0.017453292f<angle) {
            qzero(&angles);
            angles.y=func_00389380(camera_transform_us[5],ride_aimed_shot_pitch_limit_us);
            angles.z=func_00388A28(delta.x,delta.y);
            func_00388BD0(matrix,&angles);
            *(u128_t *)&delta=*(u128_t *)matrix;
        }
        func_00388830(&delta,&delta,ride_aimed_shot_distance_us);
        vec_add_ba(&pos,&delta,&hero_us.pos);
        spread=func_0037E250(ride_aimed_spread_min_us*0.017453292f,ride_aimed_spread_max_us*0.017453292f);
        limit=ride_aimed_shot_pitch_limit_us*0.017453292f;
        if(limit*0.3f<angle) spread*= (angle-limit*0.3f)/(limit*0.7f);
    } else {
        func_003886E8((f32 *)&pos,(f32 *)(obj+0xC0),func_0037E250(ride_stray_forward_min_us,ride_stray_forward_max_us));
        pitch=rand_range_signed(ride_stray_side_min_us,ride_stray_side_max_us);
        if(target==hero_us.body_moby) pitch*=0.25f;
        func_003886E8((f32 *)&delta,(f32 *)(obj+0xD0),pitch);
        __asm__("lqc2 $vf1, %0\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf2, $vf2, $vf1\n\tlqc2 $vf1, %3\n\tsqc2 $vf1, %1\n\tsqc2 $vf2, %0\n\tlqc2 $vf1, %0\n\tlqc2 $vf2, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "+m"(pos), "=m"(hero) : "m"(delta), "m"(hero_us.pos) : "vf1","vf2");
        if(target && target!=hero_us.body_moby)
            pos.z-=func_0037E250(ride_stray_drop_min_us,ride_stray_drop_max_us)*0.5f;
        else pos.z-=func_0037E250(ride_stray_drop_min_us,ride_stray_drop_max_us);
        if(target==hero_us.body_moby)
            spread=func_0037E250(ride_aimed_spread_min_us*0.017453292f,ride_aimed_spread_max_us*0.017453292f);
        else spread=func_0037E250(ride_stray_spread_min_us*0.017453292f,ride_stray_spread_max_us*0.017453292f);
    }
    if(pos.z<floor) {
        if(hero_us.pos.z-floor<64.0f) return;
        if(target==hero_us.body_moby && ride_aimed_shot_distance_us*0.3f<floor-pos.z) return;
        pos.z=floor;
    }
    qzero(&rot);
    rot.y=spread;
    if(target)
        rot.z=func_00389380(*(f32 *)(obj+0xF8),func_0037E250(ride_shot_yaw_spread_min_us*0.017453292f,ride_shot_yaw_spread_max_us*0.017453292f));
    else
        rot.z=func_00389380(*(f32 *)(obj+0xF8),(func_0037E250(ride_shot_yaw_spread_min_us*0.017453292f,ride_shot_yaw_spread_max_us*0.017453292f)+3.1415927f)*0.5f);
    func_00388BD0(matrix,&rot);
    func_003886E8((f32 *)&vel,(f32 *)matrix,0.3f);
    (*(s32 (**)(void *,void *,void *,void *,f32))class_vtable_get(7556,0,4))(obj,target,&pos,&vel,(f32)*(s32 *)(state+0x48));
}
/* localdecomp:end func_L01_003D0C28 */
