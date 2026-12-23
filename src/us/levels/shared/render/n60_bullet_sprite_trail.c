/* NTSC-U counterpart of func_L01_0035CFC8 (src/levels/shared/L01_0035C8D0.c). */
#include "common.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S_38C110v;
typedef struct { u8 pad[0x2f]; u8 player; } State_0035CFC8;
extern State_0035CFC8 D_001425C0;

/* localdecomp:start func_L01_0035C2A8 */
#include "vu0.h"
typedef struct { u8 pad0; u8 active; u8 pad2[238]; } Row_0035CFC8;
typedef struct { u8 pad[0xd4]; u8 *id; u8 pad2[0xac]; u8 *textures; } Tex_0035CFC8;
extern f32 D_L01_001DD714;
__asm__(".extern D_L01_001DD714, 4");
extern f32 D_001A4EC0[];
extern Row_0035CFC8 D_L01_002C5640_0035C2A8[];
extern Tex_0035CFC8 D_L01_00221118;
extern u8 *D_L01_0022116C;
void func_L01_0035C2A8(u8 *m, s128 *from, s128 *to) {
    extern f32 func_00388770(void *);
    extern void func_00388830(void *,void *,f32);
    extern f32 func_L01_00440918(f32,f32);
    extern f32 func_0037E250(f32,f32);
    extern void func_003886E8(void *,void *,f32);
    extern s32 func_0037E208(s32,s32);
    extern s32 func_0013D3E0(void);
    extern u8 *func_L01_0046DCB8(void *,void *,s32,u32,s32,s32,s32,f32,f32,f32,s32);
    extern s32 func_0037E1D8(s32);
    extern void func_003BF6A8(void *,f32);
    extern u8 *func_L01_00462190(void *,void *,u32,s32,s32,s32,s32,s32,s32,f32);
    S_38C110v a,b,vel,pos,step,last;
    void *vars;
    f32 size,speed;
    s32 pieces;
    s32 i,tex,life,mode;
    u32 colour;
    u8 *p;
    u8 *q;
    *(s128 *)&a=*from;
    vars=*(void **)(m+0x68);
    *(s128 *)&b=*to;
    if (!vars) return;
    size=D_L01_001DD714*210000.0f;
    speed=func_00388770(vars);
    pieces=(s32)(speed/0.1f);
    *(s128 *)&pos=*(s128 *)&b;
    vec_sub_ab(&step, &a, &b);
    func_00388830(&step,&step,speed/(f32)pieces);
    for (i=9;i>=0;i--) {
        u32 c;
        tex=(s32)func_L01_00440918(1.0f,3.0f);
        func_003886E8(&vel,D_001A4EC0,-(func_0037E250(0.1f,0.3f)*0.0166666675f));
        life=func_0037E208(6,12);
        if (func_0013D3E0()&2) {
            c=0x306fff;
            if (!((Row_0035CFC8 *)(D_001425C0.player*sizeof(Row_0035CFC8)+(s32)D_L01_002C5640_0035C2A8))->active) c=0xffff;
            mode=64;
        } else {
            c=0x2020ff;
            if (!((Row_0035CFC8 *)(D_001425C0.player*sizeof(Row_0035CFC8)+(s32)D_L01_002C5640_0035C2A8))->active) c=0x207f7f;
            mode=96;
        }
        p=func_L01_0046DCB8(&pos,&vel,life,c,tex,mode,0,size,size*0.05f,0.0f,0);
        vec_add_ab(&pos, &pos, &step);
        if (p) {
            if (func_0037E1D8(2)) p[2]=D_L01_00221118.textures[4]; else p[2]=D_L01_00221118.textures[5];
            if (mode==64) p[3]=72; else p[3]=68;
        }
    }
    func_003886E8(&last,vars,-0.0333333351f);
    func_003BF6A8(&last,0.100000009f);
    last.z+=0.0500000045f;
    colour=func_0037E1D8(2) ? 0x7f407fff : 0x7f80dfff;
    life=func_0037E208(10,20);
    q=func_L01_00462190(m+0x10,&last,colour,255,life,0,-1,-1,0,94500.0f);
    if (q) {
        *(f32 *)(q+0x2c)=0.00166666671f;
        q[2]=D_L01_00221118.id[0];
    }
}
/* localdecomp:end func_L01_0035C2A8 */
