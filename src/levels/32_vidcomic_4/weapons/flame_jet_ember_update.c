#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

typedef struct FlameJetVars {
    u8 pad00[4];
    u8 f04[8];
    f32 f0C;
    f32 f10;
    u8 pad14[0x28];
    s32 f3C;
} FlameJetVars;
typedef struct S_003BED60_arg {
    u8 pad00[0x68];
    FlameJetVars *f68;
} S_003BED60_arg;

/* declared by functions of L32_003BE008.c, which this file was cut from */
void flame_jet_init();
void flame_jet_base_sprites_draw();

/* localdecomp:start func_L32_003BE4E8 */
extern s32 flame_jet_base_glow_color;
__asm__(".extern D_L32_001DF1DC, 4");
void fx_billboard(void *, s32, s32, s32, f32, f32, f32);

/* Draws the three spinning sprites at the base of the flame jet; during warm-up (state 1) they
   grow as the timer runs down. */
void flame_jet_base_sprites_draw(u8 *moby) {
    u8 *pvars;
    f32 scale;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 1) {
        scale = 1.0f - (f32)*(s32 *)(pvars + 0x4) / (f32)*(s32 *)(pvars + 0x8);
    } else {
        scale = 1.0f;
    }
    fx_billboard(moby + 0x10, 0x43, flame_jet_base_glow_color, 1, scale * 2.25f, -0.1f, *(f32 *)(pvars + 0x10));
    fx_billboard(moby + 0x10, 0x31, 0x7FFFFFFF, 1, scale, 0.0f, -*(f32 *)(pvars + 0xC));
    fx_billboard(moby + 0x10, 0x4B, 0x7FFFFFFF, 3, scale + scale, 0.025f, -*(f32 *)(pvars + 0x10));
}
/* localdecomp:end func_L32_003BE4E8 */

/* localdecomp:start func_L32_003BE5E0 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 b8;
    u8 pad9;
    s16 hA;
    f32 fC;
    vu0_v4 pos;
} FlameJetEmber;
typedef struct {
    u8 *moby;
    void *v4;
    s16 h8;
    u16 hA;
    u16 hC;
    u16 hE;
    f32 f10;
    f32 f14;
} FlameJetEmberInfo;
extern f32 flame_jet_ember_rise_speed_min; __asm__(".extern D_L32_001DF1A8, 4");
extern f32 flame_jet_ember_rise_speed_max; __asm__(".extern D_L32_001DF1A4, 4");
extern f32 flame_jet_ember_drift_max; __asm__(".extern D_L32_001DF1AC, 4");
extern f32 flame_jet_column_half_width; __asm__(".extern D_L32_001DF1C4, 4");
extern f32 flame_jet_ember_size_min; __asm__(".extern D_L32_001DF18C, 4");
extern f32 flame_jet_ember_size_max; __asm__(".extern D_L32_001DF188, 4");
extern s32 flame_jet_ember_color_a; __asm__(".extern D_L32_001DF178, 4");
extern s32 flame_jet_ember_color_b; __asm__(".extern D_L32_001DF17C, 4");
extern f32 flame_jet_ember_gravity; __asm__(".extern D_L32_001DF1A0, 4");
extern f32 flame_jet_ember_drift_drag; __asm__(".extern D_L32_001DF19C, 4");
extern f32 flame_jet_ember_alpha; __asm__(".extern D_L32_001DF1B0, 4");
extern f32 flame_jet_ember_spin_rate; __asm__(".extern D_L32_001DF198, 4");
extern f32 rand_range(f32, f32);
extern f32 progress_ease_in(s32, s32, f32);
extern f32 cycle_phase_curve(f32, f32, f32, s32, s32, s32);
extern f32 lerp(f32, f32, f32);
extern s32 colour_lerp(s32, s32, f32);

/* Particle update for the flame jet's rising embers: starts near the moby with random upward and
   sideways speed, then slows, stops drifting sideways, spins and fades. */
void flame_jet_ember_update(FlameJetEmber *particle, FlameJetEmberInfo *info) {
    u8 *moby;
    void *emitter;
    f32 rotation_change, start_rotation, d, drift, new_drift, age_fraction, alpha;
    u16 spin;
    if (info == 0) return;
    moby = info->moby;
    emitter = info->v4;
    if (moby == 0 || emitter == 0) return;
    if (info->hA & 1) {
        *(u128_t *)&particle->pos = *(u128_t *)(moby + 0x10);
        info->f10 = rand_range(flame_jet_ember_rise_speed_min, flame_jet_ember_rise_speed_max);
        info->f14 = rand_range(-flame_jet_ember_drift_max, flame_jet_ember_drift_max);
        particle->pos.x += rand_range(-flame_jet_column_half_width, flame_jet_column_half_width);
        particle->fC = rand_range(flame_jet_ember_size_min, flame_jet_ember_size_max);
        particle->w4 = colour_lerp(flame_jet_ember_color_a, flame_jet_ember_color_b, rand_range(0.0f, 1.0f));
    }
    age_fraction = cycle_phase_curve((f32)particle->hA, (f32)info->h8, 1.0f, 1, 0, 0);
    if (*(f32 *)(moby + 0x18) < particle->pos.z || info->f10 > 0.0f) {
        info->f10 -= flame_jet_ember_gravity;
        particle->pos.z += info->f10;
    }
    drift = info->f14;
    if (drift < 0.0f) {
        d = flame_jet_ember_drift_drag;
        new_drift = drift + d;
    } else {
        d = -flame_jet_ember_drift_drag;
        new_drift = drift + d;
    }
    alpha = flame_jet_ember_alpha * (1.0f - age_fraction);
    info->f14 = new_drift;
    particle->w4 = (particle->w4 & 0xFFFFFF) | ((s32)alpha << 24);
    particle->pos.x += new_drift;
    spin = info->hE;
    rotation_change = flame_jet_ember_spin_rate * (f32)info->h8 * (f32)(spin >> 8) * 0.00390625f;
    start_rotation = (f32)(spin & 0xFF);
    particle->b8 = (s32)lerp(start_rotation, start_rotation + (start_rotation + rotation_change), progress_ease_in(particle->hA, info->h8, 0.0f)) % 256;
}
/* localdecomp:end func_L32_003BE5E0 */

/* localdecomp:start func_L32_003BE830 */
extern s32 flame_jet_ember_emitter_ready; __asm__(".extern D_L32_001DF1BC, 4");
extern s32 D_L32_001DF180; __asm__(".extern D_L32_001DF180, 4");
extern s32 D_L32_001DF184; __asm__(".extern D_L32_001DF184, 4");
extern f32 D_L32_001DF190; __asm__(".extern D_L32_001DF190, 4");
extern s32 D_L32_001DF194; __asm__(".extern D_L32_001DF194, 4");
typedef struct { s16 a, b; f32 c; s32 d, e, f; void *g; } GlowDrawMoby;
extern GlowDrawMoby flame_jet_ember_emitter __attribute__((section(".sdata")));
extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern void particle_emitter_init(void *, s32, s32, f32, s32, void *);
extern void flame_jet_ember_update();

/* Initializes the flame jet: random angles for the base sprites, no sound yet, and the ember
   emitter set up the first time. */
void flame_jet_init(void *moby)
{
    FlameJetVars *pvars = ((S_003BED60_arg *)moby)->f68;

    pvars->f0C = angle_wrap_front(rand_range(0.0f, 6.2831855f));
    pvars->f10 = angle_wrap_front(rand_range(0.0f, 6.2831855f));
    pvars->f3C = -1;
    if (flame_jet_ember_emitter_ready == 0) {
        flame_jet_ember_emitter_ready = 1;
        particle_emitter_init(&flame_jet_ember_emitter, D_L32_001DF180, D_L32_001DF184, D_L32_001DF190,
                          D_L32_001DF194, flame_jet_ember_update);
    }
}
/* localdecomp:end func_L32_003BE830 */
