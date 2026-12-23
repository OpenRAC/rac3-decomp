#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);

typedef struct {
    u8 pad0[0x60];
    void *f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} MpButtonWidget;
typedef struct {
    u8 pad0[0x48];
    s32 f48;
} MpButtonItem;

typedef struct MpWidgetVtable {
    u8 pad_00[0x30];
    s32 (*f30)(void *, void *, void *);
    s32 (*f34)(void *, void *, void *);
} MpWidgetVtable;

typedef void (*Fn_00686768)(void *);
typedef struct MpMenuManager {
    u8 pad[0x110];
    u8 *arr[1];
} MpMenuManager;

/* declared by functions of L39_00681758.c, which this file was cut from */
extern s32 gui_element_set_font(s32, s32);
s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);

/* localdecomp:start func_L39_00683FF8 */
/*
 * mp_text_row_create_elements: Class method of the text row widget class (vtable
 * `mp_text_row_vtable`: a name at +0x14 and a value string at +0x64, drawn by three text elements:
 * name +0xB4, name shadow +0xB8, value +0xBC; font mode +0xC4, value colour +0xC8, slide flag
 * +0xCC): creates the three text elements if they do not exist yet. Each gets an id, is
 * attached to the slot container `mp_widget_parent_element_id` and gets alignment 1 and the font mode (1 when
 * +0xC4 is 1, else 2). The second one shows the text `mp_colon_text`.
 */
extern s32 mp_menu_slot_next_id(void);
extern void gui_create_text(s32);
extern void gui_container_add(s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_font(s32, s32);
extern s32 mp_widget_parent_element_id __attribute__((section(".data")));
extern u8 mp_colon_text[];

void mp_text_row_create_elements(u8 *self)
{
    s32 font_mode;

    if (*(s32 *)(self + 0xC4) == 1) {
        font_mode = 1;
    } else {
        font_mode = 2;
    }
    if (*(s32 *)(self + 0xB4) == -1) {
        *(s32 *)(self + 0xB4) = mp_menu_slot_next_id();
        gui_create_text(*(s32 *)(self + 0xB4));
        gui_container_add(mp_widget_parent_element_id, *(s32 *)(self + 0xB4));
        gui_l01_element_set_alignment(*(s32 *)(self + 0xB4), 1, 3);
        gui_element_set_font(*(s32 *)(self + 0xB4), font_mode);
    }
    if (*(s32 *)(self + 0xB8) == -1) {
        *(s32 *)(self + 0xB8) = mp_menu_slot_next_id();
        gui_create_text(*(s32 *)(self + 0xB8));
        gui_container_add(mp_widget_parent_element_id, *(s32 *)(self + 0xB8));
        gui_element_set_text(*(s32 *)(self + 0xB8), (s32)mp_colon_text);
        gui_l01_element_set_alignment(*(s32 *)(self + 0xB8), 1, 3);
        gui_element_set_font(*(s32 *)(self + 0xB8), font_mode);
    }
    if (*(s32 *)(self + 0xBC) == -1) {
        *(s32 *)(self + 0xBC) = mp_menu_slot_next_id();
        gui_create_text(*(s32 *)(self + 0xBC));
        gui_container_add(mp_widget_parent_element_id, *(s32 *)(self + 0xBC));
        gui_l01_element_set_alignment(*(s32 *)(self + 0xBC), 1, 3);
        gui_element_set_font(*(s32 *)(self + 0xBC), font_mode);
    }
}
/* localdecomp:end func_L39_00683FF8 */
