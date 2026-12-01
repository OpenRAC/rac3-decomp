/* NTSC-U counterpart of func_L01_0035F048 (src/levels/shared/L01_0035E450.c). */
#include "common.h"
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S_38C110v;
typedef struct {
    u8 unk0;
    u8 type;
    u8 pad[238];
} Entry_0035F048;
#include "vu0.h"
extern Entry_0035F048 D_L01_002C5640[];
#include "vu0.h"
#include "vu0.h"
extern f32 func_00388770(void *);


/* localdecomp:start func_L01_0035E2F8 */
#include "vu0.h"
typedef struct { u8 pad[0x57]; u8 player; } State_0035F048;
typedef struct { u8 pad[0x5C]; u8 *id; } Runtime_0035F048;
extern State_0035F048 D_001425C0;
extern Runtime_0035F048 D_L01_00221118;
extern Entry_0035F048 D_L01_002C5640[];
extern S_38C110v D_001A4EC0;
void func_L01_0035E2F8(u8 *moby,s128 *start,s128 *end) {
    extern f32 func_00388770(void *);
    extern void func_00388830(void *out,void *in,f32 length);
    extern f32 func_L01_00440918(f32,f32);
    extern f32 func_0037E250(f32,f32);
    extern void func_003886E8(s128 *,s128 *,f32);
    extern s32 func_0037E208(s32,s32);
    extern s32 func_0013D3E0(void);
    extern u8 *func_L01_00466F98(S_38C110v *,S_38C110v *,s32,s32,u32,s32,f32,f32,f32,f32,f32);
    S_38C110v a,b,velocity,current,step;
    s32 i;
    s32 count;
    s32 kind,life,alpha;
    u32 color;
    u8 type;
    u8 *particle;
    f32 length;
    f32 speed;
    *(s128 *)&a=*start;
    *(s128 *)&b=*end;
    length=func_00388770(*(void **)(moby+0x68));
    current=b;
    count=(s32)(length/0.1f);
    vec_sub_ab(&step, &a, &b);
    func_00388830(&step,&step,length/(f32)count);
    i=0;
    while (i<count-2) {
        kind=(s32)func_L01_00440918(1.0f,3.0f);
        speed=func_0037E250(0.1f,0.2f);
        func_003886E8((s128 *)&velocity,(s128 *)&D_001A4EC0,-(speed*0.0166666675f));
        life=func_0037E208(3,6);
        if (func_0013D3E0()&2) {alpha=0x40;color=0x4080FF;} else {alpha=0x60;color=0x4080FF;}
        type=((Entry_0035F048 *)(D_001425C0.player*sizeof(Entry_0035F048)+(s32)D_L01_002C5640))->type;
        if (type>=3) {
            if (func_0013D3E0()&2) {alpha=0x40;color=0x407FFF;}
            else {alpha=0x60;color=0x4040FF;}
        } else if (type==2) {
            if (func_0013D3E0()&2) {alpha=0x40;color=0x4080FF;}
            else {alpha=0x60;color=0x4080FF;}
        } else if (type==1) {
            if (func_0013D3E0()&2) {alpha=0x40;color=0x407F7F;}
            else {alpha=0x60;color=0x40AFAF;}
        }
        particle=func_L01_00466F98(&current,&velocity,(life),alpha,color,kind,63000.00390625f,10000.0f,1.0f,0.0f,0.0f);
        vec_add_ab(&current, &current, &step);
        if (particle) {
            particle[2]=D_L01_00221118.id[0];
            particle[3]=alpha==0x40?0x48:0x44;
        }
        i++;
    }
}
/* localdecomp:end func_L01_0035E2F8 */
