#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "structs/globals_ui.h"
#include "structs/mp_widgets.h"

/* localdecomp:start func_L39_0068DC58 */
typedef struct {
    char _p0[0x114];
    struct MpWidget *list;
    char _p118[0x770 - 0x118];
    f32 scroll;
    f32 scroll_range;
} MpAnnouncementsScreen;

__asm__(".extern D_L39_00247914, 16");
extern struct MpMenuManager *mp_menu_manager;
void mp_announcements_refresh(MpAnnouncementsScreen *);
s32 level_sound_play_now(s32, s32, s32);
void mp_announcements_news_release(MpAnnouncementsScreen *);
void mp_announcements_mark_read(MpAnnouncementsScreen *);
s32 mp_menu_input(MpAnnouncementsScreen *, s32);
void approach_float(f32 *, f32, f32);

/*
 * Input of the announcements: closes the screen, or opens the chosen one. Returns 1 if used.
 * Triangle (5) plays the back sound and closes the screen (`mp_announcements_news_release` and
 * `mp_announcements_mark_read`) with the request 0.
 */
s32 mp_announcements_screen_input(MpAnnouncementsScreen *menu, s32 event) {
    struct MpWidget *list;

    mp_announcements_refresh(menu);
    if (event == 5) {
        level_sound_play_now(0x17, 0, 0);
        mp_announcements_news_release(menu);
        mp_announcements_mark_read(menu);
        mp_menu_manager->goto_id = 0;
        return 1;
    }
    if (mp_menu_input(menu, event) != 0) {
        return 1;
    }
    if (event == 7 KOREA_ONLY(|| event == 6)) {
        level_sound_play_now(4, 0, 0);
        mp_menu_manager->goto_id = 0x19;
        return 1;
    }
    if (event == 1 || event == 0xE) {
        approach_float(&menu->scroll, 0.0f, 0.03f);
        list = menu->list;
        list->vtable->set_text_offset(list, 0.0f, menu->scroll);
        return 1;
    }
    if (event == 2 || event == 0xF) {
        approach_float(&menu->scroll, -menu->scroll_range, 0.03f);
        list = menu->list;
        list->vtable->set_text_offset(list, 0.0f, menu->scroll);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_0068DC58 */
