#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_l01_frame_set_shadow_offset.h"

typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } GuiIsKindVtable;
typedef struct { u8 b[16]; } GuiSpriteBoundsCopy;


/* localdecomp:start func_L01_0051C440 */
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } GuiFrameShadowVtable;

extern s32 gui_l01_frame_set_shadow_offset(u8 *p, f32 a, f32 b);
extern s32 gui_l01_frame_type_id[];

/* Sets the element's drop shadow offset (+0x20, +0x24) if it is an element of type
   `gui_l01_frame_type_id`. Returns 1 then, else 0. */
s32 gui_l01_frame_set_shadow_offset(u8 *element, f32 x, f32 y) {
    if ((*(GuiFrameShadowVtable **)(element + 8))->isA(element, gui_l01_frame_type_id[0])) {
        *(f32 *)(element + 0x20) = x;
        *(f32 *)(element + 0x24) = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C440 */
