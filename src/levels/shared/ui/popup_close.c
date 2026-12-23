#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/popup_close.h"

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

/* declared by functions of L01_004BA278.c, which this file was cut from */
extern s32 D_001426A8[];

/* localdecomp:start func_L01_004C1E78 */
extern s32 vendor_popup_state[] __attribute__((section(".sdata")));

/* Returns 1 when the popup box is idle. Otherwise it tells the popup to close (state 4) and
   returns 0, so a caller can retry until it is free. */
s32 popup_close(void) {
    if (vendor_popup_state[0] != 1) {
        vendor_popup_state[0] = 4;
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L01_004C1E78 */

/* localdecomp:start func_L01_004C1EA0 */
typedef struct {
    s32 state;
    u8 pad4[8];
    s32 held;
    u8 pad10[0x90];
} VendorCardSlot;
typedef struct {
    u8 pad0[8];
    VendorCardSlot pads[2];
    u8 pad148[0x14];
    s32 f15C;
    u8 pad160[4];
    s32 f164;
    s32 f168;
} VendorCardSlots;
typedef struct {
    u8 pad0[0x38];
    s32 state;
    u8 pad3C[0x708];
    s32 f744;
    u8 pad748[0x28];
    s32 f770;
    u8 pad774[4];
    s32 f778;
} VendorSaveCheckState;
extern VendorSaveCheckState vendor_screen;
extern VendorCardSlots memory_card_state;
extern s32 D_001426A8[];
extern void vendor_discount_messages(void);
extern s32 popup_close(void);
extern s32 vendor_popup_show(s32);
extern void vendor_weapon_list(s32);
extern void vendor_flags_refresh(void);

/* Runs the vendor's popup messages each frame. The ordinary vendor goes to `vendor_discount_messages`;
   with vendor +0x744 set it checks the memory cards, probably for an earlier game's save, and
   reports how many returning weapons that unlocked. */
void func_L01_004C1EA0(void) {
    s32 weapons_found;

    if (vendor_screen.f744 == 0) {
        vendor_discount_messages();
        return;
    }
    /* 0/1 start a card check, 2/3 report slot 1, 4 start slot 2, 5 report slot 2, 6 done */
    switch (vendor_screen.state) {
    case 0:
    case 1:
        if (vendor_screen.f770 != 0) {
            vendor_screen.state = 6;
            break;
        }
        if (memory_card_state.f15C < 3 && memory_card_state.f164 < 0 &&
            memory_card_state.pads[0].state == 2 && memory_card_state.pads[0].held != 0 &&
            popup_close() != 0) {
            if (memory_card_state.f164 < 0) {
                memory_card_state.f168 = 0;
                memory_card_state.f164 = 24;
            }
            vendor_popup_show(0x17F4);
            vendor_screen.state = vendor_screen.state == 1 ? 3 : 2;
            break;
        }
        if (vendor_screen.state == 1) {
            vendor_popup_show(0x17FD);
        }
        vendor_screen.state = 6;
        break;
    case 2:
    case 3:
        if (memory_card_state.f15C < 3 && memory_card_state.f164 < 0 && popup_close() != 0) {
            if (((s32 (*)(void))vendor_flags_refresh)() != 0) {
                vendor_weapon_list(0);
            }
            if (vendor_screen.state == 3) {
                if (!(D_001426A8[0] & 0x80)) {
                    vendor_popup_show(0x17FD);
                } else if (vendor_screen.f778 == 0) {
                    vendor_popup_show(0x1804);
                }
            }
            if (vendor_screen.f778 == 1) {
                vendor_popup_show(0x1803);
            } else if (vendor_screen.f778 >= 2) {
                vendor_popup_show(0x1802);
            }
            vendor_screen.state = 6;
        }
        break;
    case 4:
        if (memory_card_state.f15C < 3 && memory_card_state.f164 < 0) {
            if (memory_card_state.pads[1].state == 2 && memory_card_state.pads[1].held != 0) {
                memory_card_state.f164 = 24;
                memory_card_state.f168 = 1;
                vendor_popup_show(0x1B90);
                vendor_screen.state = 5;
            } else {
                vendor_screen.state = 1;
            }
        }
        break;
    case 5:
        if (memory_card_state.f15C < 3 && memory_card_state.f164 < 0 && popup_close() != 0) {
            if (((s32 (*)(void))vendor_flags_refresh)() != 0) {
                vendor_weapon_list(0);
            }
            if (!(D_001426A8[0] & 0x80)) {
                vendor_screen.state = 1;
            } else {
                weapons_found = vendor_screen.f778;
                if (weapons_found == 0) {
                    vendor_popup_show(0x1804);
                    vendor_screen.state = 6;
                } else if (weapons_found == 1) {
                    vendor_popup_show(0x1803);
                    vendor_screen.state = 6;
                } else if (weapons_found >= 2) {
                    vendor_popup_show(0x1802);
                    vendor_screen.state = 6;
                }
            }
        }
        break;
    case 6:
        break;
    }
}
/* localdecomp:end func_L01_004C1EA0 */
