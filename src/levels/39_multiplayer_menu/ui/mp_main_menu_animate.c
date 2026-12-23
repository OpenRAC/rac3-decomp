#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_main_menu_animate.h"

/* localdecomp:start func_L39_006B0FA8 */
typedef struct { u8 pad[0x10]; s32 firstPanel; s32 secondPanel; } MainMenuFirstPanelData;
extern s32 mp_current_mode;
__asm__(".extern D_L39_00241128, 16");
extern s32 mp_pending_game_mode;
__asm__(".extern D_L39_00242910, 16");
extern s32 mp_menu_frame_count_l39;
__asm__(".extern D_L39_0024BB44, 16");
extern s32 mp_menu_scroll_period;
extern MainMenuFirstPanelData mp_menu_frame_elements[];
extern s32 gui_element_set_position(s32, f32, f32);
extern void mp_menu_update(void *);

/* mp_main_menu_animate: (screen) Slide the two background elements across the screen in mode 12
 * until a mode change is requested. */
void mp_main_menu_animate(void *screen) {
    if (mp_current_mode == 12) {
        /* A pending game mode change freezes the background scroll. */
        if (mp_pending_game_mode == -2) {
            MainMenuFirstPanelData *elements = mp_menu_frame_elements;
            f32 period = mp_menu_scroll_period;
            f32 phase = (f32)(mp_menu_frame_count_l39 % mp_menu_scroll_period) / period;
            phase = phase + phase;
            gui_element_set_position(elements->firstPanel, phase + 0.0f, 0.5f);
            gui_element_set_position(elements->secondPanel, phase + -2.0f, 0.5f);
        }
    }
    mp_menu_update(screen);
}
/* localdecomp:end func_L39_006B0FA8 */

LINKER_REMNANT("asm/levels", func_L39_006B1078);
