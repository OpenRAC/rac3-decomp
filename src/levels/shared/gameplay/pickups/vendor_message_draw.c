#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pickups/vendor_message_draw.h"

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
} VendorListRow;
typedef struct {
    u8 pad0[320];
    VendorListRow items[96];
    s32 count;
} VendorRowList;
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
} GuiFadeElement;

/* declared by functions of L01_004BA278.c, which this file was cut from */
extern VendorScreenState vendor_screen[];
extern void libc_sprintf(s32, u8 *, s32);

/* localdecomp:start func_L01_004BEA70 */
typedef struct {
    u8 p0[0x3C];
    s32 f3C;
    u8 p40[0x10];
    s32 f50;
    u8 p54[0x10];
    s32 f64;
    u8 p68[0x6DC];
    s32 f744;
} VendorMessageScreen;
extern VendorMessageScreen vendor_screen_004BEA70;
extern f32 vendor_y_scale;
extern s32 display_is_50hz __attribute__((section(".data")));
extern s32 vendor_common_remark_text_id;
extern s32 vendor_remark_text_ids[2];
extern void packet_set_scissor(s32, s32, s32, s32);
extern s32 libc_strlen(char *);
extern s32 rand_below(s32);
extern s32 text_get(s32);
extern void vendor_set_message(s32);
/* the colour word is a 64-bit argument: as a `long` its constant stays one `li` for the scheduler */
extern void vendor_draw_text(long, s32, s32, f32, f32, f32);
__asm__(".extern D_L01_001DAD60, 4");
__asm__(".extern D_L01_001DAD68, 8");

/* Draws the vendor's scrolling message line, advancing it each frame. When a message has
   scrolled past (outside the Ship Upgrades mode and the special vendor), queues a random vendor
   remark. */
void vendor_message_draw(void) {
    f32 scale;
    s32 base_y;
    s32 remark;
    s32 x;
    f32 text_x;
    f32 text_y;

    if (vendor_screen_004BEA70.f50 == 2) {
        base_y = 0x14;
        scale = 1.0f;
        packet_set_scissor(0x4B, 0x163, (s32)(vendor_y_scale * 19.0f + 0.5f), (s32)(vendor_y_scale * 36.0f + 0.5f));
    } else {
        base_y = 0x3C;
        scale = 1.5f;
        packet_set_scissor(0x50, 0x1B0, (s32)(vendor_y_scale * 56.0f + 0.5f), (s32)(vendor_y_scale * 100.0f + 0.5f));
    }
    if (libc_strlen((char *)vendor_screen_004BEA70.f3C) - vendor_screen_004BEA70.f64 / 20 > 0) {
        vendor_screen_004BEA70.f64 += 2;
    } else if (vendor_screen_004BEA70.f744 == 0 && vendor_screen_004BEA70.f50 != 2) {
        remark = rand_below(12);
        if (remark >= 6) {
            vendor_set_message(text_get(vendor_common_remark_text_id));
        } else {
            vendor_set_message(text_get(vendor_remark_text_ids[remark]));
        }
    }
    text_x = (f32)-vendor_screen_004BEA70.f64;
    x = (s32)((f32)base_y * vendor_y_scale + 0.5f);
    if (display_is_50hz != 0) {
        text_y = (f32)(x - 2);
    } else {
        text_y = (f32)x;
    }
    vendor_draw_text(0xF0C070, vendor_screen_004BEA70.f3C, -1, text_x, text_y, scale);
}
/* localdecomp:end func_L01_004BEA70 */
