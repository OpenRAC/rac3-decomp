#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_006AB098 */
typedef struct KeyboardWidget KeyboardWidget;
typedef struct KeyboardWidgetMethods {
    u8 pad0[0x20];
    void (*changeState)(KeyboardWidget *, s32, s32);
    void (*setText)(KeyboardWidget *, u8 *);
} KeyboardWidgetMethods;
struct KeyboardWidget {
    u8 pad0[0x60];
    KeyboardWidgetMethods *methods;
};
typedef struct KeyboardShiftKeyData {
    u8 pad0[0x118];
    KeyboardWidget *keys[45];
    KeyboardWidget *shiftKey;
    KeyboardWidget *capsKey;
    KeyboardWidget *spaceKey;
    KeyboardWidget *deleteKey;
    KeyboardWidget *actionKey;
    KeyboardWidget *doneKey;
    KeyboardWidget *lastKey;
    u8 pad1E8[0x2B0 - 0x1E8];
    s32 activePage;
} KeyboardShiftKeyData;
extern s16 mp_keyboard_layout[45][5];
extern u8 mp_keyboard_space_format[];
extern u8 mp_keyboard_action_format[];
extern u8 mp_keyboard_caps_format[];
extern u8 mp_keyboard_shift_format[];
extern u8 mp_keyboard_delete_format[];
extern u8 mp_keyboard_done_format[];
extern u8 mp_keyboard_alt_label[];
extern void mp_memset(void *, s32, s32);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern u8 *text_get(s32);
extern s32 mp_keyboard_glyph(s16);

/* Redraw the working key set and the special actions for the active character page. */
void mp_keyboard_update_labels(struct MpKeyboardScreen *page) {
    KeyboardShiftKeyData *screen = page;
    u8 caption[0x20];
    s32 i;
    KeyboardWidget *key;

    ((void *(*)(void *, s32, s32))mp_memset)(caption, 0, 0x20);
    for (i = 0; i < 45; i++) {
        s32 code = mp_keyboard_glyph(mp_keyboard_layout[i][screen->activePage]);
        if (code & 0x8000) {
            caption[1] = code;
            caption[0] = code >> 8;
            caption[2] = 0;
        } else {
            caption[0] = code;
            caption[1] = 0;
        }
        key = screen->keys[i];
        key->methods->setText(key, caption);
    }
    mp_sprintf(caption, mp_keyboard_space_format, text_get(0x11C2));
    key = screen->spaceKey;
    key->methods->setText(key, caption);
    mp_sprintf(caption, mp_keyboard_action_format, text_get(0x1396));
    key = screen->actionKey;
    key->methods->setText(key, caption);
    mp_sprintf(caption, mp_keyboard_caps_format, text_get(0x11C3));
    key = screen->capsKey;
    key->methods->setText(key, caption);
    mp_sprintf(caption, mp_keyboard_shift_format, text_get(0x11C4));
    key = screen->shiftKey;
    key->methods->setText(key, caption);
    mp_sprintf(caption, mp_keyboard_delete_format, text_get(0x1397));
    key = screen->deleteKey;
    key->methods->setText(key, caption);
    mp_sprintf(caption, mp_keyboard_done_format, text_get(0x1398));
    key = screen->doneKey;
    key->methods->setText(key, caption);
    key = screen->doneKey;
    key->methods->changeState(key, 0, 0);
    mp_sprintf(caption, mp_keyboard_shift_format, mp_keyboard_alt_label);
    key = screen->lastKey;
    key->methods->setText(key, caption);
    key = screen->lastKey;
    key->methods->changeState(key, 0, 0);
}
/* localdecomp:end func_L39_006AB098 */
