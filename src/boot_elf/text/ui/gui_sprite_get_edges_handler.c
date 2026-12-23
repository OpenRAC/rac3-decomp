#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_sprite_get_edges_handler.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 front_gui_sprite_get_edges_handler(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
/* --- end of declarations from other files --- */

typedef struct { u8 b[16]; } GuiSpriteBoundsCopy;
extern s32 gui_sprite_type_id;
extern GuiSpriteBoundsCopy gui_root_rect;
/* localdecomp:start func_003EC870 */
typedef struct {
    u8 pad[0x10];
    s32 (*isA)(void *, s32);
    u8 pad14[0xC];
    s32 (*get)(void *, void *, f32 *, s32);
} GuiSpriteEdgesVtable;
/* If the element is a sprite, asks it for its aligned rectangle within `gui_root_rect` (probably the
   whole screen) and writes the four edges out. Returns 1 if it was, else 0. */
s32 front_gui_sprite_get_edges_handler(void *element, f32 *out_left, f32 *out_top, f32 *out_right, f32 *out_bottom) {
    GuiSpriteBoundsCopy screen_rect;
    f32 bounds[4];
    if ((*(GuiSpriteEdgesVtable **)((u8 *)element + 8))->isA(element, gui_sprite_type_id) != 0) {
        screen_rect = gui_root_rect;
        (*(GuiSpriteEdgesVtable **)((u8 *)element + 8))->get(element, &screen_rect, bounds, 1);
        *out_left = bounds[0];
        *out_top = bounds[1];
        *out_right = bounds[2];
        *out_bottom = bounds[3];
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC870 */
