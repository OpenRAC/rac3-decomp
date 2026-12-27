#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

typedef struct EmitterSplash {
    f32 x;
    f32 y;
    u8 pad08[0xC];
    s32 stage;
    f32 time;
    f32 time_step;
} EmitterSplash;
typedef struct O_L02_003532F0 {
    /* 0x00 */ u8 pad00[0x20];
    /* 0x20 */ s32 splash_max;
    /* 0x24 */ u8 pad24[0xC];
    /* 0x30 */ f32 drift_x;
    /* 0x34 */ f32 drift_y;
    /* 0x38 */ u8 unk_38[0x28];
    /* 0x60 */ u8 unk_60[0x10];
} O_L02_003532F0;

typedef struct SplashEmitterVars {
    /* 0x00 */ s32 id;
    /* 0x04 */ u8 pad04[0x1C];
    /* 0x20 */ s32 cnt20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 pad_30[0x8];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ s32 cnt40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 flag50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ u8 unk_5C[0x4];
    /* 0x60 */ u8 unk_60[0x10];
} SplashEmitterVars;

/* declared by functions of L02_00352C80.c, which this file was cut from */
extern s32 splash_emitter_splash_spawn(struct Moby *, SplashEmitterVars *);
extern void splash_emitter_splashes_update();

/* localdecomp:start func_L02_00353208 */
typedef struct {
    u8 b[16];
} __attribute__((aligned(16))) V16;

extern s32 splash_emitter_random_point(struct Moby *, SplashEmitterVars *, V16 *, f32);
extern f32 rand_range(f32, f32);
extern const f32 splash_emitter_anim_step_min;
extern const f32 splash_emitter_anim_step_max;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
} EmitterSplashPad08;


/* Starts a splash in a free slot of the emitter's pool, with a random size and animation speed.
   Returns 1 if it did, or if the chosen point was out of view, and 0 otherwise. */
s32 splash_emitter_splash_spawn(struct Moby *moby, SplashEmitterVars *pvars) {
    V16 point;
    EmitterSplash *splash;
    s32 r;
    s32 i;

    r = splash_emitter_random_point(moby, pvars, &point, 1.0f);
    if (r != 0) {
        if (r == -1) {
            return 1;
        }
        for (i = 0; i < pvars->cnt20; i++) {
            if (((EmitterSplash *)(pvars->unk_60))[i].stage == -1) {
                break;
            }
        }
        if (i < pvars->cnt20) {
            splash = &((EmitterSplash *)(pvars->unk_60))[i];
            *(V16 *)splash = point;
            ((EmitterSplashPad08 *)splash->pad08)->unk_08 = rand_range(pvars->unk_38, pvars->unk_3C);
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
extern struct SplashEmitterStages splash_emitter_stages[];

/* Advances every live splash of the emitter: moves it by the drift, steps through the five
   animation stages and frees it after the last. */
void splash_emitter_splashes_update(s32 unused, O_L02_003532F0 *pvars) {
    EmitterSplash *splash;
    s32 i;
    s32 stage;
    s32 next_stage;
    f32 overshoot;

    splash = (EmitterSplash *)(pvars->unk_60);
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
