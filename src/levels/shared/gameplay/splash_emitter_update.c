#include "common.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


typedef struct SplashEmitterVars {
    s32 chunk;
    u8 pad04[0x1C];
    s32 splash_max;
    s32 splash_delay_min;
    s32 splash_delay_max;
    s32 splash_timer;
    u8 pad30[0x10];
    s32 debris_max;
    s32 debris_delay_min;
    s32 debris_delay_max;
    s32 debris_timer;
    s32 flames_enabled;
    f32 flame_rate;
    f32 flame_accum;
} SplashEmitterVars;

/* localdecomp:start func_L02_00352C80 */
extern s32 current_chunk[];
extern void splash_emitter_init(struct Moby *, SplashEmitterVars *);
extern s32 timer_tick(void *);
extern s32 splash_emitter_splash_spawn(struct Moby *, SplashEmitterVars *);
extern s32 rand_int(s32, s32);
extern void splash_emitter_splashes_update();
extern s32 splash_emitter_debris_spawn(struct Moby *, SplashEmitterVars *);
extern s32 splash_emitter_flame_spawn(struct Moby *, SplashEmitterVars *);
extern void splash_emitter_draw(u8 *);
extern void draw_callback3_add(void (*)(u8 *), void *);

/* Update function of an effect emitter (probably splashes on a liquid surface). While its level
   chunk is current it spawns splashes and thrown debris on random delays and flame particles at
   a steady rate, and queues the splash drawing. */
void splash_emitter_update(struct Moby *moby) {
    SplashEmitterVars *pvars = moby->pvar;

    if (moby->state == 0) {
        splash_emitter_init(moby, pvars);
    }
    if (current_chunk[0] != pvars->chunk) {
        return;
    }
    if (pvars->splash_max > 0) {
        if (timer_tick(&pvars->splash_timer) != 0) {
            if (splash_emitter_splash_spawn(moby, pvars) != 0) {
                pvars->splash_timer = rand_int(pvars->splash_delay_min, pvars->splash_delay_max);
            }
        }
        splash_emitter_splashes_update(moby, pvars);
    }
    if (pvars->debris_max > 0) {
        if (timer_tick(&pvars->debris_timer) != 0) {
            if (splash_emitter_debris_spawn(moby, pvars) != 0) {
                pvars->debris_timer = rand_int(pvars->debris_delay_min, pvars->debris_delay_max);
            }
        }
    }
    if (pvars->flames_enabled != 0) {
        pvars->flame_accum = pvars->flame_accum + pvars->flame_rate;
        if (pvars->flame_accum > 1.0f) {
            do {
                if (splash_emitter_flame_spawn(moby, pvars) != 0) {
                    pvars->flame_accum = pvars->flame_accum - 1.0f;
                } else {
                    pvars->flame_accum = pvars->flame_accum - 0.25f;
                }
            } while (pvars->flame_accum > 1.0f);
        }
    }
    draw_callback3_add(splash_emitter_draw, moby);
}
/* localdecomp:end func_L02_00352C80 */
