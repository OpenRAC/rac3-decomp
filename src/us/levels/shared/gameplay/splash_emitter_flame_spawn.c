#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_00353398 (src/levels/shared/L02_00353398.c) */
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
extern s32 func_0037E208(s32, s32);
extern s32 splash_emitter_debris_spawn_us(SplashEmitterMoby *, SplashEmitterVars *);

/* localdecomp:start func_L02_00352288 */
/* from the NTSC-U draft nonmatching/levels/`splash_emitter_debris_spawn_us`.c (`splash_emitter_debris_spawn_us`), with PAL names */
__asm__(".extern D_L02_001DCFD0_00352288, 4");
__asm__(".extern D_L02_001DCFD4, 4");
__asm__(".extern D_L02_001DCFD8, 4");
__asm__(".extern D_L02_001DCFDC, 4");
extern s32 D_L02_001DCFD0_00352288;
extern s32 splash_emitter_debris_life_max_us;
extern f32 splash_emitter_debris_speed_min_us;
extern f32 splash_emitter_debris_speed_max_us;
extern s32 splash_emitter_random_point(SplashEmitterMoby *, SplashEmitterVars *, void *, f32);
extern void *debris_piece_spawn_us(void *, void *, s32, s32, s32, s32);
extern void moby_set_colour(void *, s32, s32, s32);
extern f32 func_0037E250(f32, f32);
extern f32 func_0037E2A8(void);
extern s32 func_0037E208(s32, s32);
extern void func_0037E4B8(void *, f32, f32, f32);

s32 splash_emitter_debris_spawn_us(SplashEmitterMoby *a0, SplashEmitterVars *a1) {
    f32 v[4];
    f32 w[4];
    s32 r;
    f32 f21;
    f32 f20;
    void *o;

    r = splash_emitter_random_point(a0, a1, v, 0.8f);
    if (r == 0) {
        return 0;
    }
    if (r == -1) {
        return 1;
    }
    f21 = func_0037E250(0.7853982f, 1.5707964f);
    f20 = func_0037E2A8();
    func_0037E4B8(w, func_0037E250(splash_emitter_debris_speed_min_us, splash_emitter_debris_speed_max_us) * 0.016666668f, f20, f21);
    v[2] = v[2] + 0.1f;
    o = debris_piece_spawn_us(v, w, func_0037E208(D_L02_001DCFD0_00352288, splash_emitter_debris_life_max_us), 2, 0, 0);
    if (o != 0) {
        moby_set_colour(o, 0x7F, 0x40, 0x20);
    }
    return 1;
}
/* localdecomp:end func_L02_00352288 */
