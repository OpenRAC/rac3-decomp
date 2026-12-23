#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/skin_unlock.h"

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

/* localdecomp:start func_L01_004BAE90 */
extern u8 story_flags[];
extern void objectives_refresh_all(void);
/* Sets the unlocked bit of a skin entry: entries 0-7 and 8-15 are kept in two separate bytes.
   Entries 16 and above set nothing. */
void skin_unlock(u32 entry) {
    if (entry >= 8) {
        entry -= 8;
        if (entry < 8) {
            story_flags[200] |= 1 << entry;
        }
        objectives_refresh_all();
    } else {
        story_flags[62] |= 1 << entry;
        objectives_refresh_all();
    }
}
/* localdecomp:end func_L01_004BAE90 */

/* localdecomp:start func_L01_004BAF08 */
extern u8 skins_unlocked_lo[];
extern u8 skins_unlocked_hi[];
/* Returns the unlocked bit of a skin entry (0-15), or 0 for any higher number. */
s32 skin_unlocked(u32 entry) {
    if (entry >= 8) {
        entry -= 8;
        if (entry < 8) {
            return (skins_unlocked_hi[0] >> entry) & 1;
        }
        return 0;
    }
    return (skins_unlocked_lo[0] >> entry) & 1;
}
/* localdecomp:end func_L01_004BAF08 */

/* localdecomp:start func_L01_004BAF50 */
extern u8 D_00142CC1[];
extern u8 story_flag_20[];
extern u8 level_visited[] __attribute__((section(".sdata")));
extern void skin_unlock(u32 a0);
/* Unlocks skin 1, and skins 2, 3 and 4 when their respective saved flags are set. */
void skin_unlock_earned(void) {
    skin_unlock(1);
    if (D_00142CC1[0] != 0) {
        skin_unlock(2);
    }
    if (story_flag_20[0] != 0) {
        skin_unlock(3);
    }
    if (level_visited[6] != 0) {
        skin_unlock(4);
    }
}
/* localdecomp:end func_L01_004BAF50 */

/* localdecomp:start func_L01_004BAFB8 */
extern s32 skin_unlocked(u32 i);
extern VendorScreenState vendor_screen[];



extern s32 vendor_armor_worn_at_open;
extern u8 vendor_purchase_made;
extern ArmorPriceTable vendor_armor_prices;
extern s32 challenge_mode_active(void);

/* Fills the vendor's list with the armors numbered above the one worn (below 5), each with its
   price and text id. An armor is listed when its unlocked bit is set or challenge mode is
   active. */
void armor_vendor_list(void) {
    ArmorPriceTable prices;
    s32 armor;

    (*(ArmorList *)&vendor_screen).count = 0;
    armor = 1;
    if (vendor_armor_worn_at_open != 0) {
        armor = vendor_armor_worn_at_open + 1;
    }
    vendor_purchase_made = 0;
    prices = vendor_armor_prices;
    for (; armor < 5; armor++) {
        if (((s32 (*)(s32))skin_unlocked)(armor) != 0 || challenge_mode_active() != 0) {
            (*(ArmorList *)&vendor_screen).items[(*(ArmorList *)&vendor_screen).count].idx = armor;
            (*(ArmorList *)&vendor_screen).items[(*(ArmorList *)&vendor_screen).count].val = prices.v[armor];
            (*(ArmorList *)&vendor_screen).items[(*(ArmorList *)&vendor_screen).count].id = armor + 0xEA92;
            (*(ArmorList *)&vendor_screen).count++;
        }
    }
}
/* localdecomp:end func_L01_004BAFB8 */

/* localdecomp:start func_L01_004BB0F0 */
extern s32 skin_unlocked(u32 i);
/* Returns 1 for entry -1, otherwise the entry's skin unlocked bit. */
s32 skin_available(s32 entry) {
    if (entry == -1) {
        return 1;
    }
    return ((s32 (*)(s32))skin_unlocked)(entry);
}
/* localdecomp:end func_L01_004BB0F0 */

/* localdecomp:start func_L01_004BB120 */
extern void skin_unlock_004BB120(u32 a0);
/* Unlocks a skin entry; forwards to skin_unlock. */
void skin_unlock_forward(u32 entry) {
    skin_unlock_004BB120(entry);
}
/* localdecomp:end func_L01_004BB120 */
