#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
extern void vec_scale_us(f32 *, f32 *, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern struct Hero hero_us;
#include "vu0.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L01_0034DAA0 */
#include "vu0.h"
#include "structs/hero.h"
extern f32 hero_rotation_us[];
extern s32 lightning_bolt_life_ticks_us;
extern s32 lightning_bolt_next_slot_us;
extern s32 lightning_bolt_colour_us;
extern u8 lightning_bolt_short_lines_us[][160];
extern u8 lightning_bolt_long_lines_us[][320];
extern vu0_v4 coll_hit_point_us_l01;


__asm__(".extern D_L01_001DD48C, 4");
__asm__(".extern D_L01_001DD438, 4");
__asm__(".extern D_L01_001DD43C, 4");
/* Spawns a lightning bolt moby that strikes target, ending at end_point (the target's position if
   that is zero) and starting at a point on parent or just above the hero; the end is pulled in to
   the first surface in the way. Returns the moby, or 0 if none is free. */
struct LightningBoltObject *lightning_bolt_spawn_us(struct Moby *owner,s32 unused,vu0_q *direction,struct Moby *parent,s32 joint)
{
    extern struct LightningBoltObject *moby_spawn_us(s32,s32);
    extern void mat3_from_euler_vu0_us(void *,void *);
    extern void moby_point_position_us(void *,s32,void *);
    extern void vec_scale_us(f32 *,f32 *,f32);
    extern s32 coll_line_us(void *,void *,s32,void *,s32);
    extern void vec_set_length_us(void *,void *,f32);
    extern void lightning_bolt_init_us(char *);
    vu0_v4 saved;
    vu0_v4 *savedp=&saved;
    s32 slot;
    vu0_v4 v;
    struct LightningBoltObject *m;
    struct LightningBoltRecord *p;
    *(vu0_q *)savedp=*direction;
    m=moby_spawn_us(4501,128);
    if(m) {
        m->state=1;
        m->update_dist=255;
        p=m->pvar;
        p->unk_1E=(lightning_bolt_life_ticks_us);
        p->unk_18=-1;
        mat3_from_euler_vu0_us((u8 *)m+0xC0,hero_rotation_us);
        slot=lightning_bolt_next_slot_us;
        { u8 *a=lightning_bolt_short_lines_us[slot];
          u8 *b=lightning_bolt_long_lines_us[slot];
          p->unk_00=a;
          p->unk_04=b; }
        if((u32)slot>=4)lightning_bolt_next_slot_us=0;
        lightning_bolt_next_slot_us=(lightning_bolt_next_slot_us+1)%4;
        p->owner=owner;
        if(parent) {
            if(parent->oclass==6251) p->unk_24=0x800530;
            else p->unk_24=lightning_bolt_colour_us;
        } else p->unk_24=lightning_bolt_colour_us;
        p->unk_30=*savedp;
        if(parent && (parent->oclass==6222 || parent->oclass==6253)) {
            p->parent=parent;
            p->joint=joint;
            moby_point_position_us(parent,joint,&m->position);
        } else if(parent && parent->oclass==6251) {
            p->parent=parent;
            m->position=parent->position;
        } else {
            vec_scale_us(&v,(f32 *)((u8 *)hero_us.body_moby+0xE0),0.75f);
            vec_add_ab(&m->position, &(hero_us.pos), &v);
        }
        if(p->unk_30.x==0 && p->unk_30.y==0 && p->unk_30.z==0)
            *(vu0_q *)&p->unk_30=*(vu0_q *)&((struct Moby *)p->owner)->position;
        if(coll_line_us(&m->position,&p->unk_30,16,hero_us.body_moby,0)) {
            vec_sub_ab(&v, &m->position, &coll_hit_point_us_l01);
            vec_set_length_us(&v,&v,0.2f);
            vec_add_ab(&p->unk_30, &coll_hit_point_us_l01, &v);
        }
        lightning_bolt_init_us((char *)m);
    }
    return m;
}
/* localdecomp:end func_L01_0034DAA0 */
