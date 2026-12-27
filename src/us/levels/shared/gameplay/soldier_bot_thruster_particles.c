#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "pvars/soldier_bot.h"
/* localdecomp:start func_L05_00359E80 */
static __inline__ void offset_direction_359E80(vu0_v4 *position, vu0_v4 *offset, vu0_v4 *target, vu0_v4 *source, vu0_v4 *direction) {
    vu0_q delta, sum;
    __asm__("lqc2 %0, %1" : "=j"(delta) : "m"(*offset));
    __asm__("lqc2 %0, %1" : "=j"(sum) : "m"(*position));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(sum) : "j"(delta));
    __asm__("lqc2 %0, %1" : "=j"(delta) : "m"(*source));
    __asm__("sqc2 %1, %0" : "=m"(*target) : "j"(delta));
    __asm__("sqc2 %1, %0" : "=m"(*position) : "j"(sum));
    __asm__("lqc2 %0, %2\n\tlqc2 %1, %3"
        : "=&j"(delta), "=&j"(sum) : "m"(*position), "m"(*target));
    __asm__("vsub.xyz %0, %1, %0" : "+j"(delta) : "j"(sum));
    __asm__("sqc2 %1, %0" : "=m"(*direction) : "j"(delta));
}
extern vu0_v4 D_L05_001E2700_00359E80[];
extern char D_001DD6B0_sda_00359E80[8],D_001DD690_sda[8];
__asm__(".extern D_001DD6B0_sda_00359E80, 8");
__asm__(".extern D_001DD690_sda, 8");
extern void moby_point_position_us(void *,int,void *),moby_joint_matrix_us(void *,int,void *),vec4_transform_us(void *,void *,void *),vec_set_length_us(void *,void *,float),vec_jitter_us(void *,float),vec_rotate_by_matrix_us(void *,void *,void *);
extern float rand_range_us(float,float);
extern int rand_below_us(int);
extern void particle_spawn_type_56(void *,void *,void *,int,int);

/* Spawns five particles at each of two attachment points of the moby, jittered and with a random
 * downward velocity rotated by the moby's matrix, using a random sprite kind. */
void soldier_bot_thruster_particles_us(struct Moby *moby) {
    vu0_v4 velocity={0,0,0,0}; vu0_v4 position; vu0_v4 matrix[4]; vu0_v4 transformed,direction,target;
    struct SoldierBotVars *data=moby->pvar; int i,j,a; void *scratch=&transformed;
    for(i=0;i<2;i++) {
        moby_point_position_us(&data->torso->bsphere,2,&position);
        moby_joint_matrix_us(&data->torso->bsphere,2,matrix);
        vec4_transform_us(scratch,(vu0_v4 *)D_001DD6B0_sda_00359E80+i,matrix);
        offset_direction_359E80(&position,&transformed,&target,&D_L05_001E2700_00359E80[0],&direction);
        vec_set_length_us(&direction,&direction,0.0f);
        vec_add_ab(&position,&position,&direction);
        for(j=4;j>=0;j--) {
            vec_jitter_us(&position,0.0f);
            velocity.x=rand_range_us(0.0f,0.0f)*0.016666668f;
            velocity.y=rand_range_us(0.0f,0.0f)*0.016666668f;
            velocity.z=rand_range_us(-15.0f,-16.0f)*0.016666668f;
            vec_rotate_by_matrix_us(&velocity,&velocity,moby->matrix);
            a=rand_below_us(2);
            particle_spawn_type_56(&position,&velocity,D_001DD690_sda,a,rand_below_us(3)-1);
        }
    }
}
/* localdecomp:end func_L05_00359E80 */
