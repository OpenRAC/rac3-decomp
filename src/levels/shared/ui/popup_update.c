#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef struct {
    s32 id;
    u8 pad4[12];
    u8 b16;
    u8 b17;
    u8 pad18[2];
} VendorPriceSlot;
typedef struct {
    u8 pad0[128];
    s32 cur;
    u8 pad84[188];
    VendorPriceSlot slots[79];
    u8 pad76C[16];
    s32 unk77C;
} VendorScreenState;
typedef struct {
    u8 pad0[124];
    s32 value;
    u8 pad80[112];
} VendorPricedRow;
typedef struct {
    u8 pad0[124];
    s32 value;
    u8 pad80[112];
} VendorPriceRow;
typedef struct {
    u8 active;
    u8 pad[0xEF];
} WeaponRowActiveView;
typedef struct {
    s32 id;
    s32 val;
    s32 idx;
    s32 pad;
} ArmorListRow;
typedef struct {
    u8 pad0[320];
    ArmorListRow items[96];
    s32 count;
} ArmorList;
typedef struct {
    s32 v[5];
} ArmorPriceTable;
typedef struct { u8 p0[72]; s32 f72; } VendorSaveFlags;
typedef struct {
    s32 type;
    u8 b4;
    u8 p5[11];
    u8 b16;
    u8 p17[2];
    u8 b19;
} VendorFlagRow;
typedef struct {
    u8 p0[320];
    VendorFlagRow e[76];
    u8 p1[1856 - 320 - 76 * 20];
    s32 count;
    u8 p2[44];
    s32 f1904;
    u8 p3[4];
    s32 f1912;
} VendorFlagScreen;
typedef struct {
    char pad[1916];
    s32 v;
} VendorDiscountScreen;
typedef struct {
    s32 id;
    s32 f4;
    s32 kind;
    s32 color;
    u8 pad[32];
} GuiTableElement;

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
extern VendorPopupBox vendor_popup_box __attribute__((section(".sdata")));

/* localdecomp:start func_L01_004C1838 */
extern s32 D_L01_00244750[];
extern u8 *hero_pad;
typedef struct {
    u8 pad0[0x90];
    s32 v90;
} VendorScreenPopupView;
extern VendorScreenPopupView vendor_screen[];
__asm__(".extern D_001D52FC, 16");
extern s32 list_widget_get(s32);
extern void list_widget_set_overlay_visible(s32, s32);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern void gui_element_set_size(s32, f32, f32);
extern void gui_element_set_text(s32, s32);
extern s32 text_get(s32);

/* Runs the popup box for one frame: fades it open (state 2), waits for one of its buttons (state
   3), fades it shut (state 4) and lays out its elements. Returns the matching pressed buttons
   while waiting, else 0. */
s32 popup_update(void) {
    s8 vis; s32 visible; s32 pressed = 0, fully_open;
    f32 width, height, openness, padding, center_x, center_y, frame_width, frame_height;
    s32 show_prompt;
    switch (vendor_popup_box.state) {
    case 0:
        break;
    case 1:
        list_widget_set_overlay_visible(list_widget_get(0), 0);
        break;
    case 2:
        list_widget_set_overlay_visible(list_widget_get(0), 1);
        vendor_popup_box.alpha += 0.14000001f;
        D_L01_00244750[0] = 0;
        vendor_popup_box.dir = 1;
        if (vendor_popup_box.alpha > 1.0f) vendor_popup_box.alpha = 1.0f;
        else if (vendor_popup_box.alpha < 0.0f) vendor_popup_box.alpha = 0.0f;
        if (vendor_popup_box.alpha == 1.0f) vendor_popup_box.state = 3;
        break;
    case 3:
        D_L01_00244750[0] = 0;
        list_widget_set_overlay_visible(list_widget_get(0), 1);
        pressed = *(s32 *)(hero_pad + 0x1A4) & vendor_popup_box.f38;
        if (pressed) vendor_popup_box.state = 4;
        break;
    case 4:
        /* the vendor's +0x90 is held at 0 while the popup is up */
        vendor_screen[0].v90 = 0;
        list_widget_set_overlay_visible(list_widget_get(0), 1);
        vendor_popup_box.alpha -= 0.14000001f;
        vendor_popup_box.dir = -1;
        if (vendor_popup_box.alpha > 1.0f) vendor_popup_box.alpha = 1.0f;
        else if (vendor_popup_box.alpha < 0.0f) vendor_popup_box.alpha = 0.0f;
        if (vendor_popup_box.alpha == 0.0f) {
            vendor_popup_box.state = 1;
            vendor_screen[0].v90 = 0x80;
        }
        break;
    }
    fully_open = vendor_popup_box.alpha >= 1.0f;
    visible = vendor_popup_box.alpha > 0.0f;
    center_x = 0.5f;
    gui_element_set_visible(vendor_popup_box.a, fully_open);
    center_y = 0.3f;
    gui_element_set_visible(vendor_popup_box.b, fully_open & vendor_popup_box.f3C);
    vis = visible;
    gui_element_set_visible(vendor_popup_box.c, vis);
    gui_element_set_visible(vendor_popup_box.d, vis);
    gui_element_set_visible(vendor_popup_box.e, vis);
    gui_element_set_visible(vendor_popup_box.f, vis);
    width = vendor_popup_box.x;
    height = vendor_popup_box.y;
    openness = vendor_popup_box.alpha;
    padding = vendor_popup_box.g;
    show_prompt = vendor_popup_box.f3C;
    if (fully_open) {
        gui_element_set_position(vendor_popup_box.a, center_x, 0.29000002f - (f32)show_prompt * 0.03f);
        gui_element_set_size(vendor_popup_box.a, width, height);
        gui_element_set_text(vendor_popup_box.a, text_get(vendor_popup_box.f20));
        gui_element_set_position(vendor_popup_box.b, center_x, height * center_x + center_y - 0.02f);
    }
    if (visible) {
        gui_element_set_position(vendor_popup_box.c, center_x, center_y);
        frame_width = (width + padding) * openness;
        frame_height = (height + padding) * openness;
        gui_element_set_size(vendor_popup_box.c, frame_width, frame_height);
        gui_element_set_position(vendor_popup_box.d, center_x, center_y);
        gui_element_set_size(vendor_popup_box.d, frame_width, frame_height);
        gui_element_set_position(vendor_popup_box.e, center_x, center_y);
        gui_element_set_size(vendor_popup_box.e, frame_width + 0.015f, frame_height + 0.015f);
    }
    return pressed;
}
/* localdecomp:end func_L01_004C1838 */
