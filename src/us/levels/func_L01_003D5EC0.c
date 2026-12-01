/* NTSC-U counterpart of func_L01_003D79D0 (src/levels/shared/L01_003D7168.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"


/* localdecomp:start func_L01_003D5EC0 */
#include "vu0.h"
extern s32 D_L01_001DF494;
extern s32 D_L01_001DF498;
extern s32 D_L01_001D545C;
extern u8 *D_L01_00221118[];
__asm__(".extern D_L01_001DF494, 4");
__asm__(".extern D_L01_001DF498, 4");
__asm__(".extern D_L01_001D545C, 16");
void func_L01_003D5EC0(u8 *obj, void *parent) {
    extern void func_L01_00440A88(void *,f32,f32);
    extern f32 func_L01_004408C0_003D5EC0(f32,f32);
    extern void func_003886E8(void *,void *,f32);
    extern s32 func_L01_00440848_003D5EC0(s32);
    extern s32 func_L01_00440878_003D5EC0(s32,s32);
    extern u8 *func_L01_0046DCB8(void *,void *,s32,s32,s32,s32,s32,f32,f32,f32,s32);
    vu0_v4 velocity, extra;
    s32 i;
    s32 color;
    f32 size, rotation;
    u8 *particle;
    u8 *data=*(u8 **)(obj+0x68);
    for(i=1;i>=0;i--) {
        func_L01_00440A88(&velocity,0.0166666675f,0.0416666679f);
        if(data[0xBE]==0) {
            velocity.z=fabs_asm(velocity.z)+func_L01_004408C0_003D5EC0(*(f32 *)(data+0xA4)*3.5f,*(f32 *)(data+0xA4)*5.25f)*0.0166666675f;
        } else {
            func_003886E8(&extra,data,func_L01_004408C0_003D5EC0(*(f32 *)(data+0xA4)*3.5f,*(f32 *)(data+0xA4)*5.25f)*0.0166666675f);
            vec_add_ab(&velocity,&extra,&velocity);
        }
        rotation=15.6f;
        size=func_L01_004408C0_003D5EC0(0.06f,0.22f);
        color=func_L01_00440848_003D5EC0(3)?D_L01_001DF498:D_L01_001DF494;
        switch(D_L01_001D545C) {
        case 32:
            color=func_L01_00440848_003D5EC0(3)?0x364E4E:0x688383;
            rotation=*(f32 *)(data+0xA8);
            break;
        case 41: color=func_L01_00440848_003D5EC0(3)?0x605129:0x5A523E;break;
        case 42: color=func_L01_00440848_003D5EC0(3)?0x263438:0x273538;break;
        }
        particle=func_L01_0046DCB8(parent,&velocity,(func_L01_00440878_003D5EC0(90,150)),color,-2,127,127,size*210000.0f,size*210000.0f,rotation*0.000277777785f,0);
        if(particle) {
            particle[2]=D_L01_00221118[0x61][func_L01_00440848_003D5EC0(3)+10];
            particle[3]=68;
        }
    }
}
/* localdecomp:end func_L01_003D5EC0 */
