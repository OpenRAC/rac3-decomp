#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
/* localdecomp:start func_L39_00551720 */
typedef struct {
    /* 0x00 */ float pos[4];
    /* 0x10 */ float last[4];
    /* 0x20 */ float now[4];
    /* 0x30 */ char pad[32];
    /* 0x50 */ short active;
    /* 0x52 */ short timer;
    /* 0x54 */ float phase1;
    /* 0x58 */ float phase2;
    /* 0x5C */ int pad2;
} S87d;
extern S87d D_L39_003C1120[];
extern int timer_tick_short_us(short *);
extern float vec_distance_us(void *,void *);
extern void vec_set_length_us(void *,void *,float);
extern void clamp_vector_length(void *,void *,float);

/* Updates a moving trail: advances two phase values, moves the trail head toward the moby's
 * position, and returns 1 while active, 0 when inactive or its timer runs out. */
int sniper_beam_update_mp_us(struct Moby *m) {
    float v[4];
    u8 *t=m->pvar;
    S87d *s=&D_L39_003C1120[t[0x3A]];
    float d,old;
    if(!s->active)return 0;
    if(timer_tick_short_us(&s->timer)) {s->active=0;return 0;}
    *(vu0_q *)s->now=*(vu0_q *)&m->position;
    d=vec_distance_us(s,s->now);
    old=vec_distance_us(s,s->last);
    if(d<old) {
        *(vu0_q *)s->last=*(vu0_q *)&m->position;
        old=0;
    } else old=d-old;
    s->phase1+=0.05f;
    if(s->phase1>=4)s->phase1-=4;
    s->phase2+=0.075f;
    if(s->phase2>=4)s->phase2-=4;
    vec_set_length_us(v,t,0.26666668f);
    clamp_vector_length(v,v,d);
    vec_add_ba(s,s,v);
    clamp_vector_length(v,v,old);
    vec_add_ab(s->last,s->last,v);
    return 1;
}
/* localdecomp:end func_L39_00551720 */
