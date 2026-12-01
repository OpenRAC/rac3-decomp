/* NTSC-U counterpart of func_L01_003DA6E8 (src/levels/shared/L01_003D9510.c). */
#include "common.h"
#include "vu0.h"
typedef int s128_3D8F20 __attribute__((mode(TI)));
extern void func_003886E8(void *, void *, f32);
extern f32 func_0037E250(f32, f32);
extern void func_00388830(void *, void *, f32);
#include "vu0.h"


/* localdecomp:start func_L01_003D8B38 */
extern u8 *D_L01_00221118[];
void func_L01_003D8B38(u8 *obj) {
    extern s32 func_0037E208(s32,s32);
    extern s32 func_0037E1D8(s32);
    extern f32 func_0037E250(f32,f32);
    extern void func_003BDA38(void *,s32,s128_3D8F20 *);
    extern void func_L01_004C41E8(void *,void *);
    extern void func_003886E8(void *,void *,f32);
    extern void func_00388830(void *,void *,f32);
    extern u8 *func_L01_0046DCB8(void *,void *,s32,s32,s32,s32,s32,s32,f32,f32,f32);
    extern u8 *func_L01_004633E8(void *,s32,void *,s32,s32,f32,f32,f32,f32);
    extern void func_L01_003D9640(void *,void *);
    extern s32 func_0013D3E0(void);
    extern void func_L01_00463938(void *,void *,s32,f32,f32);
    union {s128_3D8F20 q; f32 v[4];} pos;
    s128_3D8F20 vel,point;
    s32 i,color,kind;
    f32 scale;
    u8 *particle;
    for(i=0;i<8;i++) {
        u8 *particle;
        func_003BDA38(obj,func_0037E208(1,13),&pos.q);
        pos.v[0]+=func_0037E250(-0.02f,0.02f);
        pos.v[1]+=func_0037E250(-0.02f,0.02f);
        pos.v[2]+=func_0037E250(-0.02f,0.02f);
        func_L01_004C41E8(obj+0x10,&vel);
        func_003886E8(&vel,&vel,func_0037E250(0.4f,1.0f)*0.0166666675f);
        if(func_0037E1D8(4)) color=func_0037E208(64,100)|0x5F404000;
        else color=(func_0037E208(150,100)<<16)|0x5F002C2C;
        particle=func_L01_0046DCB8(&pos,&vel,(func_0037E208(10,15)),color,1,79,0,0,58800.0f,27299.998046875f,0.0f);
        if(particle)particle[2]=D_L01_00221118[0x5B][0];
    }
    func_L01_004C41E8(obj+0x10,&vel);
    func_003886E8(&vel,&vel,func_0037E250(0.4f,1.0f)*0.0166666675f);
    pos.v[0]+=func_0037E250(-0.02f,0.02f);
    pos.v[1]+=func_0037E250(-0.02f,0.02f);
    pos.v[2]+=func_0037E250(-0.02f,0.02f);
    kind=func_0037E1D8(5)+1;
    scale=func_0037E250(0.25f,0.4f)*210000.0f;
    color=func_0037E208(64,80)|0x404000;
    particle=func_L01_004633E8(&pos,kind,&vel,color,0,0.0f,0.99f,0.995f,scale);
    if(particle) {
        particle[3]=func_0037E1D8(2)?68:72;
        *(s16 *)(particle+0xA)=3;
    }
    if(obj[0x20]==2) {
        func_003BDA38(obj,0,&point);
        func_L01_003D9640(obj,&point);
    }
    func_003BDA38(obj,17,&point);
    func_00388830(&vel,&vel,func_0037E250(0.0025f,0.01f));
    if(func_0013D3E0()%15==0)func_L01_00463938(&point,&vel,0,-1.0f,0.0f);
}
/* localdecomp:end func_L01_003D8B38 */
