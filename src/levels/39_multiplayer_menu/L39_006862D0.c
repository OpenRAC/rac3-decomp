#include "common.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);

typedef struct {
    u8 pad0[0x60];
    void *f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} S_00683550;
typedef struct {
    u8 pad0[0x48];
    s32 f48;
} T_00683550;

typedef struct Vt_00685D48 {
    u8 pad_00[0x30];
    s32 (*f30)(void *, void *, void *);
    s32 (*f34)(void *, void *, void *);
} Vt_00685D48;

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
} Pad_00686138;

/* localdecomp:start func_L39_006862D0 */
/*
 * mp_menu_manager_update: Per-frame update of the lobby's screen manager (45 screen slots, ids
 * 0 to 42; 0x2C means back and 0x2D nothing). It runs func_L39_00689610 first, then reads the
 * pad (mp_menu_pad_event). A pending server notice (flag in the player record, kind in +0x864,
 * texts 0x1B91 to 0x1B93) is shown in the message box, and the kinds 2 and above end in the
 * disconnect step (func_L39_00688108). The event goes to the topmost popup first (screen method
 * +0x14, then the default +0xF8), or else to the global handler func_L39_006879E0 and then the
 * current screen. Then it follows the network: with no network event and no traffic the idle
 * counter (+0x27C) resets; otherwise after 0x79 frames of waiting it asks in a box (text
 * 0x1189) whether to keep waiting or disconnect, and a network event code that is not in the
 * quiet set (0x3E, 0x2E, 0x12, 0x2F, 0x27, 0x26, 0x4B, 0xF) shows its error text (table
 * D_L39_004AE0C8) in a message box. It ends by applying the screen change requests
 * (mp_menu_apply_requests). The port hooks this function.
 */
typedef struct VT_006862D0 {
    u8 pad0[0x14];
    s32 (*handle_event)(void *, s32);
    u8 pad18[0xF8 - 0x18];
    void (*default_event)(void *, s32);
} VT_006862D0;
typedef struct Obj_006862D0 {
    u8 pad0[0x60];
    VT_006862D0 *vt;
    u8 pad64[0x108 - 0x64];
    s32 screen_id;
} Obj_006862D0;
typedef struct P_006862D0 {
    u8 pad0[0x110];
    Obj_006862D0 *stack[44];
    s32 ids[44];
    s32 current;
    s32 popup;
    u8 pad278[4];
    s32 idle_frames;
    u8 idle_disabled;
} P_006862D0;
typedef struct G_006862D0 {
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
} G_006862D0;
typedef struct M_006862D0 {
    u8 pad0[0x34];
    s32 f34;
    s32 f38;
    u8 pad3C[0x44 - 0x3C];
    s32 f44;
    s32 f48;
    s32 f4C;
} M_006862D0;
typedef struct Q_006862D0 {
    u8 pad0[0x14];
    s32 net_event;
} Q_006862D0;
extern G_006862D0 D_001A5CD0;
extern s32 D_001A5FAC[];
extern Pad_00686138 *D_L39_00241164;
__asm__(".extern D_L39_00241164, 16");
extern u8 D_L39_00372AC0[];
extern u8 D_L39_002479A0[];
extern M_006862D0 D_L39_003D2880;
extern s32 D_L39_004AE0C8[];
__asm__(".extern D_001DC204_sda, 4");
__asm__(".extern D_001E2050_sda, 4");
extern s32 D_001DC204_sda;
extern Q_006862D0 *D_001E2050_sda;
extern void func_L39_00689610(void);
extern s32 func_00120884(u8 *);
extern void func_L39_005958A0(u8 *, u8 *, s32);
extern s32 func_00381FF0(s32);
extern s32 func_L39_006872E8(void *, s32, s32, s32, s32, f32);
extern void func_L39_00688108(void *, u8 *, u8 *);
extern void func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 func_L39_006879E0(void *, s32);
extern void func_L39_00686E40(void *);
extern s32 func_001961F8(void);
extern void func_001961E8(s32);
extern void func_001375B0(u8 *, u8 *, s32);

void func_L39_006862D0(P_006862D0 *self)
{
    u8 net_status[0x40];
    u8 disconnect_message[0x40];
    u8 status_message[0x40];
    s32 event;
    s32 message;
    s32 notice_len;
    s32 i;
    Obj_006862D0 *screen;
    s32 net_event;


    func_L39_00689610();
    event = func_L39_00686138((u8 *)self, D_L39_00241164);

    if (self->popup == -1 && D_001A5CD0.notice_pending != 0 && self->ids[self->current] != 0x21) {
        if (D_001A5CD0.f868 != 2) {
            message = (s32)D_001A5CD0.notice_text;
        } else {
            notice_len = func_00120884(D_001A5CD0.notice_text);
            func_L39_005958A0(D_L39_00372AC0, D_001A5CD0.notice_text, notice_len < 0x400 ? notice_len : 0x3FF);
            message = (s32)D_L39_00372AC0;
        }
        switch (D_001A5CD0.notice_kind) {
        case 1:
            message = func_00381FF0(0x1B91);
            break;
        case 2:
            message = func_00381FF0(0x1B92);
            break;
        case 3:
            message = func_00381FF0(0x1B93);
            break;
        }
        D_001A5CD0.notice_pending = 0;
        func_L39_006872E8(self, (s32)D_L39_002479A0, message, 4, 1, 1.6f);
        if (D_001A5CD0.notice_kind >= 2) {
            func_L39_00688108(self, net_status, disconnect_message);
            return;
        }
    }
    if (self->current >= 0 || self->popup >= 0) {
        if (self->popup >= 0) {
            func_L01_00516AA0(D_L39_003D2880.f44, 1, 0);
            func_L01_00516AA0(D_L39_003D2880.f4C, 1, 0);
            func_L01_00516AA0(D_L39_003D2880.f48, 1, 0);
            func_L01_00517538(D_L39_003D2880.f34, 1.0f, 1.0f);
            func_L01_00517538(D_L39_003D2880.f38, 1.0f, 1.0f);
            if (self->stack[self->popup]->vt->handle_event(self->stack[self->popup], event) == 0) {
                self->stack[self->popup]->vt->default_event(self->stack[self->popup], event);
            }
            if (self->current >= 0) {
                screen = self->stack[self->current];
                if (screen->screen_id == 0x21) {
                    screen->vt->handle_event(screen, 0);
                }
            }
        } else if (func_L39_006879E0(self, event) == 0) {
            if (self->stack[self->current]->vt->handle_event(self->stack[self->current], event) == 0) {
                self->stack[self->current]->vt->default_event(self->stack[self->current], event);
            }
        }
    }
    if (D_001DC204_sda == 0) {
        return;
    }
    net_event = D_001E2050_sda->net_event;
    D_001E2050_sda->net_event = 0;
    if (net_event == 0 && D_001A5FAC[0] == 0 && func_001961F8() == 0) {
        self->idle_frames = 0;
    } else if (self->idle_disabled == 0) {
        if (D_001A5CD0.f2DC == 2 || net_event == 8 || net_event == 2) {
            if (++self->idle_frames >= 0x79 && self->popup < 0) {
                u8 *buf;
                self->idle_frames = 0;
                func_001375B0(net_status, status_message, 0x40);
                buf = D_L39_002479A0;
                if (func_L39_006872E8(self, func_00381FF0(0x1189), (s32)buf, 0x20, 0, 0.6f) == 0x20) {
                    func_L39_00688108(self, net_status, status_message);
                    return;
                }
                D_001A5CD0.f2DC = 0;
                func_001961E8(0);
                self->idle_frames = 0;
            }
        } else {
            if (net_event != 0 && net_event != 0x3E && net_event != 0x2E && net_event != 0x12 && net_event != 0x2F && net_event != 0x27 &&
                net_event != 0x26 && net_event != 0x4B && net_event != 0xF) {
                func_L39_006872E8(self, (s32)D_L39_002479A0, func_00381FF0(D_L39_004AE0C8[net_event]), 4, 0, 0.6f);
            }
        }
    }
    func_L39_00686E40(self);
}
/* localdecomp:end func_L39_006862D0 */
