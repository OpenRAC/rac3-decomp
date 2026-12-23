#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/particles/spawn_exhaust_particle.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
typedef int u128_t __attribute__((mode(TI)));
/* --- end of declarations from other files --- */

/* declarations of 3BF968.c's earlier functions */
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void add_pool_particle(s32 a0, u8 *src);

/* localdecomp:start func_003BFD40 */
typedef struct {
    u128_t start, end;
    f32 spin_speed, angle, f28;
    s32 base_color, color;
    s32 base_size, size;
    s32 flag;
    s32 frames_left, total_frames, owner, kind;
} ShipExhaustParticle;
extern void update_particles(s32, s32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 rand_angle(void);
extern void add_pool_particle(s32, u8 *);

/* Spawns one exhaust particle for a moby from a start and end point, with random color blend,
   size, spin and lifetime, after first tinting the moby's existing particles toward 0x502020. */
void spawn_exhaust_particle(s32 owner, u128_t *start, u128_t *end) {
    ShipExhaustParticle particle;
    s32 lifetime;

    update_particles(owner, 0x502020);
    particle.color = particle.base_color = colour_lerp(0x7F2F00, 0x800000, rand_range(0.0f, 1.0f));
    particle.size = particle.base_size = rand_int(31, 63);
    particle.f28 = rand_range(0.1f, 0.8f);
    particle.start = *start;
    particle.end = *end;
    particle.angle = rand_angle();
    particle.spin_speed = rand_range(90.0f, 180.0f) * 0.017453292f * 0.0200000014f;
    /* Converts a duration in 60 Hz frames to 50 Hz frames. */
    lifetime = (rand_int(150, 180) * 5 + 2) / 6;
    particle.kind = 5;
    particle.flag = 1;
    particle.frames_left = particle.total_frames = lifetime;
    add_pool_particle(owner, (u8 *)&particle);
}
/* localdecomp:end func_003BFD40 */
