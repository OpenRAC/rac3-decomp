#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pickups/vendor_list_buttons.h"
#include "structs/pad.h"
#include "structs/globals_gameplay.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"


/* declared by functions of L01_004BA278.c, which this file was cut from */
extern struct VendorScreen vendor_screen[];
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern u8 vendor_purchase_made;
extern struct Pad *hero_pad;
extern s32 vendor_prev_pressed_buttons;
extern s32 vendor_armor_entry_chosen;
extern void vendor_close(void);
extern s16 armor_worn[];
extern s32 vendor_skin_worn;
extern s32 skin_set(s32);
extern void vendor_skin_list_fill(void);
extern void armor_change(s32);

/* localdecomp:start func_L01_004BD618 */
__asm__(".extern D_L01_001DABA0, 4");
__asm__(".extern D_L01_001DABDC, 1");
extern u32 vendor_popup_state;
extern s32 vendor_right_hold_frames;
extern s32 vendor_left_hold_frames;
extern s32 vendor_preview_delay_frames;
extern s32 level_current;
extern s32 player_bolts[];
extern s32 item_ammo[];
extern u8 item_owned[];
extern s32 vendor_close_argument;
extern u8 vendor_followup_had_argument;
extern s32 vendor_price(void);
extern void moby_play_sound(s32, s32, s32);
extern void set_animation_parameter_copy(s32, s32);
extern void hud_weapon_icon_set(s32, s32);
extern void hud_weapon_ammo_text(s32, s32);
extern void hud_weapon_xp_update(s32);

/* Handles buttons on the vendor list in the weapons, Ship Upgrades and armor modes: Right and
   Left move the selection (repeating while held), Cross starts a purchase if it is affordable,
   Square on some weapon rows closes the vendor with a follow-up request, and Triangle leaves.
   Also shows the ammo readout for a rounds row. */
void vendor_list_buttons(void) {
    s32 changed;
    s32 changed2;
    s32 held_frames;
    s32 id;
    s32 item_id;
    VendorButtonRow *row;

    if (((VendorListButtonsView *)vendor_screen)->unk_84 == 0 && vendor_popup_state < 2) {
        if ((hero_pad->menu_pressed & 0x2000) ||
            ((held_frames = vendor_right_hold_frames) >= 16 && held_frames % 10 == 1)) {
            if (((VendorListButtonsView *)vendor_screen)->unk_6C < 57) {
                changed = 0;
                if (((VendorListButtonsView *)vendor_screen)->cur < ((VendorListButtonsView *)vendor_screen)->count - 1) {
                    ((VendorListButtonsView *)vendor_screen)->cur++;
                    changed = 1;
                }
                if (changed) {
                    if (((VendorListButtonsView *)vendor_screen)->unk_88) {
                        ((VendorListButtonsView *)vendor_screen)->unk_8C = 1;
                        vendor_preview_delay_frames = 4;
                    }
                    ((VendorListButtonsView *)vendor_screen)->unk_6C += 56;
                    moby_play_sound(1, 0x11, ((VendorListButtonsView *)vendor_screen)->unk_28);
                    if (((VendorListButtonsView *)vendor_screen)->unk_78 != -1 && ((VendorListButtonsView *)vendor_screen)->unk_50 == 0) {
                        set_animation_parameter_copy(((VendorListButtonsView *)vendor_screen)->unk_78, 0);
                    }
                    ((VendorListButtonsView *)vendor_screen)->unk_78 = -1;
                }
            }
        }
        if ((hero_pad->menu_pressed & 0x8000) ||
            ((held_frames = vendor_left_hold_frames) >= 16 && held_frames % 10 == 1)) {
            if (((VendorListButtonsView *)vendor_screen)->unk_6C >= -56) {
                changed2 = 0;
                if (((VendorListButtonsView *)vendor_screen)->cur > 0) {
                    ((VendorListButtonsView *)vendor_screen)->cur--;
                    changed2 = 1;
                }
                if (changed2) {
                    if (((VendorListButtonsView *)vendor_screen)->unk_88) {
                        ((VendorListButtonsView *)vendor_screen)->unk_8C = 1;
                    }
                    ((VendorListButtonsView *)vendor_screen)->unk_6C -= 56;
                    moby_play_sound(1, 0x11, ((VendorListButtonsView *)vendor_screen)->unk_28);
                    if (((VendorListButtonsView *)vendor_screen)->unk_78 != -1 && ((VendorListButtonsView *)vendor_screen)->unk_50 == 0) {
                        set_animation_parameter_copy(((VendorListButtonsView *)vendor_screen)->unk_78, 0);
                    }
                    ((VendorListButtonsView *)vendor_screen)->unk_78 = -1;
                }
            }
        }
        if (hero_pad->menu_pressed & 0x40) {
            if ((!(vendor_prev_pressed_buttons & 0x40) && ((VendorListButtonsView *)vendor_screen)->unk_50 != 3 && ((VendorListButtonsView *)vendor_screen)->unk_50 != 5) ||
                ((hero_pad->menu_pressed & 0x40) && !(vendor_prev_pressed_buttons & 0x40) &&
                 (((VendorListButtonsView *)vendor_screen)->unk_50 == 3 || ((VendorListButtonsView *)vendor_screen)->unk_50 == 5) &&
                 ((VendorListButtonsView *)vendor_screen)->u.i[((VendorListButtonsView *)vendor_screen)->cur].b != 0)) {
                if (((VendorListButtonsView *)vendor_screen)->unk_50 != 0) {
                    goto accept;
                }
                if (!((VendorListButtonsView *)vendor_screen)->u.e[((VendorListButtonsView *)vendor_screen)->cur].b18) {
                    if (((VendorListButtonsView *)vendor_screen)->u.e[((VendorListButtonsView *)vendor_screen)->cur].unk_04 == 0 &&
                        player_bolts[0] >= vendor_price()) {
                        goto accept;
                    }
                    if (((VendorListButtonsView *)vendor_screen)->u.e[((VendorListButtonsView *)vendor_screen)->cur].unk_04 == 1) {
                        item_id = ((VendorListButtonsView *)vendor_screen)->u.e[((VendorListButtonsView *)vendor_screen)->cur].item_id;
                        if (item_ammo[item_id] < ((VendorButtonWeaponInfo *)weapon_table_l01)[item_weapon_rows[item_id]].max_ammo &&
                            player_bolts[0] >= ((VendorButtonWeaponInfo *)weapon_table_l01)[item_weapon_rows[item_id]].unk_84) {
                            goto accept;
                        }
                    }
                }
                if (((VendorListButtonsView *)vendor_screen)->u.e[((VendorListButtonsView *)vendor_screen)->cur].b18 == 1 &&
                    ((VendorListButtonsView *)vendor_screen)->cost != 0 &&
                    player_bolts[0] >= ((VendorListButtonsView *)vendor_screen)->cost) {
                accept:
                    ((VendorListButtonsView *)vendor_screen)->unk_84 = 1;
                    if (((VendorListButtonsView *)vendor_screen)->unk_50 == 3 || ((VendorListButtonsView *)vendor_screen)->unk_50 == 5) {
                        moby_play_sound(0, 0x11, ((VendorListButtonsView *)vendor_screen)->unk_28);
                    }
                } else {
                    moby_play_sound(2, 0x11, ((VendorListButtonsView *)vendor_screen)->unk_28);
                }
            }
        }
        if (level_current == 3 && ((VendorListButtonsView *)vendor_screen)->unk_5C == 0 &&
            !((VendorListButtonsView *)vendor_screen)->u.e[((VendorListButtonsView *)vendor_screen)->cur].b18 &&
            !((VendorListButtonsView *)vendor_screen)->u.e[((VendorListButtonsView *)vendor_screen)->cur].b19) {
            row = &((VendorListButtonsView *)vendor_screen)->u.e[((VendorListButtonsView *)vendor_screen)->cur];
            if (row->item_id != 0x67 && row->item_id != 0x16 && ((VendorListButtonsView *)vendor_screen)->unk_50 == 0 &&
                (hero_pad->menu_pressed & 0x80)) {
                ((VendorListButtonsView *)vendor_screen)->unk_758 = 1;
                ((VendorListButtonsView *)vendor_screen)->unk_760 = row->item_id;
                ((VendorListButtonsView *)vendor_screen)->unk_75C = row->item_id;
                if (vendor_close_argument) {
                    vendor_followup_had_argument = 1;
                }
                vendor_close_argument = 0;
                vendor_close();
            }
        }
        if (hero_pad->menu_pressed & 0x10) {
            vendor_close();
        }
    }
    if (((VendorListButtonsView *)vendor_screen)->u.e[((VendorListButtonsView *)vendor_screen)->cur].unk_04 == 1) {
        id = ((VendorListButtonsView *)vendor_screen)->u.e[((VendorListButtonsView *)vendor_screen)->cur].item_id;
        if (((VendorButtonWeaponInfo *)weapon_table_l01)[item_weapon_rows[id]].unk_00 && item_owned[id]) {
            hud_weapon_icon_set(((VendorButtonWeaponInfo *)weapon_table_l01)[item_weapon_rows[id]].sprite, 0);
            hud_weapon_ammo_text(item_ammo[id], ((VendorButtonWeaponInfo *)weapon_table_l01)[item_weapon_rows[id]].max_ammo);
            hud_weapon_xp_update(id);
        }
    }
}
/* localdecomp:end func_L01_004BD618 */

/* localdecomp:start func_L01_004BDBA0 */
extern struct { u8 pad[16]; } option_widescreen;
__asm__(".extern D_001439FD, 16");
typedef struct {
    u8 unk_00[0x28]; s32 unk_28; u8 unk_2C[0x24]; s32 unk_50; u8 unk_54[8]; s32 unk_5C; u8 unk_60[0x18];
    s32 unk_78; u8 unk_7C[4]; s32 cur; s32 unk_84; u8 unk_88; u8 unk_89[3]; s32 unk_8C; u8 unk_90[0x38];
    f32 unk_C8; u8 unk_CC[0x74];
    union { VendorButtonRow e[1]; VendorButtonItemRow i[1]; } u;
    u8 unk_154[0x604]; u8 unk_758; u8 unk_759[3]; s32 unk_75C; s32 unk_760;
} M_4BDBA0;
typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[0x37];
    /* 0x38 */ u16 sprite;
    /* 0x3A */ u8 unk_3A[0x50];
    /* 0x8A */ u16 max_ammo;
    /* 0x8C */ u8 unk_8C[0x64];
} VendorSkinButtonWeaponInfo;
__asm__(".extern D_001D52FC, 16");
__asm__(".extern D_001D545C, 16");
__asm__(".extern D_L01_001DABC8, 1");
__asm__(".extern D_L01_001DABCC, 4");
__asm__(".extern D_L01_001DABD0, 4");
__asm__(".extern D_L01_001DABD8, 4");
extern s32 list_widget_get(s32);
extern s32 list_widget_selected_row(s32);
extern void list_widget_update(s32, s32);
extern s32 skin_available(s32);
extern void disc_read_update(s32);

/* Handles buttons on the skin list: moves the selection through the list widget, Cross equips an
   unlocked skin or starts buying a locked one, Square is handled as on the other lists, and
   Triangle leaves. */
void vendor_skin_buttons(void) {
    s32 changed;
    s32 old_row;
    s32 new_row;
    s32 item_id;

#ifdef VERSION_ASIA
    if ((u32)(((M_4BDBA0 *)vendor_screen)->u.i[((M_4BDBA0 *)vendor_screen)->cur].id - 0x10) < 2) {
        ((M_4BDBA0 *)vendor_screen)->unk_C8 = 0.0f;
    } else {
        ((M_4BDBA0 *)vendor_screen)->unk_C8 = option_widescreen.pad[0] ? -0.02f : 0.5f;
    }
#endif
    if (((M_4BDBA0 *)vendor_screen)->unk_84 == 0) {
        changed = 0;
        old_row = list_widget_selected_row(list_widget_get(0));
        list_widget_update(list_widget_get(0), hero_pad->menu_pressed);
        new_row = list_widget_selected_row(list_widget_get(0));
        if (old_row != new_row) {
            ((M_4BDBA0 *)vendor_screen)->cur = new_row;
            changed = 1;
        }
        if (changed) {
            if (((M_4BDBA0 *)vendor_screen)->unk_88) {
                ((M_4BDBA0 *)vendor_screen)->unk_8C = (((M_4BDBA0 *)vendor_screen)->unk_50 != 2) ? 1 : 3;
            }
            if (((M_4BDBA0 *)vendor_screen)->unk_78 != -1 && ((M_4BDBA0 *)vendor_screen)->unk_50 == 0) {
                set_animation_parameter_copy(((M_4BDBA0 *)vendor_screen)->unk_78, 0);
            }
            ((M_4BDBA0 *)vendor_screen)->unk_78 = -1;
        }
        if (hero_pad->menu_pressed & ASIA_OR(0x60, 0x40)) {
            if (!(vendor_prev_pressed_buttons & ASIA_OR(0x60, 0x40))) {
                if (skin_available(((M_4BDBA0 *)vendor_screen)->u.i[((M_4BDBA0 *)vendor_screen)->cur].id)) {
                    vendor_purchase_made = 1;
                    vendor_armor_entry_chosen = ((M_4BDBA0 *)vendor_screen)->u.i[((M_4BDBA0 *)vendor_screen)->cur].id;
                    vendor_skin_list_fill();
                    if (vendor_armor_entry_chosen == -1) {
                        skin_set(vendor_skin_worn);
                        armor_change(armor_worn[0]);
                    } else {
                        vendor_skin_worn = ((M_4BDBA0 *)vendor_screen)->u.i[((M_4BDBA0 *)vendor_screen)->cur].id;
                        skin_set(vendor_skin_worn);
                        armor_change(armor_worn[0]);
                    }
                    disc_read_update(1);
                } else {
                    ((M_4BDBA0 *)vendor_screen)->unk_84 = 1;
                }
                if (((M_4BDBA0 *)vendor_screen)->unk_50 == 3 || ((M_4BDBA0 *)vendor_screen)->unk_50 == 5) {
                    moby_play_sound(0, 0x11, ((M_4BDBA0 *)vendor_screen)->unk_28);
                }
            }
        }
        if (level_current == 3 && ((M_4BDBA0 *)vendor_screen)->unk_5C == 0 &&
            !((M_4BDBA0 *)vendor_screen)->u.e[((M_4BDBA0 *)vendor_screen)->cur].b18 &&
            !((M_4BDBA0 *)vendor_screen)->u.e[((M_4BDBA0 *)vendor_screen)->cur].b19) {
            VendorButtonRow *row = &((M_4BDBA0 *)vendor_screen)->u.e[((M_4BDBA0 *)vendor_screen)->cur];
            if (row->item_id != 0x67 && row->item_id != 0x16 && ((M_4BDBA0 *)vendor_screen)->unk_50 == 0 &&
                (hero_pad->menu_pressed & 0x80)) {
                vendor_close_argument = 0;
                ((M_4BDBA0 *)vendor_screen)->unk_758 = 1;
                ((M_4BDBA0 *)vendor_screen)->unk_760 = row->item_id;
                ((M_4BDBA0 *)vendor_screen)->unk_75C = row->item_id;
                vendor_close();
            }
        }
        if (hero_pad->menu_pressed & 0x10) {
            vendor_close();
        }
    }
    if (((M_4BDBA0 *)vendor_screen)->u.e[((M_4BDBA0 *)vendor_screen)->cur].unk_04 == 1) {
        item_id = ((M_4BDBA0 *)vendor_screen)->u.e[((M_4BDBA0 *)vendor_screen)->cur].item_id;
        if (((VendorSkinButtonWeaponInfo *)weapon_table_l01)[item_weapon_rows[item_id]].unk_00 && item_owned[item_id]) {
            hud_weapon_icon_set(((VendorSkinButtonWeaponInfo *)weapon_table_l01)[item_weapon_rows[item_id]].sprite, 0);
            hud_weapon_ammo_text(item_ammo[item_id], ((VendorSkinButtonWeaponInfo *)weapon_table_l01)[item_weapon_rows[item_id]].max_ammo);
            hud_weapon_xp_update(item_id);
        }
    }
}
/* localdecomp:end func_L01_004BDBA0 */
