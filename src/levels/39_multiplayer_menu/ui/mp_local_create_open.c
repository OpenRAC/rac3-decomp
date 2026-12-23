#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006AC1A0 */
typedef struct LocalCreateWidgetMethods {
    char _p0[0x40];
    void (*setFont)(void *, s32);
    char _p44[0x8];
    void (*setFlags)(void *, s32, s32);
} LocalCreateWidgetMethods;
typedef struct LocalCreateWidget {
    char _p0[0x60];
    LocalCreateWidgetMethods *methods;
} LocalCreateWidget;
typedef struct LocalCreateItemsData {
    char _p0[0x110];
    LocalCreateWidget *items[5];
    LocalCreateWidget *mapPreview;
    LocalCreateWidget *mapDetail;
} LocalCreateItemsData;
extern s32 mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern s32 text_get(s32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_footer_centre_set(void *, s32, u32, f32, f32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, u32);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void mp_menu_enter(void *);
extern void mp_local_create_update_map(void *);

/* mp_local_create_open: (screen) Screen 21 (local Create Game). Lay out the five actions and
 * synchronize the map previews and mode choices. */
void mp_local_create_open(LocalCreateItemsData *screen)
{
    s32 i;
    LocalCreateWidget *widget;

    f32 left_x, right_x, right_width, bar_width;

    mp_menu_slot_push(0x360000);
    left_x = 0.293f;
    right_x = 0.708f;
    mp_menu_frame_reset(0);
    right_width = 0.405f;
    bar_width = 0.39f;
    mp_menu_set_title(screen, text_get(0xFE5));
    mp_menu_set_footer_left(screen, text_get(0x124));
    mp_menu_footer_centre_set(screen, text_get(0x132B), 0x706EC8FF, 1.0f, 1.0f);
    mp_menu_set_footer_right(screen, text_get(0xCD5));
    mp_menu_scroll_arrow_set(screen, 0, left_x, 0.5f, 0.41f, 0.725f, 0x332299DE);
    mp_menu_scroll_arrow_set(screen, 1, right_x, 0.266f, right_width, 0.255f, 0x332299DE);
    mp_menu_scroll_arrow_set(screen, 2, right_x, 0.631f, right_width, 0.461f, 0x332299DE);
    mp_menu_row_bars_set(screen, 0, 9, left_x, 0.19685711f, 0.050357163f, bar_width, 0x332299DE);
    mp_menu_highlight_set(screen, 0, 3, 3, 1.5f, 1.5f, bar_width, 0.035f, 0.041f, 0.1f);
    mp_menu_enter(screen);
    for (i = 0; i < 5; i++) {
        widget = screen->items[i];
        widget->methods->setFont(widget, 1);
        widget = screen->items[i];
        widget->methods->setFlags(widget, 0x40, 1);
    }
    screen->mapPreview->methods->setFlags(screen->mapPreview, 0x8000, 1);
    screen->mapDetail->methods->setFlags(screen->mapDetail, 0x8000, 1);
    mp_local_create_update_map(screen);
}
/* localdecomp:end func_L39_006AC1A0 */
