#include "common.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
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
extern s32 rand_int(s32, s32);
extern s32 splash_emitter_debris_spawn(SplashEmitterMoby *, SplashEmitterVars *);

/* localdecomp:start func_L02_00353398 */
/* from the NTSC-U draft nonmatching/levels/`splash_emitter_debris_spawn`.c (func_L02_00352288), with PAL names */
__asm__(".extern D_L02_001DCF90, 4");
__asm__(".extern D_L02_001DCF94, 4");
__asm__(".extern D_L02_001DCF98, 4");
__asm__(".extern D_L02_001DCF9C, 4");
extern s32 splash_emitter_debris_life_min;
extern s32 splash_emitter_debris_life_max;
extern f32 splash_emitter_debris_speed_min;
extern f32 splash_emitter_debris_speed_max;
extern s32 splash_emitter_random_point(SplashEmitterMoby *, SplashEmitterVars *, void *, f32);
extern void *debris_piece_spawn(void *, void *, s32, s32, s32, s32);
extern void moby_set_colour(void *, s32, s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 rand_int(s32, s32);
extern void dir_from_angles(void *, f32, f32, f32);

/* Throws one piece of debris upward from a random spawn point, with random speed and direction.
   Returns 0 if no point qualified and 1 otherwise. */
s32 splash_emitter_debris_spawn(SplashEmitterMoby *moby, SplashEmitterVars *pvars) {
    f32 point[4];
    f32 velocity[4];
    s32 r;
    f32 pitch;
    f32 yaw;
    void *piece;

    r = splash_emitter_random_point(moby, pvars, point, 0.8f);
    if (r == 0) {
        return 0;
    }
    if (r == -1) {
        return 1;
    }
    pitch = rand_range(0.7853982f, 1.5707964f);
    yaw = rand_angle();
    dir_from_angles(velocity, rand_range(splash_emitter_debris_speed_min, splash_emitter_debris_speed_max) * 0.020000001f, yaw, pitch);
    point[2] = point[2] + 0.1f;
    piece = debris_piece_spawn(point, velocity, rand_int((splash_emitter_debris_life_min * 5 + 2) / 6, (splash_emitter_debris_life_max * 5 + 2) / 6), 2, 0, 0);
    if (piece != 0) {
        moby_set_colour(piece, 0x7F, 0x40, 0x20);
    }
    return 1;
}
/* localdecomp:end func_L02_00353398 */

/* localdecomp:start func_L02_003534D8 */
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

extern f32 splash_emitter_flame_range_scale;
extern f32 splash_emitter_flame_depth;
extern f32 splash_emitter_flame_rise_speed;
extern f32 splash_emitter_small_scale;
extern s32 splash_emitter_flame_life_min;
extern s32 splash_emitter_flame_life_max;
extern s32 splash_emitter_flame_spin_max;
extern f32 splash_emitter_flame_size_min;
extern f32 splash_emitter_flame_size_max;
extern f32 splash_emitter_flame_end_size_min;
extern f32 splash_emitter_flame_end_size_max;
extern f32 D_L02_001DCFC4;
__asm__(".extern D_L02_001DCFC8, 4");
__asm__(".extern D_L02_001DCFA0, 4");
__asm__(".extern D_L02_001DCFB8, 4");
__asm__(".extern D_L02_001DCFCC, 4");
__asm__(".extern D_L02_001DCFBC, 4");
__asm__(".extern D_L02_001DCFC0, 4");
__asm__(".extern D_L02_001DCFB4, 4");
__asm__(".extern D_L02_001DCFA4, 4");
__asm__(".extern D_L02_001DCFA8, 4");
__asm__(".extern D_L02_001DCFAC, 4");
__asm__(".extern D_L02_001DCFB0, 4");
__asm__(".extern D_L02_001DCFC4, 4");
extern u8 camera_position[];
extern u8 *splash_emitter_flame_textures[];
__asm__(".extern D_L02_0021E134, 16");
extern s32 splash_emitter_random_point(SplashEmitterMoby *, SplashEmitterVars *, void *, f32);
extern f32 vec_distance(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Spawns one rising flame particle at a random spawn point, fading its color toward 0 beyond
   three quarters of the range. Returns 0 if no point qualified and 1 otherwise. */
s32 splash_emitter_flame_spawn(SplashEmitterMoby *moby, SplashEmitterVars *pvars) {
    SplashFlameParams *o = (SplashFlameParams *)pvars;
    V4_003534D8 point;
    V4_003534D8 velocity;
    s32 r;
    s32 spin;
    s32 lifetime;
    s32 color;
    f32 range_fraction;
    f32 start_size;
    f32 size_scale;
    u8 *particle;
    V4_003534D8 *pv;

    r = splash_emitter_random_point(moby, pvars, &point, splash_emitter_flame_range_scale);
    if (r == 0) {
        return 0;
    }
    if (r == -1) {
        return 1;
    }
    qzero(&velocity);
    point.z = point.z - splash_emitter_flame_depth;
    velocity.z = splash_emitter_flame_rise_speed * 0.020000001f;
    range_fraction = vec_distance(&point, camera_position);
    range_fraction = range_fraction / (splash_emitter_flame_range_scale * o->f4);
    if (range_fraction < 0.75f) {
        color = o->w5C;
    } else {
        color = colour_lerp(o->w5C, 0, (range_fraction - 0.75f) * 4.0f);
    }
    size_scale = 1.0f;
    if (o->bA != 0) {
        size_scale = splash_emitter_small_scale;
    }
    pv = &velocity;
    lifetime = rand_int((splash_emitter_flame_life_min * 5 + 2) / 6, (splash_emitter_flame_life_max * 5 + 2) / 6);
    spin = rand_int(-splash_emitter_flame_spin_max, splash_emitter_flame_spin_max);
    start_size = rand_range(splash_emitter_flame_size_min, splash_emitter_flame_size_max) * size_scale * 210000.0f;
    particle = particle_spawn_flame(&point, pv, lifetime, color, spin, 0x7F, 0, 0, start_size, rand_range(splash_emitter_flame_end_size_min, splash_emitter_flame_end_size_max) * size_scale * 210000.0f, D_L02_001DCFC4);
    if (particle != 0) {
        particle[2] = splash_emitter_flame_textures[0][0];
    }
    return 1;
}
/* localdecomp:end func_L02_003534D8 */
