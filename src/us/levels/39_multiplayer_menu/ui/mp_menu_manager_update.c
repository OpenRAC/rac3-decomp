#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006862D0 (src/levels/39_multiplayer_menu/L39_006862D0.c) */
typedef struct {
    u8 pad0[0x1C0];
    u32 f1C0;
    u32 f1C4;
    u8 pad1C8[0x5C0 - 0x1C8];
} MpMenuPad;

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
    s32 f108;
} MpMenuScreen;
typedef struct MpMenuManager {
    u8 pad0[0x110];
    MpMenuScreen *objs[44];
    s32 f1C0[44];
    s32 f270;
    s32 f274;
    u8 pad278[4];
    s32 f27C;
    u8 f280;
} MpMenuManager;
typedef struct MpNetworkNoticeState {
    u8 pad0[0x2DC];
    s32 f2DC;
    u8 pad2E0[0x85D - 0x2E0];
    u8 b85D;
    u8 pad85E[0x864 - 0x85E];
    u8 b864;
    u8 pad865[0x868 - 0x865];
    s32 f868;
    u8 pad86C[0x87C - 0x86C];
    u8 s87C[1];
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
    s32 f14;
} MpNetEventState;
extern MpNetworkNoticeState mp_network_state_us;
extern s32 D_001A612C[];
extern MpMenuPad *mp_active_pad_us;
__asm__(".extern D_L39_002412E4, 16");
extern u8 mp_notice_utf8_text_us[];
extern u8 mp_menu_empty_text_us[];
extern M_006862D0 mp_menu_frame_elements_us;
extern s32 mp_net_error_text_ids_us[];
__asm__(".extern D_001DC1E4_sda, 4");
__asm__(".extern D_001E1FD0_sda, 4");
extern s32 D_001DC1E4_sda;
extern MpNetEventState *D_001E1FD0_sda;
extern void mp_menu_busy_icon_hide(void);
extern s32 func_00120884(u8 *);
extern void text_to_utf8_n(u8 *, u8 *, s32);
extern s32 func_0037DF98(s32);
extern s32 mp_menu_message_box(void *, s32, s32, s32, s32, f32);
extern void mp_menu_disconnect(void *, u8 *, u8 *);
extern void gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 mp_menu_notice_handler(void *, s32);
extern void mp_menu_apply_requests(void *);
extern s32 func_001962E8(void);
extern void func_001962D8(s32);
extern void func_001375B0(u8 *, u8 *, s32);

void mp_menu_manager_update(MpMenuManager *arg0)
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
    s19 = mp_menu_pad_event((u8 *)arg0, mp_active_pad_us);

    if (arg0->f274 == -1 && mp_network_state_us.b85D != 0 && arg0->f1C0[arg0->f270] != 0x21) {
        if (mp_network_state_us.f868 != 2) {
            str = (s32)mp_network_state_us.s87C;
        } else {
            n = func_00120884(mp_network_state_us.s87C);
            text_to_utf8_n(mp_notice_utf8_text_us, mp_network_state_us.s87C, n < 0x400 ? n : 0x3FF);
            str = (s32)mp_notice_utf8_text_us;
        }
        switch (mp_network_state_us.b864) {
        case 1:
            str = func_0037DF98(0x1B91);
            break;
        case 2:
            str = func_0037DF98(0x1B92);
            break;
        case 3:
            str = func_0037DF98(0x1B93);
            break;
        }
        mp_network_state_us.b85D = 0;
        mp_menu_message_box(arg0, (s32)mp_menu_empty_text_us, str, 4, 1, 1.6f);
        if (mp_network_state_us.b864 >= 2) {
            mp_menu_disconnect(arg0, a, b);
            return;
        }
    }
    if (arg0->f270 >= 0 || arg0->f274 >= 0) {
        if (arg0->f274 >= 0) {
            gui_element_set_flags(mp_menu_frame_elements_us.f44, 1, 0);
            gui_element_set_flags(mp_menu_frame_elements_us.f4C, 1, 0);
            gui_element_set_flags(mp_menu_frame_elements_us.f48, 1, 0);
            gui_element_set_size(mp_menu_frame_elements_us.f34, 1.0f, 1.0f);
            gui_element_set_size(mp_menu_frame_elements_us.f38, 1.0f, 1.0f);
            if (arg0->objs[arg0->f274]->vt->fn14(arg0->objs[arg0->f274], s19) == 0) {
                arg0->objs[arg0->f274]->vt->fnF8(arg0->objs[arg0->f274], s19);
            }
            if (arg0->f270 >= 0) {
                o = arg0->objs[arg0->f270];
                if (o->f108 == 0x21) {
                    o->vt->fn14(o, 0);
                }
            }
        } else if (mp_menu_notice_handler(arg0, s19) == 0) {
            if (arg0->objs[arg0->f270]->vt->fn14(arg0->objs[arg0->f270], s19) == 0) {
                arg0->objs[arg0->f270]->vt->fnF8(arg0->objs[arg0->f270], s19);
            }
        }
    }
    if (D_001DC1E4_sda == 0) {
        return;
    }
    ev = D_001E1FD0_sda->f14;
    D_001E1FD0_sda->f14 = 0;
    if (ev == 0 && D_001A612C[0] == 0 && func_001962E8() == 0) {
        arg0->f27C = 0;
    } else if (arg0->f280 == 0) {
        if (mp_network_state_us.f2DC == 2 || ev == 8 || ev == 2) {
            if (++arg0->f27C >= 0x79 && arg0->f274 < 0) {
                u8 *buf;
                arg0->f27C = 0;
                func_001375B0(a, c, 0x40);
                buf = mp_menu_empty_text_us;
                if (mp_menu_message_box(arg0, func_0037DF98(0x1189), (s32)buf, 0x30, 0, 0.6f) == 0x20) {
                    mp_menu_disconnect(arg0, a, c);
                    return;
                }
                mp_network_state_us.f2DC = 0;
                func_001962D8(0);
                arg0->f27C = 0;
            }
        } else {
            if (ev != 0 && ev != 0x3E && ev != 0x2E && ev != 0x12 && ev != 0x2F && ev != 0x27 &&
                ev != 0x26 && ev != 0x4B && ev != 0xF) {
                mp_menu_message_box(arg0, (s32)mp_menu_empty_text_us, func_0037DF98(mp_net_error_text_ids_us[ev]), 4, 0, 0.6f);
            }
        }
    }
    mp_menu_apply_requests(arg0);
}
/* localdecomp:end func_L39_006837B0 */
