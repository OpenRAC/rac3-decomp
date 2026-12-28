#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "structs/boot_elf_records.h"
#include "structs/gui.h"
#include "structs/frontbin_records.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void text_widget_set_flag(u8 *p, u8, s32);
/* --- end of declarations from other files --- */

extern struct GuiTextElement *gui_text_construct_front();
extern void text_widget_set_fit(struct GuiTextElement *p, f32, f32);

/* localdecomp:start func_003F0270 */
extern char gui_object_vtable[];
extern s32 operator_delete();
/* Destructor of a sprite: puts back the root object's vtable and frees the memory when bit 0 of
   the flags argument is set. */
void image_widget_destroy(struct BarWidgetDestroyRecord *element, s32 destroy_flags) { element->block_8 = gui_object_vtable; if (destroy_flags & 1) operator_delete(element); }
/* localdecomp:end func_003F0270 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003F02A0);

/* localdecomp:start func_003F02C8 */
/* Returns 2, the kind number of the text element. */
s32 text_widget_get_type(void) {
    return 2;
}
/* localdecomp:end func_003F02C8 */

/* localdecomp:start func_003F02D0 */
#ifdef VERSION_ASIA
extern void gui_element_init_003EFF18(void);
extern u8 gui_text_vtable[];

typedef struct {
     u8 pad_00[0x44];
     u8 unk_44;
} ImageWidgetDestroyWidget;

struct GuiTextElement *gui_text_construct_front(struct GuiTextElement *widget) {
    gui_element_init_003EFF18();
    ((s32 *)widget->methods) = gui_text_vtable;
    (widget->colour) = 0x80808080;
    (widget->unk_44) = 2;
    (widget->unk_54) = 0x10;
    (widget->children) = 0;
    (widget->unk_30) = 0;
    (widget->unk_38) = 0;
    (widget->text) = 0;
    (widget->unk_40) = 0;
    (widget->max_width) = 0;
    (widget->min_scale) = 1.0f;
    (widget->on_update) = 0;
    (widget->scale_x) = 1.0f;
    (widget->scale_y) = 1.0f;
    (widget->state) = 2;
    return widget;
}
#else
extern void gui_element_init(void);
extern u8 gui_text_vtable[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ u8 unk_44;
} GuiSpriteDestroyElement;

/* Constructs a text element: a base element with no string, gray color, fit options off and both
   draw scales 1. Returns it. */
struct GuiTextElement *gui_text_construct_front(struct GuiTextElement *element) {
    gui_element_init();
    ((s32 *)element->methods) = gui_text_vtable;
    (element->colour) = 0x80808080;
    (element->unk_54) = 0x10;
    (element->children) = 0;
    (element->unk_30) = 0;
    (element->unk_38) = 0;
    (element->text) = 0;
    (element->unk_40) = 0;
    (element->unk_44) = 0;
    (element->max_width) = 0;
    (element->min_scale) = 1.0f;
    (element->on_update) = 0;
    (element->scale_x) = 1.0f;
    (element->scale_y) = 1.0f;
    (element->state) = 2;
    return element;
}
#endif
/* localdecomp:end func_003F02D0 */

/* localdecomp:start func_003F0358 */
/*
 * Sets or clears the bits of mask in a text element's option byte. Bit 0 shrinks the text to fit
 * its width limit.
 */
void text_widget_set_flag(u8 *element, u8 mask, s32 set) {
    if (set != 0) {
        element[0x44] |= mask;
    } else {
        element[0x44] &= ~mask;
    }
}
/* localdecomp:end func_003F0358 */

/* localdecomp:start func_003F0388 */
/* Returns 1 if the text element's option byte has any of the bits in the mask. */
s32 text_widget_test_flag(GuiSpriteDestroyElement *element, s32 mask) {
    s32 bits = mask & 0xff;
    return (element->unk_44 & bits) != 0;
}
/* localdecomp:end func_003F0388 */

/* localdecomp:start func_003F03A0 */
/* Stores the two limits used to shrink a text to fit: its largest width and its smallest scale. */
void text_widget_set_fit(struct GuiTextElement *element, f32 max_width, f32 min_scale) {
    element->max_width = max_width;
    element->min_scale = min_scale;
}
/* localdecomp:end func_003F03A0 */
