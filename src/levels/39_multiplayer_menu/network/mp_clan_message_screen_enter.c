#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00695028 */
/*
 * mp_clan_message_screen_enter: Opens the CLAN MESSAGE screen (screen 7, vtable `mp_clan_message_screen_vtable`)
 * (vtable +0xEC): sets the title CLAN MESSAGE (text 0xFCE), the footers (0xCD5 and 0x1010), the
 * panel and separators, opens the menu and clears the clan news flag (`mp_clan_refresh`).
 */
typedef struct MpClanOpenWidgetVtbl MpClanOpenWidgetVtbl;
typedef struct { u8 pad[0x60]; MpClanOpenWidgetVtbl *vt; } MpClanOpenWidget;
struct MpClanOpenWidgetVtbl {
    u8 pad0[0x1C];
    void (*show)(MpClanOpenWidget *, s32, s32);
    u8 pad1[0x40 - 0x20];
    void (*setSel)(MpClanOpenWidget *, s32);
    u8 pad2[0xB8 - 0x44];
    void (*setText)(MpClanOpenWidget *, s32);
};
typedef struct {
    u8 pad0[0x114];
    MpClanOpenWidget *f114;
    u8 pad1[0x2A8 - 0x118];
    s32 shown_change_count;
    u8 refresh_pending;
    s32 message_count;
} MpClanOpenScreen;
typedef struct { u8 pad[0x38]; void *f38; } MpClanOpenLobby;
__asm__(".extern D_L39_0024D760, 16");
extern MpClanOpenLobby *mp_lobby_context;
extern u8 D_L39_00247F60[];
s32 text_get(s32);
s32 mp_menu_slot_push(s32);
void mp_menu_set_title(void *, s32);
void mp_menu_set_footer_left(void *, u8 *);
void mp_menu_set_footer_right(void *, s32);
void mp_menu_frame_reset(s32);
void mp_menu_enter(void *);
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
s32 mp_clan_refresh(void *, s32);

void mp_clan_message_screen_enter(MpClanOpenScreen *menu)
{
    mp_menu_slot_push(0x280000);
    mp_menu_set_title(menu, text_get(0xFCE));
    mp_menu_set_footer_left(menu, D_L39_00247F60);
    mp_menu_set_footer_right(menu, text_get(0xCD5));
    mp_menu_frame_reset(0);
    mp_menu_scroll_arrow_set(menu, 0, 0.5f, 0.27f, 0.82f, 0.27f, 0x332299DE);
    mp_menu_scroll_arrow_set(menu, 1, 0.5f, 0.635f, 0.82f, 0.45f, 0x332299DE);
    mp_menu_enter(menu);
    menu->f114->vt->setText(menu->f114, text_get(0x1010));
    menu->f114->vt->show(menu->f114, 2, 0);
    menu->f114->vt->setSel(menu->f114, 1);
    menu->message_count = 0;
    menu->shown_change_count = 0;
    mp_clan_refresh(mp_lobby_context->f38, 0);
    menu->refresh_pending = 1;
}
/* localdecomp:end func_L39_00695028 */
