#include "common.h"

/* localdecomp:start func_L39_00690890 */
/*
 * mp_buddies_screen_enter: Opens the BUDDIES screen (screen 4, vtable D_L39_0047C820) (vtable
 * +0xEC): sets the title BUDDIES (text 0xFC0), the footers (0x124 and 0xCD5), the panels and
 * separators, opens the menu (mp_menu_enter), places the highlight (func_L39_0068A2D0) and
 * clears the details panel (func_L39_006918A8).
 */
typedef struct S_00690890_V S_00690890_V;
typedef struct S_00690890_O { u8 pad[0x60]; S_00690890_V *vt; } S_00690890_O;
struct S_00690890_V {
    u8 p0[0x1C]; void (*f1C)(S_00690890_O *, s32, s32);
    u8 p20[0x18]; void (*f38)(S_00690890_O *, f32, f32);
    u8 p3C[4]; void (*f40)(S_00690890_O *, s32);
    u8 p44[8]; void (*f4C)(S_00690890_O *, s32, s32);
    u8 p50[0x1C]; void (*f6C)(S_00690890_O *, s32, void *);
    u8 p70[0x14]; void (*f84)(S_00690890_O *, s32);
    u8 p88[8]; void (*f90)(S_00690890_O *, f32);
    void (*f94)(S_00690890_O *, f32);
    u8 p98[0x1C]; void (*fB4)(S_00690890_O *);
    u8 pB8[0x2C]; void (*fE4)(S_00690890_O *, f32);
};
typedef struct S_00690890_E { s32 a; u8 pad[0x24]; } S_00690890_E;

extern u8 D_L39_00247D38[];
extern f32 D_L39_00247D44;
extern f32 D_L39_00247D48;
extern f32 D_L39_00247D4C;
extern f32 D_L39_00247D54;
extern f32 D_L39_00247D58;
extern f32 D_L39_00247D5C;
__asm__(".extern D_001DC630_sda, 4");
__asm__(".extern D_001DC640_sda, 4");
extern f32 D_001DC630_sda, D_001DC640_sda;
extern S_00690890_E D_001FD630[];
extern s32 func_L39_0067F100(s32);
extern void func_L39_0068A9B8(s32);
extern s32 func_00381FF0(s32);
extern void func_L39_00689BD8(void *, s32);
extern void func_L39_00689D28(void *, s32);
extern void func_L39_00689DB8(void *, s32);
extern void func_L39_0068A6D0(void *, s32, f32, f32, f32, f32, u32);
extern void func_L39_0068A7B8(void *, s32, f32, f32, f32, f32, u32);
extern void func_L39_0068A4A8(void *, s32, s32, f32, f32, f32, f32, u32);
extern void func_L39_0068A2D0(void *, s32, s32, s32, f32, f32);
extern void func_L39_0068AAB8(void *);
extern void func_L39_006918A8(void *);

void func_L39_00690890(u8 *menu) {
    void *help_lines[1];
    S_00690890_O **field_ptr;
    S_00690890_O *widget;
    f32 scale;
    s32 i;
    s32 has_entry;
    s32 j;

    help_lines[0] = D_L39_00247D38;
    func_L39_0067F100(0x230000);
    func_L39_0068A9B8(0);
    func_L39_00689BD8(menu, func_00381FF0(0xFC0));
    func_L39_00689D28(menu, func_00381FF0(0x124));
    func_L39_00689DB8(menu, func_00381FF0(0xCD5));
    func_L39_0068A6D0(menu, 0, 0.273f, 0.5f, 0.367f, 0.72f, 0x332299DE);
    func_L39_0068A7B8(menu, 0, D_001DC640_sda, D_L39_00247D54, D_L39_00247D58, D_L39_00247D5C, 0x331465B7);
    func_L39_0068A4A8(menu, 0, 10, 0.273f, 0.2747f, 0.056f, 0.35f, 0x332299DE);
    func_L39_0068A2D0(menu, 0, 3, 3, 2.0f, 2.0f);
    func_L39_0068A6D0(menu, 1, 0.687f, 0.773f, 0.45f, 0.172f, 0x332299DE);
    func_L39_0068A4A8(menu, 1, 2, D_001DC630_sda, D_L39_00247D44, D_L39_00247D48, D_L39_00247D4C, 0x332299DE);
    func_L39_0068A6D0(menu, 2, 0.687f, 0.411f, 0.45f, 0.539f, 0x332299DE);
    func_L39_0068A4A8(menu, 2, 10, 0.687f, 0.203f, 0.047f, 0.4f, 0x332299DE);
    func_L39_0068AAB8(menu);

    widget = *(S_00690890_O **)(menu + 0x120); widget->vt->f1C(widget, 1, 0);
    widget = *(S_00690890_O **)(menu + 0x110); widget->vt->f6C(widget, 1, help_lines);
    widget = *(S_00690890_O **)(menu + 0x110); widget->vt->f1C(widget, 2, 0);
    widget = *(S_00690890_O **)(menu + 0x110); widget->vt->f84(widget, 1);
    widget = *(S_00690890_O **)(menu + 0x110); widget->vt->f90(widget, 0.056f);
    widget = *(S_00690890_O **)(menu + 0x110); widget->vt->f94(widget, 0.8f);
    widget = *(S_00690890_O **)(menu + 0x110); widget->vt->fE4(widget, 0.34f);
    widget = *(S_00690890_O **)(menu + 0x124); widget->vt->f1C(widget, 1, 0);

    field_ptr = (S_00690890_O **)(menu + 0x124);
    i = 10;
    scale = 1.0f;
    do {
        i--;
        widget = *field_ptr; widget->vt->f38(widget, scale, scale);
        widget = *field_ptr; widget->vt->f40(widget, 1);
        widget = *field_ptr; widget->vt->f4C(widget, 0x40, 1);
        widget = *field_ptr; widget->vt->fB4(widget);
        field_ptr++;
    } while (i >= 0);

    widget = *(S_00690890_O **)(menu + 0x150); widget->vt->f1C(widget, 0, 0);
    widget = *(S_00690890_O **)(menu + 0x154); widget->vt->f1C(widget, 0, 0);
    widget = *(S_00690890_O **)(menu + 0x158); widget->vt->f1C(widget, 0, 0);
    widget = *(S_00690890_O **)(menu + 0x15C); widget->vt->f1C(widget, 0, 0);
    widget = *(S_00690890_O **)(menu + 0x114); widget->vt->f4C(widget, 0x40, 1);
    widget = *(S_00690890_O **)(menu + 0x118); widget->vt->f4C(widget, 0x40, 1);
    widget = *(S_00690890_O **)(menu + 0x11C); widget->vt->f4C(widget, 0x40, 1);
    widget = *(S_00690890_O **)(menu + 0x120); widget->vt->f4C(widget, 0x40, 1);

    has_entry = 0;
    j = 0;
    do {
        s32 found = has_entry | (D_001FD630[j].a >= 0);
        has_entry = found != 0;
        if (has_entry) break;
        j++;
    } while (j < 11);
    if (has_entry) {
        widget = *(S_00690890_O **)(menu + 0x118); widget->vt->f1C(widget, 3, 0);
        widget = *(S_00690890_O **)(menu + 0x118); widget->vt->f4C(widget, 0x40, 1);
    } else {
        widget = *(S_00690890_O **)(menu + 0x118); widget->vt->f1C(widget, 2, 0);
        widget = *(S_00690890_O **)(menu + 0x118); widget->vt->f4C(widget, 0x40, 0);
    }
    func_L39_006918A8(menu);
    menu[0x2A8] = 1;
}
/* localdecomp:end func_L39_00690890 */
