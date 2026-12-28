#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "structs/cuboid.h"

/*
 * NTSC-U version of `ride_fire_shot` in src/levels/shared/camera/ride_camera_update.c: launch
 * speed 0.3f (60 Hz) for PAL's 0.36f; level data at its NTSC-U addresses.
 */
/* localdecomp:start func_L01_003D0C28 */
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

typedef struct {
    /* 0x00 */ u8 pad_00[0xF8];
    /* 0xF8 */ f32 angle;
} RideFireShotObj;

__asm__(".extern D_L01_001DF3F4, 4");

/* Fires one shot from the moby through the shot class's spawn method. Aimed at the hero it goes
   toward a cuboid-relative point with spread; aimed elsewhere (or at nothing) it starts ahead of
   the moby with a random offset. Shots that would start below the floor are dropped or raised to
   it. */
void ride_fire_shot_us(u8 *obj,struct RideFireRecord *state,void *target)
{
    extern f32 vec_length_xy_us(void *);
    extern f32 fast_atan2_us(f32,f32);
    extern f32 angle_between_us(f32,f32);
    extern f32 angle_add_us(f32,f32);
    extern void mat3_from_euler_vu0_us(void *,void *);
    extern void vec_set_length_us(void *,void *,f32);
    extern void vec_scale_us(f32 *,f32 *,f32);
    extern f32 rand_range_us(f32,f32);
    extern f32 rand_range_signed_us(f32,f32);
    extern void *class_vtable_get(s32,s32,s32);
    vu0_v4 pos,rot,vel,matrix[3],delta,angles,hero;
    f32 floor,angle,pitch,spread,limit;
    floor=((Cuboid *)level_cuboids_l01_us)[state->level_cuboids_index].position.z+state->unk_3C;
    if(target==hero_us.body_moby && state->unk_5C!=-1) {
        vec_sub_ba(&delta,(void *)((state->unk_5C<<7)+level_cuboids_l01_us+0x30),&hero_us.pos);
        pitch=fast_atan2_us(vec_length_xy_us(&delta),delta.z);
        angle=angle_between_us(camera_transform_us[5],-pitch);
        if(ride_aimed_shot_pitch_limit_us*DEG_TO_RAD(1.0f)<angle) {
            qzero(&angles);
            angles.y=angle_add_us(camera_transform_us[5],ride_aimed_shot_pitch_limit_us);
            angles.z=fast_atan2_us(delta.x,delta.y);
            mat3_from_euler_vu0_us(matrix,&angles);
            *(vu0_q *)&delta=*(vu0_q *)matrix;
        }
        vec_set_length_us(&delta,&delta,ride_aimed_shot_distance_us);
        vec_add_ba(&pos,&delta,&hero_us.pos);
        spread=rand_range_us(ride_aimed_spread_min_us*DEG_TO_RAD(1.0f),ride_aimed_spread_max_us*DEG_TO_RAD(1.0f));
#ifdef VERSION_KR
        if(ride_aimed_shot_pitch_limit_us*DEG_TO_RAD(1.0f)*0.3f<angle) spread*= (angle-ride_aimed_shot_pitch_limit_us*DEG_TO_RAD(1.0f)*0.3f)/(ride_aimed_shot_pitch_limit_us*DEG_TO_RAD(1.0f)*0.7f);
#else
        limit=ride_aimed_shot_pitch_limit_us*DEG_TO_RAD(1.0f);
        if(limit*0.3f<angle) spread*= (angle-limit*0.3f)/(limit*0.7f);
#endif
    } else {
        vec_scale_us((f32 *)&pos,(f32 *)(obj+0xC0),rand_range_us(ride_stray_forward_min_us,ride_stray_forward_max_us));
        pitch=rand_range_signed_us(ride_stray_side_min_us,ride_stray_side_max_us);
        if(target==hero_us.body_moby) pitch*=0.25f;
        vec_scale_us((f32 *)&delta,(f32 *)(obj+0xD0),pitch);
        __asm__("lqc2 $vf1, %0\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf2, $vf2, $vf1\n\tlqc2 $vf1, %3\n\tsqc2 $vf1, %1\n\tsqc2 $vf2, %0\n\tlqc2 $vf1, %0\n\tlqc2 $vf2, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "+m"(pos), "=m"(hero) : "m"(delta), "m"(hero_us.pos) : "vf1","vf2");
        if(target && target!=hero_us.body_moby)
            pos.z-=rand_range_us(ride_stray_drop_min_us,ride_stray_drop_max_us)*0.5f;
        else pos.z-=rand_range_us(ride_stray_drop_min_us,ride_stray_drop_max_us);
        if(target==hero_us.body_moby)
            spread=rand_range_us(ride_aimed_spread_min_us*DEG_TO_RAD(1.0f),ride_aimed_spread_max_us*DEG_TO_RAD(1.0f));
        else spread=rand_range_us(ride_stray_spread_min_us*DEG_TO_RAD(1.0f),ride_stray_spread_max_us*DEG_TO_RAD(1.0f));
    }
    if(pos.z<floor) {
        if(hero_us.pos.z-floor<64.0f) return;
        if(target==hero_us.body_moby && ride_aimed_shot_distance_us*0.3f<floor-pos.z) return;
        pos.z=floor;
    }
    qzero(&rot);
    rot.y=spread;
    if(target)
        rot.z=angle_add_us(((RideFireShotObj *)obj)->angle,rand_range_us(ride_shot_yaw_spread_min_us*DEG_TO_RAD(1.0f),ride_shot_yaw_spread_max_us*DEG_TO_RAD(1.0f)));
    else
        rot.z=angle_add_us(((RideFireShotObj *)obj)->angle,(rand_range_us(ride_shot_yaw_spread_min_us*DEG_TO_RAD(1.0f),ride_shot_yaw_spread_max_us*DEG_TO_RAD(1.0f))+DEG_TO_RAD(180.0f))*0.5f);
    mat3_from_euler_vu0_us(matrix,&rot);
    vec_scale_us((f32 *)&vel,(f32 *)matrix,0.3f);
    (*(s32 (**)(void *,void *,void *,void *,f32))class_vtable_get(7556,0,4))(obj,target,&pos,&vel,(f32)state->shot_damage);
}
/* localdecomp:end func_L01_003D0C28 */
