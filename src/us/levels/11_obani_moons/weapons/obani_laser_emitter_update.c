#include "common.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L11_0034FE68 */
typedef int Q_34FE68 __attribute__((mode(TI)));
typedef struct { float x,y,z,w; } ObaniLaserVec;
typedef struct { char pad[0x100]; ObaniLaserVec target; int p110,active,index,other,trigger; } ObaniLaserEmitterVars;
typedef struct { char p0[0x10]; ObaniLaserVec pos; unsigned char state; char p21[0x47]; ObaniLaserEmitterVars *p; char p6c[0x8c]; float angle; } ObaniLaserEmitterMoby;
typedef struct { char pad[0x30]; ObaniLaserVec pos; char rest[0x40]; } ObaniLaserCuboidView;
typedef struct { char pad[0x10]; ObaniLaserVec pos; char rest[0xe0]; } ObaniLaserMobySlot;
extern ObaniLaserCuboidView *D_001DEF00_sda;
extern ObaniLaserMobySlot *D_001DEE1C_sda;
extern char *hero_pad_us;
extern char obani_laser_beam_draw_callback_us[],obani_refractor_glow_draw_callback_us[];
extern float func_00388960(float),func_00388978(float),func_00388A28(float,float);
extern void moby_set_state(void *,int,int);
extern void draw_callback2_add(void *,void *);
extern int moby_is_triggered(void *),pad_pressed_within(int,int,int,int);
extern void moby_set_triggered(void *,int);

/* Steps a pad-triggered moby: in state 0 picks its target point and heading (from its index or a
 * placed point, else 100 units ahead) and sets state 1; later queues draw callbacks, and activates
 * when hit or when both pad buttons are pressed. */
void obani_laser_emitter_update_us(ObaniLaserEmitterMoby *m) {
    ObaniLaserEmitterVars *p=m->p;
    if (m->state==0) {
        if (p->index==-1) {
            if (p->other==-1) {
                p->target.x=func_00388960(m->angle)*100.0f;
                p->target.y=func_00388978(m->angle)*100.0f;
                p->target.z=0;
                __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%2\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0"
                    : "=m"(p->target) : "m"(p->target),"m"(m->pos) : "vf1","vf2");
            } else {
                m->angle=func_00388A28(D_001DEE1C_sda[p->other].pos.x-m->pos.x,D_001DEE1C_sda[p->other].pos.y-m->pos.y);
                *(Q_34FE68 *)&p->target=*(Q_34FE68 *)&D_001DEE1C_sda[p->other].pos;
            }
        } else {
            m->angle=func_00388A28(D_001DEF00_sda[p->index].pos.x-m->pos.x,D_001DEF00_sda[p->index].pos.y-m->pos.y);
            *(Q_34FE68 *)&p->target=*(Q_34FE68 *)&D_001DEF00_sda[p->index].pos;
        }
        moby_set_state(m,1,-1);
    } else if (p->active) {
        draw_callback2_add(obani_laser_beam_draw_callback_us,m);
        if (*(int *)(hero_pad_us+0x1b0)&0x20) draw_callback2_add(obani_refractor_glow_draw_callback_us,m);
    } else if (moby_is_triggered(m) || (pad_pressed_within(1,60,0,0) && pad_pressed_within(2,60,0,0))) {
        p->active=1;
        if (p->trigger!=-1) moby_set_triggered(&D_001DEE1C_sda[p->trigger],1);
    }
}
/* localdecomp:end func_L11_0034FE68 */
