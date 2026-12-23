#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
typedef int u128_t __attribute__((mode(TI)));
/* --- end of declarations from other files --- */

/* declarations of 3BF968.c's earlier functions */
extern f32 func_003828C0(f32, f32);
extern s32 func_00382878(s32, s32);
extern void func_003BFC98(s32 a0, u8 *src);

/* localdecomp:start func_003BFD40 */
typedef struct {
    u128_t start, end;
    f32 spin_speed, angle, f28;
    s32 base_color, color;
    s32 base_size, size;
    s32 flag;
    s32 frames_left, total_frames, owner, kind;
} Particle_003BFD40;
extern void func_003A8708(s32, s32);
extern s32 func_0038DFB8_003BFD40(s32, s32, f32);
extern f32 func_00382918(void);
extern void func_003BFC98(s32, u8 *);

/* Spawns one exhaust particle for a moby from a start and end point, with random color blend,
   size, spin and lifetime, after first tinting the moby's existing particles toward 0x502020. */
void func_003BFD40(s32 owner, u128_t *start, u128_t *end) {
    Particle_003BFD40 particle;
    s32 lifetime;

    func_003A8708(owner, 0x502020);
    particle.color = particle.base_color = func_0038DFB8_003BFD40(0x7F2F00, 0x800000, func_003828C0(0.0f, 1.0f));
    particle.size = particle.base_size = func_00382878(31, 63);
    particle.f28 = func_003828C0(0.1f, 0.8f);
    particle.start = *start;
    particle.end = *end;
    particle.angle = func_00382918();
    particle.spin_speed = func_003828C0(90.0f, 180.0f) * 0.017453292f * 0.0200000014f;
    /* Converts a duration in 60 Hz frames to 50 Hz frames. */
    lifetime = (func_00382878(150, 180) * 5 + 2) / 6;
    particle.kind = 5;
    particle.flag = 1;
    particle.frames_left = particle.total_frames = lifetime;
    func_003BFC98(owner, (u8 *)&particle);
}
/* localdecomp:end func_003BFD40 */
