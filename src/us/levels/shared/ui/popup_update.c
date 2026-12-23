#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004C1838 (src/levels/shared/L01_004C1838.c). */
#include "common.h"
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 dir;
    f32 alpha;
    s32 f20;
    f32 g;
    s32 state;
    u8 pad2C[4];
    f32 x;
    f32 y;
    s32 f38;
    s32 f3C;
} VendorPopupBox;
extern VendorPopupBox vendor_popup_box_us __attribute__((section(".sdata")));
/* localdecomp:start func_L01_004BDC90 */
extern s32 D_L01_002447D0[];
extern u8 *hero_pad_us;
typedef struct {
    u8 pad0[0x90];
    s32 v90;
} VendorScreenPopupView;
extern VendorScreenPopupView vendor_screen_us[];
__asm__(".extern D_001D52FC, 16");
extern s32 func_003B46F0(s32);
extern void list_widget_set_overlay_visible(s32, s32);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern void gui_element_set_size(s32, f32, f32);
extern void gui_element_set_text(s32, s32);
extern s32 func_0037DF98(s32);

s32 popup_update_us(void) {
    s8 vis; s32 visible; s32 result = 0, full;
    f32 width, height, alpha, pad, half, third, w2, h2;
    s32 sel;
    switch (vendor_popup_box_us.state) {
    case 0:
        break;
    case 1:
        list_widget_set_overlay_visible(func_003B46F0(0), 0);
        break;
    case 2:
        list_widget_set_overlay_visible(func_003B46F0(0), 1);
        vendor_popup_box_us.alpha += 0.116666675f;
        D_L01_002447D0[0] = 0;
        vendor_popup_box_us.dir = 1;
        if (vendor_popup_box_us.alpha > 1.0f) vendor_popup_box_us.alpha = 1.0f;
        else if (vendor_popup_box_us.alpha < 0.0f) vendor_popup_box_us.alpha = 0.0f;
        if (vendor_popup_box_us.alpha == 1.0f) vendor_popup_box_us.state = 3;
        break;
    case 3:
        D_L01_002447D0[0] = 0;
        list_widget_set_overlay_visible(func_003B46F0(0), 1);
        result = *(s32 *)(hero_pad_us + 0x1A4) & vendor_popup_box_us.f38;
        if (result) vendor_popup_box_us.state = 4;
        break;
    case 4:
        vendor_screen_us[0].v90 = 0;
        list_widget_set_overlay_visible(func_003B46F0(0), 1);
        vendor_popup_box_us.alpha -= 0.116666675f;
        vendor_popup_box_us.dir = -1;
        if (vendor_popup_box_us.alpha > 1.0f) vendor_popup_box_us.alpha = 1.0f;
        else if (vendor_popup_box_us.alpha < 0.0f) vendor_popup_box_us.alpha = 0.0f;
        if (vendor_popup_box_us.alpha == 0.0f) {
            vendor_popup_box_us.state = 1;
            vendor_screen_us[0].v90 = 0x80;
        }
        break;
    }
    full = vendor_popup_box_us.alpha >= 1.0f;
    visible = vendor_popup_box_us.alpha > 0.0f;
    half = 0.5f;
    gui_element_set_visible(vendor_popup_box_us.a, full);
    third = 0.3f;
    gui_element_set_visible(vendor_popup_box_us.b, full & vendor_popup_box_us.f3C);
    vis = visible;
    gui_element_set_visible(vendor_popup_box_us.c, vis);
    gui_element_set_visible(vendor_popup_box_us.d, vis);
    gui_element_set_visible(vendor_popup_box_us.e, vis);
    gui_element_set_visible(vendor_popup_box_us.f, vis);
    width = vendor_popup_box_us.x;
    height = vendor_popup_box_us.y;
    alpha = vendor_popup_box_us.alpha;
    pad = vendor_popup_box_us.g;
    sel = vendor_popup_box_us.f3C;
    if (full) {
        gui_element_set_position(vendor_popup_box_us.a, half, 0.29000002f - (f32)sel * 0.03f);
        gui_element_set_size(vendor_popup_box_us.a, width, height);
        gui_element_set_text(vendor_popup_box_us.a, func_0037DF98(vendor_popup_box_us.f20));
        gui_element_set_position(vendor_popup_box_us.b, half, height * half + third - 0.02f);
    }
    if (visible) {
        gui_element_set_position(vendor_popup_box_us.c, half, third);
        w2 = (width + pad) * alpha;
        h2 = (height + pad) * alpha;
        gui_element_set_size(vendor_popup_box_us.c, w2, h2);
        gui_element_set_position(vendor_popup_box_us.d, half, third);
        gui_element_set_size(vendor_popup_box_us.d, w2, h2);
        gui_element_set_position(vendor_popup_box_us.e, half, third);
        gui_element_set_size(vendor_popup_box_us.e, w2 + 0.015f, h2 + 0.015f);
    }
    return result;
}
/* localdecomp:end func_L01_004BDC90 */
