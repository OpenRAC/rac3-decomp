#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* localdecomp:start func_L16_00434AE8 */
extern s32 kerwan_scene_frame[];
extern s32 cutscene_ring_start_frame;
__asm__(".extern D_L16_001D6C88, 4");
extern u8 cutscene_ring_matrix[] __attribute__((section(".sdata")));
extern void fx_ring_fan(void *, s32, s32, s32, s32, f32);

/* Draws the ring effect with its opacity fading to nothing over the 15 frames after the recorded
   start frame. */
void cutscene_ring_draw(void) {
    s32 alpha = 0xFF - (s32)((f32)(kerwan_scene_frame[0] - cutscene_ring_start_frame) / 15.0f * 255.0f);
    fx_ring_fan(cutscene_ring_matrix, 30, (alpha << 24) | 0xFF00 | alpha, 10, 1, 0.0f);
}
/* localdecomp:end func_L16_00434AE8 */

/* localdecomp:start func_L16_00434B70 */
__asm__(".extern D_L16_001D6C88, 4");
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);

/* Places the ring effect on joint 0 of the moby and scales its three axes by the number of
   frames since the start, so it grows. */
void cutscene_ring_place(struct Moby *moby) {
    s32 age = kerwan_scene_frame[0] - cutscene_ring_start_frame;
    Vec4f *axis;
    s32 i;

    if (moby) {
        moby_joint_matrix(moby, 0, cutscene_ring_matrix);
        axis = (Vec4f *)cutscene_ring_matrix;
        for (i = 2; i >= 0; i--) {
            vec_set_length(axis, axis, (f32)age * 0.01f);
            axis++;
        }
    }
}
/* localdecomp:end func_L16_00434B70 */
