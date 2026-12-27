#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_draco.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "vu0.h"
/* localdecomp:start func_L21_003AF360 */
extern void moby_remove_us(void *);
extern void vec_scale_us(void *,void *,float);
extern void damage_info_fill_unpushed(void *,void *,int,float);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern int coll_line_us(void *,void *,int,void *,void *);
extern u8 *coll_hit_moby_obani_draco_us[];
extern void obani_shot_emit_trail_us(void *);
extern void explosion_spawn_us(void *,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,float,float,float,float);

/* Moves a projectile moby along its heading, removing it after 300 frames; checks coll_line along
 * the step and on a hit sets the struck moby's state to 4 (class 0x186D), spawns an impact effect
 * and removes the projectile. */
void obani_bullet_update_us(struct Moby *obj) {
    vu0_v4 old; u8 loc[0x30];
    vu0_v4 *op;
    struct ObaniBulletVars *v=obj->pvar;
    int hit;
    struct LaserRecord *owner;
    if (++v->age>300) {moby_remove_us(obj);return;}
    op=&old; old=obj->position;
    v->dir=obj->matrix[0];
    vec_scale_us(&v->dir,&v->dir,v->unk_28);
    vec_add_ba(&obj->position,&v->dir,&obj->position);
    damage_info_fill_unpushed(&loc,obj,0x10001,v->damage);
    owner=(struct LaserRecord *)obj->parent;
    moby_list_coll_on();
    hit=coll_line_us(op,&obj->position,16,owner,&loc);
    if(hit && coll_hit_moby_obani_draco_us[0] && ((struct Moby *)coll_hit_moby_obani_draco_us[0])->oclass==0x186d &&
       coll_hit_moby_obani_draco_us[0][0x20]!=2 && coll_hit_moby_obani_draco_us[0][0x20]!=5)
        coll_hit_moby_obani_draco_us[0][0x20]=4;
    moby_list_coll_off();
    if(hit) {
        explosion_spawn_us(&obj->position,0,0,5,0,5,5,0,0,0,0,0,0,0,0,0,0xffde5ced,0xffe01fc8,0x407fff,0x20ff,0x8fff,0x3064ff,0x7f60a0ff,0x280000ff,0x3064ff,0,0.75f,0.0f,0.0f,0.0f);
        moby_remove_us(obj);
    } else obani_shot_emit_trail_us(obj);
}
/* localdecomp:end func_L21_003AF360 */
