#include "common.h"

/* types of func_L09_003F1A50, from upstream's L09_003F1600.c */
typedef struct { float x,y,z,w; } __attribute__((aligned(16))) V87e;
typedef struct { char pad[32]; float rate; int pad24, timer, count; } G87e;

/* localdecomp:start func_L09_003F1A50 */
/* PAL port of the NTSC-U match src/us/levels/func_L09_003EFBC8.c */

extern void *func_L01_00447490(void *,int,int);
extern void func_003A52A0(int,int,void *);
extern float func_003824E0(float,float);
extern int func_00382498(int,int);
extern void func_L01_00451FE0(void *,int,void *,int,int,int,int,int,int,int,float,float,float,float,float,float,float,float);

extern float D_L09_001D66B0_003EFBC8;
__asm__(".extern D_L09_001D66B0_003EFBC8, 16");

extern G87e D_L09_001E2B80;
__asm__(".extern D_L09_001E2B80, 0");
extern void func_L01_004450F0(void *,int,int);
extern int func_003D4D00(void *,float,int,void *,void *);
extern int func_L01_00459590(void *,int,float);
extern void func_L09_003F1600(void *);
extern void func_L09_003F1840(void *);
extern int func_0038CAD0(int *);
extern void func_003C2880(void *);
/* Update for an object that a shot (class 0x1C0C) blows up: it throws debris, shakes the camera
   (probably), hides, damages everything around it, emits dust and debris for 8 frames and is
   removed. */
void func_L09_003F1A50(u8 *moby) {
    u8 *pvars=*(u8 **)(moby+0x68);
    u8 *hit;
    float random_value;
    float size_ratio;
    int debris_value;
    struct { V87e pos; void *owner; int flags; int pad18; float power; int zero; } __attribute__((aligned(16))) damage_info;
    V87e blast_position;
    switch(moby[0x20]) {
    case 0:
        *(int *)pvars=8;
        func_L01_004450F0(moby,1,-1);
        break;
    case 1:
        hit=func_L01_00447490(moby,-1,0);
        if(hit && *(u8 **)(hit+0x20) && *(short *)(*(u8 **)(hit+0x20)+0xAA)==0x1C0C) {
            func_003A52A0(0,0,moby);
            random_value=func_003824E0(10,20);
            debris_value=func_00382498(90,150);
            func_L01_00451FE0(moby,255,&D_L09_001D66B0_003EFBC8,255,debris_value,0,0,35,0,3,0,1,0,1,2.5f,random_value,1,1);
            D_L09_001E2B80.rate=0.5f;
            D_L09_001E2B80.timer=25;
            D_L09_001E2B80.count=0;
            moby[0x31]=0;
            *(unsigned short *)(moby+0x34)|=1;
            func_L01_004450F0(moby,2,-1);
            damage_info.owner=*(void **)(hit+0x20);
            damage_info.power=100;
            damage_info.flags=0x10000;
            damage_info.zero=0;
            blast_position=*(V87e *)(moby+0x10);
            blast_position.z+=4;
            func_003D4D00(&blast_position,5,16,moby,&damage_info);
            blast_position.z-=8;
            func_003D4D00(&blast_position,5,16,moby,&damage_info);
        }
        break;
    case 2:
        size_ratio=*(float *)(moby+0x2C) / *(float *)(*(u8 **)(moby+0x24)+0x24);
        damage_info.pos=*(V87e *)(moby+0x10);
        damage_info.pos.w=size_ratio*8;
        if(func_L01_00459590(&damage_info,0,128)>=0) {
            func_L09_003F1600(moby);
            func_L09_003F1840(moby);
        }
        if(func_0038CAD0((int *)pvars))func_L01_004450F0(moby,3,-1);
        break;
    case 3:
        func_003C2880(moby);
        return;
    }
    moby[0xA8]=255;
}
/* localdecomp:end func_L09_003F1A50 */
