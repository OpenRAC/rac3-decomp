#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/menu_19e1_screen_update.h"
#include "structs/pad.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L01_00494DC8 */
extern s32 save_screen_flags;
extern s32 save_screen_flags_near;
__asm__(".extern save_screen_flags, 16");
__asm__(".extern save_screen_flags_near, 4");
extern s32 popup_open(s32, s32, s32, s32, s32);
extern s32 text_get(s32);
extern u8 story_flags[];
extern struct Pad *hero_pad;
extern s32 level_current;
extern u8 movie_language[];
extern void *class_vtable_get_kind0(s32, s32);
extern void pause_menu_call_empty_hooks(void);
extern void galaxy_map_opener_set_once(u8 *);
extern s32 pause_menu_galaxy_map_screen(void);
extern void gui_screen_set_next(s32);
extern void gui_screen_set_stopped(u8 *);
extern void pause_menu_set_exit_action(s32);
extern s32 pause_menu_exit_screen(void);
extern s32 list_widget_get(s32);
extern s32 list_widget_selected_row(s32);
extern void list_widget_update(s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);

/* Per-frame update of the class 0x19E1 screen. Triangle on levels 0xC and 0x12 (or a pending
   request in `story_flags` +0x71/+0x72) opens screen `pause_menu_galaxy_map_screen`, square leaves with exit
   code 2, and otherwise the list is updated and the class is told when the selection changes. */
void menu_19e1_screen_update(u8 *screen) {
    u8 *methods = class_vtable_get_kind0(0x19E1, 0x6C);
    s32 old_row;
#ifdef VERSION_ASIA
    if (save_screen_flags & 1) {
        s32 text;
        save_screen_flags_near = save_screen_flags & ~1;
        text = text_get(0x8E2);
        popup_open(1, text, 0, text_get(0x194), 0);
        popup_set_buttons(0x60, 0);
        return;
    }
    if (popup_update_input()) {
        popup_answer_get();
        return;
    }
#endif
    pause_menu_call_empty_hooks();
    if (story_flags[0x71] == 0xFF && story_flags[0x72] == 0xFF) {
        story_flags[0x71] = 0;
        story_flags[0x72] = 0;
        galaxy_map_opener_set_once(screen);
        gui_screen_set_next(pause_menu_galaxy_map_screen());
        gui_screen_set_stopped(screen);
    }
    if ((hero_pad->menu_pressed & 0x10) && (level_current == 0xC || level_current == 0x12)) {
        galaxy_map_opener_set_once(screen);
        gui_screen_set_next(pause_menu_galaxy_map_screen());
        gui_screen_set_stopped(screen);
        return;
    }
    if (hero_pad->menu_pressed & 0x80) {
        pause_menu_set_exit_action(2);
        gui_screen_set_next(pause_menu_exit_screen());
        gui_screen_set_stopped(screen);
        return;
    }
    old_row = list_widget_selected_row(list_widget_get(0));
    list_widget_update(list_widget_get(0), hero_pad->menu_pressed);
    if (list_widget_selected_row(list_widget_get(0)) != old_row) {
        ((void (*)(void)) ((struct OrderActorVtable *) methods)->unk_64)();
    }
    if (movie_language[0] >= 2) {
        gui_element_set_size(0x1A0010, 0.65f, 0.9f);
    }
    if (((s32 (*)(void)) ((struct OrderActorVtable *) methods)->unk_54)() != 0) {
        gui_screen_set_next(pause_menu_exit_screen());
        gui_screen_set_stopped(screen);
    }
}
/* localdecomp:end func_L01_00494DC8 */
