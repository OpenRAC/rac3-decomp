#include "common.h"

/* localdecomp:start func_L39_006B8458 */
extern s32 func_00381FF0(s32);
extern void func_L39_006B8AC8(void *, s32);
extern s32 D_L39_004B1578[];

/* mp_profile_editor_setup_skins: (screen) Install 22 choices on the skin selector and load the
 * current profile. */
void func_L39_006B8458(void *screen) {
    s32 names[32];
    s32 *source;
    s32 *destination;
    s32 i;
    void *selector;
    void (*setChoices)(void *, s32, void *);

    source = D_L39_004B1578;
    destination = names;
    *(s32 *)((u8 *)screen + 0x2AC) = 0;
    i = 0x15;
    do {
        i--;
        *destination = func_00381FF0(*source);
        source++;
        destination++;
    } while (i >= 0);

    selector = *(void **)((u8 *)screen + 0x128);
    setChoices = *(void (**)(void *, s32, void *))(*(u8 **)((u8 *)selector + 0x60) + 0x6C);
    setChoices(selector, 0x16, names);
    func_L39_006B8AC8(screen, 0);
}
/* localdecomp:end func_L39_006B8458 */

/* localdecomp:start func_L39_006B84E8 */
extern s32 func_00381FF0(s32);
extern void func_L39_006B8AC8(void *, s32);
extern s32 func_0011D2EC(void *, void *, s32);
extern s32 func_00120048(u8 *, u8 *, ...);
extern void func_L39_00689E58(void *, s32, u32, f32, f32);
extern void func_L39_00689DB8(void *, s32);
extern void func_L39_006B7E90(s32, s32, s32, s32, s32);
extern s32 D_001DDA50_sda;
extern s32 D_001DDA44_sda;
extern u8 D_L39_0037C848[];
extern u8 D_001FC6B0[];
extern u8 D_00249300[];
extern s32 D_001A43E8[];

/* mp_profile_editor_refresh: (screen) Synchronize edits, preview the chosen skin and update the
 * save prompt and password control. */
void func_L39_006B84E8(void *screen) {
    u8 label[32];
    void *item;
    s32 caption;

    item = *(void **)((u8 *)screen + 0x128);
    D_001DDA50_sda = (*(s32 (**)(void *))(*(u8 **)((u8 *)item + 0x60) + 0x8C))(item);
    func_L39_006B8AC8(screen, 1);
    if (func_0011D2EC(D_L39_0037C848 + D_001DDA44_sda * 0x1F0, D_001FC6B0 + D_001DDA44_sda * 0x1F0, 0x1F0)) {
        func_00120048(label, D_00249300, func_00381FF0(0x1256));
        *(s32 *)((u8 *)screen + 0x2A8) = 1;
    } else {
        func_00120048(label, D_00249300, func_00381FF0(0x100));
        *(s32 *)((u8 *)screen + 0x2A8) = 1;
    }
    caption = func_00381FF0(0x1CAB);
    if (D_001A43E8[0] != 2) {
        func_L39_00689E58(screen, caption, 0x80404040, 1.0f, 1.0f);
    } else {
        func_L39_00689E58(screen, caption, 0x706EC8FF, 1.0f, 1.0f);
    }
    func_L39_00689DB8(screen, func_00381FF0(0x100));
    item = *(void **)((u8 *)screen + 0x110);
    (*(void (**)(void *, s32, s32))(*(u8 **)((u8 *)item + 0x60) + 0x1C))(item, 3, 0);
    item = *(void **)((u8 *)screen + 0x118);
    if ((*(s32 (**)(void *))(*(u8 **)((u8 *)item + 0x60) + 0x64))(item) != 0) {
        item = *(void **)((u8 *)screen + 0x11C);
        (*(void (**)(void *, s32, s32))(*(u8 **)((u8 *)item + 0x60) + 0x1C))(item, 3, 0);
    } else {
        item = *(void **)((u8 *)screen + 0x11C);
        (*(void (**)(void *, s32, s32))(*(u8 **)((u8 *)item + 0x60) + 0x1C))(item, 2, 0);
    }
    func_L39_006B7E90(1, 0x123, 0x1CC, 0, 0x1A0);
    item = *(void **)((u8 *)screen + 0x134);
    (*(void (**)(void *, u32))(*(u8 **)((u8 *)item + 0x60) + 0x50))(item, 0x80CCCCCC);
}
/* localdecomp:end func_L39_006B84E8 */

/* localdecomp:start func_L39_006B8698 */
typedef struct ProfileEditorWidget {
    u8 pad[0x60];
    void **methods;
} ProfileEditorWidget;
typedef struct ProfileEditorScreen {
    u8 pad[0x110];
    ProfileEditorWidget *items[11];
} ProfileEditorScreen;
typedef struct ProfileEditorPanel {
    f32 x, y, width, height;
    s32 color;
} ProfileEditorPanel;
typedef struct ProfileEditorBars {
    s32 count;
    f32 x, y, width, height;
    s32 color;
} ProfileEditorBars;
typedef struct ProfileEditorLayout {
    f32 x, y, width, height;
    f32 spacing;
    f32 dy;
} ProfileEditorLayout;
extern ProfileEditorPanel D_L39_004B15D0;
extern ProfileEditorBars D_L39_004B15E8;
extern ProfileEditorLayout D_L39_004B1600;
extern ProfileEditorLayout D_L39_004B1638;
extern ProfileEditorPanel D_L39_004B1670;
extern u8 D_L39_004B1690[];
extern ProfileEditorPanel D_L39_004B16A0;
extern ProfileEditorLayout D_L39_004B16B8;
extern ProfileEditorLayout D_L39_004B16F0;
extern void func_L39_0068A6D0(void *, s32, f32, f32, f32, f32, s32);
extern void func_L39_0068A4A8(void *, s32, s32, f32, f32, f32, f32, s32);
extern void func_L39_006B7E68(void *);
/* mp_profile_editor_layout: (screen) Set up the preview and position the editor's controls from
 * the layout tables. */
void func_L39_006B8698(ProfileEditorScreen *screen) {
    s32 i;
    f32 y;
    func_L39_0068A6D0(screen, 0, D_L39_004B15D0.x, D_L39_004B15D0.y, D_L39_004B15D0.width, D_L39_004B15D0.height, D_L39_004B15D0.color);
    func_L39_0068A4A8(screen, 0, D_L39_004B15E8.count, D_L39_004B15E8.x, D_L39_004B15E8.y, D_L39_004B15E8.width, D_L39_004B15E8.height, D_L39_004B15E8.color);
    y = D_L39_004B1600.y;
    for (i = 0; i < 7; i++) {
        if (i == 1) {
            ((void (*)(void *, s32, s32))screen->items[1]->methods[0x48 / 4])(screen->items[1], 1, 3);
            ((void (*)(void *, f32, f32))screen->items[1]->methods[0x28 / 4])(screen->items[1], D_L39_004B1600.x, y);
            ((void (*)(void *, f32, f32))screen->items[1]->methods[0x2C / 4])(screen->items[1], D_L39_004B1600.width, D_L39_004B1600.height);
            ((void (*)(void *, s32, s32))screen->items[1]->methods[0x4C / 4])(screen->items[1], 0x40, 1);
            ((void (*)(void *, s32))screen->items[1]->methods[0x40 / 4])(screen->items[1], 1);
        } else {
            ((void (*)(void *, f32, f32))screen->items[i]->methods[0x28 / 4])(screen->items[i], D_L39_004B1600.x, y);
            ((void (*)(void *, f32, f32))screen->items[i]->methods[0x2C / 4])(screen->items[i], D_L39_004B1600.width, D_L39_004B1600.height);
            ((void (*)(void *, s32))screen->items[i]->methods[0x40 / 4])(screen->items[i], 1);
            ((void (*)(void *, s32, s32))screen->items[i]->methods[0x4C / 4])(screen->items[i], 0x40, 1);
        }
        y += D_L39_004B1600.dy;
    }
    ((void (*)(void *, f32, f32))screen->items[10]->methods[0x28 / 4])(screen->items[10], D_L39_004B1638.x, D_L39_004B1638.y);
    ((void (*)(void *, f32, f32))screen->items[10]->methods[0x2C / 4])(screen->items[10], D_L39_004B1638.width, D_L39_004B1638.height);
    ((void (*)(void *, s32, s32))screen->items[10]->methods[0x4C / 4])(screen->items[10], 0x40, 1);
    ((void (*)(void *, s32))screen->items[10]->methods[0x40 / 4])(screen->items[10], 1);
    ((void (*)(void *, s32, s32))screen->items[10]->methods[0x1C / 4])(screen->items[10], 1, 0);
    ((void (*)(void *, f32, f32))screen->items[7]->methods[0x28 / 4])(screen->items[7], D_L39_004B1600.x, y);
    ((void (*)(void *, f32, f32))screen->items[7]->methods[0x2C / 4])(screen->items[7], D_L39_004B1600.width, D_L39_004B1600.height);
    ((void (*)(void *, s32))screen->items[7]->methods[0x40 / 4])(screen->items[7], 1);
    ((void (*)(void *, s32, s32))screen->items[7]->methods[0x4C / 4])(screen->items[7], 0x40, 1);
    ((void (*)(void *, s32, s32))screen->items[7]->methods[0x1C / 4])(screen->items[7], 3, 0);
    func_L39_0068A6D0(screen, 1, D_L39_004B1670.x, D_L39_004B1670.y, D_L39_004B1670.width, D_L39_004B1670.height, D_L39_004B1670.color);
    func_L39_006B7E68(D_L39_004B1690);
    func_L39_0068A6D0(screen, 2, D_L39_004B16A0.x, D_L39_004B16A0.y, D_L39_004B16A0.width, D_L39_004B16A0.height, D_L39_004B16A0.color);
    ((void (*)(void *, f32, f32))screen->items[8]->methods[0x28 / 4])(screen->items[8], D_L39_004B16B8.x, D_L39_004B16B8.y);
    ((void (*)(void *, f32, f32))screen->items[8]->methods[0x2C / 4])(screen->items[8], D_L39_004B16B8.width, D_L39_004B16B8.height);
    ((void (*)(void *, s32, s32))screen->items[8]->methods[0x4C / 4])(screen->items[8], 0x40, 1);
    ((void (*)(void *, s32, s32))screen->items[8]->methods[0x48 / 4])(screen->items[8], 3, 3);
    ((void (*)(void *, s32))screen->items[8]->methods[0x40 / 4])(screen->items[8], 1);
    ((void (*)(void *, s32, s32))screen->items[9]->methods[0x48 / 4])(screen->items[9], 3, 3);
    ((void (*)(void *, f32, f32))screen->items[9]->methods[0x28 / 4])(screen->items[9], D_L39_004B16F0.x, D_L39_004B16F0.y);
    ((void (*)(void *, f32, f32))screen->items[9]->methods[0x2C / 4])(screen->items[9], D_L39_004B16F0.width, D_L39_004B16F0.height);
    ((void (*)(void *, s32, s32))screen->items[9]->methods[0x4C / 4])(screen->items[9], 0x40, 1);
    ((void (*)(void *, s32, s32))screen->items[9]->methods[0x1C / 4])(screen->items[9], 1, 0);
}
/* localdecomp:end func_L39_006B8698 */

/* localdecomp:start func_L39_006B8AC8 */
typedef struct ProfileEditorSkinData {
    /* 0x000 */ s32 skin;
    /* 0x004 */ u8 pad4[0x19];
    /* 0x01D */ u8 name[0x20];
    /* 0x03D */ u8 password[0x10];
    /* 0x04D */ u8 choice;
    /* 0x04E */ u8 secondary;
    /* 0x04F */ u8 disableOption;
    /* 0x050 */ u8 flags;
    /* 0x051 */ u8 pad51[0x11F];
    /* 0x170 */ u8 previewMode;
    /* 0x171 */ u8 pad171;
    /* 0x172 */ s16 slider;
    /* 0x174 */ u8 pad174[0x7C];
} ProfileEditorSkinData;

extern u8 D_L39_0037C848[];
extern s32 D_001DDA44_sda;
extern s32 D_001DDA4C_sda;
extern u8 *func_001206F4(u8 *, u8 *);

/* mp_profile_editor_transfer: (screen, save) Load fields from the working profile when save is
 * zero. Otherwise write widget values back to it. */
void func_L39_006B8AC8(void *screen, s32 save) {
    ProfileEditorSkinData *profile;
    void *item;
    s32 record;

    if (save == 0) {
        profile = &((ProfileEditorSkinData *)D_L39_0037C848)[D_001DDA44_sda];
        item = *(void **)((u8 *)screen + 0x110);
        ((void (*)(void *, u8 *))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0xB8))(item, profile->name);
        item = *(void **)((u8 *)screen + 0x11C);
        ((void (*)(void *, u8 *))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0xB8))(item, profile->password);
        item = *(void **)((u8 *)screen + 0x118);
        ((void (*)(void *, s32))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0x60))(item, profile->flags & 1);
        item = *(void **)((u8 *)screen + 0x120);
        ((void (*)(void *, s32))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0x88))(item, profile->choice);
        item = *(void **)((u8 *)screen + 0x124);
        ((void (*)(void *, s32))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0x60))(item, profile->disableOption == 0);
        item = *(void **)((u8 *)screen + 0x128);
        ((void (*)(void *, s32))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0x88))(item, profile->skin);
        item = *(void **)((u8 *)screen + 0x138);
        ((void (*)(void *, s32))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0xA8))(item, profile->slider);
        item = *(void **)((u8 *)screen + 0x130);
        ((void (*)(void *, s32))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0x88))(item, profile->secondary);
        D_001DDA4C_sda = profile->previewMode;
    } else {
        item = *(void **)((u8 *)screen + 0x110);
        func_001206F4(((ProfileEditorSkinData *)D_L39_0037C848)[D_001DDA44_sda].name, ((u8 *(*)(void *))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0xC4))(item));
        item = *(void **)((u8 *)screen + 0x11C);
        func_001206F4(((ProfileEditorSkinData *)D_L39_0037C848)[D_001DDA44_sda].password, ((u8 *(*)(void *))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0xC4))(item));
        item = *(void **)((u8 *)screen + 0x118);
        if (((s32 (*)(void *))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0x64))(item)) {
            ((ProfileEditorSkinData *)D_L39_0037C848)[D_001DDA44_sda].flags |= 1;
        } else {
            ((ProfileEditorSkinData *)D_L39_0037C848)[D_001DDA44_sda].flags &= ~1;
        }
        item = *(void **)((u8 *)screen + 0x120);
        ((ProfileEditorSkinData *)D_L39_0037C848)[D_001DDA44_sda].choice = ((s32 (*)(void *))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0x8C))(item);
        item = *(void **)((u8 *)screen + 0x124);
        ((ProfileEditorSkinData *)D_L39_0037C848)[D_001DDA44_sda].disableOption = ((s32 (*)(void *))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0x64))(item) ^ 1;
        item = *(void **)((u8 *)screen + 0x128);
        record = ((s32 (*)(void *))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0x8C))(item);
        ((ProfileEditorSkinData *)D_L39_0037C848)[D_001DDA44_sda].skin = record;
        ((ProfileEditorSkinData *)D_L39_0037C848)[D_001DDA44_sda].previewMode = D_001DDA4C_sda;
        item = *(void **)((u8 *)screen + 0x138);
        ((ProfileEditorSkinData *)D_L39_0037C848)[D_001DDA44_sda].slider = ((s32 (*)(void *))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0xAC))(item);
        item = *(void **)((u8 *)screen + 0x130);
        ((ProfileEditorSkinData *)D_L39_0037C848)[D_001DDA44_sda].secondary = ((s32 (*)(void *))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0x8C))(item);
    }
}
/* localdecomp:end func_L39_006B8AC8 */

/* localdecomp:start func_L39_006B8D48 */
/* mp_profile_editor_button_for_digit: (unused, digit) Return the face button mask associated
 * with a four-bit value. */
s32 func_L39_006B8D48(void *unused, u32 digit) {
    if (digit < 4) {
        return 0x1000;
    }
    if (digit - 4 < 4) {
        return 0x4000;
    }
    return (digit - 8 >= 4) ? 0x2000 : 0x8000;
}
/* localdecomp:end func_L39_006B8D48 */

/* localdecomp:start func_L39_006B8D88 */
extern s32 func_L39_006B8D48(void *, u32);
__asm__(".extern D_001DDA44_sda, 4");
extern s32 D_001DDA44_sda;
extern u8 D_L39_0037C848[];
extern u8 D_L39_0037C865[];
extern s32 func_00120884(u8 *);
extern u8 *func_001206F4(u8 *, u8 *);
__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_L39_00241164, 16");
__asm__(".extern D_L39_00247914_6B8D88, 16");
extern u8 *D_L39_0024D760;
extern u8 *D_L39_00241164;
extern void *D_L39_00247914_6B8D88;
extern u8 D_L39_00249170[];
extern void func_L39_006DD5B8(void *, u8 *);
extern s32 func_00381FF0(s32);
extern s32 func_L39_006872E8(void *, s32, void *, s32, s32, f32);

/* mp_profile_editor_check_unlock: (screen) Check the two skin unlock sequences and enable the
 * corresponding skin when all eight inputs match. */
void func_L39_006B8D88(void *screen) {
    u8 name[32];
    s32 length;
    s32 i;
    u32 sequence;
    u32 mixed;
    s32 shift;
    u32 mask;
    s32 expected;
    u32 pressed;
    void *selector;
    u8 *profile;
    void *manager;

    length = func_00120884(D_L39_0037C865 + D_001DDA44_sda * 0x1F0);
    if (length == 0) {
        return;
    }
    func_001206F4(name, D_L39_0037C865 + D_001DDA44_sda * 0x1F0);
    func_L39_006DD5B8(*(void **)(D_L39_0024D760 + 0x54), name);
    sequence = 0;
    for (i = 0; i < length; i++) {
        sequence += name[i] * (i + 1);
    }
    mixed = sequence * 0xE1234567;
    sequence = sequence * 0xE76B492C;
    if (*(s32 *)((u8 *)screen + 0x2B4) >= 0) {
        shift = *(s32 *)((u8 *)screen + 0x2B4) * 4;
        mask = 0xF << shift;
        expected = ((s32 (*)(void *, u32, s32))func_L39_006B8D48)(screen, (sequence & mask) >> shift, 0);
        /* Test newly pressed buttons so a held direction counts only once. */
        pressed = *(u32 *)(D_L39_00241164 + 0x1C4);
        if (pressed & expected) {
            if (++*(s32 *)((u8 *)screen + 0x2B4) == 8) {
                manager = D_L39_00247914_6B8D88;
                func_L39_006872E8(manager, func_00381FF0(0x1A5E), D_L39_00249170, 4, 0, 0.0f);
                profile = D_L39_0037C848 + D_001DDA44_sda * 0x1F0;
                profile[0x50] |= 0x80;
                selector = *(void **)((u8 *)screen + 0x128);
                (*(void (**)(void *, s32))(*(u8 **)((u8 *)selector + 0x60) + 0x88))(selector, 0x15);
                *(s32 *)((u8 *)screen + 0x2B4) = -2;
            }
        } else if (pressed & 0xF000) {
            *(s32 *)((u8 *)screen + 0x2B4) = -1;
        }
    }
    if (*(s32 *)((u8 *)screen + 0x2B8) >= 0) {
        shift = *(s32 *)((u8 *)screen + 0x2B8) * 4;
        mask = 0xF << shift;
        expected = ((s32 (*)(void *, u32, s32))func_L39_006B8D48)(screen, (mixed & mask) >> shift, 0);
        pressed = *(u32 *)(D_L39_00241164 + 0x1C4);
        if (pressed & expected) {
            if (++*(s32 *)((u8 *)screen + 0x2B8) == 8) {
                manager = D_L39_00247914_6B8D88;
                func_L39_006872E8(manager, func_00381FF0(0x1A5D), D_L39_00249170, 4, 0, 0.0f);
                profile = D_L39_0037C848 + D_001DDA44_sda * 0x1F0;
                profile[0x50] |= 0x40;
                selector = *(void **)((u8 *)screen + 0x128);
                (*(void (**)(void *, s32))(*(u8 **)((u8 *)selector + 0x60) + 0x88))(selector, 0x12);
                *(s32 *)((u8 *)screen + 0x2B8) = -2;
            }
        } else if (pressed & 0xF000) {
            *(s32 *)((u8 *)screen + 0x2B8) = -1;
        }
    }
}
/* localdecomp:end func_L39_006B8D88 */

LINKER_REMNANT("asm/levels", func_L39_006B9000);
