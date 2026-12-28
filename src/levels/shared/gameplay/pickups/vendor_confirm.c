#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pickups/vendor_confirm.h"
#include "structs/pad.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* declared by functions of L01_004BCAE8.c, which this file was cut from */

/* localdecomp:start func_L01_004BD4A8 */
extern u8 vendor_second_card_unused;
__asm__(".extern vendor_second_card_unused, 4");
typedef struct {
    s32 state;
    u8 pad4[8];
    s32 held;
    u8 pad10[0x90];
} VendorCardSlotRecord;
typedef struct {
    u8 pad0[8];
    VendorCardSlotRecord pads[2];
    u8 pad148[0x14];
    s32 unk_15C;
    u8 pad160[4];
    s32 unk_164;
} VendorCardState;
typedef struct {
    u8 pad0[0x38];
    s32 unk_38;
    u8 pad3C[0x14];
    s32 mode;
    u8 pad54[0x2C];
    s32 cur;
    s32 pending;
    u8 pad88[0xB8];
    VendorFlagRow e[76];
} VendorPurchaseScreen;
extern struct VendorScreen vendor_screen[];
extern VendorCardState memory_card_state;
extern struct Pad *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern u8 D_L01_001E0F30_004BD4A8;
extern u8 D_L01_001E0F31_004BD4A8;
__asm__(".extern D_L01_001E0F30_004BD4A8, 1");
__asm__(".extern D_L01_001E0F31_004BD4A8, 1");
extern void vendor_buy(u8 *, u8 *);
extern void armor_buy(u8 *, u8 *);
extern void skin_buy(u8 *, u8 *);
extern void ship_upgrade_buy(u8 *, u8 *);
extern s32 *list_widget_get(s32);
extern void list_widget_update(void *, s32);

/* Carries on a purchase once a row has been accepted, calling the buy step for the current mode.
   On the weapons screen's last special row it only checks both controllers and, if either has a
   button held, sets a menu state. */
void vendor_confirm(void) {
    s32 mode;
    s32 pad0_held;
    s32 pad1_held;

    if (((VendorPurchaseScreen *)vendor_screen)->pending == 0) {
        return;
    }
    mode = ((VendorPurchaseScreen *)vendor_screen)->mode;
    if (mode == 0) {
        if (((VendorPurchaseScreen *)vendor_screen)->e[((VendorPurchaseScreen *)vendor_screen)->cur].b19 == 0) {
            vendor_buy(&D_L01_001E0F30_004BD4A8, &D_L01_001E0F31_004BD4A8);
            return;
        }
#ifdef VERSION_ASIA
        pad0_held = 0;
        if (memory_card_state.unk_15C < 3 && memory_card_state.unk_164 < 0) {
            pad0_held = memory_card_state.pads[0].state == 2;
        }
        pad1_held = 0;
        if (memory_card_state.unk_15C < 3 && memory_card_state.unk_164 < 0 && memory_card_state.pads[1].state == 2) {
            pad1_held = vendor_second_card_unused == 0;
        }
#else
        pad0_held = 0;
        if (memory_card_state.unk_15C < 3 && memory_card_state.unk_164 < 0 && memory_card_state.pads[0].state == 2) {
            pad0_held = memory_card_state.pads[0].held != 0;
        }
        pad1_held = 0;
        if (memory_card_state.unk_15C < 3 && memory_card_state.unk_164 < 0 && memory_card_state.pads[1].state == 2) {
            pad1_held = memory_card_state.pads[1].held != 0;
        }
#endif
        if (pad0_held | pad1_held) {
            ((VendorPurchaseScreen *)vendor_screen)->unk_38 = 4;
        }
        ((VendorPurchaseScreen *)vendor_screen)->pending = 0;
    } else if (mode == 2) {
        ship_upgrade_buy(&D_L01_001E0F30_004BD4A8, &D_L01_001E0F31_004BD4A8);
    } else if (mode == 3) {
        armor_buy(&D_L01_001E0F30_004BD4A8, &D_L01_001E0F31_004BD4A8);
    } else if (mode == 5) {
        list_widget_update(list_widget_get(0), hero_pad->menu_pressed);
        skin_buy(&D_L01_001E0F30_004BD4A8, &D_L01_001E0F31_004BD4A8);
    }
}
/* localdecomp:end func_L01_004BD4A8 */
