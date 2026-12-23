#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_profile_editor_close.h"

/* declared by functions of L39_006B6A80.c, which this file was cut from */
extern u8 mp_profile_working_copy[];
extern s32 D_00241440;

/* localdecomp:start func_L39_006B72B0 */
extern s32 mp_menu_slot_pop();
extern void moby_remove(s32);
extern void mp_menu_close(void *);
extern s32 mp_preview_models[];
extern s32 mp_preview_attachment;
__asm__(".extern D_L39_0024D258, 16");
extern s32 mp_team_skin_preview;
extern s32 mp_preview_attachment_sda;

/* mp_profile_editor_close: (screen) Remove cached preview models and the attachment before
 * closing the screen. */
void mp_profile_editor_close(void *screen) {
    s32 i;
    mp_menu_slot_pop();
    for (i = 0; i < 10; i++) {
        if (mp_preview_models[i] != 0) {
            moby_remove(mp_preview_models[i]);
        }
        mp_preview_models[i] = 0;
    }
    if (mp_preview_attachment != 0) {
        moby_remove(mp_preview_attachment);
    }
    mp_team_skin_preview = -1;
    mp_preview_attachment_sda = 0;
    mp_menu_close(screen);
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

extern void gui_slot_release(s32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void mp_menu_elements_free(void);
extern void mp_profile_editor_defaults(void *);
extern void mp_profile_editor_transfer(void *, s32);
extern s32 mp_first_card_type __attribute__((section(".data")));
extern s32 card_dialog_state_mp;
__asm__(".extern D_L39_002403F8, 16");
extern s32 D_00241440;
__asm__(".extern D_00241440, 16");
extern s32 mp_edited_profile_index;
extern s32 mp_profile_editor_state;
extern u8 mp_profile_working_copy[];

/* mp_profile_editor_begin: (screen) Start the profile operation when storage is ready or
 * initialize a fresh working record. */
void mp_profile_editor_begin(ProfileEditorWidget *screen) {
    s32 cardState;
    screen->flag = 0;
    cardState = mp_first_card_type;
    if (cardState == 2) {
        /* The card is ready. Start a load only in the idle state. */
        if (card_dialog_state_mp == 1) {
            gui_slot_release(0xA);
            game_mode_push_mp(0x12, 1, 3, 0, 0);
            D_00241440 = 7;
            screen->methods->close(screen);
            mp_menu_elements_free();
        }
        mp_profile_editor_state = cardState;
    } else {
        mp_profile_editor_defaults(mp_profile_working_copy + mp_edited_profile_index * 0x1F0);
        mp_profile_editor_transfer(screen, 0);
        mp_profile_editor_state = 3;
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

extern void gui_slot_release(s32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void mp_menu_elements_free(void);
extern s32 mp_first_card_type __attribute__((section(".data")));
extern s32 D_00241440;
__asm__(".extern D_00241440, 16");
extern s32 mp_profile_editor_state;

/* mp_profile_editor_request_load: (screen) Switch to the storage operation if available and
 * advance the editor to state 2. */
void mp_profile_editor_request_load(ProfileEditorWidget4 *screen) {
    if (mp_first_card_type == 2) {
        gui_slot_release(0xA);
        game_mode_push_mp(0x12, 1, 3, 0, 0);
        D_00241440 = 7;
        screen->methods->close(screen);
        mp_menu_elements_free();
    }
    mp_profile_editor_state = 2;
}
/* localdecomp:end func_L39_006B7410 */

/* localdecomp:start func_L39_006B7490 */
extern s32 mp_memcard_block[];
extern s32 mp_edited_profile_index;
extern s32 D_001DDA48_sda;
extern s32 mp_profile_editor_state;
extern u8 mp_profile_working_copy[];
void mp_profile_editor_snapshot(void);
void mp_profile_editor_defaults(void *);
void mp_profile_editor_transfer(void *, s32);

/* mp_profile_editor_finish_load: (screen) Snapshot the loaded profiles and initialize a new
 * slot if requested. Enter edit state 3. */
void mp_profile_editor_finish_load(void *screen) {
    mp_profile_editor_state = 3;
    if (mp_memcard_block[2] == 2) {
        if (mp_memcard_block[0x5B] == 0) {
            mp_profile_editor_snapshot();
            if (D_001DDA48_sda != 0) {
                mp_profile_editor_defaults(mp_profile_working_copy + mp_edited_profile_index * 0x1F0);
                D_001DDA48_sda = 0;
            }
            mp_profile_editor_transfer(screen, 0);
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

extern ProfileEditorWidthData mp_profile_editor_field_highlight;
extern ProfileEditorWidthData mp_profile_editor_text_highlight;
extern ProfileEditorWidthData mp_profile_editor_choice_highlight;
void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* mp_profile_editor_highlight: (page) Apply the focused control's highlight size and offsets.
 * Return 0. */
s32 mp_profile_editor_highlight(void *page) {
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
        layout = &mp_profile_editor_field_highlight;
        width = layout->width;
        height = layout->height;
        offsetX = layout->offsetX;
        offsetY = layout->offsetY;
        borderX = layout->borderX;
        borderY = layout->borderY;
        break;
    case 8:
        layout = &mp_profile_editor_choice_highlight;
        width = layout->width;
        height = layout->height;
        offsetX = layout->offsetX;
        offsetY = layout->offsetY;
        borderX = layout->borderX;
        borderY = layout->borderY;
        break;
    case 7:
        layout = &mp_profile_editor_text_highlight;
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
    mp_menu_highlight_set(screen, 3, 3, 3, x + offsetX, y + offsetY, width, height, borderX, borderY);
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

extern s32 mp_memcard_block[];
extern s32 mp_profile_editor_state;
__asm__(".extern D_L39_00247914, 16");
extern s32 *mp_menu_manager;
extern u8 mp_profile_editor_empty_string[];
s32 level_sound_play_now(s32, s32, s32);
s32 mp_menu_message_box(s32 *, s32, s32, s32, s32, f32);
extern s32 text_get(s32);
s32 mp_strlen(u8 *);
void mp_menu_select_item(void *, s32, s32);
s32 mp_profile_editor_highlight(void *);
extern void save_slot_screen_set_mode(s32);

/* mp_profile_editor_validate: (screen) Check storage, name and optional password. Return 1 when
 * ready to save or 0 after prompting for corrections. */
s32 mp_profile_editor_validate(ProfileEditorNameFieldData *screen) {
    s32 result = 0;
    u8 *name;
    u8 *password;
    s32 usePassword;
    s32 caption;

    if (mp_memcard_block[2] != 2) {
        s32 *manager;
        level_sound_play_now(5, 0, 0);
        manager = mp_menu_manager;
        mp_menu_message_box(manager, text_get(0x19E), 0, 4, 0, 0.0f);
    } else {
        name = screen->nameField->methods->getEditText(screen->nameField);
        password = screen->passwordField->methods->getEditText(screen->passwordField);
        usePassword = screen->passwordToggle->methods->isChecked(screen->passwordToggle);
        if (mp_strlen(name) == 0) {
            mp_menu_select_item(screen, 0, 0);
            mp_profile_editor_highlight(screen);
            caption = text_get(0x1B9D);
            mp_menu_message_box(mp_menu_manager, (s32)mp_profile_editor_empty_string, caption, 4, 0, 0.0f);
            screen->nameField->methods->handleInput(screen->nameField, 7);
        } else if (usePassword != 0 && mp_strlen(password) == 0) {
            mp_menu_select_item(screen, 3, 0);
            mp_profile_editor_highlight(screen);
            caption = text_get(0x1B9E);
            mp_menu_message_box(mp_menu_manager, (s32)mp_profile_editor_empty_string, caption, 4, 0, 0.0f);
            screen->passwordField->methods->handleInput(screen->passwordField, 7);
        } else {
            result = 1;
            level_sound_play_now(4, 0, 0);
            mp_profile_editor_state = 6;
            save_slot_screen_set_mode(10);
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

extern void mp_controls_bind(s32, void *);
s32 level_sound_play_now(s32, s32, s32);
__asm__(".extern D_L39_00247914, 16");
extern s32 *mp_menu_manager;
extern u8 mp_profile_working_copy[];
extern s32 mp_edited_profile_index;

/* mp_profile_editor_activate: (screen) Open Controls and Camera or the password field for the
 * selected option. Return 0. */
s32 mp_profile_editor_activate(ProfileEditorScreen14 *screen) {
    switch (screen->focus) {
    case 1:
        mp_controls_bind(mp_menu_manager[0x10C / 4], mp_profile_working_copy + mp_edited_profile_index * 0x1F0);
        level_sound_play_now(4, 0, 0);
        mp_menu_manager[0x284 / 4] = 0x2A;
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
extern s32 *mp_menu_manager;
extern s32 mp_profile_editor_state;
s32 level_sound_play_now(s32, s32, s32);
extern s32 text_get(s32);
s32 mp_menu_message_box(s32 *, s32, s32, s32, s32, f32);

/* mp_profile_editor_confirm_cancel: Ask to discard edits and schedule a return to Profiles on
 * Yes. Return 1 to consume Back. */
s32 mp_profile_editor_confirm_cancel(void) {
    level_sound_play_now(0x17, 0, 0);
    if (mp_menu_message_box(mp_menu_manager, 0, text_get(0x1CAA), 3, 0, 0.0f) == 1) {
        mp_profile_editor_state = 7;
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

extern s32 mp_memcard_block[];
extern s32 mp_edited_profile_index;
extern s32 D_001DDA48_sda;
extern s32 mp_profile_editor_state;
extern u8 *mp_active_pad;
extern u8 mp_profile_working_copy[];
extern void mp_profile_editor_check_unlock(void *);
extern void mp_profile_editor_refresh(void *);
extern s32 mp_menu_input(void *, s32);
s32 level_sound_play_now(s32, s32, s32);
extern s32 mp_profile_editor_activate(ProfileEditorScreen14 *);
extern s32 mp_profile_editor_validate(ProfileEditorNameFieldData *);
extern s32 mp_profile_editor_confirm_cancel(void);
extern s32 mp_profile_editor_highlight(void *);

/* mp_profile_editor_edit: (screen, eventPtr) Handle changes in edit state, skipping locked
 * skins and checking save or cancel actions. Return whether the event was handled. */
s32 mp_profile_editor_edit(ProfileEditorScreen17 *screen, s32 *eventPtr) {
    ProfileEditorWidget15 *skinItem;
    s32 handled;
    s32 event;
    s32 skin;
    s32 nextSkin;

    if ((D_001DDA48_sda != 0 && mp_memcard_block[2] == 2) || (mp_memcard_block[2] == 2 && mp_memcard_block[4] != 0)) {
        D_001DDA48_sda = 0;
        mp_profile_editor_state = 7;
        return 1;
    }
    if (mp_edited_profile_index != -1 && (*(s32 *)(mp_active_pad + 0x1A0) & 1)) {
        mp_profile_editor_check_unlock(screen);
        mp_profile_editor_refresh(screen);
        return 1;
    }
    if (screen->skin21Progress != -2) screen->skin21Progress = 0;
    if (screen->skin18Progress != -2) screen->skin18Progress = 0;
    if (mp_edited_profile_index != -1) {
        if (mp_profile_working_copy[mp_edited_profile_index * 0x1F0 + 0x50] & 0x80) screen->skin21Progress = -2;
        if (mp_profile_working_copy[mp_edited_profile_index * 0x1F0 + 0x50] & 0x40) screen->skin18Progress = -2;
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
            mp_profile_editor_refresh(screen);
            return 1;
        }
    }
    mp_profile_editor_refresh(screen);
    handled = mp_menu_input(screen, *eventPtr);
    nextSkin = screen->focus;
    if (nextSkin == 7) {
        skinItem = screen->slider;
        handled = skinItem->methods->handleInput(skinItem, *eventPtr);
        if (*eventPtr == nextSkin || *eventPtr == 3 || *eventPtr == 4) {
            level_sound_play_now(3, 0, 0);
        }
    }
    switch (*eventPtr) {
    case 7:
        if (((s32 (*)(void *))mp_profile_editor_activate)(screen)) return 1;
        break;
    case 6:
        if (((s32 (*)(void *))mp_profile_editor_validate)(screen)) return 1;
        handled = 1;
        break;
    case 5:
        if (((s32 (*)(void *))mp_profile_editor_confirm_cancel)(screen)) return 1;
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
    if (mp_profile_editor_highlight(screen)) return 1;
    return handled != 0;
}
/* localdecomp:end func_L39_006B7958 */
