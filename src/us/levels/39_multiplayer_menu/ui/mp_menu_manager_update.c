#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"
#include "structs/globals_network.h"
#include "structs/ui_types.h"


/* localdecomp:start func_L39_006837B0 */
typedef struct MpMenuScreenVtable {
    u8 pad0[0x14];
    s32 (*fn14)(void *, s32);
    u8 pad18[0xF8 - 0x18];
    void (*fnF8)(void *, s32);
} MpMenuScreenVtable;
typedef struct MpMenuScreen {
    u8 pad0[0x60];
    MpMenuScreenVtable *vt;
    u8 pad64[0x108 - 0x64];
    s32 screen_id;
} MpMenuScreen;
typedef struct MpMenuManager MpMenuManager;
typedef struct MpNetEventState {
    u8 pad0[0x14];
    s32 unk_14;
} MpNetEventState;
extern struct MpNetworkState mp_network_state_us;
extern s32 D_001A612C[];
extern struct Pad *mp_active_pad_us;
__asm__(".extern D_L39_002412E4, 16");
extern u8 mp_notice_utf8_text_us[];
extern u8 mp_menu_empty_text_us[];
extern MpMenuManagerUpdateView mp_menu_frame_elements_us;
extern s32 mp_net_error_text_ids_us[];
__asm__(".extern D_001DC1E4_sda, 4");
__asm__(".extern D_001E1FD0_sda, 4");
extern s32 D_001DC1E4_sda;
extern MpNetEventState *D_001E1FD0_sda;
extern void mp_menu_busy_icon_hide(void);
extern s32 mp_strlen_us(u8 *);
extern void text_to_utf8_n(u8 *, u8 *, s32);
extern void text_from_utf8_n(u8 *, u8 *, s32);
extern s32 text_get_us(s32);
extern s32 mp_menu_message_box(void *, s32, s32, s32, s32, f32);
extern void mp_menu_disconnect_us(void *, u8 *, u8 *);
extern void gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 mp_menu_notice_handler_us(void *, s32);
extern void mp_menu_apply_requests(void *);
extern s32 net_get_request_status_us(void);
extern void net_set_request_status_us(s32);
extern void ez_net_ctl_get_status_us(u8 *, u8 *, s32);

/* Per-frame update of the menu manager: gives the input to the current screen and updates it. */
void mp_menu_manager_update_us(MpMenuManager *manager)
{
    u8 a[0x40];
    u8 b[0x40];
    u8 c[0x40];
    s32 s19;
    s32 str;
    s32 n;
    s32 i;
    MpMenuScreen *o;
    s32 ev;


    mp_menu_busy_icon_hide();
    s19 = mp_menu_pad_event(manager, mp_active_pad_us);

    if (manager->popup == -1 && mp_network_state_us.notice_pending != 0 && manager->ids[manager->current] != 0x21) {
        if (mp_network_state_us.unk_868 != 2) {
            str = (s32)(&mp_network_state_us.unk_878[4]);
        } else {
            n = mp_strlen_us((&mp_network_state_us.unk_878[4]));
            BY_VERSION(text_to_utf8_n, text_to_utf8_n, text_from_utf8_n)(mp_notice_utf8_text_us, (&mp_network_state_us.unk_878[4]), n < 0x400 ? n : 0x3FF);
            str = (s32)mp_notice_utf8_text_us;
        }
        switch (mp_network_state_us.notice_kind) {
        case 1:
            str = text_get_us(0x1B91);
            break;
        case 2:
            str = text_get_us(0x1B92);
            break;
        case 3:
            str = text_get_us(0x1B93);
            break;
        }
        mp_network_state_us.notice_pending = 0;
        mp_menu_message_box(manager, (s32)mp_menu_empty_text_us, str, 4, 1, 1.6f);
        if (mp_network_state_us.notice_kind >= 2) {
            mp_menu_disconnect_us(manager, a, b);
            return;
        }
    }
    if (manager->current >= 0 || manager->popup >= 0) {
        if (manager->popup >= 0) {
            gui_element_set_flags(mp_menu_frame_elements_us.unk_44, 1, 0);
            gui_element_set_flags(mp_menu_frame_elements_us.unk_4C, 1, 0);
            gui_element_set_flags(mp_menu_frame_elements_us.unk_48, 1, 0);
            gui_element_set_size(mp_menu_frame_elements_us.unk_34, 1.0f, 1.0f);
            gui_element_set_size(mp_menu_frame_elements_us.unk_38, 1.0f, 1.0f);
            if (manager->stack[manager->popup]->vt->fn14(manager->stack[manager->popup], s19) == 0) {
                manager->stack[manager->popup]->vt->fnF8(manager->stack[manager->popup], s19);
            }
            if (manager->current >= 0) {
                o = manager->stack[manager->current];
                if (o->screen_id == 0x21) {
                    o->vt->fn14(o, 0);
                }
            }
        } else if (mp_menu_notice_handler_us(manager, s19) == 0) {
            if (manager->stack[manager->current]->vt->fn14(manager->stack[manager->current], s19) == 0) {
                manager->stack[manager->current]->vt->fnF8(manager->stack[manager->current], s19);
            }
        }
    }
    if (D_001DC1E4_sda == 0) {
        return;
    }
    ev = D_001E1FD0_sda->unk_14;
    D_001E1FD0_sda->unk_14 = 0;
    if (ev == 0 && D_001A612C[0] == 0 && net_get_request_status_us() == 0) {
        manager->idle_frames = 0;
    } else if (manager->idle_disabled == 0) {
        if (mp_network_state_us.error == 2 || ev == 8 || ev == 2) {
            if (++manager->idle_frames >= 0x79 && manager->popup < 0) {
                u8 *buf;
                manager->idle_frames = 0;
                ez_net_ctl_get_status_us(a, c, 0x40);
                buf = mp_menu_empty_text_us;
                if (mp_menu_message_box(manager, text_get_us(0x1189), (s32)buf, BY_VERSION(0x30, 0x30, 0x20), 0, 0.6f) == 0x20) {
                    mp_menu_disconnect_us(manager, a, c);
                    return;
                }
                mp_network_state_us.error = 0;
                net_set_request_status_us(0);
                manager->idle_frames = 0;
            }
        } else {
            if (ev != 0 && ev != 0x3E && ev != 0x2E && ev != 0x12 && ev != 0x2F && ev != 0x27 &&
                ev != 0x26 && ev != 0x4B && ev != 0xF) {
                mp_menu_message_box(manager, (s32)mp_menu_empty_text_us, text_get_us(mp_net_error_text_ids_us[ev]), 4, 0, 0.6f);
            }
        }
    }
    mp_menu_apply_requests(manager);
}
/* localdecomp:end func_L39_006837B0 */
