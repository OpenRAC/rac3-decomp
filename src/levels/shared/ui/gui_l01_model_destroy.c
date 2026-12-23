#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_l01_model_destroy.h"

typedef struct GuiSpriteVtable { u8 pad[0x10]; s32 (*fn)(void *, s32); } GuiSpriteVtable;
typedef struct GuiSpriteImageElement GuiSpriteImageElement;
typedef struct { u8 pad[0x10]; s32 (*fn)(GuiSpriteImageElement *, s32); } GuiSpriteImageKindVtable;
struct GuiSpriteImageElement { u8 pad[8]; GuiSpriteImageKindVtable *vt; u8 p2[0x4A-0xC]; s16 h4A; };
typedef struct { s32 pad[4]; s32 (*fn)(void *, s32); } GuiModelKindVtable;
typedef struct { s32 pad[4]; s32 (*fn)(void *, void *); } GuiContainerKindVtable;
typedef struct GuiElementVtable { u8 pad[0x14]; s32 (*fn)(void *, s32); } GuiElementVtable;
typedef struct { u8 pad[0x18]; void (*fn)(void *, s32); } GuiElementCenterVtable;

/* localdecomp:start func_L01_00521A50 */

/* Calls the callback at +0x34 of the object, if it has one, with the second argument. Always
   returns 0. */
s32 gui_l01_model_update(void *object, s32 arg) {
    void (*callback)(s32) = *(void (**)(s32))((u8 *)object + 0x34);
    if (callback != 0) {
        callback(arg);
    }
    return 0;
}
/* localdecomp:end func_L01_00521A50 */

/* localdecomp:start func_L01_00521A80 */
extern void placement_delete();
extern char gui_l01_element_vtable[];

/* Destructor of a GUI element class: restores the base class's vtable (`gui_l01_element_vtable`) and, when
   bit 0 of the flags is set, frees the object. */
void gui_l01_model_destroy(u8 *element, s32 destroy_flags) { *(u8 **)(element + 8) = gui_l01_element_vtable; if (destroy_flags & 1) placement_delete(element); }
/* localdecomp:end func_L01_00521A80 */
