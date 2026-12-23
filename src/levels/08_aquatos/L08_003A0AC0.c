#include "common.h"

/* types of func_L08_003A0AC0, from upstream's L08_0039F5E0.c */
typedef int Q __attribute__((mode(TI)));

/* declared by functions of L08_0039F5E0.c, which this file was cut from */
extern int func_L08_003A0AC0(unsigned char *m);
extern void func_L01_004450F0(void *, s32, s32);

/* declarations func_L08_003A0AC0's C had before it in L08_0039F5E0.c */
extern void func_L01_004AA7E8(u8 *, s32);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern void func_L01_0045BD78(f32, f32, f32, f32, u8 *);
/* localdecomp:start func_L08_003A0AC0 */
/* PAL port of the NTSC-U match src/us/levels/func_L08_0039EEF0.c */

extern void func_0038D308(void*,void*);
extern float func_00382538(void);
extern float func_003C3D30(float,void*,int,int);
extern int D_001D545C_sda_0039EEF0;
__asm__(".extern D_001D545C_sda_0039EEF0, 4");
/* Initializes the small splitting enemy's pvars. It starts hidden when it waits for another
   moby, or sunk into the ground to emerge. Always returns 0. */
int func_L08_003A0AC0(unsigned char *moby) {
unsigned char *pvars=*(unsigned char**)(moby+0x68);
float ground_z;
*(Q*)(pvars+0x1a0)=*(Q*)(moby+0x10);
if(!*(short*)(moby+0xb2)){*(int*)(pvars+0x1c0)=-1;*(int*)(pvars+0x1c8)=-1;}
*(int*)(moby+0xb8)=0;
*(int*)(moby+0xf0)=0;*(int*)(moby+0xf4)=0;
func_0038D308(moby+0xc0,moby+0xf0);
*(float*)(pvars+0x1d0)=func_00382538();
*(float*)(pvars+0x74)=0.25f;*(float*)(pvars+0x70)=0.4f;*(float*)(pvars+0x78)=1.25f;*(float*)(pvars+0x7c)=1.5f;
*(float*)(pvars+0x80)=1.39626336f;*(float*)(pvars+0xa0)=0.34906584f;*(float*)(pvars+0x9c)=0.00392f;
func_L01_0045BD78(0.0064000003f, 0.080000006f, 0.010053097f, 0.25132743f, moby);
pvars[0x58]=20;pvars[0x5a]=14;
if(!*(short*)(pvars+0x34)){*(short*)(pvars+0x34)=1;*(float*)(pvars+0x30)=1.0f;}
if(!pvars[0x44]){pvars[0x44]=3;pvars[0x45]=3;pvars[0x46]=3;}
*(float*)(pvars+0x40)=0.25f;
pvars[0x39]=1;pvars[0x3f]=1;pvars[0x64]=1;pvars[0x3e]=1;
func_L01_004450F0(moby,3,0);
if(moby[0x43]!=1)func_003C3A10(moby,1,0,0);
if((*(int*)(pvars+0x1c0)!=-1 || *(int*)(pvars+0x1c8)!=-1) && D_001D545C_sda_0039EEF0!=8) {
func_L01_004450F0(moby,10,4);
*(unsigned short*)(moby+0x34)=(*(unsigned short*)(moby+0x34)|0x41)&0xefff;
*(int*)(moby+0x98)=0;
func_L01_004AA7E8(moby,1);
}else if(*(int*)(pvars+0x1c4)==1){
ground_z=func_003C3D30(0.5f,moby+0x10,0,0);
if(*(float*)(moby+0x18)-ground_z>3.0f) ground_z=*(float*)(moby+0x18);
*(float*)(moby+0x18)=ground_z-1.0f;
*(unsigned short*)(moby+0x34)=(*(unsigned short*)(moby+0x34)|0x41)&0xefff;
*(int*)(moby+0x98)=0;
func_L01_004AA7E8(moby,1);
}
return 0;
}
/* localdecomp:end func_L08_003A0AC0 */
