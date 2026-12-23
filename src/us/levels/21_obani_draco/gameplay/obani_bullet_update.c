#include "common.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
/* localdecomp:start func_L21_003AF360 */
extern void func_003BD360(void *);
extern void func_003886E8(void *,void *,float);
extern void damage_info_fill_unpushed(void *,void *,int,float);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern int func_003CE740(void *,void *,int,void *,void *);
extern u8 *coll_hit_moby_obani_draco_us[];
extern void obani_shot_emit_trail_us(void *);
extern void func_L01_0032FE90(void *,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,float,float,float,float);

/* Moves a projectile moby along its heading, removing it after 300 frames; checks coll_line along
 * the step and on a hit sets the struck moby's state to 4 (class 0x186D), spawns an impact effect
 * and removes the projectile. */
void obani_bullet_update(u8 *obj) {
    vu0_v4 old; u8 loc[0x30];
    vu0_v4 *op;
    u8 *v=*(u8 **)(obj+0x68);
    int hit;
    u8 *owner;
    if (++*(int *)(v+0x2c)>300) {func_003BD360(obj);return;}
    op=&old; old=*(vu0_v4 *)(obj+0x10);
    *(vu0_v4 *)(v+0x10)=*(vu0_v4 *)(obj+0xc0);
    func_003886E8(v+0x10,v+0x10,*(float *)(v+0x28));
    vec_add_ba(obj+0x10,v+0x10,obj+0x10);
    damage_info_fill_unpushed(&loc,obj,0x10001,*(float *)(v+0x24));
    owner=*(u8 **)(obj+0xb8);
    moby_list_coll_on();
    hit=func_003CE740(op,obj+0x10,16,owner,&loc);
    if(hit && coll_hit_moby_obani_draco_us[0] && *(short *)(coll_hit_moby_obani_draco_us[0]+0xaa)==0x186d &&
       coll_hit_moby_obani_draco_us[0][0x20]!=2 && coll_hit_moby_obani_draco_us[0][0x20]!=5)
        coll_hit_moby_obani_draco_us[0][0x20]=4;
    moby_list_coll_off();
    if(hit) {
        func_L01_0032FE90(obj+0x10,0,0,5,0,5,5,0,0,0,0,0,0,0,0,0,0xffde5ced,0xffe01fc8,0x407fff,0x20ff,0x8fff,0x3064ff,0x7f60a0ff,0x280000ff,0x3064ff,0,0.75f,0.0f,0.0f,0.0f);
        func_003BD360(obj);
    } else obani_shot_emit_trail_us(obj);
}
/* localdecomp:end func_L21_003AF360 */
