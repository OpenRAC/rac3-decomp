#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_button_create_elements.h"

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
typedef struct S_00686768 {
    u8 pad[0x110];
    u8 *arr[1];
} S_00686768;

/* localdecomp:start func_L39_006835D8 */
/*
 * mp_button_create_elements: Class method of the text button widget class (vtable
 * `mp_button_vtable`: elements text +0x64, frame +0x68, highlight +0x6C, shadow +0x70, style
 * +0x74): creates its four elements when the text element does not exist yet. The shadow
 * (+0x70, sprite 0x40000000) is drawn offset by 0.008 and 0.01 from the widget's box, the frame
 * (+0x68, sprite 0x331465B7) at the box, then the text (+0x64) and the highlight (+0x6C, sprite
 * 0x332299DE). They are attached to the slot containers `mp_widget_parent_element_id` and `mp_menu_widget_container_id`.
 */
extern s32 mp_menu_slot_next_id(void);
extern void gui_create_text(s32);
extern void gui_container_add(s32, s32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 mp_widget_parent_element_id __attribute__((section(".data")));
extern s32 mp_menu_widget_container_id;

void mp_button_create_elements(u8 *self)
{
    if (*(s32 *)(self + 0x64) == -1) {
        *(s32 *)(self + 0x70) = mp_menu_slot_next_id();
        gui_sprite_create(*(s32 *)(self + 0x70), 0x40000000, 0,
                      *(f32 *)(self + 0x50) + 0.008f, *(f32 *)(self + 0x54) + 0.01f,
                      *(f32 *)(self + 0x58), *(f32 *)(self + 0x5C));
        gui_container_add(mp_widget_parent_element_id, *(s32 *)(self + 0x70));
        *(s32 *)(self + 0x68) = mp_menu_slot_next_id();
        gui_sprite_create(*(s32 *)(self + 0x68), 0x331465B7, 0,
                      *(f32 *)(self + 0x50), *(f32 *)(self + 0x54),
                      *(f32 *)(self + 0x58), *(f32 *)(self + 0x5C));
        gui_container_add(mp_menu_widget_container_id, *(s32 *)(self + 0x68));
        *(s32 *)(self + 0x64) = mp_menu_slot_next_id();
        gui_create_text(*(s32 *)(self + 0x64));
        gui_container_add(mp_widget_parent_element_id, *(s32 *)(self + 0x64));
        *(s32 *)(self + 0x6C) = mp_menu_slot_next_id();
        gui_outline_create(*(s32 *)(self + 0x6C), 0x332299DE,
                      *(f32 *)(self + 0x50), *(f32 *)(self + 0x54),
                      *(f32 *)(self + 0x58), *(f32 *)(self + 0x5C), 0.004f, 0.005f);
        gui_container_add(mp_menu_widget_container_id, *(s32 *)(self + 0x6C));
    }
}
/* localdecomp:end func_L39_006835D8 */
