#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"
/* localdecomp:start func_L01_002F9F48 */
#include "vu0.h"
extern struct CollResult coll_result_us[];
extern u8 *hero_moby[];
extern s32 D_L01_001D9EA0;
/* One frame of a bomb under water: moves it, releases bubbles and tests for a hit. A hit or the
   fuse running out explodes it, with the underwater explosion once it has been under for 20
   frames or more. */
void bomb_update_underwater_us(struct Moby *obj) {
    extern void gravity_direction_us(void *,void *,s32);
    extern void vec_scale_us(f32 *,f32 *,f32);
    extern void moby_emit_bubbles_us(struct Moby *);
    extern void set_vector_length_xy_us(void *,void *,f32);
    extern s32 coll_line_us(void *,void *,s32,void *,void *);
    extern void vec_reflect(void *,void *,void *);
    extern void vec_set_length_us(void *,void *,f32);
    extern s32 timer_tick_us(s32 *);
    extern void projectile_curve_release(s32);
    extern void bomb_explode_us(struct Moby *,void *,void *);
    extern void bomb_explode_underwater_us(struct Moby *,void *,void *);
    vu0_v4 reflected = {0,0,0,0};
    vu0_v4 normal = {0,0,0,0};
    vu0_v4 previous;
    vu0_v4 ground;
    BombUnderwaterDamageRecord hit;
    struct BombVars *vars = obj->pvar;
    previous=obj->position;
    reflected.z=0.0333333351f;
    normal.z=1.0f;
    vec_add_ab(&obj->position,&obj->position,vars);
    gravity_direction_us(&obj->position,&ground,0);
    vec_scale_us((f32 *)&ground,(f32 *)&ground,0.000305555586f);
    moby_emit_bubbles_us(obj);
    hit.owner=obj;
    hit.flags=0x1030000;
    if (vars->countdown<290) {
        hit.flags=0x1030001;
    }
    hit.scale=1;
    hit.active=1;
    hit.vector=vars->velocity;
    set_vector_length_xy_us(&hit.vector,&hit.vector,1.0f);
    hit.type=2;
    hit.vector.w=5627.9248046875f;
    hit.kind=obj->oclass;
    hit.vector.z=1;
    hit.enabled=1;
    (vars->landed)++;
    if (coll_line_us(&previous,&obj->position,16,obj,&hit)) {
        if(coll_result_us->moby) {
            if ((coll_result_us->moby==hero_moby[0] || ((struct Moby *)coll_result_us->moby)->oclass==0xC0) && vars->countdown>=290) goto done;
            if ((s32)((struct Moby *)coll_result_us->moby)->update==D_L01_001D9EA0 && ((struct Moby *)coll_result_us->moby)->oclass!=0x336) goto done;
            obj->class_byte=1;
            obj->position=coll_result_us->pos;
            vec_reflect(&reflected,vars,&coll_result_us->normal);
            vec_set_length_us(&reflected,&reflected,0.0333333351f);
            vec_set_length_us(&normal,&coll_result_us->normal,1.0f);
        } else if (coll_result_us->surface>0) {
            obj->class_byte=1;
            obj->position=coll_result_us->pos;
            vec_reflect(&reflected,vars,&coll_result_us->normal);
            vec_set_length_us(&reflected,&reflected,0.0333333351f);
            vec_set_length_us(&normal,&coll_result_us->normal,1.0f);
        }
    } else if(timer_tick_us(&vars->countdown)) {
        obj->class_byte=1;
        vec_add_ab(&reflected,&reflected,vars);
    }
done:
    if (obj->class_byte) {
        projectile_curve_release(vars->shadow);
        if (vars->landed<20) {
            bomb_explode_us(obj,&reflected,&normal);
        }
        else {
            bomb_explode_underwater_us(obj,&reflected,&normal);
        }
    }
}
/* localdecomp:end func_L01_002F9F48 */
