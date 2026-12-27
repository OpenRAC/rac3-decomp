#include "common.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"

/* localdecomp:start func_L17_003B8B18 */
extern f32 jagged_beam_scroll;
__asm__(".extern D_L17_001DE59C, 4");
extern f32 jagged_beam_scroll_speed;
__asm__(".extern D_L17_001DE5A0, 4");
extern s32 jagged_beam_core_alpha;
__asm__(".extern D_L17_001DE58C, 4");
extern s32 jagged_beam_halo_alpha;
__asm__(".extern D_L17_001DE590, 4");
extern f32 jagged_beam_core_width;
__asm__(".extern D_L17_001DE5AC, 4");
extern f32 jagged_beam_halo_width;
__asm__(".extern D_L17_001DE5B0, 4");
extern f32 jagged_beam_end_extend;
__asm__(".extern D_L17_001DE5C8, 4");
extern s32 jagged_beam_second_core_alpha;
__asm__(".extern D_L17_001DE5B4, 4");
extern s32 jagged_beam_second_halo_alpha;
__asm__(".extern D_L17_001DE5B8, 4");
extern f32 D_L17_001DE5BC;
__asm__(".extern D_L17_001DE5BC, 4");
extern f32 jagged_beam_second_halo_width;
__asm__(".extern D_L17_001DE5C0, 4");
extern f32 jagged_beam_second_end_extend;
__asm__(".extern D_L17_001DE5CC, 4");
extern u8 jagged_beam_points[];
extern void jagged_beam_strip_draw(void *, s32, s32, s32, f32, f32, f32);

/* Draw callback of the beam: scrolls the texture offset (wrapping every 8 units) and draws the
   two point strips with their own settings. */
void draw_object_ribbon_pair_pal(struct Moby *moby) {
    struct ClassL17_003b8b18Vars *pvars = moby->pvar;
    f32 scroll = jagged_beam_scroll - jagged_beam_scroll_speed * 1.2f;
    jagged_beam_scroll = scroll;
    if (scroll <= -8.0f) {
        jagged_beam_scroll = scroll + 8.0f;
    }
    jagged_beam_strip_draw(jagged_beam_points + pvars->unk_38 * 640, jagged_beam_core_alpha, jagged_beam_halo_alpha,
                      pvars->count - 2, jagged_beam_core_width, jagged_beam_halo_width, jagged_beam_end_extend);
    jagged_beam_strip_draw(jagged_beam_points + 0x140 + pvars->unk_38 * 640, jagged_beam_second_core_alpha, jagged_beam_second_halo_alpha,
                      pvars->count, D_L17_001DE5BC, jagged_beam_second_halo_width, jagged_beam_second_end_extend);
}
/* localdecomp:end func_L17_003B8B18 */
