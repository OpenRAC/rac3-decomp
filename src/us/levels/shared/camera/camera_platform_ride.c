#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void vec_scale_us(void *, void *, f32);
#include "vu0.h"
extern struct CameraTransform camera_transform_us[];
#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/camera_types.h"

/* localdecomp:start func_L01_003E2790 */
#include "vu0.h"

extern s32 level_custom_gravity_us;

typedef struct {
    /* 0x000 */ u8 pad_00[0x454];
    /* 0x454 */ s32 unk_454;
} CameraPlatformRideEntry;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s16 unk_10;
} CameraPlatformRideLater;

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 unk_18;
} CameraPlatformRideGround;

typedef struct {
    /* 0x00 */ u8 pad_00[0xA4];
    /* 0xA4 */ f32 unk_A4;
} CameraPlatformRideMotion;


/* Carries the camera and its follow points along with a move of the hero, such as a moving
   platform's. While he stands on one, a rise of the ground is added to the move; in hero states
   11 and 12 the horizontal part is replaced by his tracked horizontal movement. */
void camera_platform_ride_us(CameraCarryObject *o,CameraCarryVector *movement) {
    extern f32 vec3_dot_us(void *, void *);
    extern void vec_scale_us(void *,void *,f32);
    CameraCarryVector delta,projection,adjusted,residual,old,duplicate;
    struct CameraPlatformRideVertical *d;
    struct CameraPlatformRideHeroInfo *hero;
    u8 *entry;
    u8 *motion;
    u8 *follow;
    CameraPlatformRideGround *ground;
    f32 dz, dot;
    CameraCarryVector *dv=&delta;
    *dv=*movement;
    entry=(u8 *)&camera_transform_us[o->player];
    follow=o->follow;
    d=follow+0x60;
    hero=entry+0x150;
    motion=entry+0x60;
    ground=hero->platform;
    if(ground && !level_custom_gravity_us) {
        s16 busy;
        do { busy=hero->busy; } while(0);
        if(!busy) {
            if(ground==d->platform) {
                dz=ground->unk_18-d->unk_11C;
                if(0.0f<dz) {
                    if(dv->f[2]<dz) dv->f[2]=dz;
                }
            } else d->platform=ground;
            d->unk_11C=((struct CameraPlatformRidePlatform *)hero->platform)->unk_18;
        } else d->platform=0;
    } else d->platform=0;
    {
        vu0_q a, b, c, t;
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(o->pos));
        __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*dv));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(b) : "j"(b), "j"(a));
        __asm__("lqc2 %0, %1" : "=j"(c) : "m"(*dv));
        __asm__("sqc2 %1, %0" : "=m"(o->pos) : "j"(b));
        __asm__("lqc2 %0, %1" : "=j"(t) : "m"(*(CameraCarryVector *)&d->unk_60));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(c) : "j"(c), "j"(t));
        __asm__("sqc2 %1, %0" : "=m"(*(CameraCarryVector *)&d->unk_60) : "j"(c));
    }
    __asm__("lqc2 $vf2,%0\n\tlqc2 $vf1,%1\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)&d->unk_00) : "m"(*dv) : "vf1","vf2");
    __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%1\n\tvadd.xyz $vf2,$vf2,$vf1\n\tsqc2 $vf2,%0" : "+m"(*(CameraCarryVector *)&d->unk_B0) : "m"(*dv) : "vf1","vf2");
    __asm__("lqc2 $vf2,%0\n\tlqc2 $vf1,%1\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)&d->unk_30) : "m"(*dv) : "vf1","vf2");
    __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%1\n\tvadd.xyz $vf2,$vf2,$vf1\n\tsqc2 $vf2,%0" : "+m"(*(CameraCarryVector *)(follow)) : "m"(*dv) : "vf1","vf2");
    dot=vec3_dot_us(dv->f,(motion+0x30));
    vec_scale_us(&projection,motion+0x30,dot);
    __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%1\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)&d->unk_10) : "m"(projection) : "vf1","vf2");
    if(!hero->busy && (!hero->platform || ((struct CameraPlatformRidePlatform *)hero->platform)->unk_AA!=0x22D || ((CameraPlatformRideEntry *)entry)->unk_454>=31))
        ((CameraCarryObjectFollow *)o->follow)->unk_200=dv->f[3];
    if((u32)(hero->unk_100-11)<2) {
        CameraPlatformRideLater *later=o->follow;
        later->unk_10=0;
        vec_scale_us(&adjusted,motion+0x80,((CameraPlatformRideMotion *)motion)->unk_A4);
        dot=vec3_dot_us((motion+0x30),dv->f);
        vec_scale_us(&residual,motion+0x30,dot);
        __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%2\n\tvsub.xyz $vf2,$vf2,$vf1\n\tlqc2 $vf1,%3\n\tsqc2 $vf1,%1\n\tsqc2 $vf2,%0" : "+m"(residual),"=m"(old) : "m"(*dv),"m"(o->pos) : "vf1","vf2");
        __asm__("lqc2 $vf2,%1\n\tlqc2 $vf1,%0\n\tvsub.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(adjusted) : "m"(residual) : "vf1","vf2");
        __asm__("lqc2 $vf1,%2\n\tlqc2 $vf2,%2\n\tsqc2 $vf1,%0\n\tlqc2 $vf1,%3\n\tvadd.xyz $vf2,$vf2,$vf1\n\tsqc2 $vf2,%1" : "=m"(duplicate),"=m"(o->pos) : "m"(adjusted),"m"(old) : "vf1","vf2");
        __asm__("lqc2 $vf2,%1\n\tlqc2 $vf1,%0\n\tvadd.xyz $vf1,$vf2,$vf1\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)&d->unk_60) : "m"(duplicate) : "vf1","vf2");
        __asm__("lqc2 $vf2,%0\n\tlqc2 $vf1,%1\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)&d->unk_00) : "m"(adjusted) : "vf1","vf2");
        __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%1\n\tvadd.xyz $vf2,$vf2,$vf1\n\tsqc2 $vf2,%0" : "+m"(*(CameraCarryVector *)&d->unk_B0) : "m"(adjusted) : "vf1","vf2");
        __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%0\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(CameraCarryVector *)(later)) : "m"(adjusted) : "vf1","vf2");
    }
}
/* localdecomp:end func_L01_003E2790 */
