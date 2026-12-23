#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/laser_l19_emitter_update.h"

typedef int u128_t __attribute__((mode(TI)));

typedef int Q __attribute__((mode(TI)));
typedef struct {u8 pad[0x30]; Q pos; u8 tail[0x40];} Rec;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0xC];
    s32 ids[8];
    u8 quads[0x80];
} SlidingSegmentsVars;

/* localdecomp:start func_L19_003ADE70 */
/* PAL port of the NTSC-U match src/us/levels/func_L19_003AC268.c */
#include "vu0.h"

extern Rec *cuboids;
extern u8 sound_slots_base[];
extern void moby_set_state(void *, int, int);
extern void laser_emitter_move(void *);
extern void laser_emitter_beam(void *);
extern int moby_state_entered(void *);
extern void sound_stop(int);
/* Update of a path-driven laser emitter. State 0 snaps it and its aim point to their path points
   and converts frame counts to 50 Hz; state 1 moves it and runs the beam; state 3 slows it to a
   stop over 25 frames; state 2 only silences it. */
void laser_l19_emitter_update(u8 *moby) {
 u8 *pvars=*(u8 **)(moby+0x68); int i;
 switch(moby[0x20]) {
 case 0:
 *(Q *)(moby+0x10)=cuboids[*(int *)(pvars+0x20)].pos;
 *(Q *)(pvars+0x40)=cuboids[*(int *)(pvars+0x28)].pos;
 if (*(int *)(pvars+4)<10) *(int *)(pvars+4)=(int)((float)*(int *)(pvars+4)*50.0f);
 else *(int *)(pvars+4)=(*(int *)(pvars+4)*5+2)/6;
 if(abs_asm(*(int *)(pvars+0x1c))<10) *(int *)(pvars+0x1c)=(int)((float)*(int *)(pvars+0x1c)*50.0f);
 else *(int *)(pvars+0x1c)=(*(int *)(pvars+0x1c)*5+2)/6;
 *(int *)(pvars+0x14)=0; *(int *)(pvars+8)=-1; *(float *)(pvars+0xc)=0; *(int *)(moby+0x98)=0;
 moby_set_state(moby,1,-1); break;
 case 1: laser_emitter_move(moby);laser_emitter_beam(moby); break;
 case 2:
 if(moby_state_entered(moby)) {
 i=*(int *)(pvars+8);
 if(i!=-1) {u8 *slot=sound_slots_base+(i<<7); if(*(u8 **)(slot+0xdc)==moby && slot[0xd0])sound_stop(i);}
 *(int *)(pvars+8)=-1;
 } break;
 /* The phase is wound back one frame for each whole unit collected, so the motion eases to a
    halt. */
 case 3: {
 float slowdown=(float)*(u16 *)(moby+0x96)/25.0f;
 float progress = *(float *)(pvars+0xc) + (slowdown>1.0f ? 1.0f : slowdown);
 *(float *)(pvars+0xc)=progress;
 if(progress>=1.0f) {--*(int *)(pvars+0x1c); *(float *)(pvars+0xc)=progress-1.0f;}
 laser_emitter_move(moby);laser_emitter_beam(moby);
 if(*(u16 *)(moby+0x96)>=25)moby_set_state(moby,2,-1);
 break;
 }
 }
 ++*(u16 *)(moby+0x96);
}
/* localdecomp:end func_L19_003ADE70 */
