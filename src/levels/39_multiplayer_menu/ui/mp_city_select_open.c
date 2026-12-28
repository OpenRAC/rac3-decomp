#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "structs/mp_widgets.h"

typedef void (*FnVt_006C7F08)(void *, s32, s32);

/* localdecomp:start func_L39_006C82C8 */
typedef struct {
    u8 pad[0x110];
    struct MpWidget *title;
    struct MpWidget *list;
    struct MpWidget *back;
    u8 pad11C[0x29C - 0x11C];
    u8 hasFrame;
    u8 pad29D[0x2A8 - 0x29D];
    s32 result;
    s32 pad2AC;
    s32 revision;
} CitySelectScreen;
s32 mp_menu_slot_push(s32);
void mp_menu_frame_reset(s32);
void mp_menu_set_title(void *, s32);
void mp_menu_set_footer_left(void *, s32);
void mp_menu_enter(void *);
extern s32 text_get();

/*
 * Screen 36 (City Select). Set up the list with a waiting message and clear the result and
 * revision.
 */
void mp_city_select_open(CitySelectScreen *screen) {
    s32 names[1];

    mp_menu_slot_push(0x440000);
    if (screen->hasFrame == 0) {
        mp_menu_frame_reset(0);
        mp_menu_set_title(screen, text_get(0xFB6));
        mp_menu_set_footer_left(screen, text_get(0x124));
        screen->title->vtable->on_state_change(screen->title, 0, 0);
        screen->back->vtable->on_state_change(screen->back, 0, 0);
    } else {
        screen->title->vtable->on_state_change(screen->title, 1, 0);
        screen->back->vtable->on_state_change(screen->back, 0, 0);
    }
    mp_menu_enter(screen);
    names[0] = text_get(0x100B);
    screen->list->vtable->set_entries(screen->list, 1, names);
    screen->list->vtable->on_state_change(screen->list, 2, 0);
    screen->list->vtable->set_always_active(screen->list, 1);
    screen->list->vtable->set_flags(screen->list, 0x40, 1);
    screen->list->vtable->set_font_mode(screen->list, 1);
    screen->title->vtable->set_flags(screen->title, 0x40, 1);
    screen->back->vtable->set_flags(screen->back, 0x40, 1);
    if (screen->hasFrame != 0) {
        screen->list->vtable->set_anchor(screen->list, 1, 0);
    }
    screen->list->vtable->set_row_pitch(screen->list, 0.05f);
    screen->revision = -1;
    screen->result = -1;
}
/* localdecomp:end func_L39_006C82C8 */
