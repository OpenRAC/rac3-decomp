#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00517F50 */
typedef struct Obj Obj;
typedef struct {
    void *pad0;
    void *pad4;
    void *pad8;
    void *padC;
    s32 (*check)(Obj *, s32);
} ObjVtbl;

struct Obj {
    u8 pad0[8];
    ObjVtbl *vt;
    u8 padC[0x3E];
    s16 field_4A;
};

extern s32 gui_manager_l01[];
extern s32 gui_sprite_type_id_l01;
extern void *gui_manager_init(void);
extern void *gui_manager_current_page(void *);
extern Obj *gui_page_find_element(void *, s32);
extern void image_widget_set_image(Obj *, s32);

/* Sets a sprite element's sprite and then its halfword at +0x4A. Returns 1 for a sprite element
   (type `gui_sprite_type_id_l01`), else 0. */
s32 gui_sprite_set_image_and_param(s32 element_id, s32 sprite, s32 value) {
    s32 *manager;
    void *ready_manager;
    Obj *element;
    s32 result = 0;

    manager = gui_manager_l01;
    if (manager[1] != 0) ready_manager = manager;
    else ready_manager = gui_manager_init();
    element = gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if (element == 0 || element->vt->check(element, gui_sprite_type_id_l01) == 0) element = 0;
    if (element != 0) {
        image_widget_set_image(element, sprite);
        result = 1;
        element->field_4A = value;
    }
    return result;
}
/* localdecomp:end func_L01_00517F50 */

/* localdecomp:start func_L01_00518010 */
extern void text_widget_set_flag(void *, u8, s32);
extern s32 gui_text_type_id_l01;

/* Turns shrink-to-fit on or off for a text element: when on, text wider than its width is scaled
   down. Returns 1 for a text element, else 0. */
s32 gui_text_set_shrink_to_fit(s32 element_id, s32 on) {
    s32 *manager;
    void *ready_manager;
    Obj *element;
    Obj *text_element;
    s32 result = 0;

    manager = gui_manager_l01;
    if (manager[1] != 0) ready_manager = manager;
    else ready_manager = gui_manager_init();
    element = gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    text_element = (element == 0 || element->vt->check(element, gui_text_type_id_l01) == 0) ? 0 : element;
    if (text_element != 0) {
        result = 1;
        text_widget_set_flag(text_element, 1, on);
    }
    return result;
}
/* localdecomp:end func_L01_00518010 */
