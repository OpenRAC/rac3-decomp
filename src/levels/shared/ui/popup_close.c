#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/popup_close.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"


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
    s32 unk_15C;
    u8 pad160[4];
    s32 unk_164;
    s32 unk_168;
} VendorCardSlots;
extern struct VendorScreen vendor_screen;
extern VendorCardSlots memory_card_state;
extern void vendor_discount_messages(void);
extern s32 popup_close(void);
extern s32 vendor_popup_show(s32);
extern void vendor_weapon_list(s32);
extern void vendor_flags_refresh(void);

/* Runs the vendor's popup messages each frame. The ordinary vendor goes to `vendor_discount_messages`;
   with vendor +0x744 set it checks the memory cards, probably for an earlier game's save, and
   reports how many returning weapons that unlocked. */
void vendor_lines_update(void) {
    s32 weapons_found;

    if (vendor_screen.slots[77].item_weapon_row_index == 0) {
        vendor_discount_messages();
        return;
    }
    /* 0/1 start a card check, 2/3 report slot 1, 4 start slot 2, 5 report slot 2, 6 done */
    switch (vendor_screen.state) {
    case 0:
    case 1:
        if (vendor_screen.skip != 0) {
            vendor_screen.state = 6;
            break;
        }
        if (memory_card_state.unk_15C < 3 && memory_card_state.unk_164 < 0 &&
            memory_card_state.pads[0].state == 2 && memory_card_state.pads[0].held != 0 &&
            popup_close() != 0) {
            if (memory_card_state.unk_164 < 0) {
                memory_card_state.unk_168 = 0;
                memory_card_state.unk_164 = 24;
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
        if (memory_card_state.unk_15C < 3 && memory_card_state.unk_164 < 0 && popup_close() != 0) {
            if (((s32 (*)(void))vendor_flags_refresh)() != 0) {
                vendor_weapon_list(0);
            }
            if (vendor_screen.state == 3) {
                if (!(D_001426A8[0] & 0x80)) {
                    vendor_popup_show(0x17FD);
                } else if (vendor_screen.result == 0) {
                    vendor_popup_show(0x1804);
                }
            }
            if (vendor_screen.result == 1) {
                vendor_popup_show(0x1803);
            } else if (vendor_screen.result >= 2) {
                vendor_popup_show(0x1802);
            }
            vendor_screen.state = 6;
        }
        break;
    case 4:
        if (memory_card_state.unk_15C < 3 && memory_card_state.unk_164 < 0) {
            if (memory_card_state.pads[1].state == 2 && memory_card_state.pads[1].held != 0) {
                memory_card_state.unk_164 = 24;
                memory_card_state.unk_168 = 1;
                vendor_popup_show(0x1B90);
                vendor_screen.state = 5;
            } else {
                vendor_screen.state = 1;
            }
        }
        break;
    case 5:
        if (memory_card_state.unk_15C < 3 && memory_card_state.unk_164 < 0 && popup_close() != 0) {
            if (((s32 (*)(void))vendor_flags_refresh)() != 0) {
                vendor_weapon_list(0);
            }
            if (!(D_001426A8[0] & 0x80)) {
                vendor_screen.state = 1;
            } else {
                weapons_found = vendor_screen.result;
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
