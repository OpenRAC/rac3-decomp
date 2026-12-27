#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_0034E370 */
extern s32 vidcomic_pickup_glow_spin_period; __asm__(".extern D_L30_001DD5B4, 4");
extern s32 vidcomic_pickup_glow_texture; __asm__(".extern D_L30_001DD5B8, 4");
extern f32 vidcomic_pickup_glow_height; __asm__(".extern D_L30_001DD5BC, 4");
extern f32 vidcomic_pickup_glow_width; __asm__(".extern D_L30_001DD5C0, 4");
extern s32 frame_counter;
extern void vidcomic_pickup_glow_point(void *, void *);
extern u32 vidcomic_pickup_color(void *, s32);
extern f32 angle_wrap_front(f32);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
/* Draw callback for a pickup: a spinning camera-facing glow at its attachment point in the color
   of its type. */
void vidcomic_pickup_glow_draw(struct Moby *moby) {
    u8 position[16];
    u32 colour;
    if (moby->state < 0xFD) {
        vidcomic_pickup_glow_point(moby, position);
        colour = vidcomic_pickup_color(moby, 2);
        fx_billboard(position, vidcomic_pickup_glow_texture, colour, 0, vidcomic_pickup_glow_width, vidcomic_pickup_glow_height,
                      angle_wrap_front((f32)(frame_counter % vidcomic_pickup_glow_spin_period) * 6.2831855f / (f32)vidcomic_pickup_glow_spin_period));
    }
}
/* localdecomp:end func_L30_0034E370 */
