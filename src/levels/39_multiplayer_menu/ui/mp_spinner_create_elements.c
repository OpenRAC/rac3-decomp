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

/* localdecomp:start func_L39_00682B80 */
/*
 * mp_spinner_create_elements: Class method of the number spinner widget class (vtable
 * `mp_spinner_vtable`): creates its three GUI elements if they do not exist: the label text (+0xA0),
 * a second text (+0xA4, with the text `mp_colon_text`) and the value text (+0xA8). Each gets an id
 * from `mp_menu_slot_next_id`, is attached to the slot container `mp_widget_parent_element_id` (the value text to the
 * same) and gets its alignment code. Then sets the last-shown value (+0x68) to -999 so the next
 * update redraws it.
 */
extern s32 mp_menu_slot_next_id(void);
extern void gui_create_text(s32);
extern void gui_container_add(s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 mp_widget_parent_element_id __attribute__((section(".data")));
extern u8 mp_colon_text[];

typedef struct {
    u8 pad0[0x68];
    s32 shown_value;
    u8 pad6C[0xA0 - 0x6C];
    s32 label_id;
    s32 label_shadow_id;
    s32 value_id;
} MpSpinnerElements;

void mp_spinner_create_elements(MpSpinnerElements *self)
{
    if (self->label_id == -1) {
        self->label_id = mp_menu_slot_next_id();
        gui_create_text(self->label_id);
        gui_container_add(mp_widget_parent_element_id, self->label_id);
        gui_l01_element_set_alignment(self->label_id, 1, 3);
    }
    if (self->label_shadow_id == -1) {
        self->label_shadow_id = mp_menu_slot_next_id();
        gui_create_text(self->label_shadow_id);
        gui_container_add(mp_widget_parent_element_id, self->label_shadow_id);
        gui_element_set_text(self->label_shadow_id, (s32)mp_colon_text);
        gui_l01_element_set_alignment(self->label_shadow_id, 1, 3);
    }
    if (self->value_id == -1) {
        self->value_id = mp_menu_slot_next_id();
        gui_create_text(self->value_id);
        gui_container_add(mp_widget_parent_element_id, self->value_id);
        gui_l01_element_set_alignment(self->value_id, 2, 3);
    }
    self->shown_value = -999;
}
/* localdecomp:end func_L39_00682B80 */
