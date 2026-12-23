#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BF5B0.c's earlier functions */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
typedef int u128_t __attribute__((mode(TI)));
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003BF8E0(s32 a0, u8 *src);

/* localdecomp:start func_003BF988 */
typedef struct {
    u128_t q0;
    u128_t q10;
    f32 spin_speed; f32 angle; f32 f28; s32 base_color; s32 color; s32 base_size; s32 size; s32 w3C; s32 frames_left; s32 total_frames; s32 w48; s32 w4C;
} P_003BF988;
extern void func_003BF8E0(s32, u8 *);
extern void func_003A8308(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern s32 func_00382498(s32, s32);
extern s32 func_0038DBD8(s32, s32, f32);

/* Spawns one exhaust particle for a moby from a start and end point, with random color blend,
   size, spin and lifetime, after first tinting the moby's existing particles toward 0x502020. */
void func_003BF988(s32 moby, u128_t *start_pos, u128_t *end_pos) {
    P_003BF988 particle;
    s32 color, lifetime;

    func_003A8308(moby, 0x502020);
    color = func_0038DBD8(0x7F2F00, 0x800000, func_003824E0(0.0f, 1.0f));
    particle.base_color = color;
    particle.color = color;
    color = func_00382498(0x1F, 0x3F);
    particle.base_size = color;
    particle.size = color;
    particle.f28 = func_003824E0(0.1f, 0.8f);
    particle.q0 = *start_pos;
    particle.q10 = *end_pos;
    particle.angle = func_00382538();
    particle.spin_speed = func_003824E0(90.0f, 180.0f) * 0.017453292f * 0.020000001f;
    lifetime = func_00382498(150, 180);
    particle.w4C = 5;
    particle.w3C = 1;
    /* Converts a duration in 60 Hz frames to 50 Hz frames. */
    lifetime = (lifetime * 5 + 2) / 6;
    particle.total_frames = lifetime;
    particle.frames_left = lifetime;
    func_003BF8E0(moby, (u8 *)&particle);
}
/* localdecomp:end func_003BF988 */
