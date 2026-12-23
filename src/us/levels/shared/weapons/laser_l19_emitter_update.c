#include "common.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
/* localdecomp:start func_L19_003AC268 */
typedef int Q __attribute__((mode(TI)));
typedef struct {u8 pad[0x30]; Q pos; u8 tail[0x40];} Rec;
extern Rec *D_L19_001DF800_003AC268;
extern u8 sound_slots_base_us[];
extern void moby_set_state(void *,int,int);
extern void laser_emitter_move(void *);
extern void laser_emitter_beam(void *);
extern int moby_state_entered(void *);
extern void func_0039FB08(int);

/* Per-frame state machine for a moby that moves between two table positions: state 0 sets it up,
 * states 1 and 3 call the move helpers (3 counts down a repeat counter), state 2 stops its sound
 * when its animation ends. */
void laser_l19_emitter_update(u8 *o) {
 u8 *p=*(u8 **)(o+0x68); int i;
 switch(o[0x20]) {
 case 0:
 *(Q *)(o+0x10)=D_L19_001DF800_003AC268[*(int *)(p+0x20)].pos;
 *(Q *)(p+0x40)=D_L19_001DF800_003AC268[*(int *)(p+0x28)].pos;
 if (*(int *)(p+4)<10) *(int *)(p+4)=(int)((float)*(int *)(p+4)*60.0f);
 if(abs_asm(*(int *)(p+0x1c))<10) *(int *)(p+0x1c)=(int)((float)*(int *)(p+0x1c)*60.0f);
 *(int *)(p+0x14)=0; *(int *)(p+8)=-1; *(float *)(p+0xc)=0; *(int *)(o+0x98)=0;
 moby_set_state(o,1,-1); break;
 case 1: laser_emitter_move(o);laser_emitter_beam(o); break;
 case 2:
 if(moby_state_entered(o)) {
 i=*(int *)(p+8);
 if(i!=-1) {u8 *slot=sound_slots_base_us+(i<<7); if(*(u8 **)(slot+0xdc)==o && slot[0xd0])func_0039FB08(i);}
 *(int *)(p+8)=-1;
 } break;
 case 3: {
 float t=(float)*(u16 *)(o+0x96)/30.0f;
 float sum = *(float *)(p+0xc) + (t>1.0f ? 1.0f : t);
 *(float *)(p+0xc)=sum;
 if(sum>=1.0f) {--*(int *)(p+0x1c); *(float *)(p+0xc)=sum-1.0f;}
 laser_emitter_move(o);laser_emitter_beam(o);
 if(*(u16 *)(o+0x96)>=30)moby_set_state(o,2,-1);
 break;
 }
 }
 ++*(u16 *)(o+0x96);
}
/* localdecomp:end func_L19_003AC268 */
