#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* declared by functions of L32_003B5828.c, which this file was cut from */

/* localdecomp:start func_L32_003B5C98 */
typedef struct {
    u8 *moby;
    void *unk_04;
    u8 unk_08;
    u8 unk_09;
    u8 padA[2];
    f32 unk_0C;
} RidePlatformStreakState;
extern s32 ring_boss_frame_counter;
__asm__(".extern D_L32_001DF9C0, 16");
extern u8 ride_platform_streak_emitter[] __attribute__((section(".sdata")));
extern f32 ride_platform_streak_alpha_high;
__asm__(".extern D_L32_001DEEE0, 4");
extern f32 ride_platform_streak_alpha_low;
__asm__(".extern D_L32_001DEEE4, 4");
extern s32 ride_platform_streak_alpha_period;
__asm__(".extern D_L32_001DEEE8, 4");
extern s32 ride_platform_streak_color_a;
__asm__(".extern D_L32_001DEEEC, 4");
extern s32 ride_platform_streak_color_b;
__asm__(".extern D_L32_001DEEF0, 4");
extern s32 ride_platform_streak_color_period;
__asm__(".extern D_L32_001DEEF4, 4");
extern f32 ride_platform_streak_end_length;
__asm__(".extern D_L32_001DEEFC, 4");
extern f32 ride_platform_streak_start_length;
__asm__(".extern D_L32_001DEF00, 4");
extern f32 ride_platform_streak_drift_speed;
__asm__(".extern D_L32_001DEF04, 4");
extern f32 D_L32_001DEF14;
__asm__(".extern D_L32_001DEF14, 4");
extern void moby_point_position(void *, s32, void *);
extern f32 cycle_phase_curve(f32, f32, f32, s32, s32, s32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 lerp(f32, f32, f32);

/* Particle update for a streak (two end points) on the platform: placed around the moby's point
   0 on the first frame, then carried in x while its ends close in, with colors pulsing on the
   frame counter. */
void ride_platform_streak_update(void *particle, void *info) {
    RidePlatformStreak *streak = particle;
    RidePlatformStreakState *state = info;
    struct Moby *moby;
    u8 *emitter;
    struct RidePlatformVars *pvars;
    f32 height_change;
    f32 age_fraction;
    f32 t;

    if (state == 0) {
        return;
    }
    moby = state->moby;
    emitter = ride_platform_streak_emitter;
    pvars = moby->pvar;
    if (moby == 0 || pvars == 0 || emitter == 0) {
        return;
    }
    if (state->unk_09 & 1) {
        moby_point_position(moby, 0, streak->p0);
        streak->p0[2] += ride_platform_streak_start_length * 0.5f;
        *(vu0_q *)streak->p1 = *(vu0_q *)streak->p0;
        streak->p1[2] -= ride_platform_streak_start_length;
        streak->p1[3] = 1.0f;
        streak->p0[3] = D_L32_001DEF14;
        state->unk_0C = ride_platform_streak_drift_speed * pvars->velocity.x;
        streak->alpha = emitter[0x10];
    }
    age_fraction = 1.0f - (f32)streak->unk_0A * 0.25f / (f32)state->unk_08;
    streak->p0[0] += state->unk_0C;
    streak->p1[0] += state->unk_0C;
    height_change = ride_platform_streak_end_length - ride_platform_streak_start_length;
    streak->p0[2] += height_change / ((f32)state->unk_08 * 4.0f);
    streak->p1[2] -= height_change / ((f32)state->unk_08 * 4.0f);
    streak->p0[3] += D_L32_001DEF14 * height_change / (ride_platform_streak_start_length * 4.0f * (f32)state->unk_08);
    t = cycle_phase_curve((f32)(ring_boss_frame_counter % ride_platform_streak_color_period), (f32)ride_platform_streak_color_period, 1.0f, 0, 0, 5);
    streak->col0 = colour_lerp(ride_platform_streak_color_a, ride_platform_streak_color_b, t);
    t = cycle_phase_curve((f32)(ring_boss_frame_counter % ride_platform_streak_alpha_period), (f32)ride_platform_streak_alpha_period, 1.0f, 0, 0, 5);
    streak->col1 = streak->col0 = (streak->col0 & 0xFFFFFF) + ((s32)(lerp(ride_platform_streak_alpha_low, ride_platform_streak_alpha_high, t) * (1.0f - age_fraction)) << 24);
}
/* localdecomp:end func_L32_003B5C98 */
