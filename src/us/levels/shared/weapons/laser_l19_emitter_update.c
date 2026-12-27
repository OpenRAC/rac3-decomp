#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/sound.h"
/* localdecomp:start func_L19_003AC268 */
typedef struct {
    /* 0x00 */ u8 pad[0x30];
    /* 0x30 */ vu0_q pos;
    /* 0x40 */ u8 tail[0x40];
} Rec;
extern Rec *D_L19_001DF800_003AC268;
extern u8 sound_slots_base_us[];
extern void moby_set_state(void *,int,int);
extern void laser_emitter_move(void *);
extern void laser_emitter_beam_us(void *);
extern int moby_state_entered(void *);
extern void sound_stop_us(int);

/* Per-frame state machine for a moby that moves between two table positions: state 0 sets it up,
 * states 1 and 3 call the move helpers (3 counts down a repeat counter), state 2 stops its sound
 * when its animation ends. */
void laser_l19_emitter_update_us(struct Moby *o) {
 struct LaserEmitterVars *p=o->pvar; int i;
 switch(o->state) {
 case 0:
 *(vu0_q *)&o->position=D_L19_001DF800_003AC268[p->cuboid_index].pos;
 *(vu0_q *)&p->handle=D_L19_001DF800_003AC268[p->cuboid_index2].pos;
 if (p->relay<10) p->relay=(int)((float)p->relay*60.0f);
 if(abs_asm(p->timer2)<10) p->timer2=(int)((float)p->timer2*60.0f);
 p->timer=0; p->receiver_8=-1; p->progress=0; o->collision=0;
 moby_set_state(o,1,-1); break;
 case 1: laser_emitter_move(o);laser_emitter_beam_us(o); break;
 case 2:
 if(moby_state_entered(o)) {
 i=p->receiver_8;
 if(i!=-1) {struct SoundSlot *slot=(struct SoundSlot *)(sound_slots_base_us+(i<<7)); if(slot->owner==o && slot->state)sound_stop_us(i);}
 p->receiver_8=-1;
 } break;
 case 3: {
 float t=(float)o->state_time/30.0f;
 float sum = p->progress + (t>1.0f ? 1.0f : t);
 p->progress=sum;
 if(sum>=1.0f) {--p->timer2; p->progress=sum-1.0f;}
 laser_emitter_move(o);laser_emitter_beam_us(o);
 if(o->state_time>=30)moby_set_state(o,2,-1);
 break;
 }
 }
 ++o->state_time;
}
/* localdecomp:end func_L19_003AC268 */
