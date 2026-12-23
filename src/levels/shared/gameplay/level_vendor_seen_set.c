#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/level_vendor_seen_set.h"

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

/* declared by functions of L01_004BA278.c, which this file was cut from */
extern u8 story_flags[];

/* localdecomp:start func_L01_004C0F28 */
extern u8 story_flags[];
extern s32 vendor_level_slot_find(s32 a0);
/* Sets bit `kind` of the byte in `story_flags` that belongs to `level` (looked up by
   `vendor_level_slot_find`); does nothing for a level that is not in the table. A vendor moby calls it
   with its vendor kind when the hero comes near, probably to record that it has been found. */
void level_vendor_seen_set(s32 level, s32 kind) {
    s32 slot = vendor_level_slot_find(level);
    if (slot >= 0) story_flags[slot] |= 1 << kind;
}
/* localdecomp:end func_L01_004C0F28 */

/* localdecomp:start func_L01_004C0F78 */
extern s32 vendor_level_slot_find(s32 a0);
extern u8 story_flags[];

/* Tests bit `bit` of the level's byte in `story_flags` and returns 1 if it is set. It also clears
   every other bit of that byte. Returns 0 for a level that is not in the table. */
s32 func_L01_004C0F78(s32 level, s32 bit) {
    s32 slot = ((s32 (*)(s32, s32))vendor_level_slot_find)(level, bit);
    if (slot >= 0) {
        story_flags[slot] &= 1 << bit;
        return story_flags[slot] != 0;
    }
    return 0;
}
/* localdecomp:end func_L01_004C0F78 */

/* localdecomp:start func_L01_004C0FD0 */
extern s32 vendor_close_argument;

/* Stores the value that the vendor hands to game_mode_pop when it closes (`vendor_close_argument`). */
void vendor_set_close_argument(s32 value) {
    vendor_close_argument = value;
}
/* localdecomp:end func_L01_004C0FD0 */

/* localdecomp:start func_L01_004C0FD8 */
extern void gui_element_set_colour(int a, int b);

/* Finds the entry for `element_id` in a GUI element table (48 bytes an entry, ended by id 0),
   stores the new color in it and applies it to the element. */
void gui_table_set_color(int *elements, int element_id, int color)
{
    while (elements[0] != 0) {
        if (elements[0] == element_id) {
            elements[3] = color;
            gui_element_set_colour(elements[0], color);
            return;
        }
        elements += 12;
    }
}
/* localdecomp:end func_L01_004C0FD8 */
