#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_update.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"

/* declared by functions of L39_0068A8F8.c, which this file was cut from */
s32 mp_menu_fix_highlight();

/* localdecomp:start func_L39_0068B058 */
typedef struct S_0068B058_C S_0068B058_C;
typedef struct {
    char _p0[0x18];
    void (*update)(S_0068B058_C *);
} S_0068B058_V;
struct S_0068B058_C {
    char _p0[0x60];
    S_0068B058_V *vtable;
};
typedef struct {
    char _p0[0x10C];
    s32 widget_count;
    S_0068B058_C *widgets[1];
} S_0068B058_A;

__asm__(".extern D_001DC320_sda, 4");
__asm__(".extern D_001DC324_sda, 1");
__asm__(".extern D_001DC328_sda, 4");
extern s32 mp_current_mode;
extern s32 mp_pending_game_mode;
extern s32 mp_menu_frame_elements[];
extern f32 mp_menu_transition_time;
extern u8 mp_menu_transition_pending;
extern s32 mp_menu_fade_colour;
extern f32 approach_float(f32 *, f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 gui_element_set_colour(s32, s32);

/*
 * Per-frame update of a menu: fades its frame in or out and updates all widgets. While the
 * screens' fade-in condition holds (`mp_current_mode` is 12 and `mp_pending_game_mode` is -2) it
 * fades the two backdrop strips toward their colour (`mp_menu_fade_colour`) or away from it,
 * depending on the flag `mp_menu_transition_pending`. Then it runs every widget's update method.
 */
void mp_menu_update(S_0068B058_A *menu) {
    s32 colour;
    struct MpMenuFrameElements *frame_ids;
    s32 i;

    if (mp_current_mode == 12 && mp_pending_game_mode == -2) {
        if (mp_menu_transition_pending) {
            approach_float(&mp_menu_transition_time, 0.0f, 0.077922083f);
        } else {
            approach_float(&mp_menu_transition_time, 1.0f, 0.077922083f);
        }
        colour = colour_lerp(mp_menu_fade_colour & 0xFFFFFF, mp_menu_fade_colour, mp_menu_transition_time);
        frame_ids = mp_menu_frame_elements;
        gui_element_set_colour(frame_ids->first_panel, colour);
        gui_element_set_colour(frame_ids->second_panel, colour);
    }
    for (i = 0; i < menu->widget_count; i++) {
        menu->widgets[i]->vtable->update(menu->widgets[i]);
    }
}
/* localdecomp:end func_L39_0068B058 */
