#include "common.h"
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
} Ent4BD808;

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

/* localdecomp:start func_L01_004C1CE0 */
typedef struct {
    s32 text_id;
    u8 pad4[4];
    s32 state;
    u8 padC[4];
    f32 width;
    f32 height;
    s32 buttons;
    s32 show_prompt;
} VendorPopupRequest;
extern VendorPopupRequest vendor_popup_request __attribute__((section(".sdata")));

/* Opens the popup box with the given text, size and buttons, if it is idle. Returns 1 if it
   started opening, 0 if the popup was busy. */
s32 popup_show(s32 text_id, f32 width, f32 height, s32 buttons, s32 show_prompt) {
    if (vendor_popup_request.state == 1) {
        vendor_popup_request.text_id = text_id;
        vendor_popup_request.width = width;
        vendor_popup_request.height = height;
        vendor_popup_request.state = 2;
        vendor_popup_request.buttons = buttons;
        vendor_popup_request.show_prompt = show_prompt;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004C1CE0 */
