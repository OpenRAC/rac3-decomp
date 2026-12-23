#include "common.h"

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
} P_003AD358;

/* localdecomp:start func_L19_003ADE70 */
/* PAL port of the NTSC-U match src/us/levels/func_L19_003AC268.c */
#include "vu0.h"

extern Rec *D_L19_001DF800_003AC268;
extern u8 D_1A30B0[];
extern void func_L01_004450F0(void *, int, int);
extern void func_L19_003AE108(void *);
extern void func_L19_003AE5A8(void *);
extern int func_L01_004561B8(void *);
extern void func_003A4F28(int);
/* Update of a path-driven laser emitter. State 0 snaps it and its aim point to their path points
   and converts frame counts to 50 Hz; state 1 moves it and runs the beam; state 3 slows it to a
   stop over 25 frames; state 2 only silences it. */
void func_L19_003ADE70(u8 *moby) {
 u8 *pvars=*(u8 **)(moby+0x68); int i;
 switch(moby[0x20]) {
 case 0:
 *(Q *)(moby+0x10)=D_L19_001DF800_003AC268[*(int *)(pvars+0x20)].pos;
 *(Q *)(pvars+0x40)=D_L19_001DF800_003AC268[*(int *)(pvars+0x28)].pos;
 if (*(int *)(pvars+4)<10) *(int *)(pvars+4)=(int)((float)*(int *)(pvars+4)*50.0f);
 else *(int *)(pvars+4)=(*(int *)(pvars+4)*5+2)/6;
 if(abs_asm(*(int *)(pvars+0x1c))<10) *(int *)(pvars+0x1c)=(int)((float)*(int *)(pvars+0x1c)*50.0f);
 else *(int *)(pvars+0x1c)=(*(int *)(pvars+0x1c)*5+2)/6;
 *(int *)(pvars+0x14)=0; *(int *)(pvars+8)=-1; *(float *)(pvars+0xc)=0; *(int *)(moby+0x98)=0;
 func_L01_004450F0(moby,1,-1); break;
 case 1: func_L19_003AE108(moby);func_L19_003AE5A8(moby); break;
 case 2:
 if(func_L01_004561B8(moby)) {
 i=*(int *)(pvars+8);
 if(i!=-1) {u8 *slot=D_1A30B0+(i<<7); if(*(u8 **)(slot+0xdc)==moby && slot[0xd0])func_003A4F28(i);}
 *(int *)(pvars+8)=-1;
 } break;
 /* The phase is wound back one frame for each whole unit collected, so the motion eases to a
    halt. */
 case 3: {
 float slowdown=(float)*(u16 *)(moby+0x96)/25.0f;
 float progress = *(float *)(pvars+0xc) + (slowdown>1.0f ? 1.0f : slowdown);
 *(float *)(pvars+0xc)=progress;
 if(progress>=1.0f) {--*(int *)(pvars+0x1c); *(float *)(pvars+0xc)=progress-1.0f;}
 func_L19_003AE108(moby);func_L19_003AE5A8(moby);
 if(*(u16 *)(moby+0x96)>=25)func_L01_004450F0(moby,2,-1);
 break;
 }
 }
 ++*(u16 *)(moby+0x96);
}
/* localdecomp:end func_L19_003ADE70 */
