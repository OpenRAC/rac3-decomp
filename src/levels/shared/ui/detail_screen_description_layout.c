#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/detail_screen_description_layout.h"

typedef struct Obj_4917A0 Obj_4917A0;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj_4917A0 *);
} Vt_4917A0;
struct Obj_4917A0 {
    s32 pad;
    Vt_4917A0 *vt;
};
typedef struct S_492AF0 S_492AF0;
typedef struct { u8 pad[0xC]; void (*fC)(S_492AF0 *); } V_492AF0;
struct S_492AF0 { s32 f0; V_492AF0 *vt; };
typedef struct Obj_492EE8 Obj_492EE8;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj_492EE8 *);
} Vt_492EE8;
struct Obj_492EE8 {
    s32 pad;
    Vt_492EE8 *vt;
};

/* localdecomp:start func_L01_00496C88 */
extern void detail_screen_upper_layout(s32 a0, s32 a1);
extern void detail_screen_list_create(s32 a, s32 b);
extern f32 detail_screen_upper_height_frac;
extern void gui_l01_container_create_00496C88(s32);
extern void gui_container_add(s32, s32);
extern void gui_layout_child(void *, s32, s32, s32, s32, s32, f32, f32);

/* Splits the content rectangle into an upper container (`detail_screen_upper_layout`) and a lower one
   (`detail_screen_list_create`) and adds both to the parent. */
void detail_screen_content_layout(s32 parent_id, s32 rect) {
    gui_l01_container_create_00496C88(0x47000B);
    gui_layout_child(((void (*)(void))detail_screen_upper_layout), 0x47000B, rect, 1, 0, 0, 1.0f, detail_screen_upper_height_frac);
    gui_container_add(parent_id, 0x47000B);
    gui_l01_container_create_00496C88(0x470021);
    gui_layout_child(((void (*)(void))detail_screen_list_create), 0x470021, rect, 1, 2, 1, 1.0f, detail_screen_upper_height_frac);
    gui_container_add(parent_id, 0x470021);
}
/* localdecomp:end func_L01_00496C88 */

/* localdecomp:start func_L01_00496D58 */
extern void detail_screen_preview_layout(s32 a, s32 b);
extern void detail_screen_info_layout(s32 a, s32 b);
extern f32 detail_screen_info_width_frac;
extern void gui_l01_container_create_00496D58(s32);
extern void gui_container_add(s32, s32);
extern void gui_layout_child(void *, s32, s32, s32, s32, s32, f32, f32);

/* Lays out the upper part: a container built by `detail_screen_info_layout` on the left and the panel of
   `detail_screen_preview_layout` on the right. */
void detail_screen_upper_layout(s32 parent_id, s32 rect) {
    gui_l01_container_create_00496D58(0x47000C);
    gui_layout_child(((void (*)(void))detail_screen_info_layout), 0x47000C, rect, 0, 1, 0, detail_screen_info_width_frac, 1.0f);
    gui_container_add(parent_id, 0x47000C);
    gui_layout_child(((void (*)(void))detail_screen_preview_layout), parent_id, rect, 2, 1, 0, detail_screen_info_width_frac, 1.0f);
}
/* localdecomp:end func_L01_00496D58 */

/* localdecomp:start func_L01_00496E08 */
extern void detail_screen_lower_info_layout(s32 a, s32 b);
extern f32 detail_screen_description_height_frac;
extern void detail_screen_description_layout(s32 a, s32 b);
extern void gui_layout_child(void *, s32, s32, s32, s32, s32, f32, f32);

/* Splits the area into an upper part (`detail_screen_description_layout`) and a lower part (`detail_screen_lower_info_layout`). */
void detail_screen_info_layout(s32 parent_id, s32 rect) {
    gui_layout_child(detail_screen_description_layout, parent_id, rect, 1, 0, 1, 1.0f, detail_screen_description_height_frac);
    gui_layout_child(((void (*)(void))detail_screen_lower_info_layout), parent_id, rect, 1, 2, 0, 1.0f, detail_screen_description_height_frac);
}
/* localdecomp:end func_L01_00496E08 */

/* localdecomp:start func_L01_00496E98 */
extern f32 detail_screen_outline_thickness_x;
extern f32 detail_screen_outline_thickness_y;
extern f32 detail_screen_heading_height_frac;
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern void gui_container_add(s32, s32);
extern void detail_screen_heading_create(s32 a, s32 b);
extern void detail_screen_textbox_create(s32 a, s32 b);
extern void gui_layout_child(void *, s32, s32, s32, s32, s32, f32, f32);

/* Draws an outline around the rectangle and lays out a heading (`detail_screen_heading_create`) above a text
   box (`detail_screen_textbox_create`) inside it. */
void detail_screen_description_layout(s32 parent_id, s32 rect) {
    f32 *area = (f32 *)rect;

    gui_outline_create(0x47000E, 0x332299DE, area[0], area[1], area[2], area[3], detail_screen_outline_thickness_x * 0.001953125f, detail_screen_outline_thickness_y / 416.0f);
    gui_container_add(parent_id, 0x47000E);
    gui_layout_child(((void (*)(void))detail_screen_heading_create), parent_id, rect, 1, 0, 0, 1.0f, detail_screen_heading_height_frac);
    gui_layout_child(((void (*)(void))detail_screen_textbox_create), parent_id, rect, 1, 2, 1, 1.0f, detail_screen_heading_height_frac);
}
/* localdecomp:end func_L01_00496E98 */
