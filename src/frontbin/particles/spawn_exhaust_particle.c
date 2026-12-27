#include "common.h"
#include "names/frontbin.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BF5B0.c's earlier functions */
extern void add_pool_particle(s32 a0, u8 *src);

/* localdecomp:start func_003BF988 */
typedef struct {
    /* 0x00 */ vu0_q unk_00;
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ f32 spin_speed;
    /* 0x24 */ f32 angle;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s32 base_color;
    /* 0x30 */ s32 color;
    /* 0x34 */ s32 base_size;
    /* 0x38 */ s32 size;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 frames_left;
    /* 0x44 */ s32 total_frames;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
} ExhaustParticle;
extern void add_pool_particle(s32, u8 *);
extern void update_particles(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 rand_int(s32, s32);
extern s32 colour_lerp(s32, s32, f32);

/* Spawns one exhaust particle for a moby from a start and end point, with random color blend,
   size, spin and lifetime, after first tinting the moby's existing particles toward 0x502020. */
void spawn_exhaust_particle(s32 moby, vu0_q *start_pos, vu0_q *end_pos) {
    ExhaustParticle particle;
    s32 color, lifetime;

    update_particles(moby, 0x502020);
    color = colour_lerp(0x7F2F00, 0x800000, rand_range(0.0f, 1.0f));
    particle.base_color = color;
    particle.color = color;
    color = rand_int(0x1F, 0x3F);
    particle.base_size = color;
    particle.size = color;
    particle.unk_28 = rand_range(0.1f, 0.8f);
    particle.unk_00 = *start_pos;
    particle.unk_10 = *end_pos;
    particle.angle = rand_angle();
    particle.spin_speed = rand_range(90.0f, 180.0f) * 0.017453292f * 0.020000001f;
    lifetime = rand_int(150, 180);
    particle.unk_4C = 5;
    particle.unk_3C = 1;
    /* Converts a duration in 60 Hz frames to 50 Hz frames. */
    lifetime = (lifetime * 5 + 2) / 6;
    particle.total_frames = lifetime;
    particle.frames_left = lifetime;
    add_pool_particle(moby, (u8 *)&particle);
}
/* localdecomp:end func_003BF988 */
