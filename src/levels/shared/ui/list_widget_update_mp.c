#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/list_widget_update_mp.h"

/* localdecomp:start func_L39_005E8598 */
extern void pause_menu_exit_start(void *);
extern void list_widget_animate_scroll(void *);
extern void list_widget_finish_scroll(void *);
extern void list_widget_position_rows(void *);
extern void list_widget_refresh_cells(void *);
extern void list_widget_update_panels(void *);
extern void list_highlight_pulse_step(void);
extern void list_widget_handle_input_mp(void *, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_visible(s32, s32);

/* Per-frame update of a list widget: animates and applies scrolling, refreshes positions, texts
   and panels, pulses the highlight, handles up and down when no scroll is in progress, and
   places the list and highlight elements. */
void list_widget_update_mp(u8 *list, s32 pressed) {
    pause_menu_exit_start(list);
    list_widget_animate_scroll(list);
    list_widget_finish_scroll(list);
    list_widget_position_rows(list);
    list_widget_refresh_cells(list);
    list_widget_update_panels(list);
    list_highlight_pulse_step();
    if (*(s32 *)(list + 0x1C) == 0) {
        list_widget_handle_input_mp(list, pressed);
    }
    gui_element_set_position(0x4F00A8, *(f32 *)(list + 0x7C), *(f32 *)(list + 0x80));
    gui_element_set_size(0x4F00A8, *(f32 *)(list + 0x84), *(f32 *)(list + 0x88));
    gui_element_set_position(0x4F00B3, *(f32 *)(list + 0x7C), *(f32 *)(list + 0x80));
    gui_element_set_size(0x4F00B3, *(f32 *)(list + 0x84), *(f32 *)(list + 0x88));
    gui_element_set_visible(0x4F00B3, *(u8 *)(list + 0xA9));
    gui_element_set_size(0x4F00AF, *(f32 *)(list + 0x60), *(f32 *)(list + 0x64));
}
/* localdecomp:end func_L39_005E8598 */
