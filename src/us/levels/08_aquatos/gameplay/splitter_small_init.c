#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"
#include "vu0.h"
/* localdecomp:start func_L08_0039EEF0 */
extern void mat3_from_euler_vu0_us(void*,void*);
extern float rand_angle_us(void);
extern void walker_set_params(void*,float,float,float,float);
extern void moby_set_state(void*,int,int);
extern void moby_anim_blend_us(void*,int,int,int);
extern void moby_sounds_stop(void*,int);
extern float raycast_down_height_us(float,void*,int,int);
extern int D_001D545C_sda_0039EEF0;
__asm__(".extern D_001D545C_sda_0039EEF0, 4");

/* Initialises a walker moby: stores its start position, clears rotation, sets walk tunables and a
 * random heading, then goes to state 3 (or state 10 when hit or already linked, dropping to the
 * ground height below). */
int splitter_small_init_us(struct Moby *m) {
struct SplitterSmallVars *p=m->pvar;
float f;
p->position=m->position;
if(!*(short *)&m->uid){p->moby_index=-1;p->moby_index2=-1;}
m->parent=0;
*(int *)&m->rotation.x=0;*(int *)&m->rotation.y=0;
mat3_from_euler_vu0_us(m->matrix,&m->rotation);
p->phase=rand_angle_us();
p->walker.clearance=0.25f;p->walker.radius=0.4f;p->walker.step_up=1.25f;p->walker.step_down=1.5f;
p->walker.max_slope=DEG_TO_RAD(80.0f);p->walker.turn_limit=DEG_TO_RAD(20.0f);p->walker.gravity=0.00272222236f;
walker_set_params(m,0.00444444455f,0.0666666701f,DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME,DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
p->damage.look_distance=20;p->damage.look_height=14;
if(!p->damage.max_health){p->damage.max_health=1;p->damage.health=1.0f;}
if(!p->damage.damage){p->damage.damage=3;p->damage.damage2=3;p->damage.damage3=3;}
p->damage.aim_height=0.25f;
p->damage.hit_sound=1;p->damage.suckable=1;p->damage.riftable=1;p->damage.life_state=1;
moby_set_state(m,3,0);
if(m->cur_seq!=1)moby_anim_blend_us(m,1,0,0);
if((p->moby_index!=-1 || p->moby_index2!=-1) && D_001D545C_sda_0039EEF0!=8) {
moby_set_state(m,10,4);
m->mode_flags=(m->mode_flags|0x41)&0xefff;
m->collision=0;
moby_sounds_stop(m,1);
}else if(p->unk_1C4==1){
f=raycast_down_height_us(0.5f,&m->position,0,0);
if(m->position.z-f>3.0f) f=m->position.z;
m->position.z=f-1.0f;
m->mode_flags=(m->mode_flags|0x41)&0xefff;
m->collision=0;
moby_sounds_stop(m,1);
}
return 0;
}
/* localdecomp:end func_L08_0039EEF0 */
