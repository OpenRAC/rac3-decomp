#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_006B7520 (src/levels/39_multiplayer_menu/L39_006B6A80.c) */
/* localdecomp:start func_L39_006B4B08 */
typedef struct ProfileEditorWidthData {
    char _p0[0x8];
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
} ProfileEditorWidthData;
typedef struct ProfileEditorWidgetMethods6 {
    char _p0[0x30];
    void (*f30)(void *, f32 *, f32 *);
} ProfileEditorWidgetMethods6;
typedef struct ProfileEditorWidget7 {
    char _p0[0x60];
    ProfileEditorWidgetMethods6 *f60;
} ProfileEditorWidget7;
typedef struct ProfileEditorScreen {
    char _p0[0x110];
    ProfileEditorWidget7 *f110[0x60];
    s32 f290;
} ProfileEditorScreen;

extern ProfileEditorWidthData mp_profile_editor_field_highlight_us;
extern ProfileEditorWidthData mp_profile_editor_text_highlight_us;
void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* Picks a table of layout floats by the object's mode (0 to 6 use `mp_profile_editor_field_highlight_us`, 7 uses
 * `mp_profile_editor_text_highlight_us`), reads the selected child's position through its virtual call at 0x30 and calls
 * `mp_menu_highlight_set` with them added. Returns 0. */
s32 mp_profile_editor_highlight_us(void *arg) {
    ProfileEditorScreen *arg0 = arg;
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 a = 0.0f, b = 0.0f, f = 0.0f, e = 0.0f, c = 0.0f, d = 0.0f;
    ProfileEditorWidthData *p;
    ProfileEditorWidget7 *o;

    switch (arg0->f290) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        p = &mp_profile_editor_field_highlight_us;
        a = p->f8;
        b = p->fC;
        c = p->f10;
        d = p->f14;
        e = p->f18;
        f = p->f1C;
        break;
    case 7:
        p = &mp_profile_editor_text_highlight_us;
        a = p->f8;
        b = p->fC;
        c = p->f10;
        d = p->f14;
        e = p->f18;
        f = p->f1C;
        break;
    }
    o = arg0->f110[arg0->f290];
    o->f60->f30(o, &x, &y);
    mp_menu_highlight_set(arg0, 3, 3, 3, x + c, y + d, a, b, e, f);
    return 0;
}
/* localdecomp:end func_L39_006B4B08 */
