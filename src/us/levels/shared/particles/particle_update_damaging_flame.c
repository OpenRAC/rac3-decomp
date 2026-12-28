#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
extern u8 rand_int_us(s32, s32);
extern s32 timer_tick_short_us(void *p);

/* localdecomp:start func_L01_00471AC0 */
extern u8 D_L01_001D7FC0_00471AC0;
extern s32 D_L01_001D7FBC_00471AC0;
extern s32 D_L01_001D7FB4_00471AC0;
extern s32 D_L01_001D7FB8_00471AC0;
extern f32 D_L01_001D7FAC_00471AC0;
extern f32 D_L01_001D7FB0_00471AC0;
extern f32 D_L01_001D7FA8_00471AC0;
#include "structs/hero.h"
extern struct Hero hero_us;

extern u8 *ball_touched_mobys_us[];
extern u8 D_L01_001D66B0_00471AC0[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7FB4_00471AC0, 4");
__asm__(".extern D_L01_001D7FB8_00471AC0, 4");
__asm__(".extern D_L01_001D7FAC_00471AC0, 4");
__asm__(".extern D_L01_001D7FB0_00471AC0, 4");
__asm__(".extern D_L01_001D7FA8_00471AC0, 4");
/* Update of particle type 0x7C: blends size and alpha over its life, moves (staying above its
   floor height while falling) and now and then drops a child particle. While still fairly opaque
   it damages the hero on contact and then sets the owner moby's triggered flag. */
void particle_update_damaging_flame_us(Particle *particle) {
    extern s32 timer_tick_short_us(void *);
    extern void particle_free_us(Particle *);
    extern s32 rand_below_us(s32);
    extern u8 rand_int_us(s32,s32);
    extern f32 rand_range_us(f32,f32);
    extern f32 fast_atan2_us(f32,f32);
    extern f32 angle_add_us(f32,f32);
    extern f32 vec_length_xy_us(void *);
    extern void vec_jitter_us(void *,f32);
    extern void dir_from_angles_us(void *,f32,f32,f32);
    extern Particle *particle_spawn_damaging_flame(s32,void *,void *,s32,f32,s32,s32,s32,s32,f32,f32);
    extern s32 ball_damage_us(void *,s32,s32,s32,f32);
    extern void damage_queue_add(void *,s32,s32,void *,void *,f32);
    extern void moby_set_triggered(s32,s32);
    DamagingFlameData *data;
    f32 t, scale, old, limit, speed, angle, a, b, range;
    u32 alpha;
    s32 n;
    u8 **objects; Particle *created;
    vu0_v4 pos, vel;
    if (timer_tick_short_us(&particle->timer)) {particle_free_us(particle);return;}
    data=&particle->data.damaging_flame;
    particle->spin+=D_L01_001D7FC0_00471AC0;
    old=particle->position.w;
    t=(f32)particle->timer*old;
    alpha=(u8)(s32)((f32)data->alpha*t);
    particle->color=(particle->color&0xFFFFFF)|(alpha<<24);
    particle->size=data->end_size+(data->start_size-data->end_size)*t;
    scale=particle->size/500000.0f;
    if (0.0f < data->velocity.w && data->velocity.z<0.0f) {
        f32 delta;
        limit=data->velocity.w+scale;
        delta=limit-particle->position.z;
        if (data->velocity.z*5.0f<delta)
            data->velocity.z=delta/5.0f;
        __asm__("lqc2 $vf1, %0
	lqc2 $vf2, %1
	vadd.xyz $vf1, $vf1, $vf2
	sqc2 $vf1, %0"
           : "+m"(particle->position) : "m"(particle->data.damaging_flame.velocity) : "vf1","vf2");
        if (particle->position.z<limit) particle->position.z=limit;
    } else {
        __asm__("lqc2 $vf1, %0
	lqc2 $vf2, %1
	vadd.xyz $vf1, $vf1, $vf2
	sqc2 $vf1, %0"
           : "+m"(particle->position) : "m"(data->velocity) : "vf1","vf2");
    }
    if (data->child_chance && !rand_below_us(data->child_chance)) {
        if (!rand_below_us(D_L01_001D7FBC_00471AC0)) {
            *(vu0_q *)&pos=0;
            pos.z=scale*0.1666666716337204f;
            created=particle_spawn_damaging_flame(data->owner,&particle->position,&pos,((s32)(t*64.0f)<<24)|0x202020,0.0f,40,0,0,1,particle->size,particle->size*0.8f);
            if(created) created->blend=68;
        } else {
            vu0_v4 *vp;
            pos = particle->position;
            vec_jitter_us(&pos,scale);
            vp=&vel;
            speed=D_L01_001D7FAC_00471AC0*scale;
            angle=fast_atan2_us(data->velocity.x,data->velocity.y);
            a=angle_add_us(angle,rand_range_us(-(D_L01_001D7FB0_00471AC0*DEG_TO_RAD(1.0f)),D_L01_001D7FB0_00471AC0*DEG_TO_RAD(1.0f)));
            b=angle_add_us(fast_atan2_us(vec_length_xy_us(&data->velocity),data->velocity.z),rand_range_us(0.0f,D_L01_001D7FB0_00471AC0*DEG_TO_RAD(1.0f)));
            dir_from_angles_us(vp,speed,a,b);
            created=particle_spawn_damaging_flame(data->owner,&pos,vp,particle->color,0.0f,rand_int_us(D_L01_001D7FB4_00471AC0,D_L01_001D7FB8_00471AC0),0,0,0,particle->size,particle->size*D_L01_001D7FA8_00471AC0);
            if(created) created->texture=particle->texture;
        }
    }
    if(data->damages && alpha>=15) {
        n=ball_damage_us(&particle->position,1,data->owner,0,scale);
        if(n>0) {
            objects=ball_touched_mobys_us;
            { s32 count=n;
            do {
                if(*objects==(u8 *)hero_us.body_moby) {
                    damage_queue_add(*objects,data->owner,1,*objects+16,D_L01_001D66B0_00471AC0,(f32)data->damages);
                    moby_set_triggered(data->owner,1);
                }
                --count; ++objects;
            }while(count); }
        }
    }
    particle->position.w=old;
}
/* localdecomp:end func_L01_00471AC0 */
