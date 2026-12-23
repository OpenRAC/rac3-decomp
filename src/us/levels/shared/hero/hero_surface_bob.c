#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_004DF000 */
extern u8 hero_us[];
extern void moby_bob(void *, void *, void *, f32, f32, f32);

/* Does nothing unless the hero's mode is 0x81 or 0x50; then calls `moby_bob` with the hero's
 * object and two of its fields and fixed constants. */
void hero_surface_bob_us(void) {
    u8 *base = hero_us;
    s32 mode = *(s32 *)(base + 0x25C4);
    if (mode != 0x81 && mode != 0x50) {
        return;
    }
    moby_bob(*(void **)(base + 0x25C0), base + 0x738, base + 0x73C,
                       0.3f, 0.1163552925f, -1.0f);
}
/* localdecomp:end func_L01_004DF000 */
