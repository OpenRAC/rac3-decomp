#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/laser_l19_emitter_update.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/cuboid.h"


/* localdecomp:start func_L19_003ADE70 */
#include "vu0.h"

extern Cuboid *cuboids;
extern u8 sound_slots_base[];
extern void moby_set_state(void *, int, int);
extern void laser_emitter_move(void *);
extern void laser_emitter_beam(void *);
extern int moby_state_entered(void *);
extern void sound_stop(int);
/* Update of a path-driven laser emitter. State 0 snaps it and its aim point to their path points
   and converts frame counts to 50 Hz; state 1 moves it and runs the beam; state 3 slows it to a
   stop over 25 frames; state 2 only silences it. */
void laser_l19_emitter_update(struct Moby *moby) {
 struct LaserEmitterVars *pvars=moby->pvar; int i;
 switch(moby->state) {
 case 0:
 *(vu0_q *)&moby->position=*(vu0_q *)&cuboids[pvars->cuboid_index].position;
 pvars->handle=cuboids[pvars->cuboid_index2].position;
 if (pvars->relay<10) pvars->relay=(int)((float)pvars->relay*50.0f);
 else pvars->relay=(pvars->relay*5+2)/6;
 if(abs_asm(pvars->timer2)<10) pvars->timer2=(int)((float)pvars->timer2*50.0f);
 else pvars->timer2=(pvars->timer2*5+2)/6;
 pvars->timer=0; pvars->receiver_8=-1; pvars->progress=0; moby->collision=0;
 moby_set_state(moby,1,-1); break;
 case 1: laser_emitter_move(moby);laser_emitter_beam(moby); break;
 case 2:
 if(moby_state_entered(moby)) {
 i=pvars->receiver_8;
 if(i!=-1) {struct SoundSlot *slot=(struct SoundSlot *)(sound_slots_base+(i<<7)); if(slot->owner==moby && slot->state)sound_stop(i);}
 pvars->receiver_8=-1;
 } break;
 /* The phase is wound back one frame for each whole unit collected, so the motion eases to a
    halt. */
 case 3: {
 float slowdown=(float)moby->state_time/25.0f;
 float progress = pvars->progress + (slowdown>1.0f ? 1.0f : slowdown);
 pvars->progress=progress;
 if(progress>=1.0f) {--pvars->timer2; pvars->progress=progress-1.0f;}
 laser_emitter_move(moby);laser_emitter_beam(moby);
 if(moby->state_time>=25)moby_set_state(moby,2,-1);
 break;
 }
 }
 ++moby->state_time;
}
/* localdecomp:end func_L19_003ADE70 */
