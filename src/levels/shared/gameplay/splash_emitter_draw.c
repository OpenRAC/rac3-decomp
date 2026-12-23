#include "common.h"
#include "names/levels/shared.h"

typedef struct EmitterSplash {
    f32 x;
    f32 y;
    u8 pad08[0xC];
    s32 state;
    f32 t18;
    f32 t1C;
} EmitterSplash;
typedef struct SplashStage {
    f32 thr;
    f32 pad[6];
} SplashStage;
typedef struct O_L02_003532F0 {
    u8 pad00[0x20];
    s32 count;
    u8 pad24[0xC];
    f32 vx;
    f32 vy;
} O_L02_003532F0;

typedef struct SplashEmitterVars {
    s32 id;
    u8 pad04[0x1C];
    s32 cnt20;
    s32 a24;
    s32 a28;
    s32 r2C;
    u8 pad30[0x10];
    s32 cnt40;
    s32 a44;
    s32 a48;
    s32 r4C;
    s32 flag50;
    f32 f54;
    f32 f58;
} SplashEmitterVars;
typedef struct SplashEmitterMoby {
    u8 pad00[0x20];
    u8 b20;
    u8 pad21[0x47];
    SplashEmitterVars *sub;
} SplashEmitterMoby;

/* declared by functions of L02_00352C80.c, which this file was cut from */
extern void splash_emitter_draw(u8 *);

/* localdecomp:start func_L02_003536B8 */
extern void splash_emitter_splashes_draw(s32);
/* Draw callback of the effect emitter: draws the splashes held in the moby's pvars. */
void splash_emitter_draw(u8 *moby) {
    splash_emitter_splashes_draw(*(s32 *)(moby + 0x68));
}
/* localdecomp:end func_L02_003536B8 */
