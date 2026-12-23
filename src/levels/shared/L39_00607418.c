#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00607418 */
__asm__(".extern D_L39_00242A50, 16");
typedef struct { u8 pad0[0xB0]; f32 xB0; } S_00607418;
extern S_00607418 mp_view_context;
extern s32 split_screen_view_index;
extern u8 *mp_hud_gui;
extern void view_projection_setup_mp(void);
extern u8 *hero_local_get(s32);

/* Zeroes the two words at +0x24DA4 and +0x24DA8 of the GUI object, with the view's field of view
   set to 0.62 meanwhile. */
void func_L39_00607418(void) {
    f32 saved_view_tangent = mp_view_context.xB0;
    u8 *gui;
    mp_view_context.xB0 = 0.62f;
    view_projection_setup_mp();
    hero_local_get(split_screen_view_index);
    gui = mp_hud_gui;
    *(s32 *)(gui + 0x24DA8) = *(s32 *)(gui + 0x24DA4) = 0;
    mp_view_context.xB0 = saved_view_tangent;
    view_projection_setup_mp();
}
/* localdecomp:end func_L39_00607418 */
