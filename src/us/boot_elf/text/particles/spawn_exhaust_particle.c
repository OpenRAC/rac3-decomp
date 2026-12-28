#include "common.h"
#include "names/us/boot_elf.h"
#include "vu0.h"

/*
 * NTSC-U version of `spawn_exhaust_particle`: the frame step is 1/60.0f and the lifetime is not
 * rescaled to 50 Hz.
 */
/* localdecomp:start func_U_003BFC50 */
typedef struct {
    vu0_q start, end;
    f32 unk_20, angle, unk_28;
    s32 color0, color1;
    s32 min, max;
    s32 flag;
    s32 time0, time1, owner, kind;
} Particle_003BFC50;
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void update_particles(s32, s32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 rand_angle(void);
extern void add_pool_particle(s32, u8 *);

/* Spawns one exhaust particle for a moby from a start and end point, with random color blend,
   size, spin and lifetime, after first tinting the moby's existing particles toward 0x502020. */
void spawn_exhaust_particle(s32 owner, vu0_q *start, vu0_q *end) {
    Particle_003BFC50 p;

    update_particles(owner, 0x502020);
    p.color1 = p.color0 = colour_lerp(0x7F2F00, 0x800000, rand_range(0.0f, 1.0f));
    p.max = p.min = rand_int(31, 63);
    p.unk_28 = rand_range(0.1f, 0.8f);
    p.start = *start;
    p.end = *end;
    p.angle = rand_angle();
    p.unk_20 = rand_range(90.0f, 180.0f) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
    p.time0 = p.time1 = rand_int(150, 180);
    p.kind = 5;
    p.flag = 1;
    add_pool_particle(owner, (u8 *)&p);
}
/* localdecomp:end func_U_003BFC50 */
