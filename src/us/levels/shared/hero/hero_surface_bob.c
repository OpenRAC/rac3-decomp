#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

/* localdecomp:start func_L01_004DF000 */
extern struct Hero hero_us;
extern void moby_bob(void *, void *, void *, f32, f32, f32);

/* Does nothing unless the hero's mode is 0x81 or 0x50; then calls `moby_bob` with the hero's
 * object and two of its fields and fixed constants. */
void hero_surface_bob_us(void) {
    struct Hero *base = &hero_us;
    s32 mode = base->state;
    if (mode != 0x81 && mode != 0x50) {
        return;
    }
    moby_bob(base->body_moby, &base->unk_738[0], &base->unk_738[4],
                       0.3f, DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME, -1.0f);
}
/* localdecomp:end func_L01_004DF000 */
