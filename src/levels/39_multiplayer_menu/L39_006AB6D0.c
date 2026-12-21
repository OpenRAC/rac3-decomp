#include "common.h"

/* declared by functions of L39_006AB098.c, which this file was cut from */
extern void func_0011D534(void *, s32, s32);

/* localdecomp:start func_L39_006AB6D0 */
typedef struct KeyboardWidget KeyboardWidget;
typedef struct KeyboardWidgetMethods {
    char _p0[0x24];
    void (*setText)(KeyboardWidget *arg0);
} KeyboardWidgetMethods;
struct KeyboardWidget {
    char _p0[0x60];
    KeyboardWidgetMethods *methods;
};
typedef struct KeyboardHeadingData {
    char _p0[0x110];
    KeyboardWidget *heading;
} KeyboardHeadingData;

/* from rac4-decomp's func_L00_0071AB38 */
/* mp_keyboard_set_title: (screen) Call the heading's text setter. The caller passes the title
 * as a second argument absent from this definition. */
void func_L39_006AB6D0(KeyboardHeadingData *screen) {
    KeyboardWidget *heading = screen->heading;
    heading->methods->setText(heading);
}
/* localdecomp:end func_L39_006AB6D0 */

/* localdecomp:start func_L39_006AB6F8 */
/* mp_keyboard_watch_card: (screen, enabled) Choose whether loss of memory card readiness
 * cancels entry. */
void func_L39_006AB6F8(void *screen, s8 enabled) {
    *(s8 *)((u8 *)screen + 0x3BC) = enabled;
}
/* localdecomp:end func_L39_006AB6F8 */

/* localdecomp:start func_L39_006AB700 */
extern void *func_120D28(void *, const char *, s32);
extern void func_L39_006AB8F8(void *);
typedef struct KeyboardScreen { char pad[0x2C4]; char *output; u8 name[0xC8]; s32 length; } KeyboardScreen;
/* mp_keyboard_bind: (screen, buffer) Keep the output buffer and copy its text into the editor.
 * Refresh the display and count the initial bytes. */
void func_L39_006AB700(KeyboardScreen *screen, char *buffer) {
    u8 *cursor;
    screen->output = buffer;
    func_120D28(screen->name, buffer, 0xC8);
    func_L39_006AB8F8(screen);
    screen->length = 0;
    cursor = screen->name;
    while (*cursor != 0) {
        cursor++;
        screen->length++;
    }
}
/* localdecomp:end func_L39_006AB700 */

/* localdecomp:start func_L39_006AB778 */
/* mp_keyboard_restrict_layout: (screen, restricted) Select the reduced keyboard layout on
 * entry. */
void func_L39_006AB778(void *screen, s8 restricted) {
    *(s8 *)((u8 *)screen + 0x2AB) = restricted;
}
/* localdecomp:end func_L39_006AB778 */

/* localdecomp:start func_L39_006AB780 */
extern void func_L39_006AB098(void *);
/* mp_keyboard_set_modifiers: (screen, shift, caps) Cycle the base page on a shift change. Caps
 * forces the displayed page to one. */
void func_L39_006AB780(u8 *screen, s32 shift, s32 caps) {
    if (screen[0x2A9] != shift) {
        *(s32 *)(screen + 0x2AC) = (*(s32 *)(screen + 0x2AC) + 1) % *(s32 *)(screen + 0x2B4);
        screen[0x2A9] = shift;
    }
    screen[0x2A8] = caps;
    if (caps) {
        *(s32 *)(screen + 0x2B0) = 1;
    } else {
        *(s32 *)(screen + 0x2B0) = *(s32 *)(screen + 0x2AC);
    }
    func_L39_006AB098(screen);
}
/* localdecomp:end func_L39_006AB780 */

/* localdecomp:start func_L39_006AB7E0 */
extern void func_L39_006AB098(void *);

/* mp_keyboard_append: (screen, inputByte) Append one byte within the length limit. Suppress
 * leading and repeated spaces, then release one-shot shift. */
void func_L39_006AB7E0(void *screen, s32 inputByte) {
    u8 *text;
    s32 length;
    u8 code;
    unsigned long highBit;

    text = (u8 *)screen + 0x2C8;
    highBit = 0;
    code = inputByte;
    length = *(s32 *)((u8 *)screen + 0x390);
    if (length < *(s32 *)((u8 *)screen + 0x394)) {
        if (length > 0) {
            unsigned long previous = text[length - 1];
            highBit = previous >> 7;
        }
        /* A space after a high byte may be part of a glyph. */
        if (code == 0x20 && (length == 0 || text[length - 1] == 0x20) && highBit == 0) {
            return;
        }
        text[*(s32 *)((u8 *)screen + 0x390)] = code;
        text[*(s32 *)((u8 *)screen + 0x390) + 1] = 0;
        *(s32 *)((u8 *)screen + 0x390) = *(s32 *)((u8 *)screen + 0x390) + 1;
        if (*(u8 *)((u8 *)screen + 0x2A9) != 0) {
            s32 basePage = *(s32 *)((u8 *)screen + 0x2AC);
            *(u8 *)((u8 *)screen + 0x2A9) = 0;
            if (basePage == 1) {
                *(s32 *)((u8 *)screen + 0x2AC) = 0;
            }
            *(s32 *)((u8 *)screen + 0x2B0) = (*(u8 *)((u8 *)screen + 0x2A8) != 0) ? 1 : *(s32 *)((u8 *)screen + 0x2AC);
        }
        func_L39_006AB098(screen);
    }
}
/* localdecomp:end func_L39_006AB7E0 */

/* localdecomp:start func_L39_006AB8A8 */
typedef struct KeyboardScreen5 KeyboardScreen5;
struct KeyboardScreen5 { char _p0[0x2c8]; u8 buf[0xC8]; s32 length; };

/* from rac4-decomp's func_L00_007418C0 */
/* mp_keyboard_delete: (screen) Remove the last character and its lead byte for a two-byte
 * glyph. The lead-byte test can read before a one-byte string. */
void func_L39_006AB8A8(KeyboardScreen5 *screen) {
    if (screen->length != 0) {
        u8 *text;
        text = screen->buf;
        text[screen->length - 1] = 0;
        screen->length = screen->length - 1;
        if (text[screen->length - 1] & 0x80) {
            text[screen->length - 1] = 0;
            screen->length = screen->length - 1;
        }
    }
}
/* localdecomp:end func_L39_006AB8A8 */

/* localdecomp:start func_L39_006AB8F8 */
typedef struct {
    u8 pad0[0x48];
    void (*setAlignment)(void *, s32, s32);
    u8 pad4C[0x58 - 0x4C];
    s32 (*measureText)(void *, void *);
    u8 pad5C[0xB8 - 0x5C];
    void (*setEditText)(void *, u8 *);
} KeyboardWidgetMethods6;
typedef struct {
    u8 pad0[0x60];
    KeyboardWidgetMethods6 *methods;
} KeyboardWidget7;
typedef struct {
    u8 pad0[0x110];
    KeyboardWidget7 *firstItem;
    KeyboardWidget7 *item1;
    u8 pad118[0x2C8 - 0x118];
    u8 name[0xC8];
    s32 length;
    u8 pad394[0x3B0 - 0x394];
    s32 frameId;
    s32 caretId;
    s32 borderId;
} KeyboardScreen8;
typedef struct {
    f32 x;
    f32 y;
    f32 w;
    f32 h;
} KeyboardRECT;
extern void func_0011D534(void *, s32, s32);
extern s32 func_00120884(u8 *);
extern void func_L01_00516AA0(s32, s32, s32);
extern void func_L39_006ABA80(void *);
extern f32 D_001DD300_sda;

/* mp_keyboard_refresh_text: (page) Fit the end of the edit string into the field, update its
 * decoration and redraw the caret. */
void func_L39_006AB8F8(void *page) {
    KeyboardScreen8 *screen = page;
    KeyboardRECT rect;
    u8 *visibleText;
    u8 *heading;

    func_0011D534(&rect, 0, 0x10);
    visibleText = screen->name;
    heading = (u8 *)screen->firstItem + 0x14;
    if (screen->caretId != -1) {
        if (func_00120884(heading) != 0) {
            func_L01_00516AA0(screen->caretId, 1, 1);
            func_L01_00516AA0(screen->frameId, 1, 1);
            func_L01_00516AA0(screen->borderId, 1, 1);
        } else {
            func_L01_00516AA0(screen->caretId, 1, 0);
            func_L01_00516AA0(screen->frameId, 1, 0);
            func_L01_00516AA0(screen->borderId, 1, 0);
        }
    }
    screen->item1->methods->setEditText(screen->item1, screen->name);
    screen->firstItem->methods->setAlignment(screen->firstItem, 3, 3);
    if (screen->length > 0 && screen->item1->methods->measureText(screen->item1, &rect) != 0) {
        while (rect.w > D_001DD300_sda && func_00120884(visibleText) != 0) {
            if (*visibleText == 0x80) {
                visibleText++;
            }
            visibleText++;
            screen->item1->methods->setEditText(screen->item1, visibleText);
            screen->item1->methods->measureText(screen->item1, &rect);
        }
    }
    func_L39_006ABA80(screen);
}
/* localdecomp:end func_L39_006AB8F8 */
