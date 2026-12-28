#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/final_boss_records.h"
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L20_003F3520 */
#include "vu0.h"
extern s32 final_boss_defeated_us;
extern u8 *D_L20_0021E880_003F3520[];
extern f32 D_001DF530_sda;
extern f32 D_001DF538_sda;
__asm__(".extern D_001DF530_sda, 4");
__asm__(".extern D_001DF538_sda, 4");
/* Update for a flying craft that patrols a looping path with a jet trail, steering to the next
   node and banking into turns. It is hidden while the level flag `final_boss_defeated` is clear.
   */
void path_flyer_update_us(struct Moby *obj) {
    extern void walker_set_params(void *,f32,f32,f32,f32);
    extern void moby_set_state(void *,s32,s32);
    extern void moby_sounds_stop(void *,s32);
    extern void jet_trail_emit(struct Moby *,s32,f32);
    extern void vec_set_length_us(void *,void *,f32);
    extern void walker_step_facing_point(void *,void *);
    extern f32 vec_distance_xy_us(void *,void *);
    extern f32 fast_atan2_us(f32,f32);
    extern void walker_turn_towards(void *,f32);
    extern f32 vec3_dot_us(void *,void *);
    vu0_v4 point;
    vu0_v4 velocity;
    struct PathFlyerVars *p=obj->pvar;
    u8 *path;
    struct MobyClass *owner;
    struct PathFlyerNode *node;
    f32 speed, desired;
    if(obj->state==0) {
        p->unk_70=0;
        p->clearance=0.5f;
        p->step_up=0.5f;
        p->step_down=1.0f;
        p->max_slope=DEG_TO_RAD(45.0f);
        p->turn_limit=DEG_TO_RAD(20.0f);
        p->gravity=0.0027222223579883575f;
        walker_set_params(obj,0.011111111380159855f,1.0f,DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME,DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
        p->walker_flags|=0x15;
        obj->update_dist=255;
        obj->draw_dist=500;
        moby_set_state(obj,1,-1);
    }
    if(final_boss_defeated_us==0) {
        obj->collision=0;
        obj->mode_flags=(obj->mode_flags|0x41)&~0x1000;
        moby_sounds_stop(obj,1);
        return;
    }
    obj->mode_flags&=~0x41;
    owner=obj->pclass;
    obj->mode_flags|=owner->mode_flags&0x1000;
    obj->collision=owner->collision;
    if(obj->state==1) {
        jet_trail_emit(obj,1,1.0f);
        path=D_L20_0021E880_003F3520[p->map_path_index];
        vec_set_length_us(&point,obj->matrix,17.0f);
        vec_add_ab(&point,&point,&obj->position);
        walker_step_facing_point(obj,&point);
        if(vec_distance_xy_us(&obj->position,path+((p->counter<<4)+0x10))<7.0f) {
            ++p->counter;
            if(p->counter>=*(s32 *)path) p->counter=0;
        }
        node=(struct PathFlyerNode *)(path+(p->counter<<4));
        walker_turn_towards(obj,fast_atan2_us(node->unk_10-obj->position.x,node->unk_14-obj->position.y));
        speed=D_001DF530_sda*DEG_TO_RAD(1.0f);
        velocity=p->velocity;
        if(vec3_dot_us(&velocity,&obj->matrix[1])/0.5f<1.0f) desired=speed*(vec3_dot_us(&velocity,&obj->matrix[1])/0.5f);
        else desired=speed;
        obj->rotation.x=obj->rotation.x*(1.0f-D_001DF538_sda)+desired*D_001DF538_sda;
    }
}
/* localdecomp:end func_L20_003F3520 */
