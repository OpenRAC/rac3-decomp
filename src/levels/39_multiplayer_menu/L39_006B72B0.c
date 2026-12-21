#include "common.h"

/* declared by functions of L39_006B6A80.c, which this file was cut from */
extern u8 D_L39_0037C848[];
extern s32 D_00241440;

/* localdecomp:start func_L39_006B72B0 */
extern s32 func_L39_0067F168();
extern void func_003C2880(s32);
extern void func_L39_0068ADC8(void *);
extern s32 D_L39_0037C7F0[];
extern s32 D_L39_0024D258;
__asm__(".extern D_L39_0024D258, 16");
extern s32 D_001DDA50_sda;
extern s32 D_001E1B48_sda;

/* mp_profile_editor_close: (screen) Remove cached preview models and the attachment before
 * closing the screen. */
void func_L39_006B72B0(void *screen) {
    s32 i;
    func_L39_0067F168();
    for (i = 0; i < 10; i++) {
        if (D_L39_0037C7F0[i] != 0) {
            func_003C2880(D_L39_0037C7F0[i]);
        }
        D_L39_0037C7F0[i] = 0;
    }
    if (D_L39_0024D258 != 0) {
        func_003C2880(D_L39_0024D258);
    }
    D_001DDA50_sda = -1;
    D_001E1B48_sda = 0;
    func_L39_0068ADC8(screen);
}
/* localdecomp:end func_L39_006B72B0 */

/* localdecomp:start func_L39_006B7340 */
typedef struct ProfileEditorWidgetMethods {
    char _p0[0xF0];
    void (*close)(void *);
} ProfileEditorWidgetMethods;
typedef struct ProfileEditorWidget {
    char _p0[0x60];
    ProfileEditorWidgetMethods *methods;
    char _p1[0x259];
    u8 flag;
} ProfileEditorWidget;

extern void func_L01_00517918(s32);
extern void func_L39_005BF798(s32, s32, s32, s32, s32);
extern void func_L39_00689A70(void);
extern void func_L39_006B6C48(void *);
extern void func_L39_006B8AC8(void *, s32);
extern s32 D_001A43E8 __attribute__((section(".data")));
extern s32 D_L39_002403F8;
__asm__(".extern D_L39_002403F8, 16");
extern s32 D_00241440;
__asm__(".extern D_00241440, 16");
extern s32 D_001DDA44_sda;
extern s32 D_001DDA64_sda;
extern u8 D_L39_0037C848[];

/* mp_profile_editor_begin: (screen) Start the profile operation when storage is ready or
 * initialize a fresh working record. */
void func_L39_006B7340(ProfileEditorWidget *screen) {
    s32 cardState;
    screen->flag = 0;
    cardState = D_001A43E8;
    if (cardState == 2) {
        /* The card is ready. Start a load only in the idle state. */
        if (D_L39_002403F8 == 1) {
            func_L01_00517918(0xA);
            func_L39_005BF798(0x12, 1, 3, 0, 0);
            D_00241440 = 7;
            screen->methods->close(screen);
            func_L39_00689A70();
        }
        D_001DDA64_sda = cardState;
    } else {
        func_L39_006B6C48(D_L39_0037C848 + D_001DDA44_sda * 0x1F0);
        func_L39_006B8AC8(screen, 0);
        D_001DDA64_sda = 3;
    }
}
/* localdecomp:end func_L39_006B7340 */

/* localdecomp:start func_L39_006B7410 */
typedef struct ProfileEditorWidgetMethods3 {
    char _p0[0xF0];
    void (*close)(void *);
} ProfileEditorWidgetMethods3;
typedef struct ProfileEditorWidget4 {
    char _p0[0x60];
    ProfileEditorWidgetMethods3 *methods;
} ProfileEditorWidget4;

extern void func_L01_00517918(s32);
extern void func_L39_005BF798(s32, s32, s32, s32, s32);
extern void func_L39_00689A70(void);
extern s32 D_001A43E8 __attribute__((section(".data")));
extern s32 D_00241440;
__asm__(".extern D_00241440, 16");
extern s32 D_001DDA64_sda;

/* mp_profile_editor_request_load: (screen) Switch to the storage operation if available and
 * advance the editor to state 2. */
void func_L39_006B7410(ProfileEditorWidget4 *screen) {
    if (D_001A43E8 == 2) {
        func_L01_00517918(0xA);
        func_L39_005BF798(0x12, 1, 3, 0, 0);
        D_00241440 = 7;
        screen->methods->close(screen);
        func_L39_00689A70();
    }
    D_001DDA64_sda = 2;
}
/* localdecomp:end func_L39_006B7410 */

/* localdecomp:start func_L39_006B7490 */
extern s32 D_1A43E0[];
extern s32 D_001DDA44_sda;
extern s32 D_001DDA48_sda;
extern s32 D_001DDA64_sda;
extern u8 D_L39_0037C848[];
void func_L39_006B6C00(void);
void func_L39_006B6C48(void *);
void func_L39_006B8AC8(void *, s32);

/* mp_profile_editor_finish_load: (screen) Snapshot the loaded profiles and initialize a new
 * slot if requested. Enter edit state 3. */
void func_L39_006B7490(void *screen) {
    D_001DDA64_sda = 3;
    if (D_1A43E0[2] == 2) {
        if (D_1A43E0[0x5B] == 0) {
            func_L39_006B6C00();
            if (D_001DDA48_sda != 0) {
                func_L39_006B6C48(D_L39_0037C848 + D_001DDA44_sda * 0x1F0);
                D_001DDA48_sda = 0;
            }
            func_L39_006B8AC8(screen, 0);
            *(u8 *)((u8 *)screen + 0x2BC) = 1;
        }
    }
}
/* localdecomp:end func_L39_006B7490 */

/* localdecomp:start func_L39_006B7520 */
typedef struct ProfileEditorWidthData {
    char _p0[0x8];
    f32 width;
    f32 height;
    f32 offsetX;
    f32 offsetY;
    f32 borderX;
    f32 borderY;
} ProfileEditorWidthData;
typedef struct ProfileEditorWidgetMethods6 {
    char _p0[0x30];
    void (*getPosition)(void *, f32 *, f32 *);
} ProfileEditorWidgetMethods6;
typedef struct ProfileEditorWidget7 {
    char _p0[0x60];
    ProfileEditorWidgetMethods6 *methods;
} ProfileEditorWidget7;
typedef struct ProfileEditorScreen {
    char _p0[0x110];
    ProfileEditorWidget7 *items[0x60];
    s32 focus;
} ProfileEditorScreen;

extern ProfileEditorWidthData D_L39_004B1618;
extern ProfileEditorWidthData D_L39_004B1650;
extern ProfileEditorWidthData D_L39_004B16D0;
void func_L39_00689F00(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* mp_profile_editor_highlight: (page) Apply the focused control's highlight size and offsets.
 * Return 0. */
s32 func_L39_006B7520(void *page) {
    ProfileEditorScreen *screen = page;
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 width = 0.0f, height = 0.0f, borderY = 0.0f, borderX = 0.0f, offsetX = 0.0f, offsetY = 0.0f;
    ProfileEditorWidthData *layout;
    ProfileEditorWidget7 *item;

    switch (screen->focus) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        layout = &D_L39_004B1618;
        width = layout->width;
        height = layout->height;
        offsetX = layout->offsetX;
        offsetY = layout->offsetY;
        borderX = layout->borderX;
        borderY = layout->borderY;
        break;
    case 8:
        layout = &D_L39_004B16D0;
        width = layout->width;
        height = layout->height;
        offsetX = layout->offsetX;
        offsetY = layout->offsetY;
        borderX = layout->borderX;
        borderY = layout->borderY;
        break;
    case 7:
        layout = &D_L39_004B1650;
        width = layout->width;
        height = layout->height;
        offsetX = layout->offsetX;
        offsetY = layout->offsetY;
        borderX = layout->borderX;
        borderY = layout->borderY;
        break;
    }
    item = screen->items[screen->focus];
    item->methods->getPosition(item, &x, &y);
    func_L39_00689F00(screen, 3, 3, 3, x + offsetX, y + offsetY, width, height, borderX, borderY);
    return 0;
}
/* localdecomp:end func_L39_006B7520 */

LINKER_REMNANT("asm/levels", func_L39_006B7650);

/* localdecomp:start func_L39_006B7658 */
typedef struct ProfileEditorWidgetMethods9 {
    char _p0[0x14];
    void (*handleInput)(void *, s32);
    char _p1[0x4C];
    s32 (*isChecked)(void *);
    char _p2[0x5C];
    u8 *(*getEditText)(void *);
} ProfileEditorWidgetMethods9;
typedef struct ProfileEditorWidget10 {
    char _p0[0x60];
    ProfileEditorWidgetMethods9 *methods;
} ProfileEditorWidget10;
typedef struct ProfileEditorNameFieldData {
    char _p0[0x110];
    ProfileEditorWidget10 *nameField;
    char _p1[0x4];
    ProfileEditorWidget10 *passwordToggle;
    ProfileEditorWidget10 *passwordField;
} ProfileEditorNameFieldData;

extern s32 D_1A43E0[];
extern s32 D_001DDA64_sda;
__asm__(".extern D_L39_00247914, 16");
extern s32 *D_L39_00247914;
extern u8 D_L39_00249170[];
s32 func_L39_00688340(s32, s32, s32);
s32 func_L39_006872E8(s32 *, s32, s32, s32, s32, f32);
extern s32 func_00381FF0(s32);
s32 func_00120884(u8 *);
void func_L39_0068B2F8(void *, s32, s32);
s32 func_L39_006B7520(void *);
extern void func_L01_00480B10(s32);

/* mp_profile_editor_validate: (screen) Check storage, name and optional password. Return 1 when
 * ready to save or 0 after prompting for corrections. */
s32 func_L39_006B7658(ProfileEditorNameFieldData *screen) {
    s32 result = 0;
    u8 *name;
    u8 *password;
    s32 usePassword;
    s32 caption;

    if (D_1A43E0[2] != 2) {
        s32 *manager;
        func_L39_00688340(5, 0, 0);
        manager = D_L39_00247914;
        func_L39_006872E8(manager, func_00381FF0(0x19E), 0, 4, 0, 0.0f);
    } else {
        name = screen->nameField->methods->getEditText(screen->nameField);
        password = screen->passwordField->methods->getEditText(screen->passwordField);
        usePassword = screen->passwordToggle->methods->isChecked(screen->passwordToggle);
        if (func_00120884(name) == 0) {
            func_L39_0068B2F8(screen, 0, 0);
            func_L39_006B7520(screen);
            caption = func_00381FF0(0x1B9D);
            func_L39_006872E8(D_L39_00247914, (s32)D_L39_00249170, caption, 4, 0, 0.0f);
            screen->nameField->methods->handleInput(screen->nameField, 7);
        } else if (usePassword != 0 && func_00120884(password) == 0) {
            func_L39_0068B2F8(screen, 3, 0);
            func_L39_006B7520(screen);
            caption = func_00381FF0(0x1B9E);
            func_L39_006872E8(D_L39_00247914, (s32)D_L39_00249170, caption, 4, 0, 0.0f);
            screen->passwordField->methods->handleInput(screen->passwordField, 7);
        } else {
            result = 1;
            func_L39_00688340(4, 0, 0);
            D_001DDA64_sda = 6;
            func_L01_00480B10(10);
        }
    }
    return result;
}
/* localdecomp:end func_L39_006B7658 */

LINKER_REMNANT("asm/levels", func_L39_006B7830);

/* localdecomp:start func_L39_006B7838 */
typedef struct ProfileEditorWidgetMethods12 {
    char _p0[0x14];
    s32 (*handleInput)(void *, s32);
    char _p1[0x4C];
    s32 (*isChecked)(void *);
} ProfileEditorWidgetMethods12;
typedef struct ProfileEditorWidget13 {
    char _p0[0x60];
    ProfileEditorWidgetMethods12 *methods;
} ProfileEditorWidget13;
typedef struct ProfileEditorScreen14 {
    char _p0[0x118];
    ProfileEditorWidget13 *passwordToggle;
    ProfileEditorWidget13 *passwordField;
    char _p1[0x170];
    s32 focus;
} ProfileEditorScreen14;

extern void func_L39_0069E1A8(s32, void *);
s32 func_L39_00688340(s32, s32, s32);
__asm__(".extern D_L39_00247914, 16");
extern s32 *D_L39_00247914;
extern u8 D_L39_0037C848[];
extern s32 D_001DDA44_sda;

/* mp_profile_editor_activate: (screen) Open Controls and Camera or the password field for the
 * selected option. Return 0. */
s32 func_L39_006B7838(ProfileEditorScreen14 *screen) {
    switch (screen->focus) {
    case 1:
        func_L39_0069E1A8(D_L39_00247914[0x10C / 4], D_L39_0037C848 + D_001DDA44_sda * 0x1F0);
        func_L39_00688340(4, 0, 0);
        D_L39_00247914[0x284 / 4] = 0x2A;
        break;
    case 2:
        if (screen->passwordToggle->methods->isChecked(screen->passwordToggle) != 0) {
            screen->passwordField->methods->handleInput(screen->passwordField, 7);
        }
        break;
    }
    return 0;
}
/* localdecomp:end func_L39_006B7838 */

/* localdecomp:start func_L39_006B78F8 */
__asm__(".extern D_L39_00247914, 16");
extern s32 *D_L39_00247914;
extern s32 D_001DDA64_sda;
s32 func_L39_00688340(s32, s32, s32);
extern s32 func_00381FF0(s32);
s32 func_L39_006872E8(s32 *, s32, s32, s32, s32, f32);

/* mp_profile_editor_confirm_cancel: Ask to discard edits and schedule a return to Profiles on
 * Yes. Return 1 to consume Back. */
s32 func_L39_006B78F8(void) {
    func_L39_00688340(0x17, 0, 0);
    if (func_L39_006872E8(D_L39_00247914, 0, func_00381FF0(0x1CAA), 3, 0, 0.0f) == 1) {
        D_001DDA64_sda = 7;
    }
    return 1;
}
/* localdecomp:end func_L39_006B78F8 */

/* localdecomp:start func_L39_006B7958 */
typedef struct ProfileEditorWidgetMethods16 ProfileEditorWidgetMethods16;
typedef struct ProfileEditorWidget15 { u8 pad[0x60]; ProfileEditorWidgetMethods16 *methods; } ProfileEditorWidget15;
struct ProfileEditorWidgetMethods16 {
    u8 p0[0x14]; s32 (*handleInput)(ProfileEditorWidget15 *, s32);
    u8 p18[0x4C]; s32 (*isChecked)(ProfileEditorWidget15 *);
    u8 p68[0x20]; void (*setSelection)(ProfileEditorWidget15 *, s32);
    s32 (*getSelection)(ProfileEditorWidget15 *);
};
typedef struct ProfileEditorScreen17 {
    u8 p0[0x118];
    ProfileEditorWidget15 *passwordToggle;
    ProfileEditorWidget15 *passwordField;
    u8 p120[8];
    ProfileEditorWidget15 *skinItem;
    u8 p12C[0xC];
    ProfileEditorWidget15 *slider;
    u8 p13C[0x154];
    s32 focus;
    u8 p294[0x20];
    s32 skin21Progress;
    s32 skin18Progress;
} ProfileEditorScreen17;

extern s32 D_1A43E0[];
extern s32 D_001DDA44_sda;
extern s32 D_001DDA48_sda;
extern s32 D_001DDA64_sda;
extern u8 *D_001D5A54_sda;
extern u8 D_L39_0037C848[];
extern void func_L39_006B8D88(void *);
extern void func_L39_006B84E8(void *);
extern s32 func_L39_0068AEF8(void *, s32);
s32 func_L39_00688340(s32, s32, s32);
extern s32 func_L39_006B7838(ProfileEditorScreen14 *);
extern s32 func_L39_006B7658(ProfileEditorNameFieldData *);
extern s32 func_L39_006B78F8(void);
extern s32 func_L39_006B7520(void *);

/* mp_profile_editor_edit: (screen, eventPtr) Handle changes in edit state, skipping locked
 * skins and checking save or cancel actions. Return whether the event was handled. */
s32 func_L39_006B7958(ProfileEditorScreen17 *screen, s32 *eventPtr) {
    ProfileEditorWidget15 *skinItem;
    s32 handled;
    s32 event;
    s32 skin;
    s32 nextSkin;

    if ((D_001DDA48_sda != 0 && D_1A43E0[2] == 2) || (D_1A43E0[2] == 2 && D_1A43E0[4] != 0)) {
        D_001DDA48_sda = 0;
        D_001DDA64_sda = 7;
        return 1;
    }
    if (D_001DDA44_sda != -1 && (*(s32 *)(D_001D5A54_sda + 0x1A0) & 1)) {
        func_L39_006B8D88(screen);
        func_L39_006B84E8(screen);
        return 1;
    }
    if (screen->skin21Progress != -2) screen->skin21Progress = 0;
    if (screen->skin18Progress != -2) screen->skin18Progress = 0;
    if (D_001DDA44_sda != -1) {
        if (D_L39_0037C848[D_001DDA44_sda * 0x1F0 + 0x50] & 0x80) screen->skin21Progress = -2;
        if (D_L39_0037C848[D_001DDA44_sda * 0x1F0 + 0x50] & 0x40) screen->skin18Progress = -2;
    }
    if (screen->focus == 6) {
        skinItem = screen->skinItem;
        skin = skinItem->methods->getSelection(skinItem);
        event = *eventPtr;
        if (event == 3 || event == 4 || event == 7) {
            if (event == 3) {
                skin--;
                if (skin < 0) {
                    skin = (screen->skin21Progress == -2) ? 0x15 : 0x14;
                }
                if (skin == 0x12 && screen->skin18Progress != -2) skin = 0x11;
            } else if (event == 4 || event == 7) {
                skin++;
                if (skin == 0x12 && screen->skin18Progress != -2) skin = 0x13;
                if (skin == 0x15 && screen->skin21Progress != -2) skin = 0x16;
                if (skin >= 0x16) skin = 0;
            }
            skinItem = screen->skinItem;
            skinItem->methods->setSelection(skinItem, skin);
            func_L39_006B84E8(screen);
            return 1;
        }
    }
    func_L39_006B84E8(screen);
    handled = func_L39_0068AEF8(screen, *eventPtr);
    nextSkin = screen->focus;
    if (nextSkin == 7) {
        skinItem = screen->slider;
        handled = skinItem->methods->handleInput(skinItem, *eventPtr);
        if (*eventPtr == nextSkin || *eventPtr == 3 || *eventPtr == 4) {
            func_L39_00688340(3, 0, 0);
        }
    }
    switch (*eventPtr) {
    case 7:
        if (((s32 (*)(void *))func_L39_006B7838)(screen)) return 1;
        break;
    case 6:
        if (((s32 (*)(void *))func_L39_006B7658)(screen)) return 1;
        handled = 1;
        break;
    case 5:
        if (((s32 (*)(void *))func_L39_006B78F8)(screen)) return 1;
        break;
    case 3:
    case 4:
        if (screen->focus != 2) return 1;
        skinItem = screen->passwordToggle;
        if (skinItem->methods->isChecked(skinItem)) {
            skinItem = screen->passwordField;
            skinItem->methods->handleInput(skinItem, 7);
        }
        break;
    }
    if (func_L39_006B7520(screen)) return 1;
    return handled != 0;
}
/* localdecomp:end func_L39_006B7958 */
