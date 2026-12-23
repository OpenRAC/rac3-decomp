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
} VendorListEntry;
typedef struct {
    u8 pad0[320];
    VendorListEntry items[96];
    s32 count;
} VendorEntryList;
typedef struct {
    s32 v[5];
} VendorArmorPrices;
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

/* localdecomp:start func_L01_004C0ED0 */
typedef struct {
    s32 key;
    s32 val;
} VendorLevelSlot;

extern VendorLevelSlot vendor_level_slot_table[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DAE00, 8");

/* Looks a0 up in a key/value table ended by a negative key; -1 when absent. */
s32 vendor_level_slot_find(s32 a0) {
    s32 i;

    for (i = 0; (vendor_level_slot_table[i].key >= 0) & (i < 60); i++) {
        if (a0 == vendor_level_slot_table[i].key) {
            return vendor_level_slot_table[i].val;
        }
    }
    return -1;
}
/* localdecomp:end func_L01_004C0ED0 */
