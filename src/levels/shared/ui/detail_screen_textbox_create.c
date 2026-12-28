#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/ui_types.h"

typedef struct Obj_4917A0 Obj_4917A0;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj_4917A0 *);
} Vt_4917A0;
struct Obj_4917A0 {
    s32 pad;
    Vt_4917A0 *vt;
};

/* declared by functions of L01_00494F98.c, which this file was cut from */
extern void gui_container_add(s32, s32);
extern void gui_layout_child(void *, s32, s32, s32, s32, s32, f32, f32);
extern void detail_screen_lower_info_layout(s32 a, s32 b);
extern void detail_screen_textbox_create(s32 a, s32 b);

/* localdecomp:start func_L01_00497090 */
#ifdef VERSION_KR
__asm__(".extern D_L01_001D91F0, 4");
__asm__(".extern D_L01_001D91F4, 4");
#endif
extern f32 detail_screen_text_margin_x;
extern f32 detail_screen_text_margin_y;
extern s32 gui_text_box_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_textbox_set_flags(s32 arg0, s32 arg1, s32 arg2);
extern s32 gui_element_set_font(s32, s32);

/* Shrinks the rectangle by a margin and creates a scrolling text box filling it. */
void detail_screen_textbox_create(s32 parent_id, s32 rect) {
    f32 margin_x = detail_screen_text_margin_x * 0.001953125f;
    f32 *area = (f32 *)rect;
    f32 margin_y = detail_screen_text_margin_y / 416.0f;

    area[2] -= margin_x;
    area[3] -= margin_y;
    gui_text_box_create(0x470012, 0, 0x8066CCFF, area[0], area[1], area[2], area[3], 1.0f);
    gui_element_set_flags(0x470012, 0x40, 1);
    gui_textbox_set_flags(0x470012, 4, 0);
    gui_textbox_set_flags(0x470012, 8, 0);
    gui_element_set_font(0x470012, 1);
    gui_container_add(parent_id, 0x470012);
}
/* localdecomp:end func_L01_00497090 */

/* localdecomp:start func_L01_00497180 */
extern f32 detail_screen_icon_panel_width_frac;
extern void detail_screen_icon_row_create(s32 a, s32 b);
extern void detail_screen_text_pair_create(s32 a, s32 b);

/* Splits the area into a left panel of three sprites (`detail_screen_icon_row_create`) and a right panel of
   two texts (`detail_screen_text_pair_create`). */
void detail_screen_lower_info_layout(s32 parent_id, s32 rect) {
    gui_layout_child(detail_screen_icon_row_create, parent_id, rect, 0, 1, 1, detail_screen_icon_panel_width_frac, 1.0f);
    gui_layout_child(detail_screen_text_pair_create, parent_id, rect, 2, 1, 1, detail_screen_icon_panel_width_frac, 1.0f);
}
/* localdecomp:end func_L01_00497180 */
