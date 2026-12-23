#include "common.h"
#include "names/levels/boot_elf.h"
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

/* declared by functions of L01_004BA278.c, which this file was cut from */
extern VendorScreenState vendor_screen[];
extern void libc_sprintf(s32, u8 *, s32);

/* localdecomp:start func_L01_004BEC88 */
extern void libc_sprintf(s32, u8 *, s32);
extern s32 number_separators_off[];
extern char number_format_millions[];
extern char number_format_thousands[];
extern char number_format_plain[];

/* Writes a number into buf as text, with thousands separators when the menu word at +0x44 is 0
   (probably the English language setting), otherwise as plain digits. */
void format_number_grouped(char *buf, s32 value) {
    if (number_separators_off[0] == 0) {
        if (value > 999999) {
            ((s32 (*)(char *, const char *, ...))libc_sprintf)(buf, number_format_millions, value / 1000000, (value / 1000) % 1000, value % 1000);
        } else if (value >= 1000) {
            ((s32 (*)(char *, const char *, ...))libc_sprintf)(buf, number_format_thousands, value / 1000, value % 1000);
        } else {
            ((s32 (*)(char *, const char *, ...))libc_sprintf)(buf, number_format_plain, value);
        }
    } else {
        ((s32 (*)(char *, const char *, ...))libc_sprintf)(buf, number_format_plain, value);
    }
}
/* localdecomp:end func_L01_004BEC88 */
