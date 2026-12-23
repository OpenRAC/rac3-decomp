#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_003534D8 (src/levels/shared/L02_00353398.c) */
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
extern s32 splash_emitter_random_point(SplashEmitterMoby *, SplashEmitterVars *, void *, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);

/* localdecomp:start func_L02_00352398 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003534D8;
typedef struct {
    u8 pad0[4];
    f32 f4;
    u8 pad8[2];
    u8 bA;
    u8 padB[0x51];
    s32 w5C;
} SplashFlameParams;

extern f32 D_L02_001DD008_00352398;
extern f32 splash_emitter_flame_depth_us;
extern f32 splash_emitter_flame_rise_speed_us;
extern f32 D_L02_001DD00C_00352398;
extern s32 splash_emitter_flame_life_min_us;
extern s32 D_L02_001DD000_00352398;
extern s32 splash_emitter_flame_spin_max_us;
extern f32 splash_emitter_flame_size_min_us;
extern f32 splash_emitter_flame_size_max_us;
extern f32 splash_emitter_flame_end_size_min_us;
extern f32 splash_emitter_flame_end_size_max_us;
extern f32 D_L02_001DD004_00352398;
__asm__(".extern D_L02_001DD008_00352398, 4");
__asm__(".extern D_L02_001DCFE0, 4");
__asm__(".extern D_L02_001DCFF8, 4");
__asm__(".extern D_L02_001DD00C_00352398, 4");
__asm__(".extern D_L02_001DCFFC, 4");
__asm__(".extern D_L02_001DD000_00352398, 4");
__asm__(".extern D_L02_001DCFF4, 4");
__asm__(".extern D_L02_001DCFE4, 4");
__asm__(".extern D_L02_001DCFE8, 4");
__asm__(".extern D_L02_001DCFEC, 4");
__asm__(".extern D_L02_001DCFF0, 4");
__asm__(".extern D_L02_001DD004_00352398, 4");
extern u8 D_L02_001E1300_00352398[];
extern u8 *splash_emitter_flame_textures_us[];
__asm__(".extern D_L02_0021E1B4, 16");
extern s32 splash_emitter_random_point(SplashEmitterMoby *, SplashEmitterVars *, void *, f32);
extern f32 func_003887C8(void *, void *);
extern s32 func_003894A0(s32, s32, f32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

s32 splash_emitter_flame_spawn_us(SplashEmitterMoby *a0, SplashEmitterVars *b) {
    SplashFlameParams *o = (SplashFlameParams *)b;
    V4_003534D8 v0;
    V4_003534D8 v1;
    s32 r;
    s32 s0;
    s32 s1;
    s32 s3;
    f32 d;
    f32 f20;
    f32 f22;
    u8 *rr;
    V4_003534D8 *pv;

    r = splash_emitter_random_point(a0, b, &v0, D_L02_001DD008_00352398);
    if (r == 0) {
        return 0;
    }
    if (r == -1) {
        return 1;
    }
    qzero(&v1);
    v0.z = v0.z - splash_emitter_flame_depth_us;
    v1.z = splash_emitter_flame_rise_speed_us * 0.016666668f;
    d = func_003887C8(&v0, D_L02_001E1300_00352398);
    d = d / (D_L02_001DD008_00352398 * o->f4);
    if (d < 0.75f) {
        s3 = o->w5C;
    } else {
        s3 = func_003894A0(o->w5C, 0, (d - 0.75f) * 4.0f);
    }
    f22 = 1.0f;
    if (o->bA != 0) {
        f22 = D_L02_001DD00C_00352398;
    }
    pv = &v1;
    s1 = func_0037E208(splash_emitter_flame_life_min_us, D_L02_001DD000_00352398);
    s0 = func_0037E208(-splash_emitter_flame_spin_max_us, splash_emitter_flame_spin_max_us);
    f20 = func_0037E250(splash_emitter_flame_size_min_us, splash_emitter_flame_size_max_us) * f22 * 210000.0f;
    rr = particle_spawn_flame(&v0, pv, s1, s3, s0, 0x7F, 0, 0, f20, func_0037E250(splash_emitter_flame_end_size_min_us, splash_emitter_flame_end_size_max_us) * f22 * 210000.0f, D_L02_001DD004_00352398);
    if (rr != 0) {
        rr[2] = splash_emitter_flame_textures_us[0][0];
    }
    return 1;
}
/* localdecomp:end func_L02_00352398 */
