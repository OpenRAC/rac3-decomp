#include "common.h"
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
} Ent4B6DF8;
typedef struct {
    s32 id;
    s32 val;
    s32 idx;
    s32 pad;
} Item_004B7420;
typedef struct {
    u8 pad0[320];
    Item_004B7420 items[96];
    s32 count;
} List_004B7420;
typedef struct {
    s32 v[5];
} Tbl_004B7420;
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

/* declared by functions of L01_004BA278.c, which this file was cut from */
extern void gui_element_set_flags(s32, s32, s32);

/* localdecomp:start func_L01_004C1460 */
extern s32 vendor_fade_frame;
extern s32 vendor_is_fading;
extern GuiTableElement vendor_weapons_gui_table[];
extern f32 fast_cos(f32);
extern f32 quad_ease_out(f32);
extern f32 lerp(f32, f32, f32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern void gui_element_set_size(s32, f32, f32);
extern void gui_container_set_flags(s32, s32, s32);

/* Animates the weapon screen's panels open or, when `closing` is set, shut: from the frame count
   in `vendor_fade_frame` it slides and stretches the frame elements and fades the element table in or
   out. */
void vendor_weapon_panel_animate(s32 closing) {
    f32 t;
    f32 slide;
    f32 upper_y;
    f32 lower_y;
    f32 middle_y;
    s32 alpha;
    s32 i;

    vendor_is_fading = 1;
    if (closing != 0) {
        t = (f32)vendor_fade_frame / 12.0f;
        t = 1.0f - t;
    } else {
        t = (f32)vendor_fade_frame / 15.0f;
    }
    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    slide = (1.0f - fast_cos(t * 3.1415927f)) * 0.5f;
    alpha = quad_ease_out(t) * 128.0f;
    upper_y = lerp(0.65f, 0.45f, slide);
    for (i = 0; i < 2; i++) {
        gui_element_set_position(i + 0x480005, 0.5f, upper_y);
        gui_element_set_position(i + 0x480009, 0.5f, upper_y);
        gui_element_set_position(i + 0x48000D, 0.5f, upper_y);
    }
    lower_y = lerp(0.25f, 0.45f, slide) - 0.187f;
    for (i = 2; i < 4; i++) {
        gui_element_set_position(i + 0x480005, 0.5f, lower_y);
        gui_element_set_position(i + 0x480009, 0.5f, lower_y);
        gui_element_set_position(i + 0x48000D, 0.5f, lower_y);
    }
    gui_element_set_colour(0x480012, (alpha << 24) | 0x1465B7);
    gui_element_set_size(0x480012, 0.84f, slide * 0.56f);
    gui_table_set_alpha(alpha, vendor_weapons_gui_table);
    gui_element_set_flags(0x480026, 1, 0);
    gui_container_set_flags(0x480004, 1, 1);
    middle_y = (upper_y + lower_y) * 0.5f;
    gui_element_set_position(0x480004, 0.5f, middle_y);
    gui_element_set_size(0x480004, 1.0f, lerp(0.145f, 0.57f, slide));
    gui_container_set_flags(0x480003, 1, 1);
    gui_element_set_position(0x480003, 0.5f, middle_y);
    gui_element_set_size(0x480003, 1.0f, lerp(0.13f, 0.57f, slide));
}
/* localdecomp:end func_L01_004C1460 */
