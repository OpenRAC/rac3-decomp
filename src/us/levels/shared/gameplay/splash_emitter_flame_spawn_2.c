#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"

extern s32 rand_int_us(s32, s32);
extern s32 splash_emitter_random_point(struct Moby *, SplashEmitterVars *, void *, f32);
extern f32 rand_range_us(f32, f32);

/* localdecomp:start func_L02_00352398 */
#include "vu0.h"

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
extern f32 vec_distance_us(void *, void *);
extern s32 colour_lerp_us(s32, s32, f32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Spawns one rising flame particle at a random spawn point, fading its color toward 0 beyond
   three quarters of the range. Returns 0 if no point qualified and 1 otherwise. */
s32 splash_emitter_flame_spawn_us(struct Moby *a0, SplashEmitterVars *b) {
    SplashFlameParams *o = (SplashFlameParams *)b;
    vu0_v4 v0;
    vu0_v4 v1;
    s32 r;
    s32 s0;
    s32 s1;
    s32 s3;
    f32 d;
    f32 f20;
    f32 f22;
    struct Particle *rr;
    vu0_v4 *pv;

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
    d = vec_distance_us(&v0, D_L02_001E1300_00352398);
    d = d / (D_L02_001DD008_00352398 * o->unk_04);
    if (d < 0.75f) {
        s3 = o->color;
    } else {
        s3 = colour_lerp_us(o->color, 0, (d - 0.75f) * 4.0f);
    }
    f22 = 1.0f;
    if (o->unk_0A != 0) {
        f22 = D_L02_001DD00C_00352398;
    }
    pv = &v1;
    s1 = rand_int_us(splash_emitter_flame_life_min_us, D_L02_001DD000_00352398);
    s0 = rand_int_us(-splash_emitter_flame_spin_max_us, splash_emitter_flame_spin_max_us);
    f20 = rand_range_us(splash_emitter_flame_size_min_us, splash_emitter_flame_size_max_us) * f22 * 210000.0f;
    rr = particle_spawn_flame(&v0, pv, s1, s3, s0, 0x7F, 0, 0, f20, rand_range_us(splash_emitter_flame_end_size_min_us, splash_emitter_flame_end_size_max_us) * f22 * 210000.0f, D_L02_001DD004_00352398);
    if (rr != 0) {
        rr->texture = splash_emitter_flame_textures_us[0][0];
    }
    return 1;
}
/* localdecomp:end func_L02_00352398 */
