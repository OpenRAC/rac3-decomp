#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_profile_editor_open.h"

/* localdecomp:start func_L39_006B71B8 */
typedef struct ProfileEditorWidgetMethods {
    char _p0[0x44];
    void (*setTextOffset)(void *, s32, f32, f32);
} ProfileEditorWidgetMethods;
typedef struct ProfileEditorWidget {
    char _p0[0x60];
    ProfileEditorWidgetMethods *methods;
} ProfileEditorWidget;
typedef struct ProfileEditorScreen {
    char _p0[0x110];
    ProfileEditorWidget *firstItem;
    char _p1[0xC];
    ProfileEditorWidget *choice;
    char _p2[0x184];
    s32 editorState;
    char _p3[8];
    s32 skin21Progress;
    s32 skin18Progress;
} ProfileEditorScreen;

extern s32 mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern s32 gui_slot_release(s32);
extern s32 text_get(s32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_status_line_hide(void *);
extern void mp_menu_enter(void *);
extern void mp_profile_editor_setup_skins(void *);
extern void mp_profile_editor_layout(void *);
extern void save_slot_screen_set_mode(s32);
__asm__(".extern D_001DDA54_sda, 4");
extern s32 mp_preview_team;

/* mp_profile_editor_open: (screen) Screen 29 (profile editor). Prepare the profile widgets,
 * skin choices and preview placement. */
void mp_profile_editor_open(ProfileEditorScreen *screen) {
    f32 offset;
    mp_menu_slot_push(0x3D0000);
    offset = 0.4f;
    mp_menu_frame_reset(0);
    gui_slot_release(2);
    mp_menu_set_title(screen, text_get(0x10C7));
    mp_menu_set_footer_left(screen, text_get(0x124));
    mp_menu_status_line_hide(screen);
    mp_menu_enter(screen);
    mp_profile_editor_setup_skins(screen);
    mp_profile_editor_layout(screen);
    screen->editorState = 1;
    save_slot_screen_set_mode(0xA);
    mp_preview_team = 0;
    screen->skin21Progress = -1;
    screen->skin18Progress = -1;
    screen->firstItem->methods->setTextOffset(screen->firstItem, 1, offset, 0.0f);
    screen->choice->methods->setTextOffset(screen->choice, 1, 0.15f, offset);
}
/* localdecomp:end func_L39_006B71B8 */
