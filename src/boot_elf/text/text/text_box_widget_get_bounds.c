#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/text/text_box_widget_get_bounds.h"
#include "structs/gui.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/text_types.h"
#include "structs/gui_handlers.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3EAB38.c's earlier functions (tools/port_from_us.py) */
extern s32 gui_element_test_flags();
extern void gui_element_get_alignment_front();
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
typedef struct S_3E7EC8 S_3E7EC8;
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 (*unk_10)(S_3E7EC8 *, s32);
} V_3E7EC8;
struct S_3E7EC8 {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ V_3E7EC8 *vt;
};
extern s32 gui_element_test_flags(void *, s32);
extern s32 *gui_manager_init();
void **gui_manager_pool(s32 *, s32);
extern s32 mem_set(void *, s32, s32);
typedef struct O_3E8EC8 O_3E8EC8F;
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void (*unk_20)(O_3E8EC8F *, s32, f32 *, s32);
} V_3E8EC8;
typedef struct O_3E8EC8 { u8 unk_00[8]; V_3E8EC8 *unk_08; u8 unk_0C[0x20]; struct { s32 *e[1]; u8 pad[0x44]; s32 n; } *unk_2C; } O_3E8EC8;
extern void **gui_manager_pool();
s32 *gui_manager_init(s32 *);
void **gui_manager_pool(s32 *, s32);
void operator_delete(void *);
void text_box_widget_set_flag(void *, s32, s32);

/* localdecomp:start func_003F1D50 */
s32 gui_element_test_flags(void *p, s32 mask);
void gui_element_get_alignment_front(void *p, s32 *a, s32 *b);
extern void gui_element_get_alignment_front(void *, s32 *, s32 *);

/* Computes a text box's screen rectangle inside its parent rectangle from its relative position
   and size. With apply_align set, the alignment bits anchor a side of the box to the position
   instead of centering it. Flag 0x40 widens the rectangle to cover the drop shadow. */
void text_box_widget_get_bounds(struct GuiTextBoxElement *element, f32 *parent, f32 *bounds, s32 apply_align) {
    f32 y_divisor = 2.0f;
    f32 y_anchor = 0.0f;
    f32 x_divisor = 2.0f;
    f32 x_anchor = 0.0f;
    f32 shadow_rect[4];
    f32 x, y, height, shadow_x, shadow_y;
    s32 h_align, v_align;
    if (apply_align) do {
        h_align = 0;
        v_align = 0;
        gui_element_get_alignment_front(element, &h_align, &v_align);
        if (h_align != 3) {
            if (h_align == 1) {
                x_anchor = 1.0f;
            } else {
                x_divisor = 2.0f;
                x_anchor = -1.0f;
            }
        }
        if (v_align != 3) {
            if (v_align == 2) {
                y_divisor = 2.0f;
                y_anchor = -1.0f;
            } else {
                y_divisor = 2.0f;
                y_anchor = 1.0f;
            }
        }
    } while (0);
    x = element->x;
    x = (parent[2] - parent[0]) * x + parent[0];
    y = element->y;
    y = (parent[3] - parent[1]) * y + parent[1];
    bounds[0] = (x - element->width / x_divisor) + (x_anchor * element->width) / x_divisor;
    height = element->height;
    bounds[1] = (y - height / y_divisor) + (y_anchor * height) / y_divisor;
    bounds[2] = bounds[0] + element->width;
    bounds[3] = bounds[1] + element->height;
    if (gui_element_test_flags(element, 0x40)) {
        shadow_x = element->shadow_x;
        shadow_y = element->shadow_y;
        mem_set(shadow_rect, 0, 0x10);
        *(TextWidgetGetBoundsView *)shadow_rect = *(TextWidgetGetBoundsView *)bounds;
        shadow_rect[0] += shadow_x;
        shadow_rect[2] += shadow_x;
        shadow_rect[1] += shadow_y;
        shadow_rect[3] += shadow_y;
        bounds[0] = (shadow_rect[0] < bounds[0]) ? shadow_rect[0] : bounds[0];
        bounds[2] = (bounds[2] < shadow_rect[2]) ? shadow_rect[2] : bounds[2];
        bounds[3] = (bounds[3] < shadow_rect[3]) ? shadow_rect[3] : bounds[3];
        bounds[1] = (shadow_rect[1] < bounds[1]) ? shadow_rect[1] : bounds[1];
    }
}
/* localdecomp:end func_003F1D50 */
