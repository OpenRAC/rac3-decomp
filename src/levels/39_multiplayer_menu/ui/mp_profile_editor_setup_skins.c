#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_profile_editor_setup_skins.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"

/* localdecomp:start func_L39_006B8458 */
extern s32 text_get(s32);
extern void mp_profile_editor_transfer(struct MpProfileEditorScreen *, s32);
extern s32 mp_profile_skin_name_ids[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ u8 *unk_60;
} MpProfileEditorSetupSkinsSelector;


/* Install 22 choices on the skin selector and load the current profile. */
void mp_profile_editor_setup_skins(struct MpProfileEditorScreen *screen) {
    s32 names[32];
    s32 *source;
    s32 *destination;
    s32 i;
    MpProfileEditorSetupSkinsSelector *selector;
    void (*setChoices)(void *, s32, void *);

    source = mp_profile_skin_name_ids;
    destination = names;
    screen->unk_2AC = 0;
    i = 0x15;
    do {
        i--;
        *destination = text_get(*source);
        source++;
        destination++;
    } while (i >= 0);

    selector = screen->selector;
    setChoices = *(void (**)(void *, s32, void *))(selector->unk_60 + 0x6C);
    setChoices(selector, 0x16, names);
    mp_profile_editor_transfer(screen, 0);
}
/* localdecomp:end func_L39_006B8458 */

/* localdecomp:start func_L39_006B84E8 */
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

/* Synchronize edits, preview the chosen skin and update the save prompt and password control. */
void mp_profile_editor_refresh(struct MpProfileEditorScreen *screen) {
    u8 label[32];
    struct MpWidget *item;
    s32 caption;

    item = screen->selector;
    mp_team_skin_preview = (*(s32 (**)(void *))(*(u8 **)&item->vtable + 0x8C))(item);
    mp_profile_editor_transfer(screen, 1);
    if (mp_memcmp(mp_profile_working_copy + mp_edited_profile_index * 0x1F0, mp_player_profiles + mp_edited_profile_index * 0x1F0, 0x1F0)) {
        mp_sprintf(label, mp_string_format_s, text_get(0x1256));
        screen->unk_2A8 = 1;
    } else {
        mp_sprintf(label, mp_string_format_s, text_get(0x100));
        screen->unk_2A8 = 1;
    }
    caption = text_get(0x1CAB);
    if (mp_first_card_type[0] != 2) {
        mp_menu_footer_centre_set(screen, caption, 0x80404040, 1.0f, 1.0f);
    } else {
        mp_menu_footer_centre_set(screen, caption, 0x706EC8FF, 1.0f, 1.0f);
    }
    mp_menu_set_footer_right(screen, text_get(0x100));
    item = screen->item_110;
    (*(void (**)(void *, s32, s32))(*(u8 **)&item->vtable + 0x1C))(item, 3, 0);
    item = screen->item_118;
    if ((*(s32 (**)(void *))(*(u8 **)&item->vtable + 0x64))(item) != 0) {
        item = screen->item_11C;
        (*(void (**)(void *, s32, s32))(*(u8 **)&item->vtable + 0x1C))(item, 3, 0);
    } else {
        item = screen->item_11C;
        (*(void (**)(void *, s32, s32))(*(u8 **)&item->vtable + 0x1C))(item, 2, 0);
    }
    mp_profile_editor_set_preview_clip(1, 0x123, 0x1CC, 0, 0x1A0);
    item = screen->item_134;
    (*(void (**)(void *, u32))(*(u8 **)&item->vtable + 0x50))(item, 0x80CCCCCC);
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
typedef struct ProfileEditorLayout {
    f32 x, y, width, height;
    f32 spacing;
    f32 dy;
} ProfileEditorLayout;
extern ProfileEditorPanel mp_profile_editor_panel_rect_0;
extern struct MpProfileEditorRowBars mp_profile_editor_row_bars;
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
/* Set up the preview and position the editor's controls from the layout tables. */
void mp_profile_editor_layout(ProfileEditorScreen *screen) {
    s32 i;
    f32 y;
    mp_menu_scroll_arrow_set(screen, 0, mp_profile_editor_panel_rect_0.x, mp_profile_editor_panel_rect_0.y, mp_profile_editor_panel_rect_0.width, mp_profile_editor_panel_rect_0.height, mp_profile_editor_panel_rect_0.color);
    mp_menu_row_bars_set(screen, 0, mp_profile_editor_row_bars.count, mp_profile_editor_row_bars.x, mp_profile_editor_row_bars.y, mp_profile_editor_row_bars.w, mp_profile_editor_row_bars.height, mp_profile_editor_row_bars.color);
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

extern s32 D_001DDA4C_sda;
extern u8 *mp_strcpy(u8 *, u8 *);

/*
 * Load fields from the working profile when save is zero. Otherwise write widget values back to
 * it.
 */
void mp_profile_editor_transfer(struct MpProfileEditorScreen *screen, s32 save) {
    ProfileEditorSkinData *profile;
    struct MpWidget *item;
    s32 record;

    if (save == 0) {
        profile = &((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index];
        item = screen->item_110;
        ((void (*)(void *, u8 *))((struct MpProfileEditorTransferRecord *)item->vtable)->unk_B8)(item, profile->name);
        item = screen->item_11C;
        ((void (*)(void *, u8 *))((struct MpProfileEditorTransferRecord *)item->vtable)->unk_B8)(item, profile->password);
        item = screen->item_118;
        ((void (*)(void *, s32))((struct MpProfileEditorTransferRecord *)item->vtable)->unk_60)(item, profile->flags & 1);
        item = screen->item_120;
        ((void (*)(void *, s32))((struct MpProfileEditorTransferRecord *)item->vtable)->unk_88)(item, profile->choice);
        item = screen->item_124;
        ((void (*)(void *, s32))((struct MpProfileEditorTransferRecord *)item->vtable)->unk_60)(item, profile->disableOption == 0);
        item = screen->selector;
        ((void (*)(void *, s32))((struct MpProfileEditorTransferRecord *)item->vtable)->unk_88)(item, profile->skin);
        item = screen->item_138;
        ((void (*)(void *, s32))((struct MpProfileEditorTransferRecord *)item->vtable)->unk_A8)(item, profile->slider);
        item = screen->item_130;
        ((void (*)(void *, s32))((struct MpProfileEditorTransferRecord *)item->vtable)->unk_88)(item, profile->secondary);
        D_001DDA4C_sda = profile->previewMode;
    } else {
        item = screen->item_110;
        mp_strcpy(((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index].name, ((u8 *(*)(void *))((struct MpProfileEditorTransferRecord *)item->vtable)->unk_C4)(item));
        item = screen->item_11C;
        mp_strcpy(((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index].password, ((u8 *(*)(void *))((struct MpProfileEditorTransferRecord *)item->vtable)->unk_C4)(item));
        item = screen->item_118;
        if (((s32 (*)(void *))((struct MpProfileEditorTransferRecord *)item->vtable)->unk_64)(item)) {
            ((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index].flags |= 1;
        } else {
            ((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index].flags &= ~1;
        }
        item = screen->item_120;
        ((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index].choice = ((s32 (*)(void *))((struct MpProfileEditorTransferRecord *)item->vtable)->unk_8C)(item);
        item = screen->item_124;
        ((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index].disableOption = ((s32 (*)(void *))((struct MpProfileEditorTransferRecord *)item->vtable)->unk_64)(item) ^ 1;
        item = screen->selector;
        record = ((s32 (*)(void *))((struct MpProfileEditorTransferRecord *)item->vtable)->unk_8C)(item);
        ((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index].skin = record;
        ((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index].previewMode = D_001DDA4C_sda;
        item = screen->item_138;
        ((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index].slider = ((s32 (*)(void *))((struct MpProfileEditorTransferRecord *)item->vtable)->unk_AC)(item);
        item = screen->item_130;
        ((ProfileEditorSkinData *)mp_profile_working_copy)[mp_edited_profile_index].secondary = ((s32 (*)(void *))((struct MpProfileEditorTransferRecord *)item->vtable)->unk_8C)(item);
    }
}
/* localdecomp:end func_L39_006B8AC8 */

/* localdecomp:start func_L39_006B8D48 */
/* Return the face button mask associated with a four-bit value. */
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
extern u8 mp_profile_working_copy_name[];
extern s32 mp_strlen(u8 *);
__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_L39_00241164, 16");
__asm__(".extern D_L39_00247914_6B8D88, 16");
extern struct MpLobbyContext *mp_lobby_context;
extern struct Pad *mp_active_pad;
extern void *mp_menu_manager;
extern u8 mp_profile_editor_empty_string[];
extern void mp_news_uppercase(void *, u8 *);
extern s32 mp_menu_message_box(void *, s32, void *, s32, s32, f32);

/*
 * Check the two skin unlock sequences and enable the corresponding skin when all eight inputs
 * match.
 */
void mp_profile_editor_check_unlock(struct MpProfileEditorCheckUnlockScreen *screen) {
    u8 name[32];
    s32 length;
    s32 i;
    u32 sequence;
    u32 mixed;
    s32 shift;
    u32 mask;
    s32 expected;
    u32 pressed;
    MpProfileEditorSetupSkinsSelector *selector;
    u8 *profile;
    void *manager;

    length = mp_strlen(mp_profile_working_copy_name + mp_edited_profile_index * 0x1F0);
    if (length == 0) {
        return;
    }
    mp_strcpy(name, mp_profile_working_copy_name + mp_edited_profile_index * 0x1F0);
    mp_news_uppercase(mp_lobby_context->news, name);
    sequence = 0;
    for (i = 0; i < length; i++) {
        sequence += name[i] * (i + 1);
    }
    mixed = sequence * 0xE1234567;
    sequence = sequence * 0xE76B492C;
    if (screen->counter >= 0) {
        shift = screen->counter * 4;
        mask = 0xF << shift;
        expected = ((s32 (*)(void *, u32, s32))mp_profile_editor_button_for_digit)(screen, (sequence & mask) >> shift, 0);
        /* Test newly pressed buttons so a held direction counts only once. */
        pressed = mp_active_pad->menu_pressed;
        if (pressed & expected) {
            if (++screen->counter == 8) {
                manager = mp_menu_manager;
                mp_menu_message_box(manager, text_get(0x1A5E), mp_profile_editor_empty_string, 4, 0, 0.0f);
                profile = mp_profile_working_copy + mp_edited_profile_index * 0x1F0;
                profile[0x50] |= 0x80;
                selector = screen->selector;
                (*(void (**)(void *, s32))(selector->unk_60 + 0x88))(selector, 0x15);
                screen->counter = -2;
            }
        } else if (pressed & 0xF000) {
            screen->counter = -1;
        }
    }
    if (screen->counter2 >= 0) {
        shift = screen->counter2 * 4;
        mask = 0xF << shift;
        expected = ((s32 (*)(void *, u32, s32))mp_profile_editor_button_for_digit)(screen, (mixed & mask) >> shift, 0);
        pressed = mp_active_pad->menu_pressed;
        if (pressed & expected) {
            if (++screen->counter2 == 8) {
                manager = mp_menu_manager;
                mp_menu_message_box(manager, text_get(0x1A5D), mp_profile_editor_empty_string, 4, 0, 0.0f);
                profile = mp_profile_working_copy + mp_edited_profile_index * 0x1F0;
                profile[0x50] |= 0x40;
                selector = screen->selector;
                (*(void (**)(void *, s32))(selector->unk_60 + 0x88))(selector, 0x12);
                screen->counter2 = -2;
            }
        } else if (pressed & 0xF000) {
            screen->counter2 = -1;
        }
    }
}
/* localdecomp:end func_L39_006B8D88 */

LINKER_REMNANT("asm/levels", func_L39_006B9000);
