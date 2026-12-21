#include "common.h"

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
extern s16 D_L39_004B0688[45][5];
extern u8 D_L39_002489D8[];
extern u8 D_L39_002489E0[];
extern u8 D_L39_002489E8[];
extern u8 D_L39_002489F0[];
extern u8 D_L39_002489F8[];
extern u8 D_L39_00248A00[];
extern u8 D_L39_00248A08[];
extern void func_0011D534(void *, s32, s32);
extern s32 func_00120048(u8 *, u8 *, ...);
extern u8 *func_00381FF0(s32);
extern s32 func_L39_006A8FB0(s16);

/* mp_keyboard_update_labels: (page) Redraw the working key set and the special actions for the
 * active character page. */
void func_L39_006AB098(void *page) {
    KeyboardShiftKeyData *screen = page;
    u8 caption[0x20];
    s32 i;
    KeyboardWidget *key;

    ((void *(*)(void *, s32, s32))func_0011D534)(caption, 0, 0x20);
    for (i = 0; i < 45; i++) {
        s32 code = func_L39_006A8FB0(D_L39_004B0688[i][screen->activePage]);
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
    func_00120048(caption, D_L39_002489D8, func_00381FF0(0x11C2));
    key = screen->spaceKey;
    key->methods->setText(key, caption);
    func_00120048(caption, D_L39_002489E0, func_00381FF0(0x1396));
    key = screen->actionKey;
    key->methods->setText(key, caption);
    func_00120048(caption, D_L39_002489E8, func_00381FF0(0x11C3));
    key = screen->capsKey;
    key->methods->setText(key, caption);
    func_00120048(caption, D_L39_002489F0, func_00381FF0(0x11C4));
    key = screen->shiftKey;
    key->methods->setText(key, caption);
    func_00120048(caption, D_L39_002489F8, func_00381FF0(0x1397));
    key = screen->deleteKey;
    key->methods->setText(key, caption);
    func_00120048(caption, D_L39_00248A00, func_00381FF0(0x1398));
    key = screen->doneKey;
    key->methods->setText(key, caption);
    key = screen->doneKey;
    key->methods->changeState(key, 0, 0);
    func_00120048(caption, D_L39_002489F0, D_L39_00248A08);
    key = screen->lastKey;
    key->methods->setText(key, caption);
    key = screen->lastKey;
    key->methods->changeState(key, 0, 0);
}
/* localdecomp:end func_L39_006AB098 */
