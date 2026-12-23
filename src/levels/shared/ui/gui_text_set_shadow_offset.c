#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_text_set_shadow_offset.h"

typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } GuiIsKindVtable;
typedef struct { u8 b[16]; } GuiSpriteBoundsCopy;


/* localdecomp:start func_L01_0051AB10 */
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E_0051AB10;

extern s32 gui_text_set_shadow_offset(u8 *p, f32 a, f32 b);
extern s32 gui_text_type_id_l01[];

/* Sets the element's drop shadow offset (+0x20, +0x24) if it is a text element. Returns 1 then,
   else 0. */
s32 gui_text_set_shadow_offset(u8 *element, f32 x, f32 y) {
    if ((*(VT_E_0051AB10 **)(element + 8))->isA(element, gui_text_type_id_l01[0])) {
        *(f32 *)(element + 0x20) = x;
        *(f32 *)(element + 0x24) = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051AB10 */
