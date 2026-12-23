#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

typedef struct EmitterSplash {
    f32 x;
    f32 y;
    u8 pad08[0xC];
    s32 stage;
    f32 time;
    f32 time_step;
} EmitterSplash;
typedef struct SplashStage {
    f32 duration;
    f32 pad[6];
} SplashStage;
typedef struct O_L02_003532F0 {
    u8 pad00[0x20];
    s32 splash_max;
    u8 pad24[0xC];
    f32 drift_x;
    f32 drift_y;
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
extern s32 splash_emitter_splash_spawn(SplashEmitterMoby *, SplashEmitterVars *);
extern void splash_emitter_splashes_update();

/* localdecomp:start func_L02_00353208 */
typedef struct {
    u8 b[16];
} __attribute__((aligned(16))) V16_00353208;

extern s32 splash_emitter_random_point(SplashEmitterMoby *, SplashEmitterVars *, V16_00353208 *, f32);
extern f32 rand_range(f32, f32);
extern const f32 splash_emitter_anim_step_min;
extern const f32 splash_emitter_anim_step_max;

/* Starts a splash in a free slot of the emitter's pool, with a random size and animation speed.
   Returns 1 if it did, or if the chosen point was out of view, and 0 otherwise. */
s32 splash_emitter_splash_spawn(SplashEmitterMoby *moby, SplashEmitterVars *pvars) {
    V16_00353208 point;
    EmitterSplash *splash;
    s32 r;
    s32 i;

    r = splash_emitter_random_point(moby, pvars, &point, 1.0f);
    if (r != 0) {
        if (r == -1) {
            return 1;
        }
        for (i = 0; i < pvars->cnt20; i++) {
            if (((EmitterSplash *)((u8 *)pvars + 0x60))[i].stage == -1) {
                break;
            }
        }
        if (i < pvars->cnt20) {
            splash = &((EmitterSplash *)((u8 *)pvars + 0x60))[i];
            *(V16_00353208 *)splash = point;
            *(f32 *)(splash->pad08 + 8) = rand_range(*(f32 *)((u8 *)pvars + 0x38), *(f32 *)((u8 *)pvars + 0x3C));
            {
                f32 lo = splash_emitter_anim_step_min;
                f32 hi = splash_emitter_anim_step_max;
                splash->stage = 0;
                splash->time = 0.0f;
                splash->time_step = rand_range(lo, hi);
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L02_00353208 */

/* localdecomp:start func_L02_003532F0 */
extern SplashStage splash_emitter_stages[];

/* Advances every live splash of the emitter: moves it by the drift, steps through the five
   animation stages and frees it after the last. */
void splash_emitter_splashes_update(s32 unused, O_L02_003532F0 *pvars) {
    EmitterSplash *splash;
    s32 i;
    s32 stage;
    s32 next_stage;
    f32 overshoot;

    splash = (EmitterSplash *)((u8 *)pvars + 0x60);
    for (i = 0; i < pvars->splash_max; i++) {
        stage = splash->stage;
        if (stage != -1) {
            splash->time = splash->time + splash->time_step;
            if (splash_emitter_stages[stage].duration < splash->time) {
                next_stage = stage + 1;
                overshoot = splash->time - splash_emitter_stages[stage].duration;
                splash->stage = next_stage;
                splash->time = overshoot;
                if (next_stage >= 5) {
                    splash->stage = -1;
                }
            }
            splash->x = splash->x + pvars->drift_x;
            splash->y = splash->y + pvars->drift_y;
        }
        splash++;
    }
}
/* localdecomp:end func_L02_003532F0 */
