#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/skin_list.h"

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

/* declared by functions of L01_004BA278.c, which this file was cut from */
extern VendorScreenState vendor_screen[];
extern u8 vendor_purchase_made;

/* localdecomp:start func_L01_004BB140 */
typedef struct {
    s32 w0;
    s32 w4;
    s32 f8;
    s32 fC;
} SkinTableEntry;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} SkinListRow;
typedef struct {
    u8 pad0[320];
    SkinListRow items[96];
    s32 count;
} SkinList;
typedef struct {
    s32 w0;
    void *p4;
    s32 w8;
    s32 wC;
    s32 w10;
    s32 w14;
} SkinListWidgetDesc;
extern SkinTableEntry skin_table[];
extern SkinListWidgetDesc vendor_skin_list_widget_desc;
extern u8 D_L01_002F1900[];
extern u8 D_0014279F[];
extern u8 vendor_purchase_made;
extern s32 vendor_skin_worn;
extern f32 D_L01_001DABAC;
extern f32 D_L01_001DABB0;
extern f32 D_L01_001DABB4;
extern u8 D_L01_001DABB8;
extern f32 D_L01_001DABBC;
extern f32 D_L01_001DABC0;
extern f32 D_L01_001DABC4;
__asm__(".extern D_L01_001DABC8, 1");
__asm__(".extern D_L01_001DABCC, 4");
__asm__(".extern D_L01_001DABAC, 4");
__asm__(".extern D_L01_001DABB0, 4");
__asm__(".extern D_L01_001DABB4, 4");
__asm__(".extern D_L01_001DABB8, 1");
__asm__(".extern D_L01_001DABBC, 4");
__asm__(".extern D_L01_001DABC0, 4");
__asm__(".extern D_L01_001DABC4, 4");
extern u8 func_L01_005147D8(void);
extern s32 skin_available(s32 a0);
extern void skin_unlock_forward(u32 a0);
extern s32 func_L01_00498610(s32);
extern s32 func_L01_004989C0(s32);
extern void func_L01_00498720(s32, SkinListWidgetDesc *);
extern void func_L01_00499780(s32, u8, f32, f32, f32, f32, f32);
extern void func_L01_004997A0(s32, f32, f32, f32, f32);
extern void vendor_skin_list_fill(void);

/* Builds the vendor's skin list from the ten-entry skin table and sets up the list widget that
   shows it. Skins already unlocked cost 0, entries priced 0xFF are left out; returns the number
   of rows. */
s32 skin_list(void) {
    u32 i;
    u32 j;

    vendor_purchase_made = 0;
    (*(SkinList *)&vendor_screen).count = 0;
    vendor_skin_worn = func_L01_005147D8();
    if (D_0014279F[0] != 0) {
        skin_table[6].f8 = 0;
        skin_unlock_forward(10);
    }
    for (i = 0; i < 10; i++) {
        if (skin_available(skin_table[i].fC) != 0) {
            skin_table[i].f8 = 0;
        }
    }
    for (j = 0; j < 10; j++) {
        if (skin_table[j].f8 != 0xFF) {
            (*(SkinList *)&vendor_screen).items[(*(SkinList *)&vendor_screen).count].f8 = skin_table[j].fC;
            (*(SkinList *)&vendor_screen).items[(*(SkinList *)&vendor_screen).count].f4 = skin_table[j].f8;
            (*(SkinList *)&vendor_screen).items[(*(SkinList *)&vendor_screen).count].f0 = 0;
            (*(SkinList *)&vendor_screen).items[(*(SkinList *)&vendor_screen).count].fC = j;
            (*(SkinList *)&vendor_screen).count++;
        }
    }
    func_L01_004989C0(func_L01_00498610(0));
    vendor_skin_list_widget_desc.p4 = D_L01_002F1900;
    vendor_skin_list_widget_desc.w0 = 800;
    vendor_skin_list_widget_desc.wC = (*(SkinList *)&vendor_screen).count;
    func_L01_00498720(func_L01_00498610(0), &vendor_skin_list_widget_desc);
    func_L01_00499780(func_L01_00498610(0), D_L01_001DABB8, D_L01_001DABAC, D_L01_001DABB0, D_L01_001DABB4, D_L01_001DABBC, D_L01_001DABC0);
    func_L01_004997A0(func_L01_00498610(0), 0.5f, 0.77f, D_L01_001DABC4, 0.12f);
    vendor_skin_list_fill();
    return (*(SkinList *)&vendor_screen).count;
}
/* localdecomp:end func_L01_004BB140 */
