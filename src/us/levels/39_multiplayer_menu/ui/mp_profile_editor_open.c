#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_widgets.h"

/* localdecomp:start func_L39_006B47D0 */
#ifdef VERSION_KR
extern u8 mp_profile_editor_is_open; /* Korea only */
__asm__(".extern mp_profile_editor_is_open, 1");
#endif
typedef struct ProfileEditorScreen {
    char _p0[0x110];
    struct MpWidget *first_item;
    char _p1[0xC];
    struct MpWidget *unk_120;
    char _p2[0x184];
    s32 editor_state;
    char _p3[8];
    s32 skin21_progress;
    s32 skin18_progress;
} ProfileEditorScreen;

extern void mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern void gui_slot_release(s32);
extern s32 text_get_us(s32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_status_line_hide(void *);
extern void mp_menu_enter(void *);
extern void mp_profile_editor_setup_skins(void *);
extern void mp_profile_editor_layout_us(void *);
extern void save_slot_screen_set_mode(s32);
__asm__(".extern D_001DDA14_sda, 4");
extern s32 D_001DDA14_sda;

/* Screen 29 (profile editor). Prepare the profile widgets, skin choices and preview placement. */
void mp_profile_editor_open_us(ProfileEditorScreen *menu) {
    f32 f;
#ifdef VERSION_KR
    mp_profile_editor_is_open = 1;
#endif
    mp_menu_slot_push(0x3D0000);
    f = 0.4f;
    mp_menu_frame_reset(0);
    gui_slot_release(2);
    mp_menu_set_title(menu, text_get_us(0x10C7));
    mp_menu_set_footer_left(menu, text_get_us(MP_FOOTER_TEXT));
    mp_menu_status_line_hide(menu);
    mp_menu_enter(menu);
    mp_profile_editor_setup_skins(menu);
    mp_profile_editor_layout_us(menu);
    menu->editor_state = 1;
    save_slot_screen_set_mode(0xA);
    D_001DDA14_sda = 0;
    menu->skin21_progress = -1;
    menu->skin18_progress = -1;
    (*(struct MpWidgetMethods **)&menu->first_item->vtable)->set_shrink_to_fit(menu->first_item, 1, f, 0.0f);
#ifdef VERSION_ASIA
    (*(struct MpWidgetMethods **)&menu->unk_120->vtable)->set_shrink_to_fit(menu->unk_120, 1, 0.15f, f);
#endif
}
/* localdecomp:end func_L39_006B47D0 */
