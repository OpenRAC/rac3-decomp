#include "common.h"

/* localdecomp:start func_L39_006992D8 */
/*
 * mp_message_box_screen_input: Handles one menu event for the message box screen (screen 11)
 * and returns 1 when used. It places the text widget and the buttons for the size in use (the
 * short box has the size parameter 0.6) and the highlight on the selected button. Up and Down
 * are swallowed, Left and Right move the highlight to the next enabled button (move sound 3).
 * Cross (7) picks the highlighted button and stores its result in +0x2A8: 1 Yes, 2 No, 4 OK, 8
 * Cancel, 0x10 Retry, 0x20 Disconnect; then the box closes (request 0x2C). If the extra flag
 * (+0x2B5) is set and the connection state D_001A43E8[0] is not 2, any event closes it with the
 * result 0x40 (connection lost). Triangle (5) is swallowed when there are two or more buttons,
 * so a question cannot be dismissed that way.
 */
typedef struct S_006992D8_obj S_006992D8_obj;

typedef struct {
    char pad0[0x28];
    void (*m28)(S_006992D8_obj *, f32, f32);
    char pad2C[0x4];
    void (*m30)(S_006992D8_obj *, f32 *, f32 *);
    char pad34[0x4];
    void (*m38)(S_006992D8_obj *, f32, f32);
    char pad3C[0x9C];
    void (*mD8)(S_006992D8_obj *, f32, f32);
} S_006992D8_vt;

struct S_006992D8_obj {
    char pad[0x60];
    S_006992D8_vt *vt;
};

typedef struct {
    char pad0[0x110];
    S_006992D8_obj *f110[3];
    S_006992D8_obj *f11C;
    char pad120[0x170];
    s32 f290;
    char pad294[0x14];
    s32 f2A8;
    s32 f2AC;
    f32 f2B0;
    u8 f2B4;
    u8 f2B5;
} S_006992D8_self;

typedef struct {
    char pad0[0x284];
    s32 f284;
} S_006992D8_g;

extern S_006992D8_g *D_L39_00247914;
extern S_006992D8_g *D_001DC204_sda;
extern f32 D_001DC9AC_sda;
extern f32 D_001DC9B0_sda;
__asm__(".extern D_001DC204_sda, 4");
__asm__(".extern D_001DC9AC_sda, 4");
__asm__(".extern D_001DC9B0_sda, 4");
typedef struct {
    f32 f0;
    f32 f4;
} S_006992D8_lit;

extern S_006992D8_lit D_L39_002480D0;
extern s32 D_001A43E8[];
extern void func_L39_00689F00(void *, f32, f32, f32, f32, f32, f32, s32, s32, s32);
extern s32 func_L39_0068B1E0(void *, s32);
extern void func_L39_00688340(s32, s32, s32);
extern void func_L39_0068B2F8(void *, s32, s32);
extern s32 func_L39_0068AEF8(void *, s32);

s32 func_L39_006992D8(u8 *menu_bytes, s32 event)
{
    S_006992D8_self *menu = (S_006992D8_self *)menu_bytes;
    S_006992D8_obj *widget;
    f32 x;
    f32 y;
    s32 r;
    s32 ok;
    s32 sel;

    if (menu->f2B0 != 0.6f) {
        widget = menu->f110[0];
        widget->vt->m38(widget, D_001DC9AC_sda, 0.65f);
        widget = menu->f110[0];
        widget->vt->mD8(widget, 0.0f, -0.064f);
        widget = menu->f11C;
        widget->vt->m28(widget, 0.5f, 0.65f);
    } else {
        widget = menu->f110[0];
        widget->vt->m38(widget, D_001DC9AC_sda, D_001DC9B0_sda);
        widget = menu->f110[0];
        widget->vt->mD8(widget, 0.0f, 0.0f);
        widget = menu->f11C;
        widget->vt->m28(widget, D_L39_002480D0.f4, 0.6125f);
    }
    if (menu->f2B4 != 0) {
        widget = menu->f110[0];
        widget->vt->m38(widget, 0.8f, 0.8f);
        widget = menu->f110[0];
        widget->vt->mD8(widget, 0.0f, -0.064f);
        widget = menu->f11C;
        widget->vt->m28(widget, 0.5f, 0.7f);
    }
    if (menu->f290 >= 0) {
        widget = menu->f110[menu->f290];
        widget->vt->m30(widget, &x, &y);
        func_L39_00689F00(menu, x, y, 0.2f, 0.05f, 0.0f, 0.0f, 0, 3, 3);
    }

    if (event == 1 || event == 2) {
        return 1;
    }
    if (event == 3 || event == 4) {
        r = func_L39_0068B1E0(menu, -1);
        if (r != -1) {
            func_L39_00688340(3, 0, 0);
        }
        func_L39_0068B2F8(menu, r, event);
        return 1;
    }
    if (func_L39_0068AEF8(menu, event) != 0) {
        return 1;
    }
    if (menu->f2B5 != 0 && D_001A43E8[0] != 2) {
        menu->f2A8 = 0x40;
        D_L39_00247914->f284 = 0x2C;
        return 1;
    }
    if (event == 7) {
        func_L39_00688340(4, 0, 0);
        ok = 0;
        sel = menu->f290;
        if (sel == 1) {
            menu->f2A8 = 1;
            ok = 1;
        } else if (sel == 2) {
            menu->f2A8 = 2;
            ok = 1;
        } else if (sel == 3) {
            menu->f2A8 = 4;
            ok = 1;
        } else if (sel == 4) {
            menu->f2A8 = 8;
            ok = 1;
        } else if (sel == 5) {
            menu->f2A8 = 0x10;
            ok = 1;
        } else if (sel == 6) {
            menu->f2A8 = 0x20;
            ok = 1;
        } else if (D_001A43E8[0] != 2) {
            menu->f2A8 = 0x40;
            ok = 1;
        }
        if (ok) {
            D_001DC204_sda->f284 = 0x2C;
            return 1;
        }
        return 0;
    }
    if (event == 5 && menu->f2AC >= 2) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_006992D8 */
