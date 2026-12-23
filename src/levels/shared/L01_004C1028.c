#include "common.h"
/* localdecomp:start func_L01_004C1028 */
typedef struct {
    s32 id;
    s32 parent_id;
    s32 type;
    s32 color;
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    s32 align_flags;
    s32 asset;
    f32 extra;
    s32 flags;
} E_004C1028;
extern s32 func_L01_00518D40_004C1028(s32);
extern s32 func_L01_00518590(s32, s32, s32);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 func_003E8EF0(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E9138(s32, s32, f32, f32, f32, f32, s32);
extern s32 func_003E9270(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E90B8(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E9358(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E7F20(s32, s32);
extern s32 func_L01_00518010(s32, s32);
extern s32 func_003E8898(s32, f32, f32);
extern s32 func_L01_00516818(s32, f32);
extern s32 func_L01_00516728(s32, f32, f32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_00518670(s32, s32, s32);
extern s32 func_L01_00517BF8(s32, s32, s32, s32, s32, s32);
extern s32 func_L01_00517DB8(s32, s32, s32, f32);
extern s32 func_L01_00516B90(s32, s32, s32);
extern s32 func_003E8630(s32, s32);
extern s32 func_00381FF0(s32);

/* Creates the GUI elements listed in a table ended by id 0. The type picks the element (0
   container, 1 model, 2 sprite, 3 outline, 4 text with shadow, 5 text box); then alignment,
   visibility and the parent container are applied. */
void func_L01_004C1028(E_004C1028 *elements) {
    s32 i = 0;
    E_004C1028 *element;

    while (elements[i].id != 0) {
        element = &elements[i];
        switch (element->type) {
        case 0:
            func_L01_00518D40_004C1028(element->id);
            if (element->flags & 1) {
                func_L01_00518590(element->id, 1, 1);
                func_L01_00516470(element->id, element->x, element->y);
                func_L01_00517538(element->id, element->width, element->height);
            }
            break;
        case 1:
            func_003E8EF0(element->id, element->asset, element->color, element->x, element->y, element->width, element->height, 0.0f);
            break;
        case 2:
            func_003E9138(element->id, element->color, element->x, element->y, element->width, element->height, element->asset);
            break;
        case 3:
            func_003E9270(element->id, element->color, element->x, element->y, element->width, element->height, element->extra, element->extra);
            break;
        case 4:
            func_003E90B8(element->id, (element->flags & 4) ? func_00381FF0(element->asset) : element->asset, element->color, element->x, element->y, element->width, element->height, 0.005f, 0.005f);
            func_003E7F20(element->id, (element->flags & 0x10) ? 1 : 2);
            if (element->extra != 0.0f) {
                func_L01_00518010(element->id, 1);
                func_003E8898(element->id, element->extra, 0.0f);
            }
            break;
        case 5:
            func_003E9358(element->id, (element->flags & 4) ? func_00381FF0(element->asset) : element->asset, element->color, element->x, element->y, element->width, element->height, 1.0f);
            func_L01_00516818(element->id, element->extra);
            func_L01_00516728(element->id, element->extra * 0.005f, element->extra * 0.005f);
            func_L01_00516AA0(element->id, 0x40, 1);
            if (element->flags & 8) func_L01_00518670(element->id, 1, 1);
            func_003E7F20(element->id, (element->flags & 0x10) ? 1 : 2);
            if (element->flags & 0x60) {
                func_L01_00517BF8(element->id, 1, 1, 1, 0, 0);
                func_L01_00517DB8(element->id, 0xF0, 0, 0.0005f);
            }
            break;
        }
        if (element->align_flags != 0) {
            s32 align_x;
            s32 align_y;
            align_x = 3;
            if (element->align_flags & 1) align_x = 1;
            else if (element->align_flags & 2) align_x = 2;
            align_y = 3;
            if (element->align_flags & 8) align_y = 1;
            else if (element->align_flags & 0x10) align_y = 2;
            func_L01_00516B90(element->id, align_x, align_y);
        }
        if (element->flags & 2) func_L01_00516AA0(element->id, 1, 0);
        if (element->parent_id != 0) func_003E8630(element->parent_id, element->id);
        i++;
    }
}
/* localdecomp:end func_L01_004C1028 */
