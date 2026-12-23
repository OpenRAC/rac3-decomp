#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_l01_frame_get_bounds.h"

typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } GuiIsKindVtable;
typedef struct { u8 b[16]; } GuiSpriteBoundsCopy;


/* localdecomp:start func_L01_0051C4A8 */
extern s32 gui_l01_frame_get_bounds(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);

extern s32 gui_l01_frame_type_id;
extern GuiSpriteBoundsCopy gui_root_rect_l01;
/* Computes the element's bounds with `gui_root_rect_l01` as the parent rectangle and writes left,
   top, right and bottom to the four outputs if it is an element of type `gui_l01_frame_type_id`. Returns
   1 then, else 0. */
s32 gui_l01_frame_get_bounds(void *element, f32 *left_out, f32 *top_out, f32 *right_out, f32 *bottom_out) {
    GuiSpriteBoundsCopy parent_rect;
    f32 rect[4];
    if ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_l01_frame_type_id) != 0) {
        parent_rect = gui_root_rect_l01;
        (*(s32 (**)(void *, void *, f32 *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x20))(element, &parent_rect, rect, 1);
        *left_out = rect[0];
        *top_out = rect[1];
        *right_out = rect[2];
        *bottom_out = rect[3];
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C4A8 */
