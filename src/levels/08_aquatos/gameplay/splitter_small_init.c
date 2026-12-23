#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "names/variants/levels/08_aquatos/gameplay/splitter_small_init.h"

/* types of `splitter_small_init`, from upstream's L08_0039F5E0.c */
typedef int Q __attribute__((mode(TI)));

/* declared by functions of L08_0039F5E0.c, which this file was cut from */
extern int splitter_small_init(unsigned char *m);
extern void moby_set_state(void *, s32, s32);

/* declarations `splitter_small_init`'s C had before it in L08_0039F5E0.c */
extern void moby_sounds_stop(u8 *, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void walker_set_params(f32, f32, f32, f32, u8 *);
/* localdecomp:start func_L08_003A0AC0 */
/* PAL port of the NTSC-U match src/us/levels/func_L08_0039EEF0.c */

extern void mat3_from_euler_vu0(void*,void*);
extern float rand_angle(void);
extern float raycast_down_height_front(float,void*,int,int);
extern int level_current;
__asm__(".extern D_001D545C_sda_0039EEF0, 4");
/* Initializes the small splitting enemy's pvars. It starts hidden when it waits for another
   moby, or sunk into the ground to emerge. Always returns 0. */
int splitter_small_init(unsigned char *moby) {
unsigned char *pvars=*(unsigned char**)(moby+0x68);
float ground_z;
*(Q*)(pvars+0x1a0)=*(Q*)(moby+0x10);
if(!*(short*)(moby+0xb2)){*(int*)(pvars+0x1c0)=-1;*(int*)(pvars+0x1c8)=-1;}
*(int*)(moby+0xb8)=0;
*(int*)(moby+0xf0)=0;*(int*)(moby+0xf4)=0;
mat3_from_euler_vu0(moby+0xc0,moby+0xf0);
*(float*)(pvars+0x1d0)=rand_angle();
*(float*)(pvars+0x74)=0.25f;*(float*)(pvars+0x70)=0.4f;*(float*)(pvars+0x78)=1.25f;*(float*)(pvars+0x7c)=1.5f;
*(float*)(pvars+0x80)=1.39626336f;*(float*)(pvars+0xa0)=0.34906584f;*(float*)(pvars+0x9c)=0.00392f;
walker_set_params(0.0064000003f, 0.080000006f, 0.010053097f, 0.25132743f, moby);
pvars[0x58]=20;pvars[0x5a]=14;
if(!*(short*)(pvars+0x34)){*(short*)(pvars+0x34)=1;*(float*)(pvars+0x30)=1.0f;}
if(!pvars[0x44]){pvars[0x44]=3;pvars[0x45]=3;pvars[0x46]=3;}
*(float*)(pvars+0x40)=0.25f;
pvars[0x39]=1;pvars[0x3f]=1;pvars[0x64]=1;pvars[0x3e]=1;
moby_set_state(moby,3,0);
if(moby[0x43]!=1)moby_anim_blend(moby,1,0,0);
if((*(int*)(pvars+0x1c0)!=-1 || *(int*)(pvars+0x1c8)!=-1) && level_current!=8) {
moby_set_state(moby,10,4);
*(unsigned short*)(moby+0x34)=(*(unsigned short*)(moby+0x34)|0x41)&0xefff;
*(int*)(moby+0x98)=0;
moby_sounds_stop(moby,1);
}else if(*(int*)(pvars+0x1c4)==1){
ground_z=raycast_down_height_front(0.5f,moby+0x10,0,0);
if(*(float*)(moby+0x18)-ground_z>3.0f) ground_z=*(float*)(moby+0x18);
*(float*)(moby+0x18)=ground_z-1.0f;
*(unsigned short*)(moby+0x34)=(*(unsigned short*)(moby+0x34)|0x41)&0xefff;
*(int*)(moby+0x98)=0;
moby_sounds_stop(moby,1);
}
return 0;
}
/* localdecomp:end func_L08_003A0AC0 */
