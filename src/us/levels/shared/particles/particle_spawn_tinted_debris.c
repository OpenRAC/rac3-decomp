#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00475F28 (src/levels/shared/L01_00472C98.c). */
#include "common.h"
#include "vu0.h"
extern u8 func_0037E208(s32, s32);
extern s32 func_0037E1D8(s32);
extern f32 func_0037E250(f32, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
typedef int s128_00470258 __attribute__((mode(TI)));
typedef struct {
    s128_00470258 v;
    s32 f10;
    s32 f14;
    s16 f18;
    u8 f1A;
} SplineMeasureHeader;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s32 f4;
    u8 f8;
    u8 f9;
    s16 fA;
    f32 fC;
    s128_00470258 f10;
    SplineMeasureHeader sub;
} LandingSparkParticle;
extern LandingSparkParticle *particle_alloc(s32);
extern u8 func_0037E208(s32, s32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/hero.h"
#include "vu0.h"


/* localdecomp:start func_L01_00472700 */
typedef int Q_00475F28 __attribute__((mode(TI)));
extern u8 *tinted_debris_textures_us[];
u8 *particle_spawn_tinted_debris(Q_00475F28 *pos, Q_00475F28 *vel, s32 unused, u8 flag, f32 scale, f32 value) {
    extern LandingSparkParticle *particle_alloc(s32);
    extern u8 func_0037E208(s32, s32);
    extern s32 func_0037E1D8(s32);
    extern f32 func_0037E250(f32, f32);
    u8 *p = (u8 *)particle_alloc(128);
    u8 *s;
    s32 choice;
    if (p != 0) {
        p[3]=72;
        p[1]=0;
        p[9]=66;
        s=p+32;
        choice=func_0037E208(0,3);
        if (choice==0) p[2]=tinted_debris_textures_us[0][0];
        else if (choice==1) p[2]=tinted_debris_textures_us[0][1];
        else if (choice>=2) p[2]=tinted_debris_textures_us[0][2];
        *(f32 *)(p+12)=scale*210000.0f;
        p[8]=func_0037E1D8(255);
        *(s16 *)(p+10)=(func_0037E208(100,120));
        s[28]=0;
        *(f32 *)(s+16)=1.0f / *(s16 *)(p+10);
        *(f32 *)(s+20)=value;
        s[29]=flag;
        *(Q_00475F28 *)(p+16)=*pos;
        *(Q_00475F28 *)s=*vel;
        *(f32 *)(s+12)=func_0037E250(1.6f,6.0f)*0.000277777785f;
    }
    return p;
}
/* localdecomp:end func_L01_00472700 */
