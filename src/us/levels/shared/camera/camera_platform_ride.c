#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003E4580 (src/levels/shared/L01_003E3930.c). */
#include "common.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[80];
    u8 *p50;
    u8 pad2[1036];
} CameraCurrentView;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void func_003886E8(void *, void *, f32);
#include "vu0.h"
extern CameraCurrentView camera_transform_us[];
#include "vu0.h"

/* localdecomp:start func_L01_003E2790 */
#include "vu0.h"
typedef union { u128_t q; f32 f[4]; } CameraCarryVector;
typedef struct { u8 bytes[0xC0]; } Memory_003E4580;
typedef struct { u8 p0[0x30]; CameraCarryVector pos; u8 p40[0x30]; u8 *follow; u8 p74[0x20]; s32 player; } CameraCarryObject;

extern CameraCurrentView camera_transform_us[];
extern s32 level_custom_gravity_us;
void camera_platform_ride_us(CameraCarryObject *o,CameraCarryVector *movement) {
    extern f32 func_00388730(void *, void *);
    extern void func_003886E8(void *,void *,f32);
    CameraCarryVector delta,projection,adjusted,residual,old,duplicate;
    u8 *d,*hero,*entry,*motion,*follow,*ground;
    f32 dz, dot;
    CameraCarryVector *dv=&delta;
    *dv=*movement;
    entry=(u8 *)&camera_transform_us[o->player];
    follow=o->follow;
    d=follow+0x60;
    hero=entry+0x150;
    motion=entry+0x60;
    ground=*(u8 **)(hero+0xF8);
    if(ground && !level_custom_gravity_us) {
        s16 busy;
        do { busy=*(s16 *)(hero+0x124); } while(0);
        if(!busy) {
            if(ground==*(u8 **)(d+0x118)) {
                dz=*(f32 *)(ground+0x18)-*(f32 *)(d+0x11C);
                if(0.0f<dz) {
                    if(dv->f[2]<dz) dv->f[2]=dz;
                }
            } else *(u8 **)(d+0x118)=ground;
            *(f32 *)(d+0x11C)=*(f32 *)(*(u8 **)(hero+0xF8)+0x18);
        } else *(s32 *)(d+0x118)=0;
    } else *(s32 *)(d+0x118)=0;
    {
        vu0_q a, b, c, t;
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(o->pos));
        __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*dv));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(b) : "j"(b), "j"(a));
        __asm__("lqc2 %0, %1" : "=j"(c) : "m"(*dv));
        __asm__("sqc2 %1, %0" : "=m"(o->pos) : "j"(b));
        __asm__("lqc2 %0, %1" : "=j"(t) : "m"(*(CameraCarryVector *)(d + 0x60)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(c) : "j"(c), "j"(t));
        __asm__("sqc2 %1, %0" : "=m"(*(CameraCarryVector *)(d + 0x60)) : "j"(c));
    }
    __asm__("lqc2 $vf2,%0\n\tlqc2 $vf1,%1\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)(d)) : "m"(*dv) : "vf1","vf2");
    __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%1\n\tvadd.xyz $vf2,$vf2,$vf1\n\tsqc2 $vf2,%0" : "+m"(*(CameraCarryVector *)(d+0xB0)) : "m"(*dv) : "vf1","vf2");
    __asm__("lqc2 $vf2,%0\n\tlqc2 $vf1,%1\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)(d+0x30)) : "m"(*dv) : "vf1","vf2");
    __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%1\n\tvadd.xyz $vf2,$vf2,$vf1\n\tsqc2 $vf2,%0" : "+m"(*(CameraCarryVector *)(follow)) : "m"(*dv) : "vf1","vf2");
    dot=func_00388730(dv->f,(f32 *)(motion+0x30));
    func_003886E8(&projection,motion+0x30,dot);
    __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%1\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)(d+0x10)) : "m"(projection) : "vf1","vf2");
    if(!*(s16 *)(hero+0x124) && (!*(u8 **)(hero+0xF8) || *(s16 *)(*(u8 **)(hero+0xF8)+0xAA)!=0x22D || *(s32 *)(entry+0x454)>=31))
        *(f32 *)(o->follow+0x200)=dv->f[3];
    if((u32)(*(s32 *)(hero+0x100)-11)<2) {
        u8 *later=o->follow;
        *(s16 *)(later+0x10)=0;
        func_003886E8(&adjusted,motion+0x80,*(f32 *)(motion+0xA4));
        dot=func_00388730((f32 *)(motion+0x30),dv->f);
        func_003886E8(&residual,motion+0x30,dot);
        __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%2\n\tvsub.xyz $vf2,$vf2,$vf1\n\tlqc2 $vf1,%3\n\tsqc2 $vf1,%1\n\tsqc2 $vf2,%0" : "+m"(residual),"=m"(old) : "m"(*dv),"m"(o->pos) : "vf1","vf2");
        __asm__("lqc2 $vf2,%1\n\tlqc2 $vf1,%0\n\tvsub.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(adjusted) : "m"(residual) : "vf1","vf2");
        __asm__("lqc2 $vf1,%2\n\tlqc2 $vf2,%2\n\tsqc2 $vf1,%0\n\tlqc2 $vf1,%3\n\tvadd.xyz $vf2,$vf2,$vf1\n\tsqc2 $vf2,%1" : "=m"(duplicate),"=m"(o->pos) : "m"(adjusted),"m"(old) : "vf1","vf2");
        __asm__("lqc2 $vf2,%1\n\tlqc2 $vf1,%0\n\tvadd.xyz $vf1,$vf2,$vf1\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)(d+0x60)) : "m"(duplicate) : "vf1","vf2");
        __asm__("lqc2 $vf2,%0\n\tlqc2 $vf1,%1\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)(d)) : "m"(adjusted) : "vf1","vf2");
        __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%1\n\tvadd.xyz $vf2,$vf2,$vf1\n\tsqc2 $vf2,%0" : "+m"(*(CameraCarryVector *)(d+0xB0)) : "m"(adjusted) : "vf1","vf2");
        __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%0\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)(later)) : "m"(adjusted) : "vf1","vf2");
    }
}
/* localdecomp:end func_L01_003E2790 */
