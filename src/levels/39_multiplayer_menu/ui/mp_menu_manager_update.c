#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_manager_update.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);

typedef struct {
    u8 pad0[0x60];
    void *f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} MpButtonWidget;
typedef struct {
    u8 pad0[0x48];
    s32 f48;
} MpButtonItem;

typedef struct MpWidgetVtable {
    u8 pad_00[0x30];
    s32 (*f30)(void *, void *, void *);
    s32 (*f34)(void *, void *, void *);
} MpWidgetVtable;

typedef void (*Fn_00686768)(void *);
typedef struct S_00686768 {
    u8 pad[0x110];
    u8 *arr[1];
} S_00686768;

/* declared by functions of L39_00686138.c, which this file was cut from */
typedef struct {
    u8 pad0[0x1C0];
    u32 f1C0;
    u32 f1C4;
    u8 pad1C8[0x5C0 - 0x1C8];
} MpMenuPad;

/* localdecomp:start func_L39_006862D0 */
/*
 * mp_menu_manager_update: Per-frame update of the lobby's screen manager (45 screen slots, ids
 * 0 to 42; 0x2C means back and 0x2D nothing). It runs `mp_menu_busy_icon_hide` first, then reads the
 * pad (mp_menu_pad_event). A pending server notice (flag in the player record, kind in +0x864,
 * texts 0x1B91 to 0x1B93) is shown in the message box, and the kinds 2 and above end in the
 * disconnect step (`mp_menu_disconnect`). The event goes to the topmost popup first (screen method
 * +0x14, then the default +0xF8), or else to the global handler `mp_menu_notice_handler` and then the
 * current screen. Then it follows the network: with no network event and no traffic the idle
 * counter (+0x27C) resets; otherwise after 0x79 frames of waiting it asks in a box (text
 * 0x1189) whether to keep waiting or disconnect, and a network event code that is not in the
 * quiet set (0x3E, 0x2E, 0x12, 0x2F, 0x27, 0x26, 0x4B, 0xF) shows its error text (table
 * `mp_net_error_text_ids`) in a message box. It ends by applying the screen change requests
 * (mp_menu_apply_requests). The port hooks this function.
 */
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
typedef struct MpMenuManager {
    u8 pad0[0x110];
    MpMenuScreen *stack[44];
    s32 ids[44];
    s32 current;
    s32 popup;
    u8 pad278[4];
    s32 idle_frames;
    u8 idle_disabled;
} MpMenuManager;
typedef struct MpNetworkNoticeState {
    u8 pad0[0x2DC];
    s32 f2DC;
    u8 pad2E0[0x85D - 0x2E0];
    u8 notice_pending;
    u8 pad85E[0x864 - 0x85E];
    u8 notice_kind;
    u8 pad865[0x868 - 0x865];
    s32 f868;
    u8 pad86C[0x87C - 0x86C];
    u8 notice_text[1];
} MpNetworkNoticeState;
typedef struct M_006862D0 {
    u8 pad0[0x34];
    s32 f34;
    s32 f38;
    u8 pad3C[0x44 - 0x3C];
    s32 f44;
    s32 f48;
    s32 f4C;
} M_006862D0;
typedef struct MpNetEventState {
    u8 pad0[0x14];
    s32 net_event;
} MpNetEventState;
extern MpNetworkNoticeState mp_network_state;
extern s32 D_001A5FAC[];
extern MpMenuPad *mp_active_pad;
__asm__(".extern D_L39_00241164, 16");
extern u8 mp_notice_utf8_text[];
extern u8 mp_menu_empty_text[];
extern M_006862D0 mp_menu_frame_elements;
extern s32 mp_net_error_text_ids[];
__asm__(".extern D_001DC204_sda, 4");
__asm__(".extern D_001E2050_sda, 4");
extern s32 mp_menu_manager;
extern MpNetEventState *mp_lobby_context;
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
    event = mp_menu_pad_event((u8 *)self, mp_active_pad);

    if (self->popup == -1 && mp_network_state.notice_pending != 0 && self->ids[self->current] != 0x21) {
        if (mp_network_state.f868 != 2) {
            message = (s32)mp_network_state.notice_text;
        } else {
            notice_len = mp_strlen(mp_network_state.notice_text);
            text_to_utf8_n(mp_notice_utf8_text, mp_network_state.notice_text, notice_len < 0x400 ? notice_len : 0x3FF);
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
            gui_element_set_flags(mp_menu_frame_elements.f44, 1, 0);
            gui_element_set_flags(mp_menu_frame_elements.f4C, 1, 0);
            gui_element_set_flags(mp_menu_frame_elements.f48, 1, 0);
            gui_element_set_size(mp_menu_frame_elements.f34, 1.0f, 1.0f);
            gui_element_set_size(mp_menu_frame_elements.f38, 1.0f, 1.0f);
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
    net_event = mp_lobby_context->net_event;
    mp_lobby_context->net_event = 0;
    if (net_event == 0 && D_001A5FAC[0] == 0 && net_get_request_status() == 0) {
        self->idle_frames = 0;
    } else if (self->idle_disabled == 0) {
        if (mp_network_state.f2DC == 2 || net_event == 8 || net_event == 2) {
            if (++self->idle_frames >= 0x79 && self->popup < 0) {
                u8 *buf;
                self->idle_frames = 0;
                ez_net_ctl_get_status(net_status, status_message, 0x40);
                buf = mp_menu_empty_text;
                if (mp_menu_message_box(self, text_get(0x1189), (s32)buf, 0x20, 0, 0.6f) == 0x20) {
                    mp_menu_disconnect(self, net_status, status_message);
                    return;
                }
                mp_network_state.f2DC = 0;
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
