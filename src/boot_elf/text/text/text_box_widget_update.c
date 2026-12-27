#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/text/text_box_widget_update.h"
#include "structs/boot_elf_records.h"
#include "structs/gui.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/text_types.h"
#include "structs/gui_handlers.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern struct GuiModelElement *model_widget_construct();

extern void gui_element_set_flags_front(void *, s32, s32);
typedef struct S_3E6CE8 S_3E6CE8;
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 (*fn)(S_3E6CE8 *, s32);
} V_3E6CE8;
struct S_3E6CE8 {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ V_3E6CE8 *vt;
    /* 0x0C */ u8 p2[0x4A-0xC];
    /* 0x4A */ s16 unk_4A;
};
extern s32 gui_model_type_id;
typedef struct S_3E7EC8 S_3E7EC8;
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 (*unk_10)(S_3E7EC8 *, s32);
} V_3E7EC8;
struct S_3E7EC8 {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ V_3E7EC8 *vt;
};
extern s32 *gui_manager_init();
void **gui_manager_pool(s32 *, s32);
typedef struct O_3E8EC8 O_3E8EC8F;
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void (*unk_20)(O_3E8EC8F *, s32, f32 *, s32);
} V_3E8EC8;
typedef struct O_3E8EC8 { u8 unk_00[8]; V_3E8EC8 *unk_08; u8 unk_0C[0x20]; struct { s32 *e[1]; u8 pad[0x44]; s32 n; } *unk_2C; } O_3E8EC8;
extern void gui_element_init(void);
extern s32 gui_element_is_kind_front(s32, s32);
extern void **gui_manager_pool();
s32 *gui_manager_init(s32 *);
void **gui_manager_pool(s32 *, s32);
void operator_delete(void *);
void text_box_widget_set_flag(void *, s32, s32);

/* localdecomp:start func_003F1FB0 */
/* Calls the function stored at +8 of the element's text block, if there is one, with arg.
   Returns 0. */
s32 text_box_widget_update(struct GuiTextBoxElement *element, s32 arg) {
    void (*callback_fn)(s32) = *(void (**)(s32))(&element->content->unk_08);
    if (callback_fn != 0) {
        callback_fn(arg);
    }
    return 0;
}
/* localdecomp:end func_003F1FB0 */

/* localdecomp:start func_003F1FE0 */
/* Class test for the text box: returns 1 for class 3 and otherwise asks the base class
   (`gui_element_is_kind_front`). */
s32 text_box_widget_is_a(s32 element, s32 class_id) {
    if (class_id != 3) {
        return gui_element_is_kind_front(element, class_id);
    }
    return 1;
}
/* localdecomp:end func_003F1FE0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003F2010);

/* localdecomp:start func_003F2060 */
extern u8 gui_model_vtable[];
/* Constructs a 2D model element: centered at (0.5, 0.5) with scale 1, the default color, no
   model yet and flag 0x100 set. Returns it. */
struct GuiModelElement *model_widget_construct(struct GuiModelElement *element)
{
  gui_element_init();
  element->children = 0;
  element->unk_30 = 0;
  element->unk_44 = 0;
  element->unk_40 = 0;
  element->on_update = 0;
  element->methods = gui_model_vtable;
  element->y = (element->x = 0.5f);
  element->unk_38 = 0x60F00000;
  element->width = 1.0f;
  element->height = 1.0f;
  gui_element_set_flags_front(element, 0x100, 1);
  return element;
}
/* localdecomp:end func_003F2060 */

/* localdecomp:start func_003F20E0 */
/* Class test for the model element: returns 1 for its own class number and otherwise asks the
   base class (`gui_element_is_kind_front`). */
s32 model_widget_is_a(s32 element, s32 class_id) {
    if (class_id != gui_model_type_id) return gui_element_is_kind_front(element, class_id);
    return 1;
}
/* localdecomp:end func_003F20E0 */

/* localdecomp:start func_003F2110 */
/* Returns the model element's class number. */
s32 model_widget_get_type(void) {
    return gui_model_type_id;
}
/* localdecomp:end func_003F2110 */
