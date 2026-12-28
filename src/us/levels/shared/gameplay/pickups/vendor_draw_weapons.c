#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"


/* localdecomp:start func_L01_004BEED8 */
extern s32 gui_text_set_shrink_to_fit(s32, s32);
#ifdef VERSION_ASIA
extern s32 gui_text_set_fit(s32, f32, f32);
extern char *help_text_get(s32);
#endif
__asm__(".extern vendor_second_card_unused, 4");
extern u8 vendor_second_card_unused;

__asm__(".extern D_L01_001DAE50, 4");
extern struct VendorScreen vendor_screen_us;
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern s32 player_bolts_us[];
extern s32 item_ammo_us[];
extern u8 item_owned_us[];
extern u8 display_is_50hz_us[];
extern VendorDiscountMessagesMemoryCardState memory_card_state;
extern StreamState sound_stream_state_us;
extern s32 level_current_us;
extern s32 vendor_shown_row_us;
extern s32 vendor_fade_frame_us;
extern s32 vendor_is_fading_us;
extern s32 D_L01_001E0FF8;
extern u8 D_L01_001E10D0_004BEED8;
extern u8 vendor_balance_text_us[8];
extern u8 D_L01_001E1070_004BEED8[8];
extern char D_L01_0024DED0_004BEED8[];
extern char vendor_rounds_name_format_us[];
extern char hud_weapon_ammo_buffer_us[];
extern u8 vendor_weapons_gui_table_us[];
extern s32 weapon_row_at_level(VendorDiscountMessagesWeaponRow *, s32, s32);
extern void popup_update_us(void);
extern void func_L01_004BB0F0_004BEED8(char *, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern void vendor_weapon_panel_animate(s32);
extern void func_L01_005130C8_004BEED8(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern void gui_element_set_text_scale(s32, f32);
extern void gui_element_set_size(s32, f32, f32);
extern char *text_get_us(s32);
extern void libc_strcpy(char *, char *);
extern void libc_sprintf(char *, char *, char *, s32);
extern void gui_element_set_text(s32, char *);
extern s32 vendor_price(void);
extern void gui_element_set_visible(s32, s32);
extern s32 gui_element_set_font_us(s32, s32);
extern void gui_table_set_color(u8 *, s32, u32);
extern void vendor_price_tag_update(s32);

/*
 * Refreshes the vendor weapon screen for the selected entry: sets its name, description, price and
 * level text, enables or greys the buy buttons by what the player can afford, and tints them.
 */
void vendor_draw_weapons_us(void)
{
    VendorDiscountMessagesWeaponRow row;
    s32 can_afford;
    s32 available;
    VendorEntry *e;
    VendorDiscountMessagesVendorScreen *v;
    VendorDiscountMessagesVendorScreen *vt;
    VendorDiscountMessagesVendorScreen *vs;
    s32 id;
    s32 sel;
    s32 i;
    s32 a;
    s32 b;
#ifdef VERSION_JP
    s32 visible;
#endif
    u32 color;

    can_afford = 1;
    available = 1;
    e = &((VendorDiscountMessagesVendorScreen *)&vendor_screen_us)->e[((VendorDiscountMessagesVendorScreen *)&vendor_screen_us)->sel];
    id = e->item_weapon_row_index;
    weapon_row_at_level(&row, id, ((VendorDiscountMessagesWeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[id]].level);
    if (e->unk_11) {
        weapon_row_at_level(&row, e->item_weapon_row_index, 5);
    }
    /* these callees return a value; the file's void prototypes would change the register allocation */
    ((s32 (*)(void))popup_update_us)();
    func_L01_004BB0F0_004BEED8(vendor_balance_text_us, player_bolts_us[0]);
    if (e->buy_all) {
        gui_element_set_sprite(0x48001F, 0xED41);
    } else if (e->unk_13) {
        gui_element_set_sprite(0x48001F, 0x755D);
    } else {
        gui_element_set_sprite(0x48001F, row.icon);
    }
    vt = (VendorDiscountMessagesVendorScreen *)&vendor_screen_us;
    if (vt->timer < 15) {
        vendor_fade_frame_us = vt->timer;
        vendor_weapon_panel_animate(0);
        if (vt->timer >= 2) {
            return;
        }
    } else {
        vendor_is_fading_us = 0;
        func_L01_005130C8_004BEED8(0x480026, 0x8066CCFF);
        gui_element_set_flags(0x480026, 1, 1);
        gui_element_set_flags(0x48002B, 1, 1);
        gui_element_set_flags(0x48002A, 1, 1);
        gui_element_set_flags(0x480029, 1, 1);
    }
    v = (VendorDiscountMessagesVendorScreen *)&vendor_screen_us;
    sel = v->sel;
    if (vendor_shown_row_us != sel) {
        D_L01_001E10D0_004BEED8 = 1;
        vendor_shown_row_us = sel;
        D_L01_001E0FF8 = 120;
    }
    if (display_is_50hz_us[0xB7] >= 2) {
        gui_element_set_text_scale(0x480026, 0.7f);
    }
    gui_element_set_size(0x480023, 1.1f, 1.1f);
    if (e->buy_all == 1) {
        v->total = 0;
        for (i = 0; i < 156; i++) {
            if (item_owned_us[i] != 0) {
                VendorDiscountMessagesWeaponRow *m = &((VendorDiscountMessagesWeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[i]];
                if (m->round_price != 0) {
                    s32 max = m->max_ammo;
                    s32 ammo = item_ammo_us[i];
                    if (ammo < max) {
                        if (((VendorDiscountMessagesVendorScreen *)&vendor_screen_us)->unk_5C != 0) {
                            if (i == 16 || i == 17 || i == 19 || i == 21 || i == 22) {
                                continue;
                            }
                        }
                        ((VendorDiscountMessagesVendorScreen *)&vendor_screen_us)->total += m->round_price * (max - ammo);
                    }
                }
            }
        }
        libc_strcpy(D_L01_0024DED0_004BEED8, text_get_us(0xBF0));
        if (display_is_50hz_us[0xB7] >= 2) {
            gui_element_set_size(0x480023, 0.8f, 0.8f);
        }
        vs = (VendorDiscountMessagesVendorScreen *)&vendor_screen_us;
        gui_element_set_text(0x480026, text_get_us(0x135A));
        gui_element_set_text(0x480027, 0);
#ifdef VERSION_KR
        gui_element_set_size(0x48002B, 0.75f, 0.75f);
#endif
        func_L01_004BB0F0_004BEED8(D_L01_001E1070_004BEED8, vs->total);
        if (player_bolts_us[0] < vs->total) {
            can_afford = 0;
        }
        if (vs->total == 0) {
            available = 0;
            D_L01_001E0FF8 = 120;
        }
        if (sound_stream_state_us.read_status == 0) {
            gui_element_set_sprite(0x48001E, 0x29);
        }
    } else if (e->unk_13 == 1) {
        if (v->unk_744 != 0) {
            ((s32 (*)(s32, char *))gui_element_set_text)(0x480026, ASIA_OR(help_text_get, text_get_us)(0x18CF));
            if (sound_stream_state_us.read_status == 0) {
                gui_element_set_sprite(0x48001E, 0x2E);
            }
            libc_strcpy(D_L01_0024DED0_004BEED8, text_get_us(0x1808));
        } else {
            ((s32 (*)(s32, char *))gui_element_set_text)(0x480026, ASIA_OR(help_text_get, text_get_us)(0x17FA));
            if (sound_stream_state_us.read_status == 0) {
                gui_element_set_sprite(0x48001E, 0x2D);
            }
            libc_strcpy(D_L01_0024DED0_004BEED8, text_get_us(0x1807));
        }
        available = 0;
    } else if (e->kind == 1) {
        if (item_ammo_us[id] >= row.max_ammo) {
            available = 0;
        }
        ((s32 (*)(char *, char *, char *, s32))libc_sprintf)(D_L01_0024DED0_004BEED8, vendor_rounds_name_format_us, text_get_us(row.name), (s32)text_get_us(0x178));
        gui_element_set_text(0x480026, text_get_us(row.desc));
        gui_element_set_text(0x480027, hud_weapon_ammo_buffer_us);
        func_L01_004BB0F0_004BEED8((char *)D_L01_001E1070_004BEED8, ((VendorDiscountMessagesWeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[v->e[v->sel].item_weapon_row_index]].round_price);
        if (player_bolts_us[0] < ((VendorDiscountMessagesWeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[v->e[v->sel].item_weapon_row_index]].round_price) {
            can_afford = 0;
        }
        if (id != 0 && sound_stream_state_us.read_status == 0) {
            gui_element_set_sprite(0x48001E, row.unk_D6 + 1);
        }
    } else {
        libc_strcpy(D_L01_0024DED0_004BEED8, text_get_us(row.name));
        gui_element_set_text(0x480026, text_get_us(row.desc));
        func_L01_004BB0F0_004BEED8((char *)D_L01_001E1070_004BEED8, vendor_price());
        if (player_bolts_us[0] < vendor_price()) {
            can_afford = 0;
        }
        if (id != 0 && sound_stream_state_us.read_status == 0) {
            gui_element_set_sprite(0x48001E, row.unk_D4 + 1);
        }
        gui_element_set_text(0x480027, 0);
        D_L01_001E0FF8 = 0;
    }
    gui_element_set_flags(0x480024, 1, available);
    gui_element_set_flags(0x480021, 1, available);
    gui_element_set_flags(0x480025, 1, available);
    gui_element_set_flags(0x48002B, 1, (u8)(available ^ 1));
    if (e->unk_13) {
        a = 0;
#ifdef VERSION_ASIA
        if (memory_card_state.unk_15C < 3 && memory_card_state.unk_164 < 0) {
            a = memory_card_state.pad[0].type == 2;
        }
#else
        if (memory_card_state.unk_15C < 3 && memory_card_state.unk_164 < 0 && memory_card_state.pad[0].type == 2) {
            a = memory_card_state.pad[0].val != 0;
        }
#endif
        b = 0;
        if (memory_card_state.unk_15C < 3 && memory_card_state.unk_164 < 0 && memory_card_state.pad[1].type == 2) {
            b = ASIA_OR(vendor_second_card_unused == 0, memory_card_state.pad[1].val != 0);
        }
#ifdef VERSION_JP
        visible = a | b;
        gui_element_set_visible(0x48002B, visible);
#else
        gui_element_set_visible(0x48002B, a | b);
#endif
        gui_element_set_font_us(0x48002B, 1);
        gui_element_set_text(0x48002B, ASIA_OR(help_text_get, text_get_us)(0x17FB));
#ifdef VERSION_JP
        if (visible == 0) {
            gui_element_set_visible(0x48002B, 1);
            gui_element_set_text(0x48002B, text_get_us(0x1FDE));
        }
#endif
    } else {
        gui_element_set_text(0x48002B, text_get_us(0x8CD));
        gui_element_set_font_us(0x48002B, 1);
    }
    if (display_is_50hz_us[0xB7] == 3) {
        gui_element_set_size(0x48002B, 0.75f, 0.9f);
    }
    if (level_current_us == 3 && ((VendorDiscountMessagesVendorScreen *)&vendor_screen_us)->unk_5C == 0 && ((VendorDiscountMessagesVendorScreen *)&vendor_screen_us)->e[((VendorDiscountMessagesVendorScreen *)&vendor_screen_us)->sel].buy_all == 0 && ((VendorDiscountMessagesVendorScreen *)&vendor_screen_us)->e[((VendorDiscountMessagesVendorScreen *)&vendor_screen_us)->sel].unk_13 == 0
        && ((VendorDiscountMessagesVendorScreen *)&vendor_screen_us)->e[((VendorDiscountMessagesVendorScreen *)&vendor_screen_us)->sel].item_weapon_row_index != 0x67 && ((VendorDiscountMessagesVendorScreen *)&vendor_screen_us)->e[((VendorDiscountMessagesVendorScreen *)&vendor_screen_us)->sel].item_weapon_row_index != 0x16 && ((VendorDiscountMessagesVendorScreen *)&vendor_screen_us)->unk_50 == 0) {
        if (vendor_is_fading_us == 0) {
            gui_element_set_flags(0x48002C, 1, 1);
        }
        gui_element_set_flags(0x480016, 1, 1);
    } else {
        gui_element_set_flags(0x48002C, 1, 0);
        gui_element_set_flags(0x480016, 1, 0);
    }
    if (available == 0 || can_afford == 0) {
        gui_element_set_flags(0x480029, 1, 0);
    } else {
        gui_element_set_flags(0x480029, 1, 1);
    }
    color = 0x80707070;
    if (can_afford) {
        color = 0x8066CCFF;
    }
    gui_table_set_color(vendor_weapons_gui_table_us, 0x480021, color);
#ifdef VERSION_ASIA
    if (((VendorDiscountMessagesVendorScreen *)&vendor_screen_us)->unk_5C != 0) {
        gui_text_set_fit(0x480025, 0.115f, 0.6f);
        gui_text_set_shrink_to_fit(0x480025, 1);
    }
#endif
    gui_table_set_color(vendor_weapons_gui_table_us, 0x480025, color);
    vendor_price_tag_update(available);
}
/* localdecomp:end func_L01_004BEED8 */
