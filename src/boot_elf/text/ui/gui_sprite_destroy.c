#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_sprite_destroy.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void *gui_text_construct_front();
extern void text_widget_set_fit(void *p, f32, f32);
extern void text_widget_set_flag(u8 *p, u8, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003F0270 */
extern char gui_object_vtable[];
extern s32 operator_delete();
/* Destructor of a sprite: puts back the root object's vtable and frees the memory when bit 0 of
   the flags argument is set. */
void image_widget_destroy(u8 *element, s32 destroy_flags) { *(u8 **)(element + 8) = gui_object_vtable; if (destroy_flags & 1) operator_delete(element); }
/* localdecomp:end func_003F0270 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003F02A0);

/* localdecomp:start func_003F02C8 */
/* Returns 2, the kind number of the text element. */
s32 text_widget_get_type(void) {
    return 2;
}
/* localdecomp:end func_003F02C8 */

/* localdecomp:start func_003F02D0 */
extern void gui_element_init(void);
extern u8 gui_text_vtable[];
/* Constructs a text element: a base element with no string, gray color, fit options off and both
   draw scales 1. Returns it. */
void *gui_text_construct_front(void *element) {
    gui_element_init();
    (*(s32 **)((u8 *)element + 8)) = gui_text_vtable;
    (*(s32 *)((u8 *)element + 0x50)) = 0x80808080;
    (*(s8 *)((u8 *)element + 0x54)) = 0x10;
    (*(s32 *)((u8 *)element + 0x2C)) = 0;
    (*(s32 *)((u8 *)element + 0x30)) = 0;
    (*(s32 *)((u8 *)element + 0x38)) = 0;
    (*(s32 *)((u8 *)element + 0x3C)) = 0;
    (*(s32 *)((u8 *)element + 0x40)) = 0;
    (*(s8 *)((u8 *)element + 0x44)) = 0;
    (*(s32 *)((u8 *)element + 0x48)) = 0;
    (*(f32 *)((u8 *)element + 0x4C)) = 1.0f;
    (*(s32 *)((u8 *)element + 0x34)) = 0;
    (*(f32 *)((u8 *)element + 0x5C)) = 1.0f;
    (*(f32 *)((u8 *)element + 0x60)) = 1.0f;
    (*(s32 *)((u8 *)element + 0x58)) = 2;
    return element;
}
/* localdecomp:end func_003F02D0 */

/* localdecomp:start func_003F0358 */
/* Sets or clears the bits of mask in a text element's option byte (+0x44). Bit 0 shrinks the
   text to fit its width limit. */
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
s32 text_widget_test_flag(void *element, s32 mask) {
    s32 bits = mask & 0xff;
    return (*(u8 *)((u8 *)element + 0x44) & bits) != 0;
}
/* localdecomp:end func_003F0388 */

/* localdecomp:start func_003F03A0 */
/* Stores the two limits used to shrink a text to fit: its largest width and its smallest scale. */
void text_widget_set_fit(void *element, f32 max_width, f32 min_scale) {
    *(f32 *)((u8 *)element + 0x48) = max_width;
    *(f32 *)((u8 *)element + 0x4C) = min_scale;
}
/* localdecomp:end func_003F03A0 */
