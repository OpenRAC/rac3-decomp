#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

#include "vu0.h"
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_003DD390;
#include "vu0.h"

/* localdecomp:start func_L01_003DD390 */
extern s32 ryno_sun_ray_texture_us;
__asm__(".extern D_L01_001DF590, 4");
/* Spawns the RY3NO's V5 sun (class 0x1DF6) at position, turned toward the camera, and creates its
   24 rays. Returns the sun, or 0. */
struct Moby *ryno_sun_spawn_us(vu0_q *position) {
    extern struct Moby *moby_spawn_us(s32,s32);
    extern void vec_set_length_us(void *,void *,f32);
    extern void gravity_direction_us(void *,void *,s32);
    extern void vec3_cross_us(void *,void *,void *);
    extern void ryno_sun_ray_init(void *,void *,f32,f32,f32,s32,u32,u32,f32,s32,s32);
    vu0_v4 direction;
    vu0_v4 normal;
    struct Moby *obj=moby_spawn_us(0x1df6,128);
    struct RynoSunVars *vars;
    s32 i;
    if(obj) {
        obj->update_dist=255;
        obj->draw_dist=255;
        obj->state=0;
        *(vu0_q *)&obj->position=*position;
        vars=obj->pvar;
        obj->position.w=1.0f;
        vec_sub_ba(&direction,&D_L01_001E2A40_003DD390,&obj->position);
        vec_set_length_us(&direction,&direction,1.0f);
        gravity_direction_us(&obj->position,&normal,1);
        obj->matrix[0]=direction;
        vec3_cross_us(&obj->matrix[1],obj->matrix,&normal);
        vec_set_length_us(&obj->matrix[1],&obj->matrix[1],1.0f);
        vec3_cross_us(&obj->matrix[2],&obj->matrix[1],obj->matrix);
        obj->matrix[0].w=obj->matrix[1].w=obj->matrix[2].w=0.0f;
        vars->timer_8=64;
        vars->timer_10=30;
        vars->unk_0C=-1;
        vars->unk_14=0;
        obj->state=1;
        vars->unk_18=-1;
        vars->unk_28=0;
        for(i=0;i<24;i++) {
            ryno_sun_ray_init(obj,&obj->position,0.03490658476948738f,0.3f,1.1f,ryno_sun_ray_texture_us,0x204080ff,0x204080ff,4.0f,255,255);
        }
    }
    return obj;
}
/* localdecomp:end func_L01_003DD390 */
