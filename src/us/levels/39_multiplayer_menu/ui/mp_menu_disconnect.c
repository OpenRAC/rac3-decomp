#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/hero.h"
#include "structs/ui_types.h"
#include "structs/globals_network.h"

extern s32 *mp_lobby_context_us;
extern u8 *D_001E1FD0_sda;
extern struct MpMenuManager *D_001DC1E4_sda;

/* localdecomp:start func_L39_006855C8 */


typedef struct S_00688108_obj {
    u8 pad0[0x110];
    s32 ids[44];
    s32 kinds[44];
    s32 current;
    u8 pad274[0x27C - 0x274];
    s32 idle_frames;
} S_00688108_obj;


__asm__(".extern D_001DC1E4_sda, 4");
__asm__(".extern D_L39_0024D860, 16");
extern s32 mp_game_leave_us(s32);
extern s32 mecha_tyhrranoid_remove_quiet(s32);
extern void mp_session_close_session_us(s32, s32);
extern void mp_lobby_stop_us(void *);
extern void net_stop_session_us(void);
extern void *ez_net_ctl_get_status_us(void *, void *, s32);
extern s32 mp_net_timer_start_us(void);
extern void mp_net_pump_us(void);
extern void mp_menu_status_line_set_us(s32, void *);
extern int mp_net_timer_elapsed(void);
extern void net_reset_room_data_us(void);
extern void net_clear_status_us(void);

/* Leaves the game, closes the session and the network, and goes back to the profile screen with a
   message. */
void mp_menu_disconnect_us(S_00688108_obj *arg0, MpMenuNoticeHandlerView *net_status, void *disconnect_message) {
    MpMenuDisconnectView buf;
    MpMenuDisconnectView *b = &buf;
    s32 saved;
    struct MpMenuManager *slot;
    struct MpLobbyContext *g;
    u8 *p;
    s32 idx;
    s32 v;
    s32 k;

    slot = (struct MpMenuManager *)D_001DC1E4_sda;
    b->in = *net_status;
    v = slot->idle_disabled;
    g = mp_lobby_context_us;
    slot->idle_disabled = 1;
    p = slot->screens[0];
    saved = v;
    v = mp_game_leave_us(mp_lobby_context_us[0x3C / 4]);
    if (p[0x2B9] != 0) {
        mecha_tyhrranoid_remove_quiet(*(s32 *)&g->account);
    }
    if (p[0x2B8] != 0) {
        mp_session_close_session_us(*(s32 *)&g->connection, 0);
    }
    mp_lobby_stop_us(D_001E1FD0_sda);
    net_stop_session_us();
    ez_net_ctl_get_status_us(b, disconnect_message, 0x40);
    if (b->in.w[0x30 / 4] != 5) {
        mp_net_timer_start_us();
    }
    do {
        mp_net_pump_us();
        ez_net_ctl_get_status_us(b, disconnect_message, 0x40);
        idx = arg0->current;
#ifdef VERSION_ASIA
        /* Widgets of these kinds have no text line. */
        k = arg0->kinds[idx];
        if (k != 0x23 && k != 0x20 && k != 0xA && k != 4 && k != 0x1F && k != 0xF && k != 0xC) {
            mp_menu_status_line_set_us(arg0->ids[idx], disconnect_message);
        }
#else
        mp_menu_status_line_set_us(arg0->ids[idx], disconnect_message);
#endif
        if (mp_net_timer_elapsed() > 30000) {
            break;
        }
    } while (b->in.w[0x30 / 4] != 5);
    D_001DC1E4_sda->goto_id = 0x18;
    arg0->idle_frames = 0;
    net_reset_room_data_us();
    net_clear_status_us();
    ((struct MpMenuManager *)D_001DC1E4_sda)->idle_disabled = saved;
}
/* localdecomp:end func_L39_006855C8 */
