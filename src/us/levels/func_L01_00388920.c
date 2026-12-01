/* NTSC-U counterpart of func_L01_00389C28 (src/levels/shared/L01_00386B38.c). */
#include "common.h"
#include "vu0.h"
extern u8 D_L01_001D66B0[8];
extern s32 func_00388398(void *);
extern void func_003886C0(void *, void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern s32 func_0037E1D8(s32);
extern f32 func_0037E250(f32, f32);
extern f32 func_L01_00440918(f32, f32);
extern u8 *D_L01_00221118[];
extern void func_00388830(void *, void *, f32);

/* localdecomp:start func_L01_00388920 */
#include "vu0.h"
typedef struct { vu0_v4 old, normal, copy, center, spawn; } Work_00389C28;
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));
extern u8 *D_L01_002211EC[];
extern u8 *D_L01_00221118[];
void func_L01_00388920(u8 *obj) {
    extern void func_003BFC18(void *, void *, s32);
    extern s32 func_L01_004C7670(void);
    extern void func_L01_004C6EC8(void *, void *);
    extern s32 func_00388398(void *);
    extern void func_003BD360(u8 *);
    extern void func_00388830(void *, void *, f32);
    extern s32 func_0037E1D8(s32);
    extern u8 *func_L01_0046C468(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void func_L01_00388DD8(void *);
    extern void func_L01_004026A0(void (*)(void *), void *);
    extern f32 func_0037E250(f32, f32);
    extern void func_003886C0(void *, void *, void *, f32);
    extern f32 func_L01_00440918(f32, f32);
    Work_00389C28 w;
    u8 *vars=*(u8 **)(obj+0x68);
    u8 *p;
    s32 spin, life, i;
    f32 t, angle, size;
    *(vu0_q *)&w.old=*(vu0_q *)(obj+0x10);
    func_003BFC18(obj+0x10,&w.normal,1);
    *(vu0_q *)&w.copy=*(vu0_q *)(obj+0x10);
    if (func_L01_004C7670()) {
        func_L01_004C6EC8(obj+0x10,obj+0x10);
        func_L01_004C6EC8(vars+0x50,vars+0x50);
        func_L01_004C6EC8(vars,vars);
    }
    if (obj[0x20]==0) {
        vec_add_ab(vars+0x50, vars+0x50, vars+0x20);
        if (func_00388398(vars+0x38)) {
            func_003BD360(obj);
            return;
        }
        func_00388830(&w.center,vars+0x20,-0.5f);
        vec_add_ab(&w.center, obj+0x10, &w.center);
        spin=func_0037E1D8(255);
        func_L01_004C7670();
        p=func_L01_0046C468(&w.center,D_L01_001D66B0,2,0x802020,spin,32,16,420000.0f,420000.0f,0.0f,2);
        if (p) p[2]=*D_L01_002211EC[0];
        spin=(spin+128)%255;
        p=func_L01_0046C468(&w.center,D_L01_001D66B0,2,0x802020,spin,32,16,420000.0f,420000.0f,0.0f,2);
        if (p) p[2]=*D_L01_002211EC[0];
        func_L01_004026A0(func_L01_00388DD8,obj);
        for (i = 0; i < 2; ++i) {
            u8 *first;
            u8 *second;
            t=func_0037E250(0.0f,1.0f);
            func_003886C0(&w.spawn,vars,&w.center,t);
            spin=func_0037E1D8(255);
            angle=-(*(f32 *)(vars+0x60)*180.0f/3.1415927f);
            t*=20.0f;
            t-=angle;
            angle*=0.01f;
            life=t;
            size=1.8f-angle*5.0f;
            if (life>=10) life=9;
            else if (life<2) life=2;
            w.spawn.x+=func_L01_00440918(0.0f,0.04f);
            w.spawn.y+=func_L01_00440918(0.0f,0.04f);
            w.spawn.z+=func_L01_00440918(0.0f,0.04f);
            first=func_L01_0046C468(&w.spawn,vars+0x20,life,0x808080,spin,48,0,size*210000.0f,size*0.2f*210000.0f,0.0f,2);
            if (first) first[2]=D_L01_00221118[91][1];
            size*=0.5f;
            second=func_L01_0046C468(&w.spawn,vars+0x20,life,0x808080,spin,48,0,size*210000.0f,size*0.2f*210000.0f,0.0f,2);
            if (second) second[2]=D_L01_00221118[91][1];
        }
    }
    if (*(f32 *)(obj+0x10)<2.0f || *(f32 *)(obj+0x10)>1021.0f ||
        *(f32 *)(obj+0x14)<2.0f || *(f32 *)(obj+0x14)>1021.0f ||
        *(f32 *)(obj+0x18)<2.0f || *(f32 *)(obj+0x18)>1021.0f) func_003BD360(obj);
}
/* localdecomp:end func_L01_00388920 */
