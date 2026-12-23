#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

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

/* declared by functions of L01_00494F98.c, which this file was cut from */
extern s32 gui_slot_release(s32);
extern void detail_screen_gui_release(void);
extern void detail_screen_list_create(s32 a, s32 b);
extern void gui_container_add(s32, s32);
extern void gui_layout_child(void *, s32, s32, s32, s32, s32, f32, f32);
extern void detail_screen_preview_layout(s32 a, s32 b);
extern f32 detail_screen_outline_thickness_x;
extern f32 detail_screen_outline_thickness_y;
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);

/* localdecomp:start func_L01_004974F0 */
extern f32 detail_screen_picture_height_frac;
extern void detail_screen_picture_create(s32 a, s32 b);
extern void detail_screen_footer_create(s32 a, s32 b);
extern void gui_layout_child(void *, s32, s32, s32, s32, s32, f32, f32);

/* Splits the area into a picture (`detail_screen_picture_create`) above and a footer row (`detail_screen_footer_create`)
   below. */
void detail_screen_preview_layout(s32 parent_id, s32 rect) {
    gui_layout_child(detail_screen_picture_create, parent_id, rect, 1, 0, 1, 1.0f, detail_screen_picture_height_frac);
    gui_layout_child(detail_screen_footer_create, parent_id, rect, 1, 2, 1, 1.0f, detail_screen_picture_height_frac);
}
/* localdecomp:end func_L01_004974F0 */
