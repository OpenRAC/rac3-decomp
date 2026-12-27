#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_manager_update.h"
#include "structs/pad.h"
#include "structs/ui_types.h"
#include "structs/globals_network.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);


typedef void (*Fn_00686768)(void *);

/* declared by functions of L39_00686138.c, which this file was cut from */

/* localdecomp:start func_L39_006862D0 */
typedef struct MpMenuScreenVtable {
    u8 pad0[0x14];
    s32 (*handle_event)(void *, s32);
    u8 pad18[0xF8 - 0x18];
    void (*default_event)(void *, s32);
} MpMenuScreenVtable;
typedef struct MpMenuScreen {
    u8 pad0[0x60];
    MpMenuScreenVtable *vt;
    u8 pad64[0x108 - 0x64];
    s32 screen_id;
} MpMenuScreen;
typedef struct MpMenuManager MpMenuManager;
extern struct MpNetworkState mp_network_state;
extern s32 D_001A5FAC[];
extern struct Pad *mp_active_pad;
__asm__(".extern D_L39_00241164, 16");
extern u8 mp_notice_utf8_text[];
extern u8 mp_menu_empty_text[];
extern MpMenuManagerUpdateView mp_menu_frame_elements;
extern s32 mp_net_error_text_ids[];
__asm__(".extern D_001DC204_sda, 4");
__asm__(".extern D_001E2050_sda, 4");
extern s32 mp_menu_manager;
extern struct MpLobbyContext *mp_lobby_context;
extern void mp_menu_busy_icon_hide(void);
extern s32 mp_strlen(u8 *);
extern void text_to_utf8_n(u8 *, u8 *, s32);
extern s32 text_get(s32);
extern s32 mp_menu_message_box(void *, s32, s32, s32, s32, f32);
extern void mp_menu_disconnect(void *, u8 *, u8 *);
extern void gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 mp_menu_notice_handler(void *, s32);
extern void mp_menu_apply_requests(void *);
extern s32 net_get_request_status(void);
extern void net_set_request_status(s32);
extern void ez_net_ctl_get_status(u8 *, u8 *, s32);

/*
 * Per-frame update of the menu manager: gives the input to the current screen and updates it.
 * Per-frame update of the lobby's screen manager (45 screen slots, ids 0 to 42; 0x2C means back
 * and 0x2D nothing). It runs `mp_menu_busy_icon_hide` first, then reads the pad
 * (mp_menu_pad_event).
 */
void mp_menu_manager_update(MpMenuManager *self)
{
    u8 net_status[0x40];
    u8 disconnect_message[0x40];
    u8 status_message[0x40];
    s32 event;
    s32 message;
    s32 notice_len;
    s32 i;
    MpMenuScreen *screen;
    s32 net_event;


    mp_menu_busy_icon_hide();
    event = mp_menu_pad_event(self, mp_active_pad);

    if (self->popup == -1 && mp_network_state.notice_pending != 0 && self->ids[self->current] != 0x21) {
        if (mp_network_state.unk_868 != 2) {
            message = (s32)(&mp_network_state.unk_878[4]);
        } else {
            notice_len = mp_strlen((&mp_network_state.unk_878[4]));
            text_to_utf8_n(mp_notice_utf8_text, (&mp_network_state.unk_878[4]), notice_len < 0x400 ? notice_len : 0x3FF);
            message = (s32)mp_notice_utf8_text;
        }
        switch (mp_network_state.notice_kind) {
        case 1:
            message = text_get(0x1B91);
            break;
        case 2:
            message = text_get(0x1B92);
            break;
        case 3:
            message = text_get(0x1B93);
            break;
        }
        mp_network_state.notice_pending = 0;
        mp_menu_message_box(self, (s32)mp_menu_empty_text, message, 4, 1, 1.6f);
        if (mp_network_state.notice_kind >= 2) {
            mp_menu_disconnect(self, net_status, disconnect_message);
            return;
        }
    }
    if (self->current >= 0 || self->popup >= 0) {
        if (self->popup >= 0) {
            gui_element_set_flags(mp_menu_frame_elements.unk_44, 1, 0);
            gui_element_set_flags(mp_menu_frame_elements.unk_4C, 1, 0);
            gui_element_set_flags(mp_menu_frame_elements.unk_48, 1, 0);
            gui_element_set_size(mp_menu_frame_elements.unk_34, 1.0f, 1.0f);
            gui_element_set_size(mp_menu_frame_elements.unk_38, 1.0f, 1.0f);
            if (self->stack[self->popup]->vt->handle_event(self->stack[self->popup], event) == 0) {
                self->stack[self->popup]->vt->default_event(self->stack[self->popup], event);
            }
            if (self->current >= 0) {
                screen = self->stack[self->current];
                if (screen->screen_id == 0x21) {
                    screen->vt->handle_event(screen, 0);
                }
            }
        } else if (mp_menu_notice_handler(self, event) == 0) {
            if (self->stack[self->current]->vt->handle_event(self->stack[self->current], event) == 0) {
                self->stack[self->current]->vt->default_event(self->stack[self->current], event);
            }
        }
    }
    if (mp_menu_manager == 0) {
        return;
    }
    net_event = mp_lobby_context->first_error;
    mp_lobby_context->first_error = 0;
    if (net_event == 0 && D_001A5FAC[0] == 0 && net_get_request_status() == 0) {
        self->idle_frames = 0;
    } else if (self->idle_disabled == 0) {
        if (mp_network_state.error == 2 || net_event == 8 || net_event == 2) {
            if (++self->idle_frames >= 0x79 && self->popup < 0) {
                u8 *buf;
                self->idle_frames = 0;
                ez_net_ctl_get_status(net_status, status_message, 0x40);
                buf = mp_menu_empty_text;
                if (mp_menu_message_box(self, text_get(0x1189), (s32)buf, 0x20, 0, 0.6f) == 0x20) {
                    mp_menu_disconnect(self, net_status, status_message);
                    return;
                }
                mp_network_state.error = 0;
                net_set_request_status(0);
                self->idle_frames = 0;
            }
        } else {
            if (net_event != 0 && net_event != 0x3E && net_event != 0x2E && net_event != 0x12 && net_event != 0x2F && net_event != 0x27 &&
                net_event != 0x26 && net_event != 0x4B && net_event != 0xF) {
                mp_menu_message_box(self, (s32)mp_menu_empty_text, text_get(mp_net_error_text_ids[net_event]), 4, 0, 0.6f);
            }
        }
    }
    mp_menu_apply_requests(self);
}
/* localdecomp:end func_L39_006862D0 */
