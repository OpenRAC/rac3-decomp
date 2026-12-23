#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_003B9DF8 (src/levels/07_annihilation_nation/L07_003B9A90.c) */
extern s32 func_003883C8(void *);
#include "vu0.h"

/* localdecomp:start func_L07_003B8508 */
typedef struct { u8 pad[0x6C]; s32 flags,index,other; u8 toggle,delay; s16 timer; u8 pad7C[0x14]; vu0_q saved; vu0_v4 motion; } CollapsingPlatformVars;
typedef struct { u8 pad[0x35C]; u8 *object; s32 mode; } CollapsingPlatformHero;
extern CollapsingPlatformHero hero_us;
void collapsing_platform_update_us(u8 *obj) {
    extern s32 arena_controller_hero_in_area(s32,s32);
    extern void moby_set_state(u8 *,s32,s32);
    extern void func_0039FE80(s32,s32,u8 *);
    extern s32 moby_state_entered(u8 *);
    extern void vec_random_direction_length(void *,f32,f32);
    extern void collapsing_platform_return(u8 *);
    CollapsingPlatformVars *s=*(CollapsingPlatformVars **)(obj+0x68);
    vu0_v4 offset;
    if (obj[0x20]!=0 && s->other!=0) {
        if (!arena_controller_hero_in_area(s->other,s->index)) return;
    }
    switch(obj[0x20]) {
    case 0:
        obj[0x30]=255;
        *(s16 *)(obj+0x32)=64;
        obj[0x31]=0;
        s->other=0;
        s->index=-1;
        moby_set_state(obj,1,-1);
        break;
    case 1:
        if(s->index!=-1) moby_set_state(obj,2,-1);
        break;
    case 2:
        if(hero_us.object==obj && hero_us.mode>=2) {
            func_0039FE80(0,0,obj);
            moby_set_state(obj,3,-1);
        }
        break;
    case 3:
        if(moby_state_entered(obj)) s->timer=s->delay;
        if(func_003883C8(&s->timer)) {
            moby_set_state(obj,4,-1);
        } else if(s->toggle) {
            s->saved=*(vu0_q *)(obj+0x10);
            vec_random_direction_length(&offset,0.0f,0.1f);
            __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%2\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "=m"(*(vu0_v4 *)(obj+0x10)) : "m"(*(vu0_v4 *)(obj+0x10)),"m"(offset) : "vf1","vf2");
            s->toggle=0;
        } else {
            *(vu0_q *)(obj+0x10)=s->saved;
            s->toggle=1;
        }
        break;
    case 4:
        if(moby_state_entered(obj)) {
            s->flags&=~1;
            *(vu0_q *)(obj+0x10)=s->saved;
            s->toggle=1;
        }
        s->motion.z+=0.0027777778f;
        *(f32 *)(obj+0x18)-=s->motion.z;
        if(*(f32 *)(obj+0x18)<200.0f) collapsing_platform_return(obj);
        break;
    case 5:
        break;
    }
}
/* localdecomp:end func_L07_003B8508 */
