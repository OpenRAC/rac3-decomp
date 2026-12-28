#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
extern f32 fast_atan2_us(f32 a, f32 b);
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/effects_types.h"
extern struct WeaponRow weapon_table_l01_us[];
extern u8 zero_vector_us_l01[8];
extern void gravity_direction_us(void *, void *, s32);
extern f32 vec_length_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern void moby_remove_us(void *);


/* localdecomp:start func_L01_00398E58 */
#include "vu0.h"
extern struct Hero hero_us;
extern f32 lightning_bolt_control_drop_us;
extern s32 lightning_bolt_duration_us;
__asm__(".extern D_L01_001DE124, 4");
__asm__(".extern D_L01_001DE120, 4");
extern u8 lightning_bolt_weapon_row_us[];
extern vu0_v4 coll_hit_point_us_l01;
extern BoltTextureView particle_type_textures_us;
/* Update of a lightning bolt that starts at its parent's point 0 and bends to a target (pvars
   +0x30). State 0 line-tests the shot, queues damage, bursts effects where it hits and adds a
   light; state 1 spawns particles, updates the strands and queues the glow draw until the timer
   ends. It is removed outside the 2..1021 map box. */
void lightning_bolt_bent_update_us(struct Moby *self)
{
    extern void moby_point_position_us(void *,s32,void *);
    extern void gravity_direction_us(void *,void *,s32);
    extern void vec_set_length_us(void *,void *,f32);
    extern f32 fast_atan2_us(f32,f32);
    extern f32 rand_range_us(f32,f32);
    extern void vec_rotate_axis_us(void *,void *,void *,f32);
    extern s32 coll_line_us(Vec4 *,s32 *,s32,s32,s32);
    extern void lightning_bolt_hit_effects_us(void *,s32,s32);
    extern f32 vec_length_us(void *);
    extern s32 light_add_floats(void *,f32,f32,f32,f32,f32);
    extern s32 timer_tick_us(void *);
    extern void light_remove(s32);
    extern void moby_remove_us(void *);
    extern u8 *particle_spawn_flame(void *,void *,s32,s32,s32,s32,s32,f32,f32,f32,s32);
    extern void lightning_bolt_strands_update_us(struct Moby *);
    extern void lightning_bolt_draw_callback_us(u8 *);
    extern void draw_callback_add(void *,void *);
    BoltScratch scratch;
    struct LightningBoltVars *vars=self->pvar;
    f32 angle;
    moby_point_position_us(self->parent,0,&scratch.initial);
    self->position=scratch.initial;
    scratch.starting=scratch.initial;
    gravity_direction_us(&self->position,&scratch.direction,1);
    scratch.previous=self->position;
    vec_sub_ba(&scratch.axis,&vars->unk_30,&self->position);
    vec_set_length_us(&scratch.axis,&scratch.axis,1.0f);
    angle=fast_atan2_us(vars->unk_30.x-hero_us.body_moby->position.x,
                       vars->unk_30.y-hero_us.body_moby->position.y);
    if(angle<DEG_TO_RAD(90.0f)) angle=rand_range_us(0.0f,-DEG_TO_RAD(45.0f));
    else angle=rand_range_us(0.0f,DEG_TO_RAD(45.0f));
    *(vu0_q *)&vars->unk_40=*(vu0_q *)&self->position;
    vars->unk_40.z-=lightning_bolt_control_drop_us;
    vec_sub_ba(&vars->unk_40,&vars->unk_40,&self->position);
    vec_rotate_axis_us(&vars->unk_40,&vars->unk_40,&scratch.axis,angle);
    vec_add_ab(&vars->unk_40,&self->position,&vars->unk_40);
    switch(self->state) {
    case 0: {
        scratch.query.owner=self;
        scratch.query.flags=0x410000;
        scratch.query.enabled=1;
        scratch.query.damage=((BoltWeaponStats *)((s32)weapon_table_l01_us+lightning_bolt_weapon_row_us[0]*sizeof(struct WeaponRow)))->damage*0.5f;
        vec_sub_ba(&scratch.query.push,&vars->unk_30,&self->position);
        vec_set_length_us(&scratch.query.push,&scratch.query.push,0.7f);
        scratch.query.push.w=5627.9248046875f;
        scratch.query.class_id=self->oclass;
        scratch.query.active=1;
        scratch.query.kind=1;
        if(coll_line_us(&self->position,(s32 *)&vars->unk_30,0,(s32)(u8 *)hero_us.body_moby,(s32)&scratch.query)) {
            struct Moby *hit;
            scratch.temporary=coll_hit_point_us_l01;
            hit=(struct Moby *)*(u8 **)((u8 *)&coll_hit_point_us_l01-8);
            if(hit==0) lightning_bolt_hit_effects_us(&scratch.temporary,15,0);
            else if(hit->collision!=0) lightning_bolt_hit_effects_us(&scratch.temporary,10,0);
            self->state=1;
            vars->timer=(lightning_bolt_duration_us);
        } else {
            self->state=1;
            vars->timer=(lightning_bolt_duration_us);
        }
        vec_sub_ba(&scratch.temporary,&vars->unk_30,&self->position);
        vec_set_length_us((void *)&scratch.temporary,(void *)&scratch.temporary,vec_length_us(&scratch.temporary)*0.5f);
        vec_add_ba(&scratch.temporary,&self->position,&scratch.temporary);
        vars->light_slot=light_add_floats(&scratch.temporary,10.0f,0.0f,0.1f,0.1f,1.0f);
        break;
    }
    case 1: {
        s32 i;
        if(timer_tick_us(&vars->timer)) {
            vars->unk_0C=0;
            if(vars->light_slot!=-1) light_remove(vars->light_slot);
            moby_remove_us(self);
            return;
        }
        for(i=9;i>=0;i--) {
            f32 size=rand_range_us(0.15f,0.25f)*210000.0f;
            u8 *p=particle_spawn_flame(&self->position,zero_vector_us_l01,2,0x804020,2,127,16,size,size,0.0f,0);
            if(p) p[2]=particle_type_textures_us.first[0];
            p=particle_spawn_flame(&self->position,zero_vector_us_l01,2,0x804020,-1,127,16,size,size,0.0f,0);
            if(p) p[2]=particle_type_textures_us.second[0];
        }
        if(vars->timer>=6) lightning_bolt_strands_update_us(self);
        draw_callback_add(lightning_bolt_draw_callback_us,self);
        break;
    }
    }
    if(self->position.x<2.0f || self->position.x>1021.0f ||
       self->position.y<2.0f || self->position.y>1021.0f ||
       self->position.z<2.0f || self->position.z>1021.0f) moby_remove_us(self);
}
/* localdecomp:end func_L01_00398E58 */
