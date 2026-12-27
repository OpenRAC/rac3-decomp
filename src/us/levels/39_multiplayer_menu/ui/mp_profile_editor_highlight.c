#include "common.h"
#include "names/us/levels/level_39.h"
#include "structs/mp_widgets.h"

/* localdecomp:start func_L39_006B4B08 */
typedef struct ProfileEditorWidthData {
    char _p0[0x8];
    f32 width;
    f32 height;
    f32 offset_x;
    f32 offset_y;
    f32 border_x;
    f32 border_y;
} ProfileEditorWidthData;
typedef struct ProfileEditorScreen {
    char _p0[0x110];
    struct MpWidget *items[0x60];
    s32 state;
} ProfileEditorScreen;

extern ProfileEditorWidthData mp_profile_editor_field_highlight_us;
extern ProfileEditorWidthData mp_profile_editor_text_highlight_us;
void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* Picks a table of layout floats by the object's mode (0 to 6 use `mp_profile_editor_field_highlight_us`, 7 uses
 * `mp_profile_editor_text_highlight_us`), reads the selected child's position through its virtual call at 0x30 and calls
 * `mp_menu_highlight_set` with them added. Returns 0. */
s32 mp_profile_editor_highlight_us(void *screen) {
    ProfileEditorScreen *menu = screen;
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 a = 0.0f, b = 0.0f, f = 0.0f, e = 0.0f, c = 0.0f, d = 0.0f;
    ProfileEditorWidthData *p;
    struct MpWidget *o;

    switch (menu->state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        p = &mp_profile_editor_field_highlight_us;
        a = p->width;
        b = p->height;
        c = p->offset_x;
        d = p->offset_y;
        e = p->border_x;
        f = p->border_y;
        break;
    case 7:
        p = &mp_profile_editor_text_highlight_us;
        a = p->width;
        b = p->height;
        c = p->offset_x;
        d = p->offset_y;
        e = p->border_x;
        f = p->border_y;
        break;
    }
    o = menu->items[menu->state];
    o->vtable->get_position(o, &x, &y);
    mp_menu_highlight_set(menu, 3, 3, 3, x + c, y + d, a, b, e, f);
    return 0;
}
/* localdecomp:end func_L39_006B4B08 */
