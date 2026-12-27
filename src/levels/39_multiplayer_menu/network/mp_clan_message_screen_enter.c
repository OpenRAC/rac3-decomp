#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "structs/globals_network.h"
#include "structs/mp_widgets.h"

/* localdecomp:start func_L39_00695028 */
typedef struct {
    u8 pad0[0x114];
    struct MpWidget *unk_114;
    u8 pad1[0x2A8 - 0x118];
    s32 shown_change_count;
    u8 refresh_pending;
    s32 message_count;
} MpClanOpenScreen;
__asm__(".extern D_L39_0024D760, 16");
extern struct MpLobbyContext *mp_lobby_context;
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

/* Enters the screen with the clan's message. */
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
    menu->unk_114->vtable->set_text(menu->unk_114, text_get(0x1010));
    menu->unk_114->vtable->on_state_change(menu->unk_114, 2, 0);
    menu->unk_114->vtable->set_font_mode(menu->unk_114, 1);
    menu->message_count = 0;
    menu->shown_change_count = 0;
    mp_clan_refresh(mp_lobby_context->clan, 0);
    menu->refresh_pending = 1;
}
/* localdecomp:end func_L39_00695028 */
