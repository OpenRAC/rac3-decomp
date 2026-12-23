#include "common.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L01_0035C620: the 60 Hz values (1/60 for 0.02, life not rescaled to 50 Hz, -1/30 for -0.04, 0.1 for 0.12, 0.05 for 0.06, life 10..20 for 8..17, 0.0016667 for 0.0024). */

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} __attribute__((aligned(16))) S_38C110v;
    f32 w;
typedef struct { u8 pad[0x2f]; u8 player; } State_0035C620;
extern State_0035C620 D_001425C0;
typedef struct { u8 pad0; u8 active; u8 pad2[238]; } Row_0035C620;
typedef struct { u8 pad[0xd4]; u8 *id; u8 pad2[0xac]; u8 *textures; } Tex_0035C620;
extern f32 D_001A4EC0[];
extern Row_0035C620 D_L01_002C5640[];
extern Tex_0035C620 D_L01_00221118;
/* localdecomp:start func_L01_0035C620 */
extern f32 func_00388770(void *);
extern void func_00388830(void *,void *,f32);
extern f32 func_L01_00440918(f32,f32);
extern f32 func_0037E250(f32,f32);
extern void func_003886E8(void *,void *,f32);
extern s32 func_0037E208(s32,s32);
extern s32 func_0013D3E0(void);
extern void func_L01_004C6EC8(void *,void *);
extern u8 *func_L01_00466F98(void *,void *,s32,s32,u32,s32,f32,f32,f32,f32,f32);
extern s32 func_0037E1D8(s32);
extern void func_003BF6A8(void *,f32);
extern u8 *func_L01_00462190(void *,void *,u32,s32,s32,s32,s32,s32,s32,f32);
void func_L01_0035C620(u8 *m, s128 *from, s128 *to) {
    S_38C110v a,b,vel,pos,step,last;
    void *vars;
    f32 speed;
    f32 scale;
    s32 pieces;
    s32 i,life,mode;
    /* FAKEMATCH: tex pinned to $s4 and colour to $s1; without the 50 Hz life rescale, plain C gives tex $s5 and the loop counter $s4 (retail swaps them), and pinning tex alone shifts the tail registers by one */
    register s32 tex __asm__("$20");
    u32 c;
    register u32 colour __asm__("$17");
    s32 type;
    s32 off;
    u8 *p;
    u8 *q;
    S_38C110v *v;
    *(s128 *)&a=*from;
    vars=*(void **)(m+0x68);
    *(s128 *)&b=*to;
    if (!vars) return;
    speed=func_00388770(vars);
    pieces=(s32)(speed/0.1f);
    *(s128 *)&pos=*(s128 *)&b;
    vec_sub_ab(&step, &a, &b);
    func_00388830(&step,&step,speed/(f32)pieces);
    for (i=0;i<pieces;i++) {
        tex=(s32)func_L01_00440918(1.0f,3.0f);
        scale=func_0037E250(0.1f,0.3f);
        func_003886E8(&vel,D_001A4EC0,-(scale*0.0166666675f));
        life=func_0037E208(3,6);
        if (func_0013D3E0()&2) {
            mode=64;
            c=0x407fff;
        } else {
            c=0x4040ff;
            mode=96;
        }
        off=D_001425C0.player*sizeof(Row_0035C620);
        type=((Row_0035C620 *)(off+(s32)D_L01_002C5640))->active;
        if (!type) c=0x107f7f;
        switch (type) {
        case 2: c=0x1010af; break;
        case 3: c=0x1010af; break;
        }
        v=&vel;
        func_L01_004C6EC8(v,v);
        p=func_L01_00466F98(&pos,v,life,mode,c,tex,42000.0f,1000.0f,1.0f,0.0f,0.0f);
        vec_add_ab(&pos, &pos, &step);
        if (p) {
            if (func_0037E1D8(2)) p[2]=D_L01_00221118.textures[4]; else p[2]=D_L01_00221118.textures[5];
            if (mode==64) p[3]=72; else p[3]=68;
        }
    }
    if (((Row_0035C620 *)(D_001425C0.player*sizeof(Row_0035C620)+(s32)D_L01_002C5640))->active) {
        func_003886E8(&last,vars,-0.0333333351f);
        colour=0x7f80dfff;
        func_003BF6A8(&last,0.100000009f);
        last.z+=0.0500000045f;
        if (func_0037E1D8(2)) colour=0x7f407fff;
        switch (((Row_0035C620 *)(D_001425C0.player*sizeof(Row_0035C620)+(s32)D_L01_002C5640))->active) {
        case 2: colour=0x7f1010af; break;
        case 3: colour=0x7f1010af; break;
        }
        func_L01_004C6EC8(&last,&last);
        life=func_0037E208(10,20);
        q=func_L01_00462190(m+0x10,&last,colour,255,life,0,-1,-1,0,94500.0f);
        if (q) {
            *(f32 *)(q+0x2c)=0.00166666671f;
            q[2]=D_L01_00221118.id[0];
        }
    }
}
/* localdecomp:end func_L01_0035D358 */
