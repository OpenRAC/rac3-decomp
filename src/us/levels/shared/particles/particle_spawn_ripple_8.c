#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
/* localdecomp:start func_L01_00469928 */
typedef struct {vu0_v4 velocity; f32 r,g,b,a;} CoolingSparkData;
typedef struct {u32 f0,color;u8 life,p9;s16 time;f32 value;vu0_v4 position; CoolingSparkData vars;} CoolingSparkParticle;
extern vu0_v4 coll_hit_point_us_l01;
extern s32 func_003CE740(void *,void *,s32,void *,s32);
extern s32 func_003883C8(s16 *);
extern void func_003C7CE0(void *);
extern u32 colour_from_floats(f32,f32,f32,f32);

/* Updates a falling spark particle: moves it by its velocity with a coll_line wall check, applies
 * gravity, fades its colour channels each frame, and frees it with particle_free when its life,
 * timer or size runs out. */
void particle_cooling_spark_update_us(CoolingSparkParticle *o) {
    vu0_v4 position;
    CoolingSparkData *v;
    if(o) {
        v=&o->vars;
        v->a+=0.0f;
        o->value+=-100.0f;
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(position) : "m"(o->position),"m"(v->velocity));
        if(v->velocity.x!=0.0f || v->velocity.y!=0.0f || v->velocity.z!=0.0f) {
            if(func_003CE740(&o->position,&position,2,o,0)) {
                o->position=coll_hit_point_us_l01;
                qzero(&v->velocity);
                o->value+=o->value;
            } else {
                o->position=position;
                if(v->velocity.w!=0.0f) v->velocity.z+=v->velocity.w;
                else v->velocity.z+=-0.0063f;
            }
        }
        if(v->a<=0.0f || func_003883C8(&o->time) || o->value<0.0f || position.x<0.01f || position.y<0.01f || position.z<0.01f) {
            func_003C7CE0(o);
            return;
        }
        v->r+=-0.01f;
        if(v->r<0.0f) v->r=0.0f;
        v->g+=-0.03001f;
        if(v->g<0.0f) v->g=0.0f;
        v->b+=-0.05f;
        if(v->b<0.0f) v->b=0.0f;
        v->a+=0.0f;
        if(v->a<0.0f) v->a=0.0f;
        o->color=colour_from_floats(v->r,v->g,v->b,v->a);
        o->life--;
    }
}
/* localdecomp:end func_L01_00469928 */
