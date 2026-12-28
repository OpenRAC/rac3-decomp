#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"
#include "structs/ui_types.h"
#include "structs/globals_gameplay.h"
extern PopupUpdateVendorPopupBox vendor_popup_box_us __attribute__((section(".sdata")));
/* localdecomp:start func_L01_004BDC90 */
extern s32 D_L01_002447D0[];
extern struct Pad *hero_pad_us;
extern struct VendorScreen vendor_screen_us[];
__asm__(".extern D_001D52FC, 16");
extern s32 list_widget_get_us(s32);
extern void list_widget_set_overlay_visible(s32, s32);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern void gui_element_set_size(s32, f32, f32);
extern void gui_element_set_text(s32, s32);
extern s32 text_get_us(s32);
#ifdef VERSION_ASIA
extern s32 help_text_get(s32);
#endif

/* Runs the popup box for one frame: fades it open (state 2), waits for one of its buttons (state
   3), fades it shut (state 4) and lays out its elements. Returns the matching pressed buttons
   while waiting, else 0. */
s32 popup_update_us(void) {
    s8 vis; s32 visible; s32 result = 0, full;
    f32 width, height, alpha, pad, half, third, w2, h2;
    s32 sel;
    switch (vendor_popup_box_us.state) {
    case 0:
        break;
    case 1:
        list_widget_set_overlay_visible(list_widget_get_us(0), 0);
        break;
    case 2:
        list_widget_set_overlay_visible(list_widget_get_us(0), 1);
        vendor_popup_box_us.alpha += 0.116666675f;
        D_L01_002447D0[0] = 0;
        vendor_popup_box_us.dir = 1;
        if (vendor_popup_box_us.alpha > 1.0f) vendor_popup_box_us.alpha = 1.0f;
        else if (vendor_popup_box_us.alpha < 0.0f) vendor_popup_box_us.alpha = 0.0f;
        if (vendor_popup_box_us.alpha == 1.0f) vendor_popup_box_us.state = 3;
        break;
    case 3:
        D_L01_002447D0[0] = 0;
        list_widget_set_overlay_visible(list_widget_get_us(0), 1);
        result = hero_pad_us->pressed & vendor_popup_box_us.unk_38;
        if (result) vendor_popup_box_us.state = 4;
        break;
    case 4:
        vendor_screen_us[0].alpha = 0;
        list_widget_set_overlay_visible(list_widget_get_us(0), 1);
        vendor_popup_box_us.alpha -= 0.116666675f;
        vendor_popup_box_us.dir = -1;
        if (vendor_popup_box_us.alpha > 1.0f) vendor_popup_box_us.alpha = 1.0f;
        else if (vendor_popup_box_us.alpha < 0.0f) vendor_popup_box_us.alpha = 0.0f;
        if (vendor_popup_box_us.alpha == 0.0f) {
            vendor_popup_box_us.state = 1;
            vendor_screen_us[0].alpha = 0x80;
        }
        break;
    }
    full = vendor_popup_box_us.alpha >= 1.0f;
    visible = vendor_popup_box_us.alpha > 0.0f;
    half = 0.5f;
    gui_element_set_visible(vendor_popup_box_us.a, full);
    third = 0.3f;
    gui_element_set_visible(vendor_popup_box_us.b, full & vendor_popup_box_us.unk_3C);
    vis = visible;
    gui_element_set_visible(vendor_popup_box_us.c, vis);
    gui_element_set_visible(vendor_popup_box_us.d, vis);
    gui_element_set_visible(vendor_popup_box_us.e, vis);
    gui_element_set_visible(vendor_popup_box_us.f, vis);
    width = vendor_popup_box_us.x;
    height = vendor_popup_box_us.y;
    alpha = vendor_popup_box_us.alpha;
    pad = vendor_popup_box_us.g;
    sel = vendor_popup_box_us.unk_3C;
    if (full) {
        gui_element_set_position(vendor_popup_box_us.a, half, 0.29000002f - (f32)sel * 0.03f);
        gui_element_set_size(vendor_popup_box_us.a, width, height);
        gui_element_set_text(vendor_popup_box_us.a, ASIA_OR(help_text_get, text_get_us)(vendor_popup_box_us.unk_20));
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
