#include "common.h"
#include "names/us/frontbin.h"
#include "vu0.h"

/*
 * NTSC-U version of `spawn_exhaust_particle`: 1/60.0f per frame for 0.02f, the random count used
 * as it is (no (r * 5 + 2) / 6).
 */
/* localdecomp:start func_U_003BA490 */
typedef struct {
    /* 0x00 */ vu0_q unk_00;
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 angle;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
} ExhaustParticleSpawnUs;
extern void add_pool_particle(s32, u8 *);
extern void update_particles(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 rand_int(s32, s32);
extern s32 colour_lerp(s32, s32, f32);

/* Spawns one exhaust particle for a moby from a start and end point, with random color blend,
   size, spin and lifetime, after first tinting the moby's existing particles toward 0x502020. */
void spawn_exhaust_particle_us(s32 a0, vu0_q *a1, vu0_q *a2) {
    ExhaustParticleSpawnUs p;
    s32 c, r;

    update_particles(a0, 0x502020);
    c = colour_lerp(0x7F2F00, 0x800000, rand_range(0.0f, 1.0f));
    p.unk_2C = c;
    p.unk_30 = c;
    c = rand_int(0x1F, 0x3F);
    p.unk_34 = c;
    p.unk_38 = c;
    p.unk_28 = rand_range(0.1f, 0.8f);
    p.unk_00 = *a1;
    p.unk_10 = *a2;
    p.angle = rand_angle();
    p.unk_20 = rand_range(90.0f, 180.0f) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
    r = rand_int(150, 180);
    p.unk_44 = r;
    p.unk_40 = r;
    p.unk_4C = 5;
    p.unk_3C = 1;
    add_pool_particle(a0, (u8 *)&p);
}
/* localdecomp:end func_U_003BA490 */
