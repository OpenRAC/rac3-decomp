#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_error_dialog_frame.h"

/* localdecomp:start func_L39_006A0998 */
/* best: 3 diff (--as ps2as; default assembler 57). Only diff: retail computes a1 = a0+0x2B4 before the two
 * mov.s f12/f13 = 0.5. Tried struct fields, casts of a0. */
extern void mp_menu_elements_create(void *a0, void *p1, void *p2, void *p3, void *p4, void *p5, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5);
extern s32 mp_menu_slot_next_id(void);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_container_add(s32, s32);
extern s32 mp_menu_widget_container_id;
typedef struct {
    u8 pad0[0x2B0];
    s32 innerFrame, outerFrame, backdrop, leftEdge, border, highlight, separator;
} ErrorDialogScreen;
/* mp_error_dialog_frame: (screen) Allocate the frame, movable button highlight and separator
 * line. */
void mp_error_dialog_frame(ErrorDialogScreen *screen)
{
    mp_menu_elements_create(screen, &screen->outerFrame, &screen->border, &screen->backdrop, &screen->leftEdge, &screen->innerFrame,
                      0.5f, 0.5f, 1.0f, 1.0f, 0.7f);
    screen->highlight = mp_menu_slot_next_id();
    gui_outline_create(screen->highlight, 0x332299DE, 0.5f, 0.58f, 0.25f, 0.05f, 0.004f, 0.005f);
    gui_container_add(mp_menu_widget_container_id, screen->highlight);
    screen->separator = mp_menu_slot_next_id();
    gui_sprite_create(screen->separator, 0x332299DE, 0, 0.5f, 0.36f, 0.44f, 0.005f);
    gui_container_add(mp_menu_widget_container_id, screen->separator);
}
/* localdecomp:end func_L39_006A0998 */
