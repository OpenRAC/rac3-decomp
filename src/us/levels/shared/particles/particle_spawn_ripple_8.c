#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "vu0.h"
/* localdecomp:start func_L01_00469928 */
extern vu0_v4 coll_hit_point_us_l01;
extern s32 coll_line_us(void *,void *,s32,void *,s32);
extern s32 timer_tick_short_us(s16 *);
extern void particle_free_us(void *);
extern u32 colour_from_floats(f32,f32,f32,f32);

/* Updates a falling spark particle: moves it by its velocity with a coll_line wall check, applies
 * gravity, fades its colour channels each frame, and frees it with particle_free when its life,
 * timer or size runs out. */
void particle_cooling_spark_update_us(Particle *particle) {
    vu0_v4 position;
    CoolingSparkData *data;
    if(particle) {
        data=&particle->data.cooling_spark;
        data->alpha+=0.0f;
        particle->size+=-100.0f;
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(position) : "m"(particle->position),"m"(data->velocity));
        if(data->velocity.x!=0.0f || data->velocity.y!=0.0f || data->velocity.z!=0.0f) {
            if(coll_line_us(&particle->position,&position,2,particle,0)) {
                particle->position=coll_hit_point_us_l01;
                qzero(&data->velocity);
                particle->size+=particle->size;
            } else {
                particle->position=position;
                if(data->velocity.w!=0.0f) data->velocity.z+=data->velocity.w;
                else data->velocity.z+=-0.0063f;
            }
        }
        if(data->alpha<=0.0f || timer_tick_short_us(&particle->timer) || particle->size<0.0f || position.x<0.01f || position.y<0.01f || position.z<0.01f) {
            particle_free_us(particle);
            return;
        }
        data->red+=-0.01f;
        if(data->red<0.0f) data->red=0.0f;
        data->green+=-0.03001f;
        if(data->green<0.0f) data->green=0.0f;
        data->blue+=-0.05f;
        if(data->blue<0.0f) data->blue=0.0f;
        data->alpha+=0.0f;
        if(data->alpha<0.0f) data->alpha=0.0f;
        particle->color=colour_from_floats(data->red,data->green,data->blue,data->alpha);
        particle->spin--;
    }
}
/* localdecomp:end func_L01_00469928 */
