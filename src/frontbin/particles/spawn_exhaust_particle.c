#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/particles/spawn_exhaust_particle.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BF5B0.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
typedef int u128_t __attribute__((mode(TI)));
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void add_pool_particle(s32 a0, u8 *src);

/* localdecomp:start func_003BF988 */
typedef struct {
    u128_t q0;
    u128_t q10;
    f32 spin_speed; f32 angle; f32 f28; s32 base_color; s32 color; s32 base_size; s32 size; s32 w3C; s32 frames_left; s32 total_frames; s32 w48; s32 w4C;
} ExhaustParticle;
extern void add_pool_particle(s32, u8 *);
extern void update_particles(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 rand_int(s32, s32);
extern s32 colour_lerp(s32, s32, f32);

/* Spawns one exhaust particle for a moby from a start and end point, with random color blend,
   size, spin and lifetime, after first tinting the moby's existing particles toward 0x502020. */
void spawn_exhaust_particle(s32 moby, u128_t *start_pos, u128_t *end_pos) {
    ExhaustParticle particle;
    s32 color, lifetime;

    update_particles(moby, 0x502020);
    color = colour_lerp(0x7F2F00, 0x800000, rand_range(0.0f, 1.0f));
    particle.base_color = color;
    particle.color = color;
    color = rand_int(0x1F, 0x3F);
    particle.base_size = color;
    particle.size = color;
    particle.f28 = rand_range(0.1f, 0.8f);
    particle.q0 = *start_pos;
    particle.q10 = *end_pos;
    particle.angle = rand_angle();
    particle.spin_speed = rand_range(90.0f, 180.0f) * 0.017453292f * 0.020000001f;
    lifetime = rand_int(150, 180);
    particle.w4C = 5;
    particle.w3C = 1;
    /* Converts a duration in 60 Hz frames to 50 Hz frames. */
    lifetime = (lifetime * 5 + 2) / 6;
    particle.total_frames = lifetime;
    particle.frames_left = lifetime;
    add_pool_particle(moby, (u8 *)&particle);
}
/* localdecomp:end func_003BF988 */
