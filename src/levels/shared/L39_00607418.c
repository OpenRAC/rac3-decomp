#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L39_00607418 */
__asm__(".extern D_L39_00242A50, 16");
extern struct MpViewContext mp_view_context;
extern s32 split_screen_view_index;
extern struct MpHudGui *mp_hud_gui;
extern void view_projection_setup_mp(void);
extern u8 *hero_local_get(s32);

/* Zeroes the two words of the GUI object, with the view's field of view set to 0.62 meanwhile. */
void func_L39_00607418(void) {
    f32 saved_view_tangent = mp_view_context.unk_B0;
    struct MpHudGui *gui;
    mp_view_context.unk_B0 = 0.62f;
    view_projection_setup_mp();
    hero_local_get(split_screen_view_index);
    gui = mp_hud_gui;
    gui->unk_24DA8 = gui->unk_24DA4 = 0;
    mp_view_context.unk_B0 = saved_view_tangent;
    view_projection_setup_mp();
}
/* localdecomp:end func_L39_00607418 */
