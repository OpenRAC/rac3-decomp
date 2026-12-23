#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_busy_icon_hide.h"

/* localdecomp:start func_L39_00689610 */
/*
 * mp_menu_busy_icon_hide: Hides the six busy icon elements. The manager calls it at the start
 * of every update.
 */
extern s32 mp_menu_frame_elements[];
extern void gui_element_set_flags();
void mp_menu_busy_icon_hide(void) {
    s32 i;
    s32 *element;
    if (mp_menu_frame_elements[0x260 / 4] > 0) {
        element = &mp_menu_frame_elements[0x260 / 4];
        for (i = 5; i >= 0; i--) {
            gui_element_set_flags(*element, 1, 0);
            element++;
        }
    }
}
/* localdecomp:end func_L39_00689610 */

/* localdecomp:start func_L39_00689670 */
/*
 * mp_menu_build_items: Builds a screen's widgets from its item table. The screen takes its
 * frame rectangle (+0x50 to +0x5C) from the table (+0x38 to +0x44), the count (+0x4C) and the
 * item descriptions (+0x50). For each item the kind (the first word) picks the widget class and
 * its object size, made in the screen's arena (+0x2A4): 0 base widget, 1 label, 2 toggle row, 3
 * choice row, 4 image, 5 list box, 6 number spinner, 7 text row, 8 text field, 9 text line, 10
 * slider, 11 button, 12 panel. Each widget gets state 3 (or 1 for the images, buttons and
 * panels) through its vtable method +0x1C and a back pointer to the screen. Then the arena end
 * and size are recorded (+0x294, +0x298), the first selectable widget is highlighted
 * (mp_menu_select_item) and, the first time, the shared frame is built (`mp_menu_frame_elements_create`).
 */
typedef struct MpMenuBuildScreen MpMenuBuildScreen;
typedef struct {
    u8 pad0[0x1C];
    s32 (*set_state)(MpMenuBuildScreen *, s32, s32);
} MpMenuBuildVtable;
struct MpMenuBuildScreen {
    u8 pad0[0x10];
    void *screen;
    u8 pad14[0x50 - 0x14];
    f32 frame_x;
    f32 frame_y;
    f32 frame_width;
    f32 frame_height;
    MpMenuBuildVtable *vtable;
    u8 pad64[0x10C - 0x64];
    s32 widget_count;
    MpMenuBuildScreen *widgets[0x60];
    s32 highlighted;
    s32 arena_end;
    s32 arena_used;
    u8 pad29C[8];
    s32 arena;
};
typedef struct {
    s32 kind;
} MpMenuItemDesc;
typedef struct {
    u8 pad0[0x38];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    u8 pad48[4];
    s32 count;
    MpMenuItemDesc *items[0x60];
} MpMenuItemTable;
extern s32 placement_new(s32, s32);
extern void *mp_menu_widget_init(void *, void *);
extern void *mp_label_init(void *, void *);
extern void *mp_toggle_row_init(void *, void *);
extern void *mp_choice_row_init(void *, void *);
extern void *mp_image_widget_init(void *, void *);
extern void *mp_panel_init(void *, void *);
extern void *mp_list_box_init(void *, void *);
extern void *mp_spinner_init(void *, void *);
extern void *mp_button_init(void *, void *);
extern void *mp_slider_init(void *, void *);
extern void *mp_text_row_init(void *, void *);
extern void *mp_text_field_init(void *, void *);
extern void *mp_text_line_init(void *, void *);
extern s32 mp_menu_first_selectable(void *);
extern s32 mp_menu_select_item(void *, s32, s32);
extern void mp_menu_current_object_set(void *);
extern void mp_menu_row_ids_begin(s32, s32);
extern void mp_menu_slot_reset(s32);
extern void mp_menu_frame_elements_create(void);
extern u8 mp_menu_timeout_enabled;
void mp_menu_build_items(MpMenuBuildScreen *menu, MpMenuItemTable *layout) {
    s32 arena_next;
    s32 i;
    s32 first;
    arena_next = menu->arena;
    menu->frame_x = layout->x;
    menu->frame_y = layout->y;
    menu->frame_width = layout->width;
    menu->frame_height = layout->height;
    menu->widget_count = layout->count;
    for (i = 0; i < menu->widget_count; i++) {
        if (layout->items[i]->kind == 0) {
            menu->widgets[i] = mp_menu_widget_init((void *)placement_new(0x64, arena_next), layout->items[i]);
            arena_next += 0x64;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 3, 0);
        } else if (layout->items[i]->kind == 1) {
            menu->widgets[i] = mp_label_init((void *)placement_new(0x6C, arena_next), layout->items[i]);
            arena_next += 0x6C;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 3, 0);
        } else if (layout->items[i]->kind == 2) {
            menu->widgets[i] = mp_toggle_row_init((void *)placement_new(0x74, arena_next), layout->items[i]);
            arena_next += 0x74;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 3, 0);
        } else if (layout->items[i]->kind == 3) {
            menu->widgets[i] = mp_choice_row_init((void *)placement_new(0x1494, arena_next), layout->items[i]);
            arena_next += 0x1494;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 3, 0);
        } else if (layout->items[i]->kind == 4) {
            menu->widgets[i] = mp_image_widget_init((void *)placement_new(0x84, arena_next), layout->items[i]);
            arena_next += 0x84;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 1, 0);
        } else if (layout->items[i]->kind == 12) {
            menu->widgets[i] = mp_panel_init((void *)placement_new(0x84, arena_next), layout->items[i]);
            arena_next += 0x84;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 1, 0);
        } else if (layout->items[i]->kind == 5) {
            menu->widgets[i] = mp_list_box_init((void *)placement_new(0x105A4, arena_next), layout->items[i]);
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 3, 0);
            arena_next += 0x105A4;
        } else if (layout->items[i]->kind == 6) {
            menu->widgets[i] = mp_spinner_init((void *)placement_new(0xB8, arena_next), layout->items[i]);
            arena_next += 0xB8;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 3, 0);
        } else if (layout->items[i]->kind == 11) {
            menu->widgets[i] = mp_button_init((void *)placement_new(0x78, arena_next), layout->items[i]);
            arena_next += 0x78;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 1, 0);
        } else if (layout->items[i]->kind == 10) {
            menu->widgets[i] = mp_slider_init((void *)placement_new(0x88, arena_next), layout->items[i]);
            arena_next += 0x88;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 3, 0);
        } else if (layout->items[i]->kind == 7) {
            menu->widgets[i] = mp_text_row_init((void *)placement_new(0xD0, arena_next), layout->items[i]);
            arena_next += 0xD0;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 3, 0);
        } else if (layout->items[i]->kind == 8) {
            menu->widgets[i] = mp_text_field_init((void *)placement_new(0x4A8, arena_next), layout->items[i]);
            arena_next += 0x4A8;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 3, 0);
        } else if (layout->items[i]->kind == 9) {
            menu->widgets[i] = mp_text_line_init((void *)placement_new(0x470, arena_next), layout->items[i]);
            arena_next += 0x470;
            menu->widgets[i]->vtable->set_state(menu->widgets[i], 3, 0);
        }
        menu->widgets[i]->screen = menu;
    }
    menu->arena_end = arena_next;
    menu->arena_used = arena_next - menu->arena;
    first = mp_menu_first_selectable(menu);
    mp_menu_select_item(menu, first, 0);
    if (!mp_menu_timeout_enabled) {
        mp_menu_current_object_set(0);
        mp_menu_row_ids_begin(2, 0x200000);
        mp_menu_slot_reset(3);
        mp_menu_frame_elements_create();
        mp_menu_timeout_enabled = 1;
    }
}
/* localdecomp:end func_L39_00689670 */

/* localdecomp:start func_L39_00689A70 */
/*
 * mp_menu_elements_free: Frees the shared frame elements (`gui_slot_release_mp` with 2) and marks the frame as not built.
 */
void gui_slot_release_mp(s32);
extern u8 mp_menu_timeout_enabled;

void mp_menu_elements_free(void) {
    gui_slot_release_mp(2);
    mp_menu_timeout_enabled = 0;
}
/* localdecomp:end func_L39_00689A70 */

/* localdecomp:start func_L39_00689A90 */
/*
 * Hides the element `mp_menu_status_line_id`[0] when `timer_tick` reports its condition (the cursor
 * hint).
 */
extern s32 mp_menu_status_line_timer_sda;
extern int mp_menu_status_line_id[];
extern int timer_tick(char *);
extern void gui_element_set_flags();
void mp_menu_status_line_tick(void)
{
    /* The element hidden here is shared frame id 0x10, the status line. */
    if (timer_tick((char *)&mp_menu_status_line_timer_sda)) {
        gui_element_set_flags(mp_menu_status_line_id[0], 1, 0);
    }
}
/* localdecomp:end func_L39_00689A90 */

/* localdecomp:start func_L39_00689AC8 */
/*
 * mp_menu_status_line_set: Shows the status line (element 0x10 of the shared frame) with text
 * 0xF69 formatted with val, and starts its timer at 0x96 frames. Does nothing before the frame
 * is built. a0 is not used.
 */
extern s32 mp_menu_status_line_timer __attribute__((section(".sdata")));
extern u8 mp_menu_timeout_enabled;
extern s32 mp_menu_frame_elements[];
extern u8 mp_menu_status_line_format[];
extern s32 mp_menu_status_line_text;
__asm__(".extern D_L39_0024D7B0, 32");
extern void gui_element_set_flags();
extern char *text_get(s32);
extern void gui_element_set_text(s32, u8 *);
extern s32 mp_sprintf(u8 *, u8 *, ...);

void mp_menu_status_line_set(s32 unused, s32 message) {
    if (mp_menu_timeout_enabled != 0) {
        mp_menu_status_line_timer = 0x96;
        gui_element_set_flags(mp_menu_frame_elements[0x10], 1, 1);
        mp_sprintf((u8 *)&mp_menu_status_line_text, mp_menu_status_line_format, text_get(0xF69), message);
        gui_element_set_text(mp_menu_frame_elements[0x10], (u8 *)&mp_menu_status_line_text);
    }
}
/* localdecomp:end func_L39_00689AC8 */

/* localdecomp:start func_L39_00689B58 */
/*
 * If the frame is built, passes its arguments to `gui_element_set_position` for the element
 * `mp_menu_status_line_id`[0] (places it).
 */
extern int mp_menu_status_line_id[];
extern void gui_element_set_position(int);

void mp_menu_status_line_place(void) {
    if (*(unsigned char *)&mp_menu_timeout_enabled != 0)
        gui_element_set_position(mp_menu_status_line_id[0]);
}
/* localdecomp:end func_L39_00689B58 */

/* localdecomp:start func_L39_00689B80 */
/*
 * If the frame is built, hides the element `mp_menu_status_line_id`[0].
 */
extern int mp_menu_status_line_id[];
extern void gui_element_set_flags();
__asm__(".extern D_L39_003D28C0, 16");
void mp_menu_status_line_hide(void)
{
    if (mp_menu_timeout_enabled)
        gui_element_set_flags(mp_menu_status_line_id[0], 1, 0);
}
/* localdecomp:end func_L39_00689B80 */

/* localdecomp:start func_L39_00689BB0 */
/*
 * libc_localeconv: Passes its arguments to gui_element_set_flags for the element `mp_menu_title_text_id`[0] (the existing
 * table name for it is wrong: this function does not read a locale).
 */
extern s32 mp_menu_title_text_id[];
void gui_element_set_flags(s32);

void mp_menu_element_set_flags(void) {
    /* gui_element_set_flags on shared frame id 0xC, the title text; the mask and value arguments
       pass straight through. */
    gui_element_set_flags(mp_menu_title_text_id[0]);
}
/* localdecomp:end func_L39_00689BB0 */
