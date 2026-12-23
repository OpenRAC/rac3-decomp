/* NTSC-U counterpart of func_L01_0035CAD0 (src/levels/shared/L01_0035C8D0.c). */
#include "common.h"
#include "vu0.h"
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S_38C110v;
extern f32 func_00389380(f32 a, f32 b);

/* localdecomp:start func_L01_0035BDC8 */
extern S_38C110v D_L01_001E2A40_0035BDC8;
typedef struct { u8 pad[0x2f]; u8 player; } State_0035CFC8;
extern State_0035CFC8 D_001425C0;
typedef struct { u8 pad; u8 level; u8 tail[0xEE]; } Row_0035CAD0;
extern Row_0035CAD0 D_L01_002C5640[];
extern u8 D_L01_001D66B0[8];
void func_L01_0035BDC8(S_38C110v *pos) {
    extern f32 func_00388A28(f32, f32);
    extern f32 func_0037E250(f32, f32);
    extern f32 func_L01_00440918(f32, f32);
    extern f32 func_00389380(f32, f32);
    extern void func_0037E4B8(void *, f32, f32, f32);
    extern void func_L01_00466F98(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void func_00388830(void *, void *, f32);
    extern s32 func_0037E208(s32, s32);
    extern void func_L01_0046CF70(void *, void *, s32, f32);
    extern void func_L01_0046D570(void *, s32, u32, s32, s32, void *, s32, s32, s32, s32, f32, f32);
    S_38C110v direction, velocity, spawn;
    s32 i, j, kind;
    f32 heading, scale, angle, azimuth, amount;
    f32 lifetime;
    vec_sub_ab(&direction, &D_L01_001E2A40_0035BDC8, pos);
    heading=func_00388A28(direction.x,direction.y);
    for (i=0;i<8;i++) {
        scale=func_0037E250(0.5f,1.0f);
        kind=(s32)func_L01_00440918(1.0f,2.0f);
        func_0037E250(0.05f,0.2f);
        lifetime=210000.0f;
        angle=func_0037E250(0.0f,1.39626336f);
        azimuth=func_00389380(heading,func_L01_00440918(0.0f,1.39626336f));
        func_0037E4B8(&velocity,scale*0.0166666675f,azimuth,angle);
        spawn.x=pos->x+func_L01_00440918(0.0f,0.1f);
        spawn.y=pos->y+func_L01_00440918(0.0f,0.1f);
        spawn.z=pos->z+func_L01_00440918(0.0f,0.1f);
        amount=func_0037E250(0.05f,0.2f);
        func_L01_00466F98(&spawn,&velocity,30,127,0x7F7F7F,kind,amount*lifetime,500.0f,1.0f,0.0f,1.0f);
    }
    if (((Row_0035CAD0 *)((u8 *)D_L01_002C5640+D_001425C0.player*0xF0))->level>=2) {
        vec_sub_ab(&velocity, &D_L01_001E2A40_0035BDC8, pos);
        func_00388830(&velocity,&velocity,func_0037E250(0.05f,0.1f));
        for (j=0;j<8;j++) {
            velocity.x+=func_0037E250(-0.03f,0.03f);
            velocity.y+=func_0037E250(-0.03f,0.03f);
            velocity.z+=func_0037E250(0.0f,0.03f);
            func_L01_0046CF70(pos,&velocity,(func_0037E208(25,40)),0.00405555591f);
        }
    }
    if (((Row_0035CAD0 *)((u8 *)D_L01_002C5640+D_001425C0.player*0xF0))->level>=3) {
        func_L01_0046D570(pos,40,0x64FFFFFF,2,4,D_L01_001D66B0,0,1,6,1,0.1f,1.04999995f);
        func_L01_0046D570(pos,30,0x3C3882F7,2,0,D_L01_001D66B0,0,0,6,1,0.4f,2.04999995f);
        func_L01_0046D570(pos,40,0x323882F7,0,2,D_L01_001D66B0,0,4,6,1,0.15f,1.64999998f);
        func_L01_0046D570(pos,27,0x3C0045F7,2,0,D_L01_001D66B0,3,0,6,1,0.5f,2.34999990f);
        func_L01_0046D570(pos,27,0x1E0045F7,1,-2,D_L01_001D66B0,3,4,6,1,0.3f,1.75f);
    }
}
/* localdecomp:end func_L01_0035BDC8 */
