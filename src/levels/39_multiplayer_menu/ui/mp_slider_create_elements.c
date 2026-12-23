#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_slider_create_elements.h"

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
extern void mp_widget_destroy(u8 *, s32);
s32 level_sound_play_now(s32, s32, s32);
extern MpButtonWidget *mp_menu_widget_init(void *, void *);

/* localdecomp:start func_L39_00683060 */
/*
 * mp_slider_create_elements: Class method of the slider widget class (vtable `mp_slider_vtable`:
 * minimum +0x78, maximum +0x7C, value +0x80, step +0x84): creates its three drawn elements if
 * they do not exist: the track (+0x6C, sprite 0x60000000), the thumb (+0x70, sprite 0x331465B7)
 * and the thumb highlight (+0x74, sprite 0x706EC8FF). They are attached to the slot container
 * `mp_widget_parent_element_id` (the highlight to `mp_menu_widget_container_id`).
 */
extern s32 mp_menu_slot_next_id(void);
extern void gui_container_add(s32, s32);
extern s32 gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 mp_widget_parent_element_id;
__asm__(".extern D_0024736C, 16");
extern s32 mp_menu_widget_container_id;

void mp_slider_create_elements(u8 *self)
{
    if (*(s32 *)(self + 0x6C) == -1) {
        *(s32 *)(self + 0x6C) = mp_menu_slot_next_id();
        /* The second argument of `gui_sprite_create` and `gui_outline_create` is probably the element's
           color, not a sprite. */
        gui_sprite_create(*(s32 *)(self + 0x6C), 0x60000000, 0.0f, 0.0f, 0.0f, 0.0f, 0);
        gui_container_add(mp_widget_parent_element_id, *(s32 *)(self + 0x6C));
    }
    if (*(s32 *)(self + 0x70) == -1) {
        *(s32 *)(self + 0x70) = mp_menu_slot_next_id();
        gui_sprite_create(*(s32 *)(self + 0x70), 0x331465B7, 0.0f, 0.0f, 0.0f, 0.0f, 0);
        gui_container_add(mp_widget_parent_element_id, *(s32 *)(self + 0x70));
    }
    if (*(s32 *)(self + 0x74) == -1) {
        *(s32 *)(self + 0x74) = mp_menu_slot_next_id();
        gui_outline_create(*(s32 *)(self + 0x74), 0x706EC8FF, 0.0f, 0.0f, 0.0f, 0.0f, 0.004f, 0.005f);
        gui_container_add(mp_menu_widget_container_id, *(s32 *)(self + 0x74));
    }
}
/* localdecomp:end func_L39_00683060 */
