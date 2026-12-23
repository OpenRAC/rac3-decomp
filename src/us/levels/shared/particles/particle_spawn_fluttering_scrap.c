#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004749C8 (src/levels/shared/L01_00472C98.c). */
#include "common.h"
#include "vu0.h"
extern u8 func_L01_00440878_00471248(s32, s32);
extern s32 func_L01_00440848_00471248(s32);
extern f32 func_L01_004408C0_00471248(f32, f32);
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
extern LandingSparkParticle *func_L01_0045E438_00471248(s32);
extern u8 func_L01_00440878_00471248(s32, s32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"


/* localdecomp:start func_L01_00471248 */
typedef int Q_004749C8 __attribute__((mode(TI)));
extern u8 *fluttering_scrap_textures_us[];
u8 *particle_spawn_fluttering_scrap(Q_004749C8 *pos, Q_004749C8 *vel, s32 life)
{
    extern LandingSparkParticle *func_L01_0045E438_00471248(s32);
    extern s32 func_L01_00440848_00471248(s32);
    extern f32 func_L01_004408C0_00471248(f32, f32);
    extern u8 func_L01_00440878_00471248(s32, s32);
    extern f32 func_L01_00440978_00471248(void);
    u8 *p = (u8 *)func_L01_0045E438_00471248(121);
    u8 *s;
    if (p != 0) {
        p[9] = 66;
        p[3] = func_L01_00440848_00471248(4) ? 72 : 68;
        p[1] = 0;
        s = p + 32;
        p[2] = *fluttering_scrap_textures_us[0];
        *(f32 *)(p + 12) = func_L01_004408C0_00471248(0.05f, 0.15f) * 210000.0f;
        p[8] = func_L01_00440848_00471248(255);
        *(s16 *)(p + 10) = (life);
        *(Q_004749C8 *)(p + 16) = *pos;
        *(Q_004749C8 *)s = *vel;
        *(f32 *)(s + 12) = func_L01_004408C0_00471248(0.6f, 2.6f) * 0.000277777785f;
        *(f32 *)(s + 24) = *(f32 *)(p + 12) * 2.0f;
        *(s16 *)(s + 22) = func_L01_00440878_00471248(0, 3);
        *(s16 *)(s + 20) = ((life / 2));
        *(f32 *)(s + 28) = func_L01_00440978_00471248();
    }
    return p;
}
/* localdecomp:end func_L01_00471248 */
