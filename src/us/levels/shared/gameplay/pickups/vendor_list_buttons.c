#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"
#include "structs/globals_gameplay.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
extern struct VendorScreen vendor_screen_us[];
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern struct Pad *hero_pad_us;
extern s32 vendor_prev_pressed_buttons_us;
extern void vendor_close(void);
/* localdecomp:start func_L01_004B9A80 */
extern u8 vendor_second_card_unused;
__asm__(".extern vendor_second_card_unused, 4");
__asm__(".extern D_L01_001DABE0_004B9A80, 4");
__asm__(".extern D_L01_001DAC1C, 1");
extern u32 D_L01_001E0FE0_004B9A80;
extern s32 vendor_right_hold_frames_us;
extern s32 D_L01_001E1008_004B9A80;
extern s32 D_L01_001DABE0_004B9A80;
extern s32 level_current_us;
extern s32 player_bolts_us[];
extern s32 item_ammo_us[];
extern u8 item_owned_us[];
extern s32 vendor_close_argument_us;
extern u8 vendor_followup_had_argument_us;
extern s32 vendor_price(void);
extern void moby_play_sound_us(s32, s32, s32);
extern void func_0038ED78(s32, s32);
extern void hud_weapon_icon_set(s32, s32);
extern void hud_weapon_ammo_text_us(s32, s32);
extern void hud_weapon_xp_update(s32);

/* Handles buttons on the vendor list in the weapons, Ship Upgrades and armor modes: Right and
   Left move the selection (repeating while held), Cross starts a purchase if it is affordable,
   Square on some weapon rows closes the vendor with a follow-up request, and Triangle leaves.
   Also shows the ammo readout for a rounds row. */
void vendor_list_buttons_us(void) {
    s32 changed;
    s32 changed2;
    s32 r;
    s32 id;
    s32 buy;
    VendorButtonRow *e;

#ifdef VERSION_JP
    vendor_second_card_unused = 0;
#endif
#ifdef VERSION_KR
    vendor_second_card_unused = mtap_get_connection(1) != 0;
#endif
    if (((VendorListButtonsView *)vendor_screen_us)->unk_84 == 0 && D_L01_001E0FE0_004B9A80 < 2) {
        if ((hero_pad_us->menu_pressed & 0x2000) ||
            ((r = vendor_right_hold_frames_us) >= 16 && r % 10 == 1)) {
            if (((VendorListButtonsView *)vendor_screen_us)->unk_6C < 57) {
                changed = 0;
                if (((VendorListButtonsView *)vendor_screen_us)->cur < ((VendorListButtonsView *)vendor_screen_us)->count - 1) {
                    ((VendorListButtonsView *)vendor_screen_us)->cur++;
                    changed = 1;
                }
                if (changed) {
                    if (((VendorListButtonsView *)vendor_screen_us)->unk_88) {
                        ((VendorListButtonsView *)vendor_screen_us)->unk_8C = 1;
                        D_L01_001DABE0_004B9A80 = 5;
                    }
                    ((VendorListButtonsView *)vendor_screen_us)->unk_6C += 56;
                    moby_play_sound_us(1, 0x11, ((VendorListButtonsView *)vendor_screen_us)->unk_28);
                    if (((VendorListButtonsView *)vendor_screen_us)->unk_78 != -1 && ((VendorListButtonsView *)vendor_screen_us)->unk_50 == 0) {
                        func_0038ED78(((VendorListButtonsView *)vendor_screen_us)->unk_78, 0);
                    }
                    ((VendorListButtonsView *)vendor_screen_us)->unk_78 = -1;
                }
            }
        }
        if ((hero_pad_us->menu_pressed & 0x8000) ||
            ((r = D_L01_001E1008_004B9A80) >= 16 && r % 10 == 1)) {
            if (((VendorListButtonsView *)vendor_screen_us)->unk_6C >= -56) {
                changed2 = 0;
                if (((VendorListButtonsView *)vendor_screen_us)->cur > 0) {
                    ((VendorListButtonsView *)vendor_screen_us)->cur--;
                    changed2 = 1;
                }
                if (changed2) {
                    if (((VendorListButtonsView *)vendor_screen_us)->unk_88) {
                        ((VendorListButtonsView *)vendor_screen_us)->unk_8C = 1;
                    }
                    ((VendorListButtonsView *)vendor_screen_us)->unk_6C -= 56;
                    moby_play_sound_us(1, 0x11, ((VendorListButtonsView *)vendor_screen_us)->unk_28);
                    if (((VendorListButtonsView *)vendor_screen_us)->unk_78 != -1 && ((VendorListButtonsView *)vendor_screen_us)->unk_50 == 0) {
                        func_0038ED78(((VendorListButtonsView *)vendor_screen_us)->unk_78, 0);
                    }
                    ((VendorListButtonsView *)vendor_screen_us)->unk_78 = -1;
                }
            }
        }
        if (hero_pad_us->menu_pressed & ASIA_OR(0x60, 0x40)) {
            if ((!(vendor_prev_pressed_buttons_us & ASIA_OR(0x60, 0x40)) && ((VendorListButtonsView *)vendor_screen_us)->unk_50 != 3 && ((VendorListButtonsView *)vendor_screen_us)->unk_50 != 5) ||
                ((hero_pad_us->menu_pressed & ASIA_OR(0x60, 0x40)) && !(vendor_prev_pressed_buttons_us & ASIA_OR(0x60, 0x40)) &&
                 (((VendorListButtonsView *)vendor_screen_us)->unk_50 == 3 || ((VendorListButtonsView *)vendor_screen_us)->unk_50 == 5) &&
                 ((VendorListButtonsView *)vendor_screen_us)->u.i[((VendorListButtonsView *)vendor_screen_us)->cur].b != 0)) {
                if (((VendorListButtonsView *)vendor_screen_us)->unk_50 != 0) {
                    goto accept;
                }
                if (!((VendorListButtonsView *)vendor_screen_us)->u.e[((VendorListButtonsView *)vendor_screen_us)->cur].b18) {
                    if (((VendorListButtonsView *)vendor_screen_us)->u.e[((VendorListButtonsView *)vendor_screen_us)->cur].unk_04 == 0 &&
                        player_bolts_us[0] >= vendor_price()) {
                        goto accept;
                    }
                    if (((VendorListButtonsView *)vendor_screen_us)->u.e[((VendorListButtonsView *)vendor_screen_us)->cur].unk_04 == 1) {
                        buy = ((VendorListButtonsView *)vendor_screen_us)->u.e[((VendorListButtonsView *)vendor_screen_us)->cur].item_id;
                        if (item_ammo_us[buy] < ((VendorButtonWeaponInfo *)weapon_table_l01_us)[item_weapon_rows_us[buy]].max_ammo &&
                            player_bolts_us[0] >= ((VendorButtonWeaponInfo *)weapon_table_l01_us)[item_weapon_rows_us[buy]].unk_84) {
                            goto accept;
                        }
                    }
                }
                if (((VendorListButtonsView *)vendor_screen_us)->u.e[((VendorListButtonsView *)vendor_screen_us)->cur].b18 == 1 &&
                    ((VendorListButtonsView *)vendor_screen_us)->cost != 0 &&
                    player_bolts_us[0] >= ((VendorListButtonsView *)vendor_screen_us)->cost) {
                accept:
                    ((VendorListButtonsView *)vendor_screen_us)->unk_84 = 1;
                    if (((VendorListButtonsView *)vendor_screen_us)->unk_50 == 3 || ((VendorListButtonsView *)vendor_screen_us)->unk_50 == 5) {
                        moby_play_sound_us(0, 0x11, ((VendorListButtonsView *)vendor_screen_us)->unk_28);
                    }
                } else {
                    moby_play_sound_us(2, 0x11, ((VendorListButtonsView *)vendor_screen_us)->unk_28);
                }
            }
        }
        if (level_current_us == 3 && ((VendorListButtonsView *)vendor_screen_us)->unk_5C == 0 &&
            !((VendorListButtonsView *)vendor_screen_us)->u.e[((VendorListButtonsView *)vendor_screen_us)->cur].b18 &&
            !((VendorListButtonsView *)vendor_screen_us)->u.e[((VendorListButtonsView *)vendor_screen_us)->cur].b19) {
            e = &((VendorListButtonsView *)vendor_screen_us)->u.e[((VendorListButtonsView *)vendor_screen_us)->cur];
            if (e->item_id != 0x67 && e->item_id != 0x16 && ((VendorListButtonsView *)vendor_screen_us)->unk_50 == 0 &&
                (hero_pad_us->menu_pressed & 0x80)) {
                ((VendorListButtonsView *)vendor_screen_us)->unk_758 = 1;
                ((VendorListButtonsView *)vendor_screen_us)->unk_760 = e->item_id;
                ((VendorListButtonsView *)vendor_screen_us)->unk_75C = e->item_id;
                if (vendor_close_argument_us) {
                    vendor_followup_had_argument_us = 1;
                }
                vendor_close_argument_us = 0;
                vendor_close();
            }
        }
        if (hero_pad_us->menu_pressed & 0x10) {
            vendor_close();
        }
    }
    if (((VendorListButtonsView *)vendor_screen_us)->u.e[((VendorListButtonsView *)vendor_screen_us)->cur].unk_04 == 1) {
        id = ((VendorListButtonsView *)vendor_screen_us)->u.e[((VendorListButtonsView *)vendor_screen_us)->cur].item_id;
        if (((VendorButtonWeaponInfo *)weapon_table_l01_us)[item_weapon_rows_us[id]].unk_00 && item_owned_us[id]) {
            hud_weapon_icon_set(((VendorButtonWeaponInfo *)weapon_table_l01_us)[item_weapon_rows_us[id]].sprite, 0);
            hud_weapon_ammo_text_us(item_ammo_us[id], ((VendorButtonWeaponInfo *)weapon_table_l01_us)[item_weapon_rows_us[id]].max_ammo);
            hud_weapon_xp_update(id);
        }
    }
}
/* localdecomp:end func_L01_004B9A80 */
