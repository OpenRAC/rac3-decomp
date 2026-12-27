#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
/* localdecomp:start func_L40_003EF758 */
extern float D_001DB684_sda;
__asm__(".extern D_001DB684_sda, 4");
extern int net_time_us[];
extern void vec_scale_us(void*,void*,float);
extern float vec_length_us(void*),fast_atan2_us(float,float);
extern void walker_follow_goal(void*,void*,float);

/* Moves a moby toward its target: sets its velocity to the xy vector to the target divided by a
 * step count from a timer, and, once moving, turns it toward the target with `walker_follow_goal`;
 * decrements a counter. */
void squad_bot_hop_velocity_us(struct Moby *m){
 struct SquadBotHopVelocityVars *v=m->pvar;
 vu0_v4 d;
 int n;
 float angle;
 vec_sub_ba(&d,&v->goal,&m->position);
 n=v->unk_2B4+(int)D_001DB684_sda-net_time_us[0];
 n=(int)(n*0.06f);
 d.z=0.0f;
 if(n<=0)n=0;
 ++n;
 vec_scale_us(&v->unk_110,&d,1.0f/n);
 if(vec_length_us(&v->unk_110)==0.0f){--v->timer;}
 else {
 angle=fast_atan2_us(v->goal.x-m->position.x,v->goal.y-m->position.y);
 if(n!=1){walker_follow_goal(m,&v->goal,angle);}
 else {walker_follow_goal(m,&v->goal,angle);}
 --v->timer;
 }
}
/* localdecomp:end func_L40_003EF758 */
