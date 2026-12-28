#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "structs/mp_widgets.h"

/* declared by functions of L39_006B0720.c, which this file was cut from */
void mp_menu_destroy(void *, s32);

/* localdecomp:start func_L39_006B15F8 */


#ifdef VERSION_KR
extern f32 mp_online_help_offset; /* Korea only: a height of the help text, which mp_online_input moves */
__asm__(".extern mp_online_help_offset, 4");
#endif

typedef struct {
    char pad0[0x110];
    struct MpWidget *items[8];
    char pad130[0x4];
    struct MpWidget *item9;
    struct MpWidget *buddyList;
    struct MpWidget *help;
    char pad140[0x16C];
    s32 searchState;
    s32 lastAction;
    char pad2B4[0x1D8];
    u8 requestBuddies;
} OnlineScreen;

extern char mp_online_empty_text[];
char *text_get(s32);
s32 mp_menu_slot_push(s32);
void mp_menu_frame_reset(s32);
void mp_menu_set_title(void *, void *);
void mp_menu_set_footer_left(void *, char *);
void mp_menu_set_footer_right(void *, char *);
void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
void mp_menu_row_bars_set(void *, s32, s32, s32, f32, f32, f32, f32);
void mp_menu_enter(void *);
s32 mp_menu_select_item(void *, s32, s32);

/*
 * Screen 25 (Online Play). Set up the action list and buddy panel, focus Quick Play and request a
 * buddy refresh.
 */
void mp_online_open(OnlineScreen *screen)
{
    struct MpWidget **items;
    s32 i;

    items = screen->items;
    mp_menu_slot_push(0x390000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(screen, text_get(0xF5B));
    mp_menu_set_footer_left(screen, text_get(MP_FOOTER_TEXT));
    mp_menu_set_footer_right(screen, text_get(0x18D5));
    mp_menu_scroll_arrow_set(screen, 0, 0.272f, 0.34f, 0.372f, 0.405f, 0x332299DE);
    mp_menu_scroll_arrow_set(screen, 1, 0.688f, 0.34f, 0.445f, 0.405f, 0x332299DE);
    mp_menu_scroll_arrow_set(screen, 2, 0.312f, 0.706f, 0.45f, 0.31f, 0x332299DE);
    mp_menu_scroll_arrow_set(screen, 3, 0.728f, 0.706f, 0.367f, 0.31f, 0x332299DE);
    mp_menu_row_bars_set(screen, 0, 6, 0x332299DE, 0.272f, 0.2025f, BY_VERSION(0.054999992f, 0.054999992f, 0.055000007f), 0.33200002f);
    mp_menu_enter(screen);
    {
        char *second[2] = { mp_online_empty_text, text_get(0x100C) };
        screen->buddyList->vtable->set_entries(screen->buddyList, 2, second);
    }
    screen->buddyList->vtable->on_state_change(screen->buddyList, 2, 0);
    screen->buddyList->vtable->set_always_active(screen->buddyList, 1);
    screen->buddyList->vtable->set_font_mode(screen->buddyList, 1);
    screen->buddyList->vtable->set_row_pitch(screen->buddyList, 0.048333347f);
    screen->item9->vtable->on_state_change(screen->item9, 1, 0);
    screen->item9->vtable->set_flags(screen->item9, 0x40, 1);
    screen->item9->vtable->set_shrink_to_fit(screen->item9, 1, 0.32700002f, 0.0f);
    for (i = 7; i >= 0; i--) {
        (*items)->vtable->on_state_change(*items, 3, 0);
        (*items)->vtable->set_flags(*items, 0x40, 1);
        (*items)->vtable->set_shrink_to_fit(*items, 1, 0.33200002f, 0.0f);
        items++;
    }
    screen->help->vtable->on_state_change(screen->help, 0, 0);
    screen->help->vtable->set_font_mode(screen->help, 1);
    screen->items[7]->vtable->on_state_change(screen->items[7], 0, 0);
    mp_menu_select_item(screen, 0, 0);
    screen->lastAction = 0;
    screen->requestBuddies = 1;
    screen->searchState = 0;
#ifdef VERSION_KR
    mp_online_help_offset = 0.3f;
#endif
}
/* localdecomp:end func_L39_006B15F8 */
