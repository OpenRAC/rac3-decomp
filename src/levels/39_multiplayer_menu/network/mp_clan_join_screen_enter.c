#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* declared by functions of L39_00695328.c, which this file was cut from */
extern s32 *mp_lobby_context;
extern s32 text_get(s32);
extern void mp_menu_footer_centre_set(void *, s32, u32, f32, f32);

/* localdecomp:start func_L39_006957C0 */
typedef struct MpClanJoinEnterWidgetVtbl {
    u8 pad0[0x1C];
    void (*fn1C)(void *, s32, s32);
    u8 pad20[0x40 - 0x20];
    void (*fn40)(void *, s32);
    u8 pad44[0x4C - 0x44];
    void (*fn4C)(void *, s32, s32);
    u8 pad50[0x6C - 0x50];
    void (*fn6C)(void *, s32, s32 *);
    u8 pad70[0x84 - 0x70];
    void (*fn84)(void *, s32);
    u8 pad88[0x90 - 0x88];
    void (*fn90)(void *, f32);
    u8 pad94[0xB8 - 0x94];
    void (*fnB8)(void *, s32);
} MpClanJoinEnterWidgetVtbl;
typedef struct MpClanJoinEnterWidget {
    u8 pad0[0x60];
    MpClanJoinEnterWidgetVtbl *vt;
} MpClanJoinEnterWidget;
extern void mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_menu_scroll_arrow_set(void *, s32, u32, f32, f32, f32, f32);
extern void mp_menu_row_bars_set(void *, s32, s32, u32, f32, f32, f32, f32);
extern void mp_menu_row_text_set(void *, s32, u32, f32, f32, f32, f32);
extern void mp_menu_enter(void *);
extern s32 mp_clan_refresh(void *, s32);

/* Enters the clan invitations: title, footers, frame and list. */
s32 mp_clan_join_screen_enter(struct MpMenu *menu)
{
    s32 note_rows[1];
    s32 result;
    MpClanJoinEnterWidget *widget;
    MpClanJoinEnterWidgetVtbl *methods;

    mp_menu_slot_push(0x290000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(menu, text_get(0xFC8));
    mp_menu_set_footer_left(menu, text_get(0x124));
    mp_menu_footer_centre_set(menu, text_get(0xFCB), 0x706EC8FF, 1.0f, 1.0f);
    mp_menu_set_footer_right(menu, text_get(0xCD5));
    mp_menu_scroll_arrow_set(menu, 0, 0x332299DE, 0.274f, 0.418f, 0.365f, 0.554f);
    mp_menu_scroll_arrow_set(menu, 1, 0x332299DE, 0.688f, 0.418f, 0.445f, 0.554f);
    mp_menu_scroll_arrow_set(menu, 2, 0x332299DE, 0.501f, 0.783f, 0.82f, 0.155f);
    mp_menu_row_bars_set(menu, 0, 1, 0x331465B7, 0.274f, 0.2528f, 0.053f, 0.32500002f);
    mp_menu_row_text_set(menu, 0, 0x332299DE, 0.274f, 0.2044f, 0.47060007f, 0.34500003f);
    mp_menu_enter(menu);
    note_rows[0] = text_get(0x100F);
    widget = menu->widget_118;
    widget->vt->fn6C(widget, 1, note_rows);
    widget = menu->widget_118;
    widget->vt->fn1C(widget, 2, 0);
    widget = menu->widget_118;
    widget->vt->fn40(widget, 1);
    widget = menu->widget_118;
    widget->vt->fn90(widget, 0.053399995f);
    widget = menu->widget_118;
    widget->vt->fn84(widget, 1);
    widget = menu->list;
    widget->vt->fn1C(widget, 1, 0);
    widget = menu->list;
    widget->vt->fn4C(widget, 0x40, 1);
    widget = menu->widget_11C;
    widget->vt->fn1C(widget, 1, 0);
    methods = ((struct MpClanJoinEnterWidget *)menu->widget_11C)->vt;
    methods->fnB8(menu->widget_11C, text_get(0x1662));
    widget = menu->widget_11C;
    widget->vt->fn40(widget, 1);
    menu->unk_2B4 = 0;
    result = mp_clan_refresh((void *)mp_lobby_context[0x38 / 4], 0);
    menu->unk_2AC = 1;
    return result;
}
/* localdecomp:end func_L39_006957C0 */

/* localdecomp:start func_L39_00695AE0 */
/*
 * Counts frames on the CLAN screen (screen 8) and, after 750 of them, restarts the count and sets
 * the flag that makes the invitation list be fetched again.
 */
void mp_clan_join_screen_tick_refresh(struct MpClanJoinScreenTickRefreshMenu *menu)
{
    s32 frames;

    frames = menu->frames + 1;
    menu->frames = frames;
    if ((f32)frames > 750.0f) {
        menu->frames = 0;
        menu->unk_2AC = 1;
    }
}
/* localdecomp:end func_L39_00695AE0 */
