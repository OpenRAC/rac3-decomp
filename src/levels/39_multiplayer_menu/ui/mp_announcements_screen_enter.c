#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0068D9D8 */
/*
 * mp_announcements_screen_enter: Opens the ANNOUNCEMENTS screen (screen 2, vtable
 * `mp_announcements_screen_vtable`) (vtable +0xEC): sets the title (text 0xFFE), the footers (0x218, 0x1924 and
 * 0xCD5) and the two panels, opens the menu and fills the list widget (+0x114) with the
 * announcement line (text 0x1014), and, when a clan record exists, also two separators and
 * texts 0x1608 and 0x1010. It then sets the list's modes, marks it active and starts the scroll
 * at 0 with a range of 50.0 (+0x770, +0x774).
 */
__asm__(".extern D_L39_0024D760, 16");
extern s32 *mp_lobby_context;
extern u8 mp_announcements_separator_line[];
extern s32 mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern u8 *text_get(s32);
extern void mp_menu_set_title(void *, u8 *);
extern void mp_menu_set_footer_left(void *, u8 *);
extern void mp_menu_footer_centre_set(void *, u8 *, u32, f32, f32);
extern void mp_menu_set_footer_right(void *, u8 *);
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_text_set(void *, s32, u32, f32, f32, f32, f32);
extern void mp_menu_enter(void *);

void mp_announcements_screen_enter(u8 *menu) {
    void *lines[5];
    s32 *clan_record;
    s32 line_count;

    mp_menu_slot_push(0x220000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(menu, text_get(0xFFE));
    mp_menu_set_footer_left(menu, text_get(0x218));
    mp_menu_footer_centre_set(menu, text_get(0x1924), 0x706EC8FF, 0.7f, 1.0f);
    mp_menu_set_footer_right(menu, text_get(0xCD5));
    mp_menu_scroll_arrow_set(menu, 0, 0.5f, 0.27f, 0.82f, 0.27f, 0x332299DE);
    mp_menu_scroll_arrow_set(menu, 1, 0.5f, 0.635f, 0.82f, 0.45f, 0x332299DE);
    mp_menu_row_text_set(menu, 0, 0x331465B7, 0.5f, 0.43f, 0.41f, 0.78f);
    mp_menu_enter(menu);
    clan_record = (s32 *)mp_lobby_context[0x38 / 4];
    lines[0] = text_get(0x1014);
    line_count = 1;
    if (*clan_record >= 0) {
        u8 *separator = mp_announcements_separator_line;
        lines[1] = separator;
        lines[2] = text_get(0x1608);
        lines[3] = separator;
        lines[4] = text_get(0x1010);
        line_count = 5;
    }
    {
        u8 *list = *(u8 **)(menu + 0x114);
        (*(void (**)(void *, s32, void **))(*(u8 **)(list + 0x60) + 0x6C))(list, line_count, lines);
    }
    {
        u8 *list = *(u8 **)(menu + 0x114);
        (*(void (**)(void *, s32, s32))(*(u8 **)(list + 0x60) + 0x20))(list, 2, 0);
    }
    {
        u8 *list = *(u8 **)(menu + 0x114);
        (*(void (**)(void *, s32, s32))(*(u8 **)(list + 0x60) + 0x1C))(list, 1, 0);
    }
    {
        u8 *list = *(u8 **)(menu + 0x114);
        (*(void (**)(void *, s32))(*(u8 **)(list + 0x60) + 0x84))(list, 1);
    }
    {
        u8 *list = *(u8 **)(menu + 0x114);
        (*(void (**)(void *, s32))(*(u8 **)(list + 0x60) + 0x40))(list, 1);
    }
    menu[0x2A8] = 1;
    *(s32 *)(menu + 0x770) = 0;
    *(f32 *)(menu + 0x774) = 50.0f;
    menu[0x2B8] = 1;
}
/* localdecomp:end func_L39_0068D9D8 */
