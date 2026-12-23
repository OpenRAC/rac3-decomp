/* NTSC-U counterpart of func_L01_0034E558 (src/levels/shared/L01_0034D2F0.c). */
#include "common.h"
typedef struct {
    char pad0[0x1A];
    s16 unk1A;
} Vars;
typedef struct {
    char pad0[0x68];
    Vars *vars;
} Moby;
typedef int s128 __attribute__((mode(TI)));
extern void func_003886E8(f32 *, f32 *, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern struct Hero D_001A4BE0;
#include "vu0.h"
extern struct Hero D_001A4BE0;


/* localdecomp:start func_L01_0034DAA0 */
#include "vu0.h"
#include "structs/hero.h"
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_0034E558;
extern struct Hero D_001A4BE0;
extern f32 D_001A4C70[];
extern s32 D_L01_001DD48C;
extern s32 D_L01_001DD438;
extern s32 D_L01_001DD43C;
extern u8 D_L01_00283C20[][160];
extern u8 D_L01_00283EA0[][320];
extern V_0034E558 D_L01_001EAAA0;
__asm__(".extern D_L01_001DD48C, 4");
__asm__(".extern D_L01_001DD438, 4");
__asm__(".extern D_L01_001DD43C, 4");
u8 *func_L01_0034DAA0(u8 *owner,s32 unused,s128 *direction,u8 *parent,s32 joint)
{
    extern u8 *func_003BCFB0(s32,s32);
    extern void func_00388BD0(void *,void *);
    extern void func_003BDA38(void *,s32,void *);
    extern void func_003886E8(f32 *,f32 *,f32);
    extern s32 func_003CE740(void *,void *,s32,void *,s32);
    extern void func_00388830(void *,void *,f32);
    extern void func_L01_0034DF10(char *);
    V_0034E558 saved;
    V_0034E558 *savedp=&saved;
    s32 slot;
    V_0034E558 v;
    u8 *m,*p;
    *(s128 *)savedp=*direction;
    m=func_003BCFB0(4501,128);
    if(m) {
        m[0x20]=1;
        m[0x30]=255;
        p=(u8 *)((Moby *)m)->vars;
        *(s16 *)(p+0x1E)=(D_L01_001DD48C);
        *(s32 *)(p+0x18)=-1;
        func_00388BD0(m+0xC0,D_001A4C70);
        slot=D_L01_001DD438;
        { u8 *a=D_L01_00283C20[slot];
          u8 *b=D_L01_00283EA0[slot];
          *(u8 **)(p+0)=a;
          *(u8 **)(p+4)=b; }
        if((u32)slot>=4)D_L01_001DD438=0;
        D_L01_001DD438=(D_L01_001DD438+1)%4;
        *(u8 **)(p+0x20)=owner;
        if(parent) {
            if(*(s16 *)(parent+0xAA)==6251) *(s32 *)(p+0x24)=0x800530;
            else *(s32 *)(p+0x24)=D_L01_001DD43C;
        } else *(s32 *)(p+0x24)=D_L01_001DD43C;
        *(s128 *)(p+0x30)=*(s128 *)savedp;
        if(parent && (*(s16 *)(parent+0xAA)==6222 || *(s16 *)(parent+0xAA)==6253)) {
            *(u8 **)(p+0x40)=parent;
            *(s32 *)(p+0x44)=joint;
            func_003BDA38(parent,joint,m+16);
        } else if(parent && *(s16 *)(parent+0xAA)==6251) {
            *(u8 **)(p+0x40)=parent;
            *(s128 *)(m+16)=*(s128 *)(parent+16);
        } else {
            func_003886E8((f32 *)&v,(f32 *)((u8 *)D_001A4BE0.hero_moby+0xE0),0.75f);
            vec_add_ab((V_0034E558 *)(m+16), &(D_001A4BE0.pos), &v);
        }
        if(*(f32 *)(p+0x30)==0 && *(f32 *)(p+0x34)==0 && *(f32 *)(p+0x38)==0)
            *(s128 *)(p+0x30)=*(s128 *)(*(u8 **)(p+0x20)+16);
        if(func_003CE740(m+16,p+0x30,16,D_001A4BE0.hero_moby,0)) {
            vec_sub_ab(&v, (V_0034E558 *)(m+16), &D_L01_001EAAA0);
            func_00388830(&v,&v,0.2f);
            vec_add_ab((V_0034E558 *)(p+0x30), &D_L01_001EAAA0, &v);
        }
        func_L01_0034DF10((char *)m);
    }
    return m;
}
/* localdecomp:end func_L01_0034DAA0 */
