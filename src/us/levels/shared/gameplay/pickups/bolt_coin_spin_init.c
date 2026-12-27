#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* NTSC-U version of `moby_emit_bubbles`. Constants changed from PAL to NTSC-U: 4 -> 5. */
extern f32 rand_range_us(f32, f32);

/* localdecomp:start func_L01_002FB580 */
extern s32 func_00382468(s32);
extern f32 surface_height_at_us(u8 *position, f32 *out);
extern void func_0038CE20(f32 *, f32 *, f32);
extern void particle_spawn_bubble_us(u8 *position, f32 *velocity, s32 colour, f32 size, f32 f13);

/* One frame in four on average, a bubble (particle_spawn_bubble, type 0x22) at the moby, moving
 * at a quarter of the vector its vars start with; `surface_height_at`'s result (it also writes the
 * buffer, which the scale then overwrites) goes to the bubble as its f13. */
void moby_emit_bubbles_us(struct Moby *moby)
{
    f32 velocity[4];
    f32 got;
    struct BombVars *vars = moby->pvar;

    if (func_00382468(5) != 0) {
        return;
    }
    got = surface_height_at_us(&moby->position, velocity);
    func_0038CE20(velocity, (f32 *)vars, 0.25f);
    particle_spawn_bubble_us(&moby->position, velocity, 0x88A0A0A0, rand_range_us(0.05f, 0.1f) * 210000.0f, got);
}
/* localdecomp:end func_L01_002FB580 */
