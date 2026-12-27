#include "common.h"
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
extern void gui_layout_child(void *, s32, s32, s32, s32, s32, f32, f32);
extern void detail_screen_preview_layout(s32 a, s32 b);

/* localdecomp:start func_L01_004974F0 */
extern f32 detail_screen_picture_height_frac;
extern void detail_screen_picture_create(s32 a, s32 b);
extern void detail_screen_footer_create(s32 a, s32 b);

/* Splits the area into a picture (`detail_screen_picture_create`) above and a footer row (`detail_screen_footer_create`)
   below. */
void detail_screen_preview_layout(s32 parent_id, s32 rect) {
    gui_layout_child(detail_screen_picture_create, parent_id, rect, 1, 0, 1, 1.0f, detail_screen_picture_height_frac);
    gui_layout_child(detail_screen_footer_create, parent_id, rect, 1, 2, 1, 1.0f, detail_screen_picture_height_frac);
}
/* localdecomp:end func_L01_004974F0 */
