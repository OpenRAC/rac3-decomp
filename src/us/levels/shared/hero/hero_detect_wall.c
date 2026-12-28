#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/hero_types.h"
extern struct Hero hero_us;

/* localdecomp:start func_L01_004E39B8 */
#include "vu0.h"
extern s32 level_current_us;
extern struct CollResult coll_result_us;

typedef struct {
    /* 0x00 */ u8 pad_00[0x3C];
    /* 0x3C */ s32 unk_3C;
} HeroDetectWallMaterial;

/*
 * Opens the wall window: probes along the facing at 3.0 u (1.7 in a wall jump, 0.5 on a material
 * with flag 0x20) and 0.2 u above the feet for a wall steeper than 75 degrees facing the hero
 * within 50 degrees, at most 0.72 u (0.95 in state 17) from the axis; material 15 marks wall-jump
 * surfaces.
 */
void hero_detect_wall_us(void) {
    extern f32 hero_up_component(void *);
    extern void hero_set_up_component(GatlingVec4 *, GatlingVec4 *, f32);
    extern void hero_frame_set_length_xy(f32 *, f32 *, f32);
    extern void hero_raise_along_up(void *,void *,f32);
    /* levels 02 and 09 call their own variant of func_L01_004E8318 here */
    extern s32 func_L01_004E4550_004E39B8(void *,void *,s32);
    extern s32 hero_wall_probe(s32,f32,f32);
    extern u8 *moby_moving_collision_us(void *);
    extern void hero_point_in_front(char *target, f32 magnitude, f32 angle, f32 height, s32 add_position);
    extern s32 coll_line_us(void *,void *,s32,s32,s32);
    extern s32 collision_hit_material_us(void);
    extern f32 hero_frame_angle_from_up(void *);
    extern void vec4_transform_us(GatlingVec4 *,void *,void *);
    extern f32 fast_atan2_us(f32,f32);
    extern f32 angle_between_us(f32,f32);
    extern f32 vec_distance_xy_us(vu0_v4 *,vu0_v4 *);
    extern void vec_set_length_us(void *,s32,float);
    vu0_v4 pos;
    vu0_v4 delta;
    GatlingVec4 local_normal;
    HeroDetectWallMaterial *material;
    f32 distance, limit;
    s32 type;
    f32 k17;
    if (hero_us.ground_clearance < 0.4f) return;
    if (hero_up_component(&hero_us.intended_vel) < -0.333333343f) return;
    if (hero_us.gravity_mode || level_current_us == 28) return;
    if ((*(HeroWallProbeView *)(&hero_us)).disabled) { (*(HeroWallProbeView *)(&hero_us)).next_state=0; return; }
    pos=hero_us.pos;
    delta=hero_us.vel;
    k17 = 20.0f;
    hero_set_up_component((GatlingVec4 *)&delta,(GatlingVec4 *)&delta,0.0f);
    hero_frame_set_length_xy((f32 *)&delta,(f32 *)&delta,k17);
    vec_add_ab(&pos, &pos, &delta);
    hero_raise_along_up(&pos,&pos,hero_up_component(&hero_us.intended_vel)*k17-hero_us.air_gravity*k17*k17*0.5f);
    if (func_L01_004E4550_004E39B8(&pos,&hero_us.rot,0)) { (*(HeroWallProbeView *)((u8 *)&hero_us)).next_state=0;(*(HeroWallProbeView *)((u8 *)&hero_us)).timer=22;return; }
    if (!hero_wall_probe(0,0.3f,1.0f)) return;
    material=0;
    if ((void *)coll_result_us.moby) material=moby_moving_collision_us((void *)coll_result_us.moby);
    distance=1.7f;
    if (material && (material->unk_3C&0x20)) distance=0.5f;
    else if (hero_us.state!=17 && (!hero_us.unk_2A4[1] || hero_us.unk_2A4[0])) distance=3.0f;
    hero_point_in_front((char *)&pos,0.0f,0.0f,distance,1);
    hero_point_in_front((char *)&delta,hero_us.radius+1.4f,0.0f,distance,1);
    if (!coll_line_us(&pos,&delta,2,0,0)) return;
    type=collision_hit_material_us();
    if (type==10 || type==12) return;
    (*(HeroWallProbeView *)((u8 *)&hero_us)).hit_moby=(void *)coll_result_us.moby;
    if (hero_frame_angle_from_up(&coll_result_us.normal)<DEG_TO_RAD(75.0f) /* 75 degrees */) return;
    vec4_transform_us(&local_normal,&coll_result_us.normal,&hero_us.unk_10[48]);
    if (angle_between_us(fast_atan2_us(local_normal.f[0],local_normal.f[1]),3.1415927f)>DEG_TO_RAD(50.0f) /* 50 degrees */) return;
    limit=0.72f;
    if (hero_us.state==17) limit=0.95f;
    hero_point_in_front((char *)&pos,0.0f,0.0f,0.2f,1);
    hero_point_in_front((char *)&delta,hero_us.radius+1.4f,0.0f,0.2f,1);
    if (!coll_line_us(&pos,&delta,2,0,0)) return;
    if (vec_distance_xy_us(&coll_result_us.pos,(vu0_v4 *)&pos)>limit) return;
    hero_us.wall_normal=coll_result_us.normal;
    hero_us.wall_normal.w=fast_atan2_us(coll_result_us.normal.x,coll_result_us.normal.y);
    (*(HeroWallProbeView *)((u8 *)&hero_us)).reach=5.0f;
    pos=(*(HeroWallProbeView *)((u8 *)&hero_us)).capsule;
    vec_set_length_us(&delta,(s32)&coll_result_us.normal,10.0f);
    vec_add_ab(&delta, &delta, &pos);
    if (coll_line_us(&pos,&delta,2,0,0)) (*(HeroWallProbeView *)((u8 *)&hero_us)).reach=vec_distance_xy_us((vu0_v4 *)&pos,(vu0_v4 *)&delta);
    if (hero_us.state_type==4 || hero_us.prev_state_type==4 || hero_us.prev_state_type2==4) {
        if ((*(HeroWallProbeView *)((u8 *)&hero_us)).attached && angle_between_us(hero_us.wall_jump_normal.w,hero_us.wall_normal.w)<DEG_TO_RAD(170.0f) /* 170 degrees */) return;
        hero_us.unk_285E=0;
        if(type==15) hero_us.unk_285E=1;
        else if(hero_us.unk_285F) return;
        if (hero_us.state==17) (*(HeroWallProbeView *)((u8 *)&hero_us)).next_state=7;
        else (*(HeroWallProbeView *)((u8 *)&hero_us)).next_state=6;
    }
}
/* localdecomp:end func_L01_004E39B8 */
