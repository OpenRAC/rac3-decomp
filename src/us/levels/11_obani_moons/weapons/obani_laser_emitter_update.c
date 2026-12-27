#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/pad.h"

/* localdecomp:start func_L11_0034FE68 */
typedef struct {
    /* 0x000 */ char pad[0x100];
    /* 0x100 */ Vec4f target;
    /* 0x110 */ int unk_110;
    /* 0x114 */ int active;
    /* 0x118 */ int index;
    /* 0x11C */ int other;
    /* 0x120 */ int trigger;
} ObaniLaserEmitterVars;
typedef struct {
    /* 0x00 */ char pad[0x30];
    /* 0x30 */ Vec4f pos;
    /* 0x40 */ char rest[0x40];
} ObaniLaserCuboidView;
typedef struct {
    /* 0x00 */ char pad[0x10];
    /* 0x10 */ Vec4f pos;
    /* 0x20 */ char rest[0xe0];
} ObaniLaserMobySlot;
extern ObaniLaserCuboidView *D_001DEF00_sda;
extern ObaniLaserMobySlot *D_001DEE1C_sda;
extern struct Pad *hero_pad_us;
extern char obani_laser_beam_draw_callback_us[],obani_refractor_glow_draw_callback_us[];
extern float fast_cos_us(float),fast_sin_us(float),fast_atan2_us(float,float);
extern void moby_set_state(void *,int,int);
extern void draw_callback2_add(void *,void *);
extern int moby_is_triggered(void *),pad_pressed_within(int,int,int,int);
extern void moby_set_triggered(void *,int);

/* Steps a pad-triggered moby: in state 0 picks its target point and heading (from its index or a
 * placed point, else 100 units ahead) and sets state 1; later queues draw callbacks, and activates
 * when hit or when both pad buttons are pressed. */
void obani_laser_emitter_update_us(struct Moby *m) {
    ObaniLaserEmitterVars *p=m->pvar;
    if (m->state==0) {
        if (p->index==-1) {
            if (p->other==-1) {
                p->target.x=fast_cos_us(m->rotation.z)*100.0f;
                p->target.y=fast_sin_us(m->rotation.z)*100.0f;
                p->target.z=0;
                __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%2\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0"
                    : "=m"(p->target) : "m"(p->target),"m"(m->position) : "vf1","vf2");
            } else {
                m->rotation.z=fast_atan2_us(D_001DEE1C_sda[p->other].pos.x-m->position.x,D_001DEE1C_sda[p->other].pos.y-m->position.y);
                *(vu0_q *)&p->target=*(vu0_q *)&D_001DEE1C_sda[p->other].pos;
            }
        } else {
            m->rotation.z=fast_atan2_us(D_001DEF00_sda[p->index].pos.x-m->position.x,D_001DEF00_sda[p->index].pos.y-m->position.y);
            *(vu0_q *)&p->target=*(vu0_q *)&D_001DEF00_sda[p->index].pos;
        }
        moby_set_state(m,1,-1);
    } else if (p->active) {
        draw_callback2_add(obani_laser_beam_draw_callback_us,m);
        if (hero_pad_us->raw_held&0x20) draw_callback2_add(obani_refractor_glow_draw_callback_us,m);
    } else if (moby_is_triggered(m) || (pad_pressed_within(1,60,0,0) && pad_pressed_within(2,60,0,0))) {
        p->active=1;
        if (p->trigger!=-1) moby_set_triggered(&D_001DEE1C_sda[p->trigger],1);
    }
}
/* localdecomp:end func_L11_0034FE68 */
