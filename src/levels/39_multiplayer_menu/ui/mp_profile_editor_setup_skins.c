#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_profile_editor_setup_skins.h"

/* localdecomp:start func_L39_006B8458 */
extern s32 text_get(s32);
extern void mp_profile_editor_transfer(void *, s32);
extern s32 mp_profile_skin_name_ids[];

/* mp_profile_editor_setup_skins: (screen) Install 22 choices on the skin selector and load the
 * current profile. */
void mp_profile_editor_setup_skins(void *screen) {
    s32 names[32];
    s32 *source;
    s32 *destination;
    s32 i;
    void *selector;
    void (*setChoices)(void *, s32, void *);

    source = mp_profile_skin_name_ids;
    destination = names;
    *(s32 *)((u8 *)screen + 0x2AC) = 0;
    i = 0x15;
    do {
        i--;
        *destination = text_get(*source);
        source++;
        destination++;
    } while (i >= 0);

    selector = *(void **)((u8 *)screen + 0x128);
    setChoices = *(void (**)(void *, s32, void *))(*(u8 **)((u8 *)selector + 0x60) + 0x6C);
    setChoices(selector, 0x16, names);
    mp_profile_editor_transfer(screen, 0);
}
/* localdecomp:end func_L39_006B8458 */

/* localdecomp:start func_L39_006B84E8 */
extern s32 text_get(s32);
extern void mp_profile_editor_transfer(void *, s32);
extern s32 mp_memcmp(void *, void *, s32);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern void mp_menu_footer_centre_set(void *, s32, u32, f32, f32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_profile_editor_set_preview_clip(s32, s32, s32, s32, s32);
extern s32 mp_team_skin_preview;
extern s32 mp_edited_profile_index;
extern u8 mp_profile_working_copy[];
extern u8 mp_player_profiles[];
extern u8 mp_string_format_s[];
extern s32 mp_first_card_type[];

/* mp_profile_editor_refresh: (screen) Synchronize edits, preview the chosen skin and update the
 * save prompt and password control. */
void mp_profile_editor_refresh(void *screen) {
    u8 label[32];
    void *item;
    s32 caption;

    item = *(void **)((u8 *)screen + 0x128);
    mp_team_skin_preview = (*(s32 (**)(void *))(*(u8 **)((u8 *)item + 0x60) + 0x8C))(item);
    mp_profile_editor_transfer(screen, 1);
    if (mp_memcmp(mp_profile_working_copy + mp_edited_profile_index * 0x1F0, mp_player_profiles + mp_edited_profile_index * 0x1F0, 0x1F0)) {
        mp_sprintf(label, mp_string_format_s, text_get(0x1256));
        *(s32 *)((u8 *)screen + 0x2A8) = 1;
    } else {
        mp_sprintf(label, mp_string_format_s, text_get(0x100));
        *(s32 *)((u8 *)screen + 0x2A8) = 1;
    }
    caption = text_get(0x1CAB);
    if (mp_first_card_type[0] != 2) {
        mp_menu_footer_centre_set(screen, caption, 0x80404040, 1.0f, 1.0f);
    } else {
        mp_menu_footer_centre_set(screen, caption, 0x706EC8FF, 1.0f, 1.0f);
    }
    mp_menu_set_footer_right(screen, text_get(0x100));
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
    mp_profile_editor_set_preview_clip(1, 0x123, 0x1CC, 0, 0x1A0);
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
extern ProfileEditorPanel mp_profile_editor_panel_rect_0;
extern ProfileEditorBars mp_profile_editor_row_bars;
extern ProfileEditorLayout mp_profile_editor_field_layout;
extern ProfileEditorLayout mp_profile_editor_slider_layout;
extern ProfileEditorPanel mp_profile_editor_panel_rect_1;
extern u8 mp_profile_editor_preview_position[];
extern ProfileEditorPanel mp_profile_editor_panel_rect_2;
extern ProfileEditorLayout mp_profile_editor_choice_rect;
extern ProfileEditorLayout mp_profile_editor_status_rect;
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, s32);
extern void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, s32);
extern void mp_profile_editor_set_preview_position(void *);
/* mp_profile_editor_layout: (screen) Set up the preview and position the editor's controls from
 * the layout tables. */
void mp_profile_editor_layout(ProfileEditorScreen *screen) {
    s32 i;
    f32 y;
    mp_menu_scroll_arrow_set(screen, 0, mp_profile_editor_panel_rect_0.x, mp_profile_editor_panel_rect_0.y, mp_profile_editor_panel_rect_0.width, mp_profile_editor_panel_rect_0.height, mp_profile_editor_panel_rect_0.color);
    mp_menu_row_bars_set(screen, 0, mp_profile_editor_row_bars.count, mp_profile_editor_row_bars.x, mp_profile_editor_row_bars.y, mp_profile_editor_row_bars.width, mp_profile_editor_row_bars.height, mp_profile_editor_row_bars.color);
    y = mp_profile_editor_field_layout.y;
    for (i = 0; i < 7; i++) {
        if (i == 1) {
            ((void (*)(void *, s32, s32))screen->items[1]->methods[0x48 / 4])(screen->items[1], 1, 3);
            ((void (*)(void *, f32, f32))screen->items[1]->methods[0x28 / 4])(screen->items[1], mp_profile_editor_field_layout.x, y);
            ((void (*)(void *, f32, f32))screen->items[1]->methods[0x2C / 4])(screen->items[1], mp_profile_editor_field_layout.width, mp_profile_editor_field_layout.height);
            ((void (*)(void *, s32, s32))screen->items[1]->methods[0x4C / 4])(screen->items[1], 0x40, 1);
            ((void (*)(void *, s32))screen->items[1]->methods[0x40 / 4])(screen->items[1], 1);
        } else {
            ((void (*)(void *, f32, f32))screen->items[i]->methods[0x28 / 4])(screen->items[i], mp_profile_editor_field_layout.x, y);
            ((void (*)(void *, f32, f32))screen->items[i]->methods[0x2C / 4])(screen->items[i], mp_profile_editor_field_layout.width, mp_profile_editor_field_layout.height);
            ((void (*)(void *, s32))screen->items[i]->methods[0x40 / 4])(screen->items[i], 1);
            ((void (*)(void *, s32, s32))screen->items[i]->methods[0x4C / 4])(screen->items[i], 0x40, 1);
        }
        y += mp_profile_editor_field_layout.dy;
    }
    ((void (*)(void *, f32, f32))screen->items[10]->methods[0x28 / 4])(screen->items[10], mp_profile_editor_slider_layout.x, mp_profile_editor_slider_layout.y);
    ((void (*)(void *, f32, f32))screen->items[10]->methods[0x2C / 4])(screen->items[10], mp_profile_editor_slider_layout.width, mp_profile_editor_slider_layout.height);
    ((void (*)(void *, s32, s32))screen->items[10]->methods[0x4C / 4])(screen->items[10], 0x40, 1);
    ((void (*)(void *, s32))screen->items[10]->methods[0x40 / 4])(screen->items[10], 1);
    ((void (*)(void *, s32, s32))screen->items[10]->methods[0x1C / 4])(screen->items[10], 1, 0);
    ((void (*)(void *, f32, f32))screen->items[7]->methods[0x28 / 4])(screen->items[7], mp_profile_editor_field_layout.x, y);
    ((void (*)(void *, f32, f32))screen->items[7]->methods[0x2C / 4])(screen->items[7], mp_profile_editor_field_layout.width, mp_profile_editor_field_layout.height);
    ((void (*)(void *, s32))screen->items[7]->methods[0x40 / 4])(screen->items[7], 1);
    ((void (*)(void *, s32, s32))screen->items[7]->methods[0x4C / 4])(screen->items[7], 0x40, 1);
    ((void (*)(void *, s32, s32))screen->items[7]->methods[0x1C / 4])(screen->items[7], 3, 0);
    mp_menu_scroll_arrow_set(screen, 1, mp_profile_editor_panel_rect_1.x, mp_profile_editor_panel_rect_1.y, mp_profile_editor_panel_rect_1.width, mp_profile_editor_panel_rect_1.height, mp_profile_editor_panel_rect_1.color);
    mp_profile_editor_set_preview_position(mp_profile_editor_preview_position);
    mp_menu_scroll_arrow_set(screen, 2, mp_profile_editor_panel_rect_2.x, mp_profile_editor_panel_rect_2.y, mp_profile_editor_panel_rect_2.width, mp_profile_editor_panel_rect_2.height, mp_profile_editor_panel_rect_2.color);
    ((void (*)(void *, f32, f32))screen->items[8]->methods[0x28 / 4])(screen->items[8], mp_profile_editor_choice_rect.x, mp_profile_editor_choice_rect.y);
    ((void (*)(void *, f32, f32))screen->items[8]->methods[0x2C / 4])(screen->items[8], mp_profile_editor_choice_rect.width, mp_profile_editor_choice_rect.height);
    ((void (*)(void *, s32, s32))screen->items[8]->methods[0x4C / 4])(screen->items[8], 0x40, 1);
    ((void (*)(void *, s32, s32))screen->items[8]->methods[0x48 / 4])(screen->items[8], 3, 3);
    ((void (*)(void *, s32))screen->items[8]->methods[0x40 / 4])(screen->items[8], 1);
    ((void (*)(void *, s32, s32))screen->items[9]->methods[0x48 / 4])(screen->items[9], 3, 3);
    ((void (*)(void *, f32, f32))screen->items[9]->methods[0x28 / 4])(screen->items[9], mp_profile_editor_status_rect.x, mp_profile_editor_status_rect.y);
    ((void (*)(void *, f32, f32))screen->items[9]->methods[0x2C / 4])(screen->items[9], mp_profile_editor_status_rect.width, mp_profile_editor_status_rect.height);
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

extern u8 mp_profile_working_copy[];
extern s32 mp_edited_profile_index;
extern s32 D_001DDA4C_sda;
extern u8 *mp_strcpy(u8 *, u8 *);

/* mp_profile_editor_transfer: (screen, save) Load fields from the working profile when save is
 * zero. Otherwise write widget values back to it. */
void mp_profile_editor_transfer(void *screen, s32 save) {
    ProfileEditorSkinData *profile;
    void *item;
    s32 record;

    if (save == 0) {
        profile = &((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index];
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
        mp_strcpy(((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index].name, ((u8 *(*)(void *))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0xC4))(item));
        item = *(void **)((u8 *)screen + 0x11C);
        mp_strcpy(((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index].password, ((u8 *(*)(void *))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0xC4))(item));
        item = *(void **)((u8 *)screen + 0x118);
        if (((s32 (*)(void *))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0x64))(item)) {
            ((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index].flags |= 1;
        } else {
            ((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index].flags &= ~1;
        }
        item = *(void **)((u8 *)screen + 0x120);
        ((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index].choice = ((s32 (*)(void *))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0x8C))(item);
        item = *(void **)((u8 *)screen + 0x124);
        ((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index].disableOption = ((s32 (*)(void *))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0x64))(item) ^ 1;
        item = *(void **)((u8 *)screen + 0x128);
        record = ((s32 (*)(void *))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0x8C))(item);
        ((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index].skin = record;
        ((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index].previewMode = D_001DDA4C_sda;
        item = *(void **)((u8 *)screen + 0x138);
        ((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index].slider = ((s32 (*)(void *))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0xAC))(item);
        item = *(void **)((u8 *)screen + 0x130);
        ((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index].secondary = ((s32 (*)(void *))*(void **)(*(u8 **)((u8 *)item + 0x60) + 0x8C))(item);
    }
}
/* localdecomp:end func_L39_006B8AC8 */

/* localdecomp:start func_L39_006B8D48 */
/* mp_profile_editor_button_for_digit: (unused, digit) Return the face button mask associated
 * with a four-bit value. */
s32 mp_profile_editor_button_for_digit(void *unused, u32 digit) {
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
extern s32 mp_profile_editor_button_for_digit(void *, u32);
__asm__(".extern D_001DDA44_sda, 4");
extern s32 mp_edited_profile_index;
extern u8 mp_profile_working_copy[];
extern u8 mp_profile_working_copy_name[];
extern s32 mp_strlen(u8 *);
extern u8 *mp_strcpy(u8 *, u8 *);
__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_L39_00241164, 16");
__asm__(".extern D_L39_00247914_6B8D88, 16");
extern u8 *mp_lobby_context;
extern u8 *mp_active_pad;
extern void *mp_menu_manager;
extern u8 mp_profile_editor_empty_string[];
extern void mp_news_uppercase(void *, u8 *);
extern s32 text_get(s32);
extern s32 mp_menu_message_box(void *, s32, void *, s32, s32, f32);

/* mp_profile_editor_check_unlock: (screen) Check the two skin unlock sequences and enable the
 * corresponding skin when all eight inputs match. */
void mp_profile_editor_check_unlock(void *screen) {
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

    length = mp_strlen(mp_profile_working_copy_name + mp_edited_profile_index * 0x1F0);
    if (length == 0) {
        return;
    }
    mp_strcpy(name, mp_profile_working_copy_name + mp_edited_profile_index * 0x1F0);
    mp_news_uppercase(*(void **)(mp_lobby_context + 0x54), name);
    sequence = 0;
    for (i = 0; i < length; i++) {
        sequence += name[i] * (i + 1);
    }
    mixed = sequence * 0xE1234567;
    sequence = sequence * 0xE76B492C;
    if (*(s32 *)((u8 *)screen + 0x2B4) >= 0) {
        shift = *(s32 *)((u8 *)screen + 0x2B4) * 4;
        mask = 0xF << shift;
        expected = ((s32 (*)(void *, u32, s32))mp_profile_editor_button_for_digit)(screen, (sequence & mask) >> shift, 0);
        /* Test newly pressed buttons so a held direction counts only once. */
        pressed = *(u32 *)(mp_active_pad + 0x1C4);
        if (pressed & expected) {
            if (++*(s32 *)((u8 *)screen + 0x2B4) == 8) {
                manager = mp_menu_manager;
                mp_menu_message_box(manager, text_get(0x1A5E), mp_profile_editor_empty_string, 4, 0, 0.0f);
                profile = mp_profile_working_copy + mp_edited_profile_index * 0x1F0;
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
        expected = ((s32 (*)(void *, u32, s32))mp_profile_editor_button_for_digit)(screen, (mixed & mask) >> shift, 0);
        pressed = *(u32 *)(mp_active_pad + 0x1C4);
        if (pressed & expected) {
            if (++*(s32 *)((u8 *)screen + 0x2B8) == 8) {
                manager = mp_menu_manager;
                mp_menu_message_box(manager, text_get(0x1A5D), mp_profile_editor_empty_string, 4, 0, 0.0f);
                profile = mp_profile_working_copy + mp_edited_profile_index * 0x1F0;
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
