#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0060B428 */
extern void view_matrices_update(void);
extern void draw_environment_emit_mp(void);
extern void transition_draw_overlay_mp(void);
extern void gfx_frame_texture_copy_send(void);
extern s32 D_L39_0024BB58;
extern void (*transition_render_callback_mp)(void);
/* Builds the transition frame's draw list: view matrices and setup, the transition's render
   callback if set, then the screen overlay. */
void transition_draw_frame_mp(void) {
    view_matrices_update();
    draw_environment_emit_mp();
    D_L39_0024BB58 = -1;
    if (transition_render_callback_mp != 0) {
        transition_render_callback_mp();
    }
    transition_draw_overlay_mp();
    gfx_frame_texture_copy_send();
}
/* localdecomp:end func_L39_0060B428 */
