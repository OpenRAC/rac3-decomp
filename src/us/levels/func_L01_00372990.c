/* NTSC-U counterpart of func_L01_003739C0 (src/levels/shared/L01_00373438.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00372990 */
typedef int Q_003739C0 __attribute__((mode(TI)));
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_003739C0;
typedef struct {
    u8 pad0[0xBD8];
    u8 *target_now;
    u8 padBDC[0x1210 - 0xBDC];
    s32 fire_button;
    u8 pad1214[0x1430 - 0x1214];
    u8 *lockon;
    u8 pad1434[0x16B0 - 0x1434];
    s32 cam_mode;
    u8 pad16B4[0x16D4 - 0x16B4];
    s32 pulse;
    s32 alpha;
    u8 pad16DC[0x25C0 - 0x16DC];
    u8 *moby;
    s32 state;
    u8 pad25C8[0x25E9 - 0x25C8];
    u8 firing;
} H_003739C0;
extern H_003739C0 D_001A4BE0;
extern u8 D_001425C0[];
extern u8 D_00142A60[];
extern u8 D_L01_002C5640[][240];
extern u8 *D_001D52FC;
extern s32 D_L01_001E1DB0;
extern s32 D_L01_001E1DB4;
extern s32 D_L01_001E1DD0_00372990;
extern u8 D_L01_001DDA50[] __attribute__((section(".sdata")));
extern u8 D_L01_001DDA60[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDA50, 8");
__asm__(".extern D_L01_001DDA60, 8");
extern V_003739C0 D_L01_001E2A60;
extern u8 D_L01_002B3AC0_00372990[];
void func_L01_00372990(u8 *obj)
{
    extern void func_L01_004FC518_00372990(s32,s32);
    extern s32 func_00388398(void *);
    extern void func_003888C8(void *,void *,void *);
    extern void func_00388830(void *,void *,f32);
    extern u8 *func_L01_0044D930(void *,void *,f32,f32,f32,f32,f32,s32);
    extern u8 *func_0037E0B8(void *);
    extern void func_003886E8(void *,void *,f32);
    extern s32 func_L01_004C7588(f32,f32);
    extern void func_L01_003F4D78(s32,void *,s32,s32,s32,s32,s32,f32,f32,f32,f32,f32,f32,f32);
    extern s32 func_L01_0050D8F8(s32,s32);
    extern void func_L01_004E6A08(s32);
    extern s32 func_L01_003F0118(void *,s32);
    extern f32 func_0037E250(f32,f32);
    extern s32 func_0039FE80(s32,s32,void *);
    extern s32 func_L01_00373738(void *,void *,void *,f32);
    extern void func_L01_004026A0(void (*)(u8 *),void *);
    extern void func_L01_003735E0(u8 *);
    extern void func_L01_00372F48(u8 *);
    extern void func_L01_004E6CB0(void);
    extern s32 func_L01_0050DA08(s32);
    extern void func_L01_003F0338(s32,s32);
    extern s32 func_L01_003F0080(s32,s32);
    V_003739C0 pos,delta;
    u8 *p=*(u8 **)(obj+0x68);
    u8 *target,*data;
    u8 category;
    u8 *weapon;
    u8 *kind;
    u8 *tier;
    u8 *dst;
    if(obj[0x20]==0) {
        obj[0x30]=255;
        D_L01_001E1DB4=0;
        *(s32 *)(p+0x58)=-1;
        obj[0x20]=1;
    }
    if(D_001A4BE0.state==1) func_L01_004FC518_00372990(29,1);
    weapon=D_L01_002C5640[D_001425C0[0x5F]];
    if(weapon[1]>=2)D_00142A60[0x5F]|=32;
    if(D_001A4BE0.lockon)D_001A4BE0.target_now=D_001A4BE0.lockon;
    func_00388398(&D_L01_001E1DB0);
    kind=D_L01_002C5640[D_001425C0[0x5F]];
    category=kind[1];
    if(category==3)*(s16 *)(obj+0x7C)=7;
    if(category==2)*(s16 *)(obj+0x7C)=3;
    else if(category==1)*(s16 *)(obj+0x7C)=1;
    tier=D_L01_002C5640[D_001425C0[0x5F]];
    if(tier[1]>=4)
        func_003888C8(&pos,D_L01_001DDA50,obj+0xC0);
    else func_003888C8(&pos,D_L01_001DDA60,obj+0xC0);
    vec_add_ab(&pos, &pos, obj + 0x10);
    dst=p+0x10;
    *(Q_003739C0 *)dst=*(Q_003739C0 *)&pos;
    func_00388830(p+0x40,obj+0xD0,-20.0f);
    func_00388830(p+0x30,obj+0xD0,-20.0f);
    func_00388830(p+0x30,p+0x30,1.0f);
    if(D_001A4BE0.lockon)target=D_001A4BE0.target_now;
    else target=func_L01_0044D930(p+0x10,p+0x30,0.034906585f,0.034906585f,35.0f,0.05235988f,0.05235988f,1);
    if(target) {
        *(Q_003739C0 *)&delta=*(Q_003739C0 *)(target+16);
        data=func_0037E0B8(target);
        if(data) {
            func_003886E8(&delta,target+0xE0,*(f32 *)(data+16));
            vec_add_ba(&delta, &delta, target + 0x10);
        }
    }
    if(D_001A4BE0.state==29) {
        func_00388830(p+0x30,&D_L01_001E2A60,20.0f);
        vec_add_ab(p, p + 0x30, &pos);
        func_L01_003F4D78(0,obj,func_L01_004C7588(1.0f,150.0f),0,33,-1,4,0.8f,0.0f,90.0f,0.5f,0.5f,40.0f,40.0f);
    } else {
        D_001A4BE0.pulse=0;
        D_001A4BE0.alpha=0;
        func_00388830(p+0x30,D_001A4BE0.moby+0xC0,20.0f);
        vec_add_ab(p, p + 0x30, &pos);
    }
    if((*(s32 *)(D_001D52FC+0x1A4)&D_001A4BE0.fire_button) ||
       ((*(s32 *)(D_001D52FC+0x1A0)&8) && D_001A4BE0.state==29)) {
        D_L01_001E1DB4++;
        *(s32 *)(p+0x54)=20;
        if(D_L01_001E1DB0<=0) {
            if(func_L01_0050D8F8(-1,1)) {
                D_L01_001E1DD0_00372990=1;
                func_L01_004E6A08(-1);
                *(s32 *)(p+0x58)=func_L01_003F0118(D_L01_002B3AC0_00372990,0);
                func_00388830(&delta,p+0x30,func_0037E250(60.0f,80.0f)*0.0166666675f);
                func_0039FE80(1,0,obj);
                if(D_001A4BE0.cam_mode)
                    func_00388830(&delta,&D_L01_001E2A60,func_0037E250(60.0f,80.0f)*0.0166666675f);
                func_L01_00373738(obj,p+0x10,&delta,0.5f);
                D_L01_001E1DB0=30;
                func_L01_004026A0(func_L01_003735E0,obj);
                func_L01_00372F48(obj);
            } else if((*(s32 *)(D_001D52FC+0x1A4)&D_001A4BE0.fire_button) || D_L01_001E1DD0_00372990==1) {
                func_0039FE80(5,0,obj);
                D_L01_001E1DD0_00372990=0;
            }
        }
    } else {
        func_L01_004E6CB0();
        if(*(s32 *)(p+0x54)<=0)D_L01_001E1DB4=0;
    }
    if(!(*(s32 *)(D_001D52FC+0x1A0)&D_001A4BE0.fire_button) || !func_L01_0050DA08(-1) || !D_001A4BE0.firing) {
        if(*(s32 *)(p+0x58)<0)return;
        func_L01_003F0338(*(s32 *)(p+0x58),0);
        *(s32 *)(p+0x58)=-1;
    }
    if(*(s32 *)(p+0x58)>0 && !func_L01_003F0080(*(s32 *)(p+0x58)-1,0))
        *(s32 *)(p+0x58)=-1;
}
/* localdecomp:end func_L01_00372990 */
