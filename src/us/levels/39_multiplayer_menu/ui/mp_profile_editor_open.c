#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006B71B8 (src/levels/39_multiplayer_menu/L39_006B71B8.c) */
/* localdecomp:start func_L39_006B47D0 */
typedef struct ProfileEditorWidgetMethods {
    char _p0[0x44];
    void (*f44)(void *, s32, f32, f32);
} ProfileEditorWidgetMethods;
typedef struct ProfileEditorWidget {
    char _p0[0x60];
    ProfileEditorWidgetMethods *f60;
} ProfileEditorWidget;
typedef struct ProfileEditorScreen {
    char _p0[0x110];
    ProfileEditorWidget *f110;
    char _p1[0xC];
    ProfileEditorWidget *f120;
    char _p2[0x184];
    s32 f2A8;
    char _p3[8];
    s32 f2B4;
    s32 f2B8;
} ProfileEditorScreen;

extern void mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern void gui_slot_release(s32);
extern s32 func_0037DF98(s32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_status_line_hide(void *);
extern void mp_menu_enter(void *);
extern void mp_profile_editor_setup_skins(void *);
extern void mp_profile_editor_layout_us(void *);
extern void save_slot_screen_set_mode(s32);
__asm__(".extern D_001DDA14_sda, 4");
extern s32 D_001DDA14_sda;

void mp_profile_editor_open_us(ProfileEditorScreen *arg0) {
    f32 f;
    mp_menu_slot_push(0x3D0000);
    f = 0.4f;
    mp_menu_frame_reset(0);
    gui_slot_release(2);
    mp_menu_set_title(arg0, func_0037DF98(0x10C7));
    mp_menu_set_footer_left(arg0, func_0037DF98(0x124));
    mp_menu_status_line_hide(arg0);
    mp_menu_enter(arg0);
    mp_profile_editor_setup_skins(arg0);
    mp_profile_editor_layout_us(arg0);
    arg0->f2A8 = 1;
    save_slot_screen_set_mode(0xA);
    D_001DDA14_sda = 0;
    arg0->f2B4 = -1;
    arg0->f2B8 = -1;
    (*(ProfileEditorWidgetMethods **)((u8 *)arg0->f110 + 0x60))->f44(arg0->f110, 1, f, 0.0f);
}
/* localdecomp:end func_L39_006B47D0 */
