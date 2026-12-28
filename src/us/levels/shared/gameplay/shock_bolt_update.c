#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
/* localdecomp:start func_L40_0042C5E0 */
typedef struct {
    /* 0x00 */ char unk_00[12];
    /* 0x0C */ float strength;
    /* 0x10 */ int timer;
    /* 0x14 */ int unk_14;
    /* 0x18 */ int handle;
    /* 0x1C */ char p1c[20];
    /* 0x30 */ vu0_v4 target;
    /* 0x40 */ vu0_v4 control;
} State;
typedef struct {
    /* 0x00 */ char unk_00[16];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ char unk_21[71];
    /* 0x68 */ State *p;
    /* 0x6C */ char p6c[76];
    /* 0xB8 */ char *parent;
} Obj;
typedef struct {
    /* 0x00 */ char unk_00[0x98];
    /* 0x98 */ int value;
} Other;
extern float D_001DC220_sda[2];
__asm__(".extern D_001DC220_sda, 8");
extern float D_001DC214_sda;
__asm__(".extern D_001DC214_sda, 4");
extern int D_001DC210_sda_0042C5E0;
__asm__(".extern D_001DC210_sda_0042C5E0, 4");
extern vu0_q coll_line_hit_point_us[];

extern struct ParticleTextureTable particle_texture_table_us[];
extern int ranger_debris_pieces_us;
__asm__(".extern D_L40_00242AB0, 16");
extern void vec_rotate_by_matrix_us(void*,void*,void*),moby_point_position_us(void*,int,void*);
extern void gravity_up_at_mp(void*,void*,int);
extern void vec_set_length_us(void*,void*,float);
extern float fast_atan2_us(float,float),rand_range_mp_us(float,float);
extern void vec_rotate_axis_us(void*,void*,void*,float);
extern int coll_line_us(void*,void*,int,void*,int);
extern void ball_damage_pushed(float,float,float,void*,void*,int,int,int,int);
extern void shock_bolt_impact_effects_us(void*,int,int);
extern float vec_length_us(void*);
extern int point_light_add_mp(void*,float,float,float,float,float);
extern int timer_tick_us(int*);
extern void light_remove(int),moby_remove_us(void*);
extern u8 *particle_spawn_flame(void*,void*,int,int,int,int,int,float,float,int,float);
extern void lightning_bolt_strands_update_us(void*),shock_bolt_draw_callback(void*);
extern void draw_callback_add(void(*)(void*),void*);

/* Steps a thrown projectile moby: places it at a joint of its parent, aims it at a target with a
 * curved control point, and on a ray hit deals damage via ball_damage_pushed, spawns flame
 * particles and starts a timer before removal. */
void shock_bolt_update_us(Obj *o) {
 vu0_v4 a,b,c,d,e,f; State *p=o->p; float angle,t; int i; u8 *r;
 vec_rotate_by_matrix_us(&a,D_001DC220_sda,o->parent+0xc0);
 moby_point_position_us(o->parent,3,&o->pos);
 vec_add_ba(&o->pos,&o->pos,&a); b=o->pos;
 gravity_up_at_mp(&o->pos,&c,1);
 d=o->pos; vec_sub_ba(&e,&p->target,&o->pos);
 vec_set_length_us(&e,&e,1.0f);
 angle=fast_atan2_us(p->target.x-o->pos.x,p->target.y-o->pos.y);
 if(angle<DEG_TO_RAD(90.0f)) angle=rand_range_mp_us(0,-DEG_TO_RAD(45.0f));else angle=rand_range_mp_us(0,DEG_TO_RAD(45.0f));
 *(vu0_q*)&p->control=*(vu0_q*)&o->pos;p->control.z-=D_001DC214_sda;
 vec_sub_ba(&p->control,&p->control,&o->pos);
 vec_rotate_axis_us(&p->control,&p->control,&e,angle);
 vec_add_ab(&p->control,&o->pos,&p->control);
 switch(o->state) {
 case 0:
 if(coll_line_us(&o->pos,&p->target,0,o->parent,0)) {
 *(vu0_q*)&f=coll_line_hit_point_us[0];
 ball_damage_pushed(1.5f,p->strength,1,o,&f,0x210001,1,1,0);
 if(!(*(Other **)((char *)coll_line_hit_point_us - 8)))shock_bolt_impact_effects_us(&f,15,0);
 else if((*(Other **)((char *)coll_line_hit_point_us - 8))->value)shock_bolt_impact_effects_us(&f,10,0);
 o->state=1;p->timer=D_001DC210_sda_0042C5E0;
 }else {o->state=1;p->timer=D_001DC210_sda_0042C5E0;}
 vec_sub_ba(&f,&p->target,&o->pos);t=vec_length_us(&f);vec_set_length_us(&f,&f,t*0.5f);
 vec_add_ba(&f,&o->pos,&f);
 p->handle=point_light_add_mp(&f,10,0,0.1f,0.1f,1);
 break;
 case 1:
 if(timer_tick_us(&p->timer)) {if(p->handle!=-1)light_remove(p->handle);moby_remove_us(o);return;}
 for(i=0;i<10;i++) {
 t=rand_range_mp_us(0.25f,0.4f)*210000.0f;
 r=particle_spawn_flame(&o->pos,&ranger_debris_pieces_us,2,0x804020,2,127,16,t,t,0,0);
 if(r)r[2]=*particle_texture_table_us->data;
 r=particle_spawn_flame(&o->pos,&ranger_debris_pieces_us,2,0xff8040,-1,127,16,t,t,0,0);
 if(r)r[2]=*particle_texture_table_us->data;
 }
 lightning_bolt_strands_update_us(o);draw_callback_add(shock_bolt_draw_callback,o);break;
 }
 if(o->pos.x<2 || o->pos.x>1021 || o->pos.y<2 || o->pos.y>1021 || o->pos.z<2 || o->pos.z>1021)moby_remove_us(o);
}
/* localdecomp:end func_L40_0042C5E0 */
