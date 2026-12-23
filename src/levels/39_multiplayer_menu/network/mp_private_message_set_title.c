#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006B6A80 */
typedef struct PrivateMessageWidget PrivateMessageWidget;
typedef struct PrivateMessageWidgetMethods {
    char _p0[0x24];
    void (*setText)(PrivateMessageWidget *arg0);
} PrivateMessageWidgetMethods;
struct PrivateMessageWidget {
    char _p0[0x60];
    PrivateMessageWidgetMethods *methods;
};
typedef struct PrivateMessageTitleData {
    char _p0[0x110];
    PrivateMessageWidget *title;
} PrivateMessageTitleData;

/* from rac4-decomp's func_L00_0071AB38 */
/* mp_private_message_set_title: (screen) Forward the title to the first widget. The caller
 * supplies it as an extra argument. */
void mp_private_message_set_title(PrivateMessageTitleData *screen) {
    PrivateMessageWidget *heading = screen->title;
    heading->methods->setText(heading);
}
/* localdecomp:end func_L39_006B6A80 */

/* localdecomp:start func_L39_006B6AA8 */
typedef struct PrivateMessageWidget5 PrivateMessageWidget5;
typedef struct PrivateMessageWidgetMethods4 {
    char _p0[0xB8];
    void (*setEditText)(PrivateMessageWidget5 *arg0);
} PrivateMessageWidgetMethods4;
struct PrivateMessageWidget5 {
    char _p0[0x60];
    PrivateMessageWidgetMethods4 *methods;
};
typedef struct PrivateMessageMessageItemData {
    char _p0[0x114];
    PrivateMessageWidget5 *messageItem;
} PrivateMessageMessageItemData;

/* from rac4-decomp's func_L00_0071AB38 */
/* mp_private_message_set_text: (screen) Pass the caller's extra text argument to the message
 * widget. */
void mp_private_message_set_text(PrivateMessageMessageItemData *screen) {
    PrivateMessageWidget5 *message = screen->messageItem;
    message->methods->setEditText(message);
}
/* localdecomp:end func_L39_006B6AA8 */

/* localdecomp:start func_L39_006B6AD0 */
/* mp_private_message_buffer: (screen) Return the address of the editable message at +0x2A8. */
s32 mp_private_message_buffer(s32 screen) {
    return screen + 0x2A8;
}
/* localdecomp:end func_L39_006B6AD0 */

/* localdecomp:start func_L39_006B6AD8 */
typedef struct PrivateMessageWidgetMethods7 {
    char _p0[0x1C];
    s32 (*setState)(void *, s32, s32);
} PrivateMessageWidgetMethods7;
typedef struct PrivateMessageWidget8 {
    char _p0[0x60];
    PrivateMessageWidgetMethods7 *methods;
} PrivateMessageWidget8;
typedef struct PrivateMessageComposeData {
    char _p0[0x118];
    PrivateMessageWidget8 *compose;
    PrivateMessageWidget8 *accept;
    PrivateMessageWidget8 *alternate;
    PrivateMessageWidget8 *lastAction;
    char _p1[0x1F4];
    s32 buttonCount;
} PrivateMessageComposeData;

/* mp_private_message_set_buttons: (screen, mask) Show the actions selected by bits 0, 2, 3 and
 * 4 and count them for Back handling. */
void mp_private_message_set_buttons(PrivateMessageComposeData *screen, s32 mask) {
    screen->buttonCount = ((mask >> 4) & 1) + (((mask >> 3) & 1) + (((mask >> 2) & 1) + (mask & 1)));
    screen->accept->methods->setState(screen->accept, (mask & 1) ? 3 : 0, 0);
    screen->compose->methods->setState(screen->compose, (mask & 4) ? 3 : 0, 0);
    screen->alternate->methods->setState(screen->alternate, (mask & 8) ? 3 : 0, 0);
    screen->lastAction->methods->setState(screen->lastAction, (mask & 0x10) ? 3 : 0, 0);
}
/* localdecomp:end func_L39_006B6AD8 */

/* localdecomp:start func_L39_006B6BC0 */
/* mp_private_message_result: (screen) Return the action bit chosen in the modal popup. */
s32 mp_private_message_result(void *screen) {
    return (*(s32 *)((u8 *)screen + 0x318));
}
/* localdecomp:end func_L39_006B6BC0 */

LINKER_REMNANT("asm/levels", func_L39_006B6BC8);

/* localdecomp:start func_L39_006B6BD0 */
void copy_memory_aligned(void *, void *, s32);
extern u8 mp_player_profiles[];
extern u8 mp_profile_working_copy[];

/* mp_profile_editor_commit: Copy the eight edited profiles to the live array before saving. */
void mp_profile_editor_commit(void) {
    /* Each of the eight profile slots occupies 0x1F0 bytes. */
    copy_memory_aligned(mp_player_profiles, mp_profile_working_copy, 0xF80);
}
/* localdecomp:end func_L39_006B6BD0 */

/* localdecomp:start func_L39_006B6C00 */
void copy_memory_aligned(void *, void *, s32);
extern u8 mp_player_profiles[];
extern u8 mp_profile_working_copy[];

/* mp_profile_editor_snapshot: Copy all 0xF80 bytes of the live profiles into the editor's
 * working array. */
void mp_profile_editor_snapshot(void) {
    copy_memory_aligned(mp_profile_working_copy, mp_player_profiles, 0xF80);
}
/* localdecomp:end func_L39_006B6C00 */

/* localdecomp:start func_L39_006B6C30 */
extern s32 D_00241440;
__asm__(".extern D_00241440, 16");
extern u8 D_001DDA58_sda;

/* mp_profile_editor_save_complete: Mark the profile operation complete and request a return to
 * the menu. */
void mp_profile_editor_save_complete(void) {
    D_00241440 = 7;
    D_001DDA58_sda = 1;
}
/* localdecomp:end func_L39_006B6C30 */

/* localdecomp:start func_L39_006B6C48 */
extern u8 mp_profile_editor_blank_text __attribute__((section(".data")));
void *mp_memset(void *, s32, s32);
typedef struct { u8 axisTwo; u8 axisOne; s32 sensitivity; } ProfileEditorPreset;
typedef struct { u8 pad0[4]; ProfileEditorPreset presets[3]; u8 layout; u8 name; u8 pad1E[0x3D-0x1E]; u8 password; u8 pad3E[0x50-0x3E]; u8 flags; u8 pad51[0x171-0x51]; u8 toggle; s16 slider; } ProfileEditorRecord;
/* mp_profile_editor_defaults: (record) Initialize one new profile with empty credentials,
 * default camera presets and sensitivity 50. */
void mp_profile_editor_defaults(void *record) {
    ProfileEditorRecord *profile = record;
    mp_memset(profile, 0, 0x1F0);
    profile->name = mp_profile_editor_blank_text;
    profile->password = mp_profile_editor_blank_text;
    profile->layout = 0;
    profile->flags = 0;
    profile->presets[0].axisTwo = 1; profile->presets[0].axisOne = 1; profile->presets[0].sensitivity = 0x32;
    profile->presets[1].axisTwo = 1; profile->presets[1].axisOne = 1; profile->presets[1].sensitivity = 0x32;
    profile->presets[2].axisTwo = 1; profile->presets[2].axisOne = 1;
    profile->slider = 0x300;
    profile->toggle = 1;
    profile->presets[2].sensitivity = 0x32;
}
/* localdecomp:end func_L39_006B6C48 */

/* localdecomp:start func_L39_006B6CC8 */
typedef struct { s32 type; u8 pad04[0x34]; f32 x, y, width, height; } ProfileEditorItem;
typedef struct {
    ProfileEditorItem base;
    s32 pageId, itemCount;
    void *items[11];
    u8 pad7C[0x154];
} ProfileEditorPage;
typedef struct {
    ProfileEditorItem base;
    u8 initialText;
    u8 pad49[0xC7];
    s32 maxLength;
    u8 entryMode, editFlag, inputFlag;
    u8 pad117[9];
} ProfileEditorLabel;
typedef struct { ProfileEditorItem base; u8 pad48[8]; } ProfileEditorSmall;
typedef struct { char *first, *second, *third; } ProfileEditorFirstData;
typedef struct { char *first, *second; } ProfileEditorFirstData17;
typedef struct {
    ProfileEditorItem base;
    s32 choiceCount;
    void *choices;
    s32 selection;
    u8 pad54[0x1C];
} ProfileEditorChoice;
typedef struct {
    ProfileEditorItem base;
    s32 minimum, maximum, current, step;
    u8 pad58[8];
} ProfileEditorSlider;
typedef struct { ProfileEditorItem base; char text[80]; u8 pad98[8]; } ProfileEditorLabel20;
extern u8 mp_profile_editor_methods[];
extern u8 mp_profile_editor_blank_text __attribute__((section(".data")));
extern const f32 mp_profile_editor_field_layout[];
extern const f32 mp_profile_editor_choice_rect[];
extern const f32 mp_profile_editor_status_rect[];
extern void mp_menu_init(void *);
extern void mp_menu_item_init(void *, char *, f32, f32, f32, f32);
extern char *text_get(s32);
extern void mp_strncpy(void *, void *, s32);
extern void mp_menu_build_items(void *, void *);

/* base_006B6CC8: (item, text, x, y, width, height) Prepare the base item description. */
static __inline__ void base_006B6CC8(ProfileEditorItem *item, char *text, f32 x, f32 y, f32 width, f32 height) {
    item->type = 0;
    mp_menu_item_init(item, text, x, y, width, height);
}

/* large_006B6CC8: (item, text, x, y, width, height, mode, enabled) Prepare the edit field
 * description and return its address. */
static __inline__ ProfileEditorLabel *large_006B6CC8(ProfileEditorLabel *item, char *text, f32 x, f32 y, f32 width, f32 height, s32 mode, s32 enabled) {
    base_006B6CC8(&item->base, text, x, y, width, height);
    item->base.type = 8;
    item->initialText = 0;
    item->entryMode = mode;
    item->maxLength = 15;
    item->editFlag = enabled;
    item->inputFlag = 0;
    return item;
}
/* small_006B6CC8: (item, text, x, y, width, height) Prepare the label description and return
 * its address. */
static __inline__ ProfileEditorSmall *small_006B6CC8(ProfileEditorSmall *item, char *text, f32 x, f32 y, f32 width, f32 height) {
    base_006B6CC8(&item->base, text, x, y, width, height);
    item->base.type = 1;
    return item;
}
/* small2_006B6CC8: (item, text, x, y, width, height) Prepare the check box description and
 * return its address. */
static __inline__ ProfileEditorSmall *small2_006B6CC8(ProfileEditorSmall *item, char *text, f32 x, f32 y, f32 width, f32 height) {
    base_006B6CC8(&item->base, text, x, y, width, height);
    item->base.type = 2;
    return item;
}
/* select_006B6CC8: (item, text, x, y, width, height, count, options) Prepare the choice list
 * description and return its address. */
static __inline__ ProfileEditorChoice *select_006B6CC8(ProfileEditorChoice *item, char *text, f32 x, f32 y, f32 width, f32 height, s32 count, void *options) {
    base_006B6CC8(&item->base, text, x, y, width, height);
    item->base.type = 3;
    item->choiceCount = count;
    item->choices = options;
    item->selection = 0;
    return item;
}
/* select_empty_006B6CC8: (item, text, x, y, width, height) Prepare the choice list description
 * and return its address. */
static __inline__ ProfileEditorChoice *select_empty_006B6CC8(ProfileEditorChoice *item, char *text, f32 x, f32 y, f32 width, f32 height) {
    base_006B6CC8(&item->base, text, x, y, width, height);
    item->base.type = 3;
    item->choiceCount = 0;
    item->choices = 0;
    item->selection = 0;
    return item;
}
/* number_006B6CC8: (item, text, x, y, width, height, maximum, step) Prepare the slider
 * description and return its address. */
static __inline__ ProfileEditorSlider *number_006B6CC8(ProfileEditorSlider *item, char *text, f32 x, f32 y, f32 width, f32 height, s32 maximum, s32 step) {
    base_006B6CC8(&item->base, text, x, y, width, height);
    item->base.type = 10;
    item->minimum = 0;
    item->maximum = maximum;
    item->current = maximum;
    item->step = step;
    return item;
}
/* text_006B6CC8: (item, label, x, y, width, height, value) Prepare the text display description
 * and return its address. */
static __inline__ ProfileEditorLabel20 *text_006B6CC8(ProfileEditorLabel20 *item, char *label, f32 x, f32 y, f32 width, f32 height, char *value) {
    base_006B6CC8(&item->base, label, x, y, width, height);
    item->base.type = 7;
    if (value) {
        mp_strncpy(item->text, value, 79);
        item->text[79] = 0;
    } else item->text[0] = 0;
    return item;
}

/* root_006B6CC8: (item) Prepare the item description. */
static __inline__ void root_006B6CC8(ProfileEditorPage *item) {
    base_006B6CC8(&item->base, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    item->pageId = 46;
    item->base.x = 0.0f;
    item->base.y = 0.0f;
    item->base.width = 1.0f;
    item->base.height = 1.0f;
    item->itemCount = 11;
}

/* mp_profile_editor_init: (screen) Screen 29 (profile editor). Build the identity, camera, skin
 * and preference controls for the selected profile. Return the initialized screen. */
void *mp_profile_editor_init(u8 *screen) {
    ProfileEditorPage root;
    ProfileEditorLabel name;
    ProfileEditorSmall controls;
    ProfileEditorSmall usePassword;
    ProfileEditorLabel password;
    ProfileEditorFirstData options;
    f32 y;
    f32 step;
    s32 enabled = 1;

    mp_menu_init(screen);
    *(void **)(screen + 0x60) = mp_profile_editor_methods;
    *(void **)(screen + 0x2A4) = screen + 0x2C8;
    root_006B6CC8(&root);
    y = mp_profile_editor_field_layout[1];
    root.items[0] = large_006B6CC8(&name, text_get(0xF5C), mp_profile_editor_field_layout[0], y, mp_profile_editor_field_layout[2], mp_profile_editor_field_layout[3], 0, enabled);
    step = mp_profile_editor_field_layout[5];
    y += step;
    root.items[1] = small_006B6CC8(&controls, text_get(0x18C8), mp_profile_editor_field_layout[0], y, mp_profile_editor_field_layout[2], mp_profile_editor_field_layout[3]);
    y += step;
    root.items[2] = small2_006B6CC8(&usePassword, text_get(0x10CD), mp_profile_editor_field_layout[0], y, mp_profile_editor_field_layout[2], mp_profile_editor_field_layout[3]);
    y += step;
    root.items[3] = large_006B6CC8(&password, text_get(0xF5D), mp_profile_editor_field_layout[0], y, mp_profile_editor_field_layout[2], mp_profile_editor_field_layout[3], enabled, enabled);
    y += step;
    {
        ProfileEditorFirstData labels;

        labels.first = text_get(9);
        labels.second = text_get(0x10C2);
        labels.third = text_get(0x10CC);
        options = labels;
    }
    {
        ProfileEditorChoice choice;
        ProfileEditorSlider slider;
        ProfileEditorLabel20 action;

        root.items[4] = select_006B6CC8(&choice, text_get(0x10CB), mp_profile_editor_field_layout[0], y, 0.2f, 0.21f, 3, &options);
        y += step;
        root.items[10] = number_006B6CC8(&slider, (char *)&mp_profile_editor_blank_text, mp_profile_editor_field_layout[0], y, mp_profile_editor_field_layout[2], mp_profile_editor_field_layout[3], 1024, 64);
        root.items[7] = text_006B6CC8(&action, text_get(0x234), mp_profile_editor_field_layout[0], y, mp_profile_editor_field_layout[2], mp_profile_editor_field_layout[3], (char *)&mp_profile_editor_blank_text);
        {
        ProfileEditorSmall toggle;
        ProfileEditorChoice skin;
        f32 step = mp_profile_editor_field_layout[5];

        y += step;
        root.items[5] = small2_006B6CC8(&toggle, text_get(0x10CE), mp_profile_editor_field_layout[0], y, mp_profile_editor_field_layout[2], mp_profile_editor_field_layout[3]);
        y += step;
        root.items[6] = select_empty_006B6CC8(&skin, text_get(0x1632), mp_profile_editor_field_layout[0], y, mp_profile_editor_field_layout[2], mp_profile_editor_field_layout[3]);
        {
            ProfileEditorFirstData17 secondaryOptions;

            {
                ProfileEditorFirstData17 choices;

                choices.first = text_get(0x1944);
                choices.second = text_get(0x1943);
                secondaryOptions = choices;
            }
            {
                ProfileEditorChoice secondary;
                ProfileEditorLabel20 status;

                root.items[8] = select_006B6CC8(&secondary, text_get(0x1945), mp_profile_editor_choice_rect[0], mp_profile_editor_choice_rect[1], mp_profile_editor_choice_rect[2], mp_profile_editor_choice_rect[3], 2, &secondaryOptions);
                root.items[9] = text_006B6CC8(&status, (char *)&mp_profile_editor_blank_text, mp_profile_editor_status_rect[0], mp_profile_editor_status_rect[1], mp_profile_editor_status_rect[2], mp_profile_editor_status_rect[3], (char *)&mp_profile_editor_blank_text);
                mp_menu_build_items(screen, &root);
            }
        }
        }
    }
    return screen;
}
/* localdecomp:end func_L39_006B6CC8 */

LINKER_REMNANT("asm/levels", func_L39_006B7180);

/* localdecomp:start func_L39_006B7188 */
extern u8 mp_profile_editor_methods[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_profile_editor_destroy: (screen, flags) Restore the profile editor method table and call
 * the base destructor with the supplied flags. */
void mp_profile_editor_destroy(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = mp_profile_editor_methods;
    mp_menu_destroy(screen, flags);
}
/* localdecomp:end func_L39_006B7188 */

LINKER_REMNANT("asm/levels", func_L39_006B71B0);
