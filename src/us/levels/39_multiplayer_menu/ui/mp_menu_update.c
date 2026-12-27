#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"

/*
 * NTSC-U version of `mp_menu_update`. Constants changed from PAL to NTSC-U: 0.0779221 ->
 * 0.0666667.
 */
/* localdecomp:start func_L39_006884B0 */
typedef struct S_0068B058_C S_0068B058_C;
typedef struct {
    char _p0[0x18];
    void (*unk_18)(S_0068B058_C *);
} S_0068B058_V;
struct S_0068B058_C {
    char _p0[0x60];
    S_0068B058_V *unk_60;
};
typedef struct {
    char _p0[0x10C];
    s32 widget_count;
    S_0068B058_C *widgets[1];
} S_0068B058_A;

__asm__(".extern D_001DC300_sda, 4");
__asm__(".extern D_001DC304_sda, 1");
__asm__(".extern D_001DC308_sda, 4");
extern s32 D_L39_002412A8;
extern s32 mp_pending_game_mode_us;
extern s32 mp_menu_frame_elements_us[];
extern f32 D_001DC300_sda;
extern u8 D_001DC304_sda;
extern s32 D_001DC308_sda;
extern f32 approach_float_us(f32 *, f32, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void gui_element_set_colour(s32, s32);

/* When the screen is state 12 and a sub-state is -2, fades a colour with `approach_float` and applies
 * it to two elements; then calls the update method of each child object in the list. */
void mp_menu_update_us(S_0068B058_A *screen) {
    s32 c;
    struct MpMenuFrameElements *p;
    s32 i;

    if (D_L39_002412A8 == 12 && mp_pending_game_mode_us == -2) {
        if (D_001DC304_sda) {
            approach_float_us(&D_001DC300_sda, 0.0f, 0.0666666701f);
        } else {
            approach_float_us(&D_001DC300_sda, 1.0f, 0.0666666701f);
        }
        c = colour_lerp_us(D_001DC308_sda & 0xFFFFFF, D_001DC308_sda, D_001DC300_sda);
        p = mp_menu_frame_elements_us;
        gui_element_set_colour(p->first_panel, c);
        gui_element_set_colour(p->second_panel, c);
    }
    for (i = 0; i < screen->widget_count; i++) {
        screen->widgets[i]->unk_60->unk_18(screen->widgets[i]);
    }
}
/* localdecomp:end func_L39_006884B0 */
