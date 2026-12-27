#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/hero.h"
#include "structs/moby.h"

extern s32 timer_tick_short_us(void *);
#include "vu0.h"

/* localdecomp:start func_L07_003B8508 */
extern struct Hero hero_us;
/* Update of a collapsing platform: once placed, it waits for the hero to stand on it, shakes for
   a set time, then falls and returns to its original place. Its controller's cuboid flag must be
   set for it to run. */
void collapsing_platform_update_us(struct Moby *obj) {
    extern s32 arena_controller_hero_in_area(s32,s32);
    extern void moby_set_state(struct Moby *,s32,s32);
    extern void moby_play_sound_us(s32,s32,struct Moby *);
    extern s32 moby_state_entered(struct Moby *);
    extern void vec_random_direction_length(void *,f32,f32);
    extern void collapsing_platform_return(struct Moby *);
    struct CollapsingPlatformL07Vars *s=obj->pvar;
    vu0_v4 offset;
    if (obj->state!=0 && s->other!=0) {
        if (!arena_controller_hero_in_area(s->other,s->index)) return;
    }
    switch(obj->state) {
    case 0:
        obj->update_dist=255;
        obj->draw_dist=64;
        obj->in_view=0;
        s->other=0;
        s->index=-1;
        moby_set_state(obj,1,-1);
        break;
    case 1:
        if(s->index!=-1) moby_set_state(obj,2,-1);
        break;
    case 2:
        if(hero_us.ground_moby==obj && hero_us.ground_frames>=2) {
            moby_play_sound_us(0,0,obj);
            moby_set_state(obj,3,-1);
        }
        break;
    case 3:
        if(moby_state_entered(obj)) s->timer=s->delay;
        if(timer_tick_short_us(&s->timer)) {
            moby_set_state(obj,4,-1);
        } else if(s->toggle) {
            s->saved=obj->position;
            vec_random_direction_length(&offset,0.0f,0.1f);
            __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%2\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "=m"(obj->position) : "m"(obj->position),"m"(offset) : "vf1","vf2");
            s->toggle=0;
        } else {
            obj->position=s->saved;
            s->toggle=1;
        }
        break;
    case 4:
        if(moby_state_entered(obj)) {
            s->flags&=~1;
            obj->position=s->saved;
            s->toggle=1;
        }
        s->unk_A0.z+=0.0027777778f;
        obj->position.z-=s->unk_A0.z;
        if(obj->position.z<200.0f) collapsing_platform_return(obj);
        break;
    case 5:
        break;
    }
}
/* localdecomp:end func_L07_003B8508 */
