#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_l01_model_get_position.h"

typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } GuiIsKindVtable;

typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } GuiModelGetPositionVtable;

/* localdecomp:start func_L01_0051C5E8 */
extern s32 gui_l01_model_set_position(u8 *p, f32 a, f32 b);

extern s32 gui_l01_model_type_id_0051C5E8[];
/* Sets the element's position (+0x10, +0x14) if it is an element of type `gui_l01_model_type_id`. Returns
   1 then, else 0. */
s32 gui_l01_model_set_position(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_l01_model_type_id_0051C5E8[0])) {
        *(f32 *)(element + 0x10) = x;
        *(f32 *)(element + 0x14) = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C5E8 */

/* localdecomp:start func_L01_0051C650 */
extern s32 gui_l01_model_type_id_0051C650;
extern void gui_element_get_position_front();
extern s32 gui_l01_model_get_position(u8 *p, s32 a, s32 b);

/* Reads the element's position into the two outputs if it is an element of type `gui_l01_model_type_id`.
   Returns 1 then, else 0. */
s32 gui_l01_model_get_position(u8 *element, s32 x_out, s32 y_out) {
    if ((*(GuiModelGetPositionVtable **)(element + 8))->isA(element, gui_l01_model_type_id_0051C650)) {
        gui_element_get_position_front(element, x_out, y_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C650 */

/* localdecomp:start func_L01_0051C6B8 */
extern s32 gui_l01_model_set_size(u8 *p, f32 a, f32 b);
extern s32 gui_l01_model_type_id_0051C6B8[];

/* Sets the element's width and height if it is an element of type `gui_l01_model_type_id`. Returns 1
   then, else 0. */
s32 gui_l01_model_set_size(u8 *element, f32 width, f32 height) {
    if ((*(VT_E **)(element + 8))->isA(element, gui_l01_model_type_id_0051C6B8[0])) {
        *(f32 *)(element + 0x18) = width;
        *(f32 *)(element + 0x1C) = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C6B8 */
