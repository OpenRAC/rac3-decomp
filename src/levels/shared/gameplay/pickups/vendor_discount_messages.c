#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pickups/vendor_discount_messages.h"
#include "structs/gui.h"
#include "structs/weapon.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"
#include "structs/globals_save.h"

typedef struct ImageLoader ImageLoader;
typedef struct {
    /* 0x00 */ u8 unk_00[12];
    /* 0x0C */ void (*f)(ImageLoader *);
} ImageLoaderVtable;
struct ImageLoader {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ ImageLoaderVtable *vt;
};
typedef struct {
    u8 unk_00[4];
    s32 val;
    s32 idx;
    u8 unk_0C[4];
} E_4BFEA0;
typedef struct {
    u8 unk_00[4];
    s32 frames_open;
    u8 pad_08[0x64];
    s32 unk_6C;
    u8 pad_70[0x10];
    s32 sel;
    u8 unk_84[0xBC];
    E_4BFEA0 ent[1];
} G_4BFEA0;
typedef struct {
    s32 unk_00;
    u8 unk_04[0x74];
    s32 armor;
} H_4BFEA0;
typedef struct {
    s32 a[5];
} ArmorDescriptionIds;
typedef struct {
    /* 0x00 */ s32 price;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} E_4C01C8;
typedef struct {
    /* 0x000 */ u8 unk_00[0x80];
    /* 0x080 */ s32 unk_80;
    /* 0x084 */ s32 unk_84;
    /* 0x088 */ u8 unk_88[0xBC];
    /* 0x144 */ E_4C01C8 e[1];
} S_4C01C8;
typedef struct {
    u8 unk_00[0x20];
    s32 w32;
} E_4C0BF8;
typedef struct {
    u8 unk_00[0x80];
    s32 idx;
    s32 active;
    u8 unk_88[0x9C];
    E_4C0BF8 e[1];
} B_4C0BF8;
typedef struct {
    u8 unk_00[4];
    s32 val;
    u8 unk_08[4];
    s32 idx;
} E_4C1638;
typedef struct {
    u8 unk_00[4];
    s32 unk_04;
    u8 unk_08[0x78];
    s32 sel;
    u8 unk_84[0xBC];
    E_4C1638 ent[1];
} G_4C1638;

/* localdecomp:start func_L01_004C21D0 */
extern struct VendorScreen vendor_screen;
extern Pads memory_card_state_004C21D0;
extern s32 player_bolts[];
extern u8 story_flags[];
extern u32 vendor_popup_state;
extern s32 popup_close(void);
extern s32 vendor_popup_show(s32);
extern s32 vendor_flags_refresh(void);
extern void skin_list(void);
extern void vendor_weapon_list(s32);
extern s32 objectives_refresh_all(void);
extern s32 skin_available(s32);
extern void skin_unlock_forward(u32);

/* Runs the ordinary weapon vendor's message sequence: checks the memory cards, probably for an
   earlier game's save, applies the vendor bonus and shows whether the discount applies, using
   the popup box. */
void vendor_discount_messages(void) {
    /* 0/1 start a card check, 2/3 report slot 1, 4 start slot 2, 5 report slot 2, 6 done, 7
       follow-up message */
    switch (((struct VendorScreen *)&vendor_screen)->state) {
    case 0:
    case 1: {
        Pads *cards;
        if (((struct VendorScreen *)&vendor_screen)->unk_77C) { ((struct VendorScreen *)&vendor_screen)->state = 6; break; }
        cards = &memory_card_state_004C21D0;
        if (cards->unk_15C < 3 && cards->unk_164 < 0 && cards->pad[0].type == 2 && cards->pad[0].val && popup_close()) {
            if (cards->unk_164 < 0) {
                cards->unk_168 = 0;
                cards->unk_164 = 24;
            }
            vendor_popup_show(0x17F4);
            ((struct VendorScreen *)&vendor_screen)->state = ((struct VendorScreen *)&vendor_screen)->state == 1 ? 3 : 2;
        } else {
            if (((struct VendorScreen *)&vendor_screen)->state == 1) vendor_popup_show(0x5C5);
            ((struct VendorScreen *)&vendor_screen)->state = 6;
        }
        break;
    }
    case 2:
    case 3: {
        struct VendorScreen *vendor;
        Pads *cards = &memory_card_state_004C21D0;
        if (cards->unk_15C >= 3 || cards->unk_164 >= 0 || !popup_close()) return;
        if (vendor_flags_refresh()) {
            if (((struct VendorScreen *)&vendor_screen)->type == 5) skin_list();
            else vendor_weapon_list(0);
        }
        vendor = (struct VendorScreen *)&vendor_screen;
        if (vendor->state == 3) {
            if (!(player_bolts[18] & 0x40)) {
                vendor_popup_show(0x5C5);
                goto state_six;
            }
            if (vendor->unk_77C == 0) {
                vendor_popup_show(0x17F8);
                vendor->state = 7;
            } else {
                vendor_popup_show(0x17F7);
                vendor->state = 7;
            }
        } else {
            if (!vendor->unk_77C || story_flags[0xE2]) {
                goto state_six;
            } else if (vendor_popup_show(0x17F7)) {
                story_flags[0xE2] |= 1;
                objectives_refresh_all();
                vendor->state = 7;
            } else {
                goto state_six;
            }
        }
        break;
    }
    case 4: {
        Pads *cards = &memory_card_state_004C21D0;
        if (cards->unk_15C >= 3 || cards->unk_164 >= 0) return;
        if (cards->pad[1].type == 2 && cards->pad[1].val) {
            cards->unk_164 = 24;
            cards->unk_168 = 1;
            vendor_popup_show(0x1B90);
            ((struct VendorScreen *)&vendor_screen)->state = 5;
        } else {
            ((struct VendorScreen *)&vendor_screen)->state = 1;
        }
        break;
    }
    case 5: {
        Pads *cards = &memory_card_state_004C21D0;
        struct VendorScreen *vendor;
        if (cards->unk_15C >= 3 || cards->unk_164 >= 0 || !popup_close()) return;
        if (vendor_flags_refresh()) vendor_weapon_list(0);
        if (!(player_bolts[18] & 0x40)) {
            ((struct VendorScreen *)&vendor_screen)->state = 1;
            break;
        }
        vendor = (struct VendorScreen *)&vendor_screen;
        if (vendor->unk_77C) {
            vendor_popup_show(0x17F7);
            vendor->state = 7;
        }
        break;
    }
    case 6: break;
    case 7:
        if (skin_available(5)) goto state_six;
        else if (vendor_popup_state < 2 && vendor_popup_show(0x17F9)) {
            skin_unlock_forward(5);
            goto state_six;
        }
        break;
    }
    return;
state_six:
    ((struct VendorScreen *)&vendor_screen)->state = 6;
}
/* localdecomp:end func_L01_004C21D0 */

/* localdecomp:start func_L01_004C2548 */
extern u8 vendor_weapons_gui_table[];
extern struct DiscToc disc_toc[];
extern u8 vendor_image_buffer[];
extern s32 gui_manager_l01[];
extern s32 gui_sprite_type_id_l01;
/* Returns the GUI manager at `gui_manager_l01`, fetching it through `gui_manager_init` when it is not
   set up yet. */
static __inline__ s32 *root_004C2548(void) {
    extern s32 *gui_manager_init(void);
    if (gui_manager_l01[1] == 0) return gui_manager_init();
    return gui_manager_l01;
}
/* Returns the element if it passes its type test against `gui_sprite_type_id_l01` (the sprite type), else
   0. */
static __inline__ struct GuiSpriteElement *test_004C2548(struct GuiSpriteElement *element) {
    if (element && element->methods->is_kind(element, gui_sprite_type_id_l01)) return element;
    return 0;
}
/* Opens the weapon vendor screen: creates its GUI elements, loads the item pictures into image
   loader 0, attaches that loader to the picture element and sets up the popup box. */
void vendor_weapons_screen_open(void) {
    extern void moby_empty_update_20_004C2548(s32);
    extern s32 hud_health_dismiss(void);
    extern s32 hud_bolts_hide(void);
    extern s32 hud_weapon_dismiss(void);
    extern void gui_table_create(void *);
#ifdef VERSION_KR
    extern s32 gui_element_set_position(s32, f32, f32);
    extern s32 gui_element_set_text_scale(s32, f32);
    extern s32 gui_element_set_size(s32, f32, f32);
#endif
    extern ImageLoader *image_loader_get(s32);
    extern s32 image_loader_configure(void *, s32, s32, s32, s32);
    extern s32 *gui_manager_init(void);
    extern void *gui_manager_current_page(s32 *);
    extern struct GuiSpriteElement *gui_page_find_element(void *, s32);
    extern s32 gui_element_set_flags(s32, s32, s32);
    extern s32 gui_slot_assign(s32, s32);
    extern void gui_table_set_alpha(s32, u8 *);
    extern void popup_init(s32, s32, s32, s32, s32, s32, f32);
    s32 *manager;
    struct GuiSpriteElement *element;
    moby_empty_update_20_004C2548(1);
    hud_health_dismiss();
    hud_bolts_hide();
    hud_weapon_dismiss();
    gui_table_create(vendor_weapons_gui_table);
#ifdef VERSION_KR
    gui_element_set_position(0x48002C, 0.707f, 0.455f);
    gui_element_set_text_scale(0x48002C, 0.85f);
    gui_element_set_size(0x48002B, 0.75f, 0.75f);
#endif
    image_loader_configure(image_loader_get(0), (s32)vendor_image_buffer, 0, disc_toc[0].base_sector, (s32)disc_toc[0].unk_6A38);
    manager = root_004C2548();
    element = gui_page_find_element(gui_manager_current_page(manager), 0x48001E);
    element = test_004C2548(element);
    element->loader = image_loader_get(0);
    gui_element_set_flags(0x48001E, 0x8000, 1);
    gui_slot_assign(27, 0x480000);
    gui_table_set_alpha(0, vendor_weapons_gui_table);
    popup_init(0x480033, 0x480034, 0x480035, 0x480036, 0x480037, 0x480032, 0.03f);
    moby_empty_update_20_004C2548(0);
}
/* localdecomp:end func_L01_004C2548 */

/* localdecomp:start func_L01_004C26A8 */
extern s32 list_widget_get(s32);
extern void list_widget_release(s32);
extern void gui_slot_release(s32);
extern ImageLoader *image_loader_get(s32);
extern void disc_read_update(s32);
/* Tears down a vendor screen's GUI: clears the list widget, releases GUI slot 27 and resets both
   image loaders. */
void vendor_screen_close(void) {
    ImageLoader *loader;
    list_widget_release(list_widget_get(0));
    gui_slot_release(27);
    loader = image_loader_get(0);
    loader->vt->f(loader);
    loader = image_loader_get(1);
    loader->vt->f(loader);
    disc_read_update(1);
}
/* localdecomp:end func_L01_004C26A8 */

/* localdecomp:start func_L01_004C2718 */
extern void gui_text_set_fit(s32, f32, f32);
extern void gui_text_set_shrink_to_fit(s32, s32);
typedef struct {
    /* 0x00 */ s32 item_weapon_row_index;
    /* 0x04 */ u8 pad4[14];
    /* 0x12 */ u8 all;
    /* 0x13 */ u8 pad13;
} Entry_004C2718;
typedef struct {
    /* 0x000 */ u8 pad0[0x5C];
    /* 0x05C */ s32 mode;
    /* 0x060 */ u8 pad60[0x20];
    /* 0x080 */ s32 selected;
    /* 0x084 */ u8 pad84[0xBC];
    /* 0x140 */ Entry_004C2718 entries[77];
    /* 0x744 */ u8 pad744[0x10];
    /* 0x754 */ s32 total;
} Vendor_004C2718;
typedef struct {
    /* 0x00 */ u8 pad0[0x84];
    /* 0x84 */ u16 price;
    /* 0x86 */ u16 unit;
    /* 0x88 */ u8 pad88[2];
    /* 0x8A */ u16 max;
    /* 0x8C */ u8 pad8C[0x64];
} Row_004C2718;
extern struct WeaponRow weapon_table_l01[];
extern u8 item_weapon_rows[];
extern s32 item_ammo[];
extern u8 item_owned[];
extern char vendor_price_tag_text[8];
/* Updates the second price tag at the vendor with +0x5C set: the cost of the selected rounds, or
   of refilling every gun for the refill-all row, grayed when the player cannot afford it. Hides
   it when `show` is 0 or the flag is clear. */
void vendor_price_tag_update(s32 show) {
    extern void gui_element_set_visible(s32,s32);
    extern void format_number_grouped(char *,s32);
    extern void gui_l01_element_get_bounds(s32,f32 *,f32 *,f32 *,f32 *);
    extern void gui_element_set_position(s32,f32,f32);
    extern void gui_element_set_size(s32,f32,f32);
    extern s32 gui_element_set_colour(s32,u32);
    f32 left,y,right;
    Vendor_004C2718 *vendor=(Vendor_004C2718 *)&vendor_screen;
    Entry_004C2718 *entries=vendor->entries;
    Entry_004C2718 *selected_entry=&entries[vendor->selected];
    Row_004C2718 *row;
    s32 visible=0;
    u32 affordable=1;
    s32 i;
    s32 price_color;
    if(vendor->mode) visible=show;
    gui_element_set_visible(0x48002E,visible);
#ifdef VERSION_ASIA
    gui_text_set_fit(0x48002E,0.115f,0.6f);
    gui_text_set_shrink_to_fit(0x48002E,1);
#endif
    gui_element_set_visible(0x480030,visible);
    gui_element_set_visible(0x48002F,visible);
    if(!visible) return;
    if(selected_entry->all==1) {
        ((Vendor_004C2718 *)&vendor_screen)->total=0;
        for(i=0;i<156;i++) {
            if(item_owned[i]) {
                row=(Row_004C2718 *)&weapon_table_l01[item_weapon_rows[i]];
                if(row->price!=0 && item_ammo[i]<row->max) {
                    if(((Vendor_004C2718 *)&vendor_screen)->mode && (i==16 || i==17 || i==19 || i==21 || i==22)) continue;
                    ((Vendor_004C2718 *)&vendor_screen)->total+=row->unit*(row->max-item_ammo[i]);
                }
            }
        }
        format_number_grouped(vendor_price_tag_text,((Vendor_004C2718 *)&vendor_screen)->total);
        if(player_bolts[0]<((Vendor_004C2718 *)&vendor_screen)->total) affordable=0;
    } else {
        row=(Row_004C2718 *)&weapon_table_l01[item_weapon_rows[entries[((Vendor_004C2718 *)&vendor_screen)->selected].item_weapon_row_index]];
        affordable=player_bolts[0]>row->unit;
        format_number_grouped(vendor_price_tag_text,row->unit);
    }
    gui_l01_element_get_bounds(0x480025,&left,&y,&right,&y);
    price_color=0x80707070;
    gui_element_set_position(0x48002E,right+0.05f,0.565f);
    gui_element_set_position(0x48002F,left-0.03f,0.566f);
    gui_element_set_size(0x48002F,right-left+0.04f,0.006f);
    gui_l01_element_get_bounds(0x48002E,&left,&y,&y,&y);
    gui_element_set_position(0x480030,left-0.015f,0.565f);
    gui_element_set_colour(0x480021,0x80707070);
    gui_element_set_colour(0x480025,0x80707070);
    if(affordable) price_color=0x8066CCFF;
    gui_element_set_colour(0x480030,price_color);
    gui_element_set_colour(0x48002E,price_color);
}
/* localdecomp:end func_L01_004C2718 */

/* localdecomp:start func_L01_004C2A80 */

__asm__(".extern D_L01_001DAE10, 4");
extern u8 display_is_50hz[];
extern VendorDiscountMessagesMemoryCardState memory_card_state;
extern s16 disc_read_state[];
extern StreamState sound_stream_state;
extern s32 level_current;
extern s32 vendor_shown_row;
extern s32 vendor_fade_frame;
extern s32 vendor_is_fading;
extern s32 D_L01_001E0F78;
extern u8 vendor_selection_changed;
extern u8 vendor_balance_text[8];
extern u8 vendor_price_text[8];
extern char vendor_item_name_text[];
extern char vendor_rounds_name_format[];
extern char hud_weapon_ammo_buffer[];
extern s32 weapon_row_at_level(VendorDiscountMessagesWeaponRow *, s32, s32);
extern void popup_update(void);
extern void format_number_grouped(char *, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern void vendor_weapon_panel_animate(s32);
extern void gui_element_set_colour_004C2A80(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern void gui_element_set_text_scale(s32, f32);
extern void gui_element_set_size(s32, f32, f32);
extern char *text_get(s32);
extern void libc_strcpy(char *, char *);
extern void libc_sprintf(char *, char *, char *, s32);
extern void gui_element_set_text(s32, char *);
extern s32 vendor_price(void);
extern void gui_element_set_visible(s32, s32);
extern s32 gui_element_set_font(s32, s32);
extern void gui_table_set_color(u8 *, s32, u32);
extern void vendor_price_tag_update(s32);

/* Updates the weapon screen for the selected row each frame: opening animation, item name,
   description, picture and price against the player's bolts, the prompts, and whether buying and
   trying out are offered. */
void vendor_draw_weapons(void)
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
    u32 color;

    can_afford = 1;
    available = 1;
    e = &((VendorDiscountMessagesVendorScreen *)&vendor_screen)->e[((VendorDiscountMessagesVendorScreen *)&vendor_screen)->sel];
    id = e->item_weapon_row_index;
    weapon_row_at_level(&row, id, ((VendorDiscountMessagesWeaponRow *)weapon_table_l01)[item_weapon_rows[id]].level);
    if (e->unk_11) {
        weapon_row_at_level(&row, e->item_weapon_row_index, 5);
    }
    /* these callees return a value; the file's void prototypes would change the register allocation */
    ((s32 (*)(void))popup_update)();
    format_number_grouped(vendor_balance_text, player_bolts[0]);
    if (e->buy_all) {
        gui_element_set_sprite(0x48001F, 0xED41);
    } else if (e->unk_13) {
        gui_element_set_sprite(0x48001F, 0x755D);
    } else {
        gui_element_set_sprite(0x48001F, row.icon);
    }
    vt = (VendorDiscountMessagesVendorScreen *)&vendor_screen;
    if (vt->timer < 15) {
        vendor_fade_frame = vt->timer;
        vendor_weapon_panel_animate(0);
        if (vt->timer >= 2) {
            return;
        }
    } else {
        vendor_is_fading = 0;
        gui_element_set_colour_004C2A80(0x480026, 0x8066CCFF);
        gui_element_set_flags(0x480026, 1, 1);
        gui_element_set_flags(0x48002B, 1, 1);
        gui_element_set_flags(0x48002A, 1, 1);
        gui_element_set_flags(0x480029, 1, 1);
    }
    v = (VendorDiscountMessagesVendorScreen *)&vendor_screen;
    sel = v->sel;
    if (vendor_shown_row != sel) {
        vendor_selection_changed = 1;
        vendor_shown_row = sel;
        D_L01_001E0F78 = 100;
    }
    if (display_is_50hz[0xB7] >= 2) {
        gui_element_set_text_scale(0x480026, 0.7f);
    }
    gui_element_set_size(0x480023, 1.1f, 1.1f);
    if (e->buy_all == 1) {
        v->total = 0;
        for (i = 0; i < 156; i++) {
            if (item_owned[i] != 0) {
                VendorDiscountMessagesWeaponRow *m = &((VendorDiscountMessagesWeaponRow *)weapon_table_l01)[item_weapon_rows[i]];
                if (m->round_price != 0) {
                    s32 max = m->max_ammo;
                    s32 ammo = item_ammo[i];
                    if (ammo < max) {
                        if (((VendorDiscountMessagesVendorScreen *)&vendor_screen)->unk_5C != 0) {
                            if (i == 16 || i == 17 || i == 19 || i == 21 || i == 22) {
                                continue;
                            }
                        }
                        ((VendorDiscountMessagesVendorScreen *)&vendor_screen)->total += m->round_price * (max - ammo);
                    }
                }
            }
        }
        libc_strcpy(vendor_item_name_text, text_get(0xBF0));
        if (display_is_50hz[0xB7] >= 2) {
            gui_element_set_size(0x480023, 0.8f, 0.8f);
        }
        vs = (VendorDiscountMessagesVendorScreen *)&vendor_screen;
        gui_element_set_text(0x480026, text_get(0x135A));
        gui_element_set_text(0x480027, 0);
        format_number_grouped(vendor_price_text, vs->total);
        if (player_bolts[0] < vs->total) {
            can_afford = 0;
        }
        if (vs->total == 0) {
            available = 0;
            D_L01_001E0F78 = 100;
        }
        if (sound_stream_state.read_status == 0) {
            gui_element_set_sprite(0x48001E, 0x29);
        }
    } else if (e->unk_13 == 1) {
        if (v->unk_744 != 0) {
            ((s32 (*)(s32, char *))gui_element_set_text)(0x480026, text_get(0x1B94));
            if (sound_stream_state.read_status == 0) {
                gui_element_set_sprite(0x48001E, 0x2E);
            }
            libc_strcpy(vendor_item_name_text, text_get(0x1808));
        } else {
            ((s32 (*)(s32, char *))gui_element_set_text)(0x480026, text_get(0x17FA));
            if (sound_stream_state.read_status == 0) {
                gui_element_set_sprite(0x48001E, 0x2D);
            }
            libc_strcpy(vendor_item_name_text, text_get(0x1807));
        }
        available = 0;
    } else if (e->kind == 1) {
        if (item_ammo[id] >= row.max_ammo) {
            available = 0;
        }
        ((s32 (*)(char *, char *, char *, s32))libc_sprintf)(vendor_item_name_text, vendor_rounds_name_format, text_get(row.name), (s32)text_get(0x178));
        gui_element_set_text(0x480026, text_get(row.desc));
        gui_element_set_text(0x480027, hud_weapon_ammo_buffer);
        format_number_grouped(vendor_price_text, ((VendorDiscountMessagesWeaponRow *)weapon_table_l01)[item_weapon_rows[v->e[v->sel].item_weapon_row_index]].round_price);
        if (player_bolts[0] < ((VendorDiscountMessagesWeaponRow *)weapon_table_l01)[item_weapon_rows[v->e[v->sel].item_weapon_row_index]].round_price) {
            can_afford = 0;
        }
        if (id != 0 && sound_stream_state.read_status == 0) {
            gui_element_set_sprite(0x48001E, row.unk_D6 + 1);
        }
    } else {
        libc_strcpy(vendor_item_name_text, text_get(row.name));
        gui_element_set_text(0x480026, text_get(row.desc));
        format_number_grouped(vendor_price_text, vendor_price());
        if (player_bolts[0] < vendor_price()) {
            can_afford = 0;
        }
        if (id != 0 && sound_stream_state.read_status == 0) {
            gui_element_set_sprite(0x48001E, row.unk_D4 + 1);
        }
        gui_element_set_text(0x480027, 0);
        D_L01_001E0F78 = 0;
    }
    gui_element_set_flags(0x480024, 1, available);
    gui_element_set_flags(0x480021, 1, available);
    gui_element_set_flags(0x480025, 1, available);
    gui_element_set_flags(0x48002B, 1, (u8)(available ^ 1));
    if (e->unk_13) {
        a = 0;
        if (memory_card_state.unk_15C < 3 && memory_card_state.unk_164 < 0 && memory_card_state.pad[0].type == 2) {
            a = memory_card_state.pad[0].val != 0;
        }
        b = 0;
        if (memory_card_state.unk_15C < 3 && memory_card_state.unk_164 < 0 && memory_card_state.pad[1].type == 2) {
            b = memory_card_state.pad[1].val != 0;
        }
        gui_element_set_visible(0x48002B, a | b);
        gui_element_set_font(0x48002B, 1);
        gui_element_set_text(0x48002B, text_get(0x17FB));
    } else {
        gui_element_set_text(0x48002B, text_get(0x8CD));
        gui_element_set_font(0x48002B, 1);
    }
    if (display_is_50hz[0xB7] == 3) {
        gui_element_set_size(0x48002B, 0.75f, 0.9f);
    }
    if (level_current == 3 && ((VendorDiscountMessagesVendorScreen *)&vendor_screen)->unk_5C == 0 && ((VendorDiscountMessagesVendorScreen *)&vendor_screen)->e[((VendorDiscountMessagesVendorScreen *)&vendor_screen)->sel].buy_all == 0 && ((VendorDiscountMessagesVendorScreen *)&vendor_screen)->e[((VendorDiscountMessagesVendorScreen *)&vendor_screen)->sel].unk_13 == 0
        && ((VendorDiscountMessagesVendorScreen *)&vendor_screen)->e[((VendorDiscountMessagesVendorScreen *)&vendor_screen)->sel].item_weapon_row_index != 0x67 && ((VendorDiscountMessagesVendorScreen *)&vendor_screen)->e[((VendorDiscountMessagesVendorScreen *)&vendor_screen)->sel].item_weapon_row_index != 0x16 && ((VendorDiscountMessagesVendorScreen *)&vendor_screen)->unk_50 == 0) {
        if (vendor_is_fading == 0) {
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
    gui_table_set_color(vendor_weapons_gui_table, 0x480021, color);
    gui_table_set_color(vendor_weapons_gui_table, 0x480025, color);
    vendor_price_tag_update(available);
}
/* localdecomp:end func_L01_004C2A80 */

/* localdecomp:start func_L01_004C3448 */


extern char vendor_confirm_text[];
extern char vendor_round_count_format[];
extern s32 vendor_round_count;
extern char vendor_total_price_text[8];
extern char D_L01_001E1009;
extern void gui_element_set_position(s32, f32, f32);
extern void gui_container_set_flags_l01(s32, s32, s32);
extern s32 libc_strlen(char *);
extern void gui_l01_element_get_bounds(s32, f32 *, f32 *, f32 *, f32 *);

/* Draws the weapon screen's confirm panel: the plain button labels while browsing, the number of
   rounds and their total price when confirming ammo, or the yes/no question for an item the
   player can afford. */
void vendor_weapons_confirm_update(void)
{
    f32 bounds[2];
    s32 i;

    if (vendor_screen.state_84 == 0) {
        gui_element_set_text(0x480029, text_get(2252));
        gui_element_set_text(0x48002A, text_get(256));
        gui_element_set_text_scale(0x480026, 1.0f);
        gui_element_set_position(0x480026, 0.3025f, 0.325f);
        gui_container_set_flags_l01(0x480026, 0, 0);
        gui_element_set_flags(0x48002D, 1, 0);
        gui_element_set_flags(0x480022, 1, 0);
        return;
    }
    if (vendor_screen.slots[vendor_screen.cur].ammo == 1) {
        libc_sprintf(vendor_confirm_text, vendor_round_count_format, text_get(2254), vendor_round_count);
        gui_element_set_text(0x480026, vendor_confirm_text);
        gui_element_set_text_scale(0x480026, 1.0f);
        gui_container_set_flags_l01(0x480026, 1, 1);
        gui_element_set_position(0x480026, 0.3f, BY_VERSION(0.27f, 0.27f, 0.282f));
        gui_element_set_text(0x48002A, text_get(2251));
        gui_element_set_flags(0x48002D, 1, 1);
        gui_element_set_flags(0x480022, 1, 1);
        if (vendor_screen.unk_5C == 0) {
            format_number_grouped(vendor_total_price_text, vendor_round_count * ((struct WeaponRow *)((u8 *)weapon_table_l01 + item_weapon_rows[vendor_screen.slots[vendor_screen.cur].item_weapon_row_index] * 240))->round_price);
        } else {
            format_number_grouped(vendor_total_price_text, vendor_round_count * ((struct WeaponRow *)((u8 *)weapon_table_l01 + item_weapon_rows[vendor_screen.slots[vendor_screen.cur].item_weapon_row_index] * 240))->round_price_kind4);
        }
        for (i = libc_strlen(vendor_total_price_text); i >= 0; i--) {
            vendor_total_price_text[i + 2] = vendor_total_price_text[i];
        }
        D_L01_001E1009 = ' ';
        vendor_total_price_text[0] = ' ';
        gui_l01_element_get_bounds(0x48002D, &bounds[0], &bounds[1], &bounds[1], &bounds[1]);
        gui_element_set_position(0x480022, bounds[0], BY_VERSION(0.33f, 0.33f, 0.36f));
    } else if (vendor_price() <= player_bolts[0]) {
        gui_element_set_text(0x480026, text_get(2256));
        gui_element_set_text_scale(0x480026, 1.0f);
        gui_container_set_flags_l01(0x480026, 1, 1);
        gui_element_set_position(0x480026, 0.3f, 0.25f);
        gui_element_set_text(0x480029, text_get(ASIA_OR(0x1FEA, 0x8E2)));
        gui_element_set_text(0x48002A, text_get(2271));
        gui_element_set_flags(0x48002D, 1, 0);
        gui_element_set_flags(0x480022, 1, 0);
    }
}
/* localdecomp:end func_L01_004C3448 */

/* localdecomp:start func_L01_004C3840 */
extern u8 vendor_armor_gui_table[];

extern f32 quad_ease_out(f32 f12);
extern void gui_table_set_alpha(s32 a0, u8 *a1);

/* Fades the armor screen's element table in over 15 frames, or out when `closing` is set. */
void vendor_armor_screen_fade(s32 closing) {
    f32 t;

    vendor_is_fading = 1;
    ((void (*)(s32 a0, s32 a1, s32 a2))gui_element_set_flags)(0x48000C, 1, 0);
    t = (f32)vendor_fade_frame / 15.0f;
    if (closing != 0) {
        t = 1.0f - t;
    }
    if (1.0f < t) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    gui_table_set_alpha((s32)(quad_ease_out(t) * 128.0f), vendor_armor_gui_table);
}
/* localdecomp:end func_L01_004C3840 */

/* localdecomp:start func_L01_004C3910 */
typedef struct Obj_004C3910 Obj_004C3910;
typedef struct {
    u8 pad[16];
    s32 (*isA)(Obj_004C3910 *, s32);
} Vt_004C3910;
struct Obj_004C3910 {
    u8 pad0[8];
    Vt_004C3910 *vt;
    u8 padC[0x44];
    ImageLoader *unk_50;
};
extern s32 gui_sprite_type_id_l01_004C3910;
/* Opens the armor vendor screen: creates its GUI elements, loads the pictures into image loader
   0, attaches it to the picture element and fills the screen. */
void vendor_armor_screen_open(void) {
    extern void moby_empty_update_20_004C3910(s32);
    extern s32 hud_health_dismiss(void);
    extern s32 hud_bolts_hide(void);
    extern s32 hud_weapon_dismiss(void);
    extern void gui_table_create(void *);
    extern s32 gui_slot_assign(s32, s32);
    extern void gui_table_set_alpha(s32 a0, u8 *a1);
    extern ImageLoader *image_loader_get(s32);
    extern s32 image_loader_configure(void *, s32, s32, s32, s32);
    extern s32 *gui_manager_init(s32 *);
    extern void *gui_manager_current_page(s32 *);
    extern Obj_004C3910 *gui_page_find_element(void *, s32);
    extern s32 gui_element_set_sprite(s32, s32);
    extern s32 gui_element_set_flags(s32, s32, s32);
    extern void vendor_armor_screen_update(void);
    extern void vendor_armor_confirm_update(void);
    s32 *manager;
    Obj_004C3910 *element;
    moby_empty_update_20_004C3910(1);
    hud_health_dismiss();
    hud_bolts_hide();
    hud_weapon_dismiss();
    gui_table_create(vendor_armor_gui_table);
    gui_slot_assign(27, 0x480000);
    gui_table_set_alpha(0, vendor_armor_gui_table);
    moby_empty_update_20_004C3910(0);
    image_loader_configure(image_loader_get(0), (s32)vendor_image_buffer, 0, disc_toc[0].base_sector, (s32)disc_toc[0].unk_6A38);
    manager = gui_manager_l01[1] ? gui_manager_l01 : gui_manager_init(gui_manager_l01);
    element = gui_page_find_element(gui_manager_current_page(manager), 0x480019);
    if (element == 0 || !element->vt->isA(element, gui_sprite_type_id_l01_004C3910)) element = 0;
    element->unk_50 = image_loader_get(0);
    if (disc_read_state[0] == 0) gui_element_set_sprite(0x480019, 42);
    gui_element_set_flags(0x480019, 0x8000, 1);
    vendor_armor_screen_update();
    vendor_armor_confirm_update();
}
/* localdecomp:end func_L01_004C3910 */

/* localdecomp:start func_L01_004C3A48 */


extern ArmorDescriptionIds armor_description_text_ids;

extern s32 armor_name_text_id(s32);
extern void vendor_armor_screen_fade(s32);

/* Updates the armor screen for the selected entry: armor name and description, price against the
   player's bolts and the opening fade. With no price it shows text 1196 and hides the price
   elements. */
void vendor_armor_screen_update(void) {
    G_4BFEA0 *vendor;
    ArmorDescriptionIds desc_text_ids;
    s32 armor;
    s32 price;
    s32 affordable;
    s32 for_sale;
    s32 frames_open;
    u32 price_color;
    f32 price_y;
    f32 edge_x;
    f32 y;

    vendor = &(*(G_4BFEA0 *)&vendor_screen);
    armor = vendor->ent[vendor->sel].idx;
    if (armor == 0) {
        armor = (*(H_4BFEA0 *)&player_bolts).armor;
    }
    desc_text_ids = armor_description_text_ids;
    price_color = 0x80707070;
    price_y = 0.563f;
    ((s32 (*)(s32, s32))gui_element_set_text)(0x48000B, ((s32 (*)(s32))text_get)(armor_name_text_id(armor)));
    ((s32 (*)(s32, s32))gui_element_set_text)(0x48000C, ((s32 (*)(s32))text_get)(desc_text_ids.a[armor]));
    ((void (*)(u8 *, s32))format_number_grouped)(vendor_balance_text, (*(H_4BFEA0 *)&player_bolts).unk_00);
    gui_l01_element_get_bounds(0x480011, &edge_x, &y, &y, &y);
    ((s32 (*)(s32, f32, f32))gui_element_set_position)(0x48001B, edge_x - 0.015f, 0.64f);
    price = vendor->ent[vendor->sel].val;
    affordable = price < (*(H_4BFEA0 *)&player_bolts).unk_00;
    ((void (*)(u8 *, s32))format_number_grouped)(vendor_price_text, price);
    gui_l01_element_get_bounds(0x48000E, &y, &y, &edge_x, &y);
    ((s32 (*)(s32, f32, f32))gui_element_set_position)(0x48001A, edge_x + 0.012f, price_y);
    gui_l01_element_get_bounds(0x48001A, &y, &y, &edge_x, &y);
    ((s32 (*)(s32, f32, f32))gui_element_set_position)(0x48000F, edge_x + 0.01f, price_y);
    if (affordable) {
        price_color = 0x8066CCFF;
    }
    gui_table_set_color(vendor_armor_gui_table, 0x48001A, price_color);
    gui_table_set_color(vendor_armor_gui_table, 0x48000F, price_color);
    frames_open = vendor->frames_open;
    if (frames_open < 15) {
        vendor_fade_frame = frames_open;
        vendor_armor_screen_fade(0);
        ((void (*)(s32, s32, s32))gui_element_set_flags)(0x48000C, 1, 0);
    } else {
        vendor_is_fading = 0;
        ((void (*)(s32, s32, s32))gui_element_set_flags)(0x48000C, 1, 1);
    }
    if (price == 0) {
        ((s32 (*)(s32, s32))gui_element_set_text)(0x48000B, ((s32 (*)(s32))text_get)(1196));
    }
    for_sale = price != 0;
    gui_element_set_visible(0x480011, for_sale);
    gui_element_set_visible(0x48001B, for_sale);
    gui_element_set_visible(0x48000E, for_sale);
    gui_element_set_visible(0x48001A, for_sale);
    gui_element_set_visible(0x48000F, for_sale);
    gui_element_set_visible(0x480012, for_sale);
    if (price != 0) {
        gui_element_set_visible(0x480012, affordable);
    }
}
/* localdecomp:end func_L01_004C3A48 */

/* localdecomp:start func_L01_004C3D70 */

/* Sets the armor screen's button labels: the plain ones while browsing, or the yes/no question
   (or the cannot-afford message) while confirming a purchase. */
void vendor_armor_confirm_update(void) {
    S_4C01C8 *vendor = ((S_4C01C8 *)&(*(G_4BFEA0 *)&vendor_screen));

    if (vendor->unk_84 == 0) {
        ((s32 (*)(s32, s32))gui_element_set_text)(0x480012, ((s32 (*)(s32))text_get)(2252));
        ((s32 (*)(s32, s32))gui_element_set_text)(0x480013, ((s32 (*)(s32))text_get)(256));
        gui_element_set_flags(0x48000D, 1, 0);
        if (vendor_is_fading == 0) {
            gui_element_set_flags(0x48000C, 1, 1);
        }
    } else {
        if (((s32 *)&(*(H_4BFEA0 *)&player_bolts))[0] >= vendor->e[vendor->unk_80].price) {
            ((s32 (*)(s32, s32))gui_element_set_text)(0x480012, ((s32 (*)(s32))text_get)(ASIA_OR(0x1FEA, 0x8E2)));
            ((s32 (*)(s32, s32))gui_element_set_text)(0x480013, ((s32 (*)(s32))text_get)(2271));
            ((s32 (*)(s32, s32))gui_element_set_text)(0x48000D, ((s32 (*)(s32))text_get)(2256));
        } else {
            ((s32 (*)(s32, s32))gui_element_set_text)(0x48000D, ((s32 (*)(s32))text_get)(2255));
        }
        gui_element_set_flags(0x48000D, 1, 1);
        gui_element_set_flags(0x48000C, 1, 0);
    }
}
/* localdecomp:end func_L01_004C3D70 */

/* localdecomp:start func_L01_004C3EB8 */
#include "vu0.h"
typedef struct {
    /* 0x000 */ u8 unk_00[4];
    /* 0x004 */ s32 timer;
    /* 0x008 */ u8 unk_08[0x64];
    /* 0x06C */ s32 offset;
    /* 0x070 */ u8 unk_70[0x10];
    /* 0x080 */ s32 selected;
    /* 0x084 */ u8 unk_84[0xBC];
    /* 0x140 */ s32 entries[96][4];
    /* 0x740 */ s32 count;
} Menu_004C3EB8;
extern f32 vendor_y_scale;
extern s32 screen_width, screen_height;
/* Draws the vendor's scrolling column of item icons: the highlight box around the selection,
   pulsing with time, and up to eight icons that fade toward the ends of the list. */
void vendor_icon_list_draw(void) {
    extern void packet_set_scissor(s32,s32,s32,s32);
    extern s32 colour_lerp(s32,s32,f32);
    extern void DrawFramebufferRect(s32,s32,s32,s32,s32,s32,s32);
    extern s32 hud_get_texture(s32,s32);
    extern void hud_draw_sprite_gradient(s32,s32,s32,s32,s32,u32 *);
    G_4BFEA0 *vendor;
    s32 pulse, highlight_color, i, row_y, icon_texture, top_alpha, bottom_alpha;
    u32 colors[4];
    f64 distance;
    packet_set_scissor(58,426,(s32)(vendor_y_scale*120.0f+0.5f)+176,
       (s32)(vendor_y_scale*185.0f+0.5f)+(*(s32 *)display_is_50hz ? 180:176));
    { Menu_004C3EB8 *scroll=(Menu_004C3EB8 *)&vendor_screen;
    if(scroll->offset<0) scroll->offset+=4;
    else if(scroll->offset>0) scroll->offset-=4; }
    vendor=(G_4BFEA0 *)&vendor_screen;
    pulse=abs_asm(((vendor->frames_open*4)&63)-32);
    pulse+=64;
    if(vendor->ent[vendor->sel].val>0) {
        highlight_color=colour_lerp(0x331465B7,0,0.8f);
        DrawFramebufferRect(229,(s32)(vendor_y_scale*299.0f+0.5f)+(*(s32 *)display_is_50hz?4:0),285,(s32)(vendor_y_scale*355.0f+0.5f)+(*(s32 *)display_is_50hz?4:0),screen_width,screen_height,(pulse*0x10202)|0x80000000);
        DrawFramebufferRect(231,(s32)(vendor_y_scale*301.0f+0.5f)+(*(s32 *)display_is_50hz?4:0),283,(s32)(vendor_y_scale*353.0f+0.5f)+(*(s32 *)display_is_50hz?4:0),screen_width,screen_height,highlight_color);
    }
    row_y=vendor->unk_6C-61;
    {
    for(i=-3;i<5;i++,row_y+=56) {
        s32 row=i+((Menu_004C3EB8 *)&vendor_screen)->selected;
        s32 draw_y=row_y+130;
        if(row>=0 && row<((Menu_004C3EB8 *)&vendor_screen)->count) {
            u32 rgb=0x66CCFF;
            u32 left, right;
            icon_texture=hud_get_texture(((Menu_004C3EB8 *)&vendor_screen)->entries[row][0],0);
            distance=128.0f-(f32)(row_y+2);
            if(distance<0.0) distance=0.0-distance;
            top_alpha=128-(s32)(distance*0.75);
            distance=128.0f-(f32)(row_y+40);
            if(distance<0.0) distance=0.0-distance;
            bottom_alpha=128-(s32)(distance*0.75);
            if(top_alpha<0) top_alpha=0;
            if(bottom_alpha<0) bottom_alpha=0;
            top_alpha<<=24;
            bottom_alpha<<=24;
            left = top_alpha | rgb;
            right = bottom_alpha | rgb;
            colors[1] = right;
            colors[3] = right;
            colors[0] = left;
            colors[2] = left;
            hud_draw_sprite_gradient(icon_texture,draw_y,(s32)(vendor_y_scale*305.0f+0.5f)+(*(s32 *)display_is_50hz?6:2),40,(s32)(vendor_y_scale*40.0f+0.5f),colors);
        }
    }
    }
}
/* localdecomp:end func_L01_004C3EB8 */

/* localdecomp:start func_L01_004C42D0 */
extern u8 vendor_ship_gui_table[];

/* Fades the ship upgrade screen's element table in over 15 frames, or out when `closing` is set. */
void vendor_ship_screen_fade(s32 closing) {
    f32 t;

    vendor_is_fading = 1;
    t = (f32)vendor_fade_frame / 15.0f;
    if (closing != 0) {
        t = 1.0f - t;
    }
    if (1.0f < t) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    gui_table_set_alpha((s32)(quad_ease_out(t) * 128.0f), vendor_ship_gui_table);
}
/* localdecomp:end func_L01_004C42D0 */

/* localdecomp:start func_L01_004C4380 */
extern u8 vendor_image_buffer_second[];
extern void moby_empty_update_20_004C4380(s32);
extern s32 hud_health_dismiss(void);
extern s32 hud_bolts_hide(void);
extern s32 hud_weapon_dismiss(void);
extern void gui_table_create(void *);
extern s32 gui_slot_assign(s32, s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);
extern s32 gui_sprite_set_image_loader_by_id(s32, s32);
extern void vendor_ship_screen_update(void);
extern void vendor_ship_confirm_update(void);
/* Opens the ship upgrade screen: creates its GUI elements, loads pictures into both image
   loaders, attaches them to two picture elements and fills the screen. */
void vendor_ship_screen_open(void) {
    moby_empty_update_20_004C4380(1);
    hud_health_dismiss();
    hud_bolts_hide();
    hud_weapon_dismiss();
    gui_table_create(vendor_ship_gui_table);
    gui_slot_assign(27, 0x480000);
    ((void (*)(s32, void *))gui_table_set_alpha)(0, vendor_ship_gui_table);
    if (disc_read_state[0] == 0) {
        image_loader_configure(((void * (*)(s32))image_loader_get)(0), (s32)vendor_image_buffer, 0, disc_toc->base_sector, (s32)disc_toc->unk_6A38);
        gui_sprite_set_image_loader_by_id(0x480019, (s32)((void * (*)(s32))image_loader_get)(0));
        image_loader_configure(((void * (*)(s32))image_loader_get)(1), (s32)vendor_image_buffer_second, 0, disc_toc->base_sector, (s32)disc_toc->unk_6A38);
        gui_sprite_set_image_loader_by_id(0x48001A, (s32)((void * (*)(s32))image_loader_get)(1));
        gui_element_set_sprite(0x480019, 43);
        gui_element_set_sprite(0x48001A, 44);
        gui_element_set_flags(0x480019, 0x8000, 1);
        gui_element_set_flags(0x48001A, 0x8000, 1);
    }
    moby_empty_update_20_004C4380(0);
    vendor_ship_screen_update();
    vendor_ship_confirm_update();
}
/* localdecomp:end func_L01_004C4380 */

/* localdecomp:start func_L01_004C44D8 */
typedef struct {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 price;
    /* 0x08 */ u8 unk_08[12];
    /* 0x14 */ char *label;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ u8 flag;
    /* 0x21 */ u8 unk_21[3];
} ShipUpgradeEntry;
typedef struct {
    /* 0x000 */ u8 unk_00[4];
    /* 0x004 */ s32 timer;
    /* 0x008 */ u8 unk_08[0x78];
    /* 0x080 */ s32 sel;
    /* 0x084 */ u8 unk_84[0xBC];
    /* 0x140 */ ShipUpgradeEntry e[1];
} V_004C44D8;
extern char vendor_label_format[];
extern s32 gui_sprite_set_image_and_param(s32, s32, s32);
/* Returns whether image loader i is in state 2, probably loaded. */
static __inline__ s32 ready_004C44D8(s32 index) { return image_loader_get(index)->unk_00 == 2; }
/* Shows or hides a GUI element. */
static __inline__ void enable_004C44D8(s32 element_id, u8 visible) { ((s32 (*)(s32, s32))gui_element_set_visible)(element_id, visible); }
/* Updates the ship upgrade screen for the selected part: title, picture, price against the
   player's bolts and, for a part already owned, the owned marker in place of the price. */
void vendor_ship_screen_update(void) {
    s32 price;
    s32 not_owned;
    s32 affordable;
    u32 price_color;
    f32 edge_x;
    f32 y;

    ((s32 (*)(char *, char *, char *))libc_sprintf)(vendor_item_name_text, vendor_label_format, ((V_004C44D8 *)&vendor_screen)->e[((V_004C44D8 *)&vendor_screen)->sel].label);
    if (((V_004C44D8 *)&vendor_screen)->timer < 15) {
        vendor_fade_frame = ((V_004C44D8 *)&vendor_screen)->timer;
        vendor_ship_screen_fade(0);
    } else {
        vendor_is_fading = 0;
    }
    price = ((V_004C44D8 *)&vendor_screen)->e[((V_004C44D8 *)&vendor_screen)->sel].price;
    ((void (*)(u8 *, s32))format_number_grouped)(vendor_price_text, price);
    ((s32 (*)(s32, f32 *, f32 *, f32 *, f32 *))gui_l01_element_get_bounds)(0x48000C, &y, &y, &edge_x, &y);
    ((s32 (*)(s32, f32, f32))gui_element_set_position)(0x48000F, edge_x + 0.015f, 0.645f);
    ((s32 (*)(s32, f32 *, f32 *, f32 *, f32 *))gui_l01_element_get_bounds)(0x48000F, &y, &y, &edge_x, &y);
    ((s32 (*)(s32, f32, f32))gui_element_set_position)(0x48000D, edge_x + 0.015f, 0.645f);
    not_owned = ((V_004C44D8 *)&vendor_screen)->e[((V_004C44D8 *)&vendor_screen)->sel].flag ^ 1;
    ((s32 (*)(s32, s32))gui_element_set_visible)(0x48000F, not_owned);
    ((s32 (*)(s32, s32))gui_element_set_visible)(0x48000C, not_owned);
    ((s32 (*)(s32, s32))gui_element_set_visible)(0x48000D, not_owned);
    ((s32 (*)(s32, s32))gui_element_set_visible)(0x480017, not_owned ^ 1);
    if (ready_004C44D8(0) && ready_004C44D8(1)) {
        ((s32 (*)(s32, s32))gui_element_set_visible)(0x480019, 1);
        ((s32 (*)(s32, s32))gui_element_set_visible)(0x48001A, 1);
    } else {
        ((s32 (*)(s32, s32))gui_element_set_visible)(0x480019, 0);
        ((s32 (*)(s32, s32))gui_element_set_visible)(0x48001A, 0);
    }
    ((void (*)(u8 *, s32))format_number_grouped)(vendor_balance_text, player_bolts[0]);
    price_color = 0x80707070;
    affordable = price < player_bolts[0];
    if (affordable) {
        price_color = 0x8066CCFF;
    }
    gui_table_set_color(vendor_ship_gui_table, 0x48000D, price_color);
    gui_table_set_color(vendor_ship_gui_table, 0x48000F, price_color);
    gui_sprite_set_image_and_param(0x48000E, 0xEA97, ((V_004C44D8 *)&vendor_screen)->e[((V_004C44D8 *)&vendor_screen)->sel].id);
    enable_004C44D8(0x480014, affordable && not_owned);
}
/* localdecomp:end func_L01_004C44D8 */

/* localdecomp:start func_L01_004C47A0 */


extern char *text_get(s32 id);
extern void gui_element_set_text(s32 id, char *s);

/* Sets the ship upgrade screen's button labels: the plain ones while browsing, or the yes/no
   question (or the cannot-afford message) while confirming a purchase. */
void vendor_ship_confirm_update(void) {
    B_4C0BF8 *vendor = &(*(B_4C0BF8 *)&vendor_screen);
    s32 selected = vendor->idx;

    if (vendor->active == 0) {
        gui_element_set_text(0x480014, text_get(2252));
        gui_element_set_text(0x480015, text_get(256));
        ((void (*)(s32 id, s32 a, s32 vendor))gui_element_set_flags)(0x480016, 1, 0);
        return;
    }
    if (vendor->e[selected].w32 <= player_bolts[0]) {
        gui_element_set_text(0x480014, text_get(ASIA_OR(0x1FEA, 0x8E2)));
        gui_element_set_text(0x480015, text_get(2271));
        gui_element_set_text(0x480016, text_get(2256));
    } else {
        gui_element_set_text(0x480016, text_get(2255));
        gui_element_set_text(0x480015, text_get(2251));
    }
    ((void (*)(s32 id, s32 a, s32 vendor))gui_element_set_flags)(0x480016, 1, 1);
}
/* localdecomp:end func_L01_004C47A0 */

/* localdecomp:start func_L01_004C48D0 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ s32 frame;
    /* 0x04 */ u8 unk_04[0x18];
    /* 0x1C */ u32 rgb;
    /* 0x20 */ u8 unk_20[4];
} Entry_004C48D0;
typedef struct {
    /* 0x000 */ u8 unk_00[4];
    /* 0x004 */ s32 timer;
    /* 0x008 */ u8 unk_08[0x64];
    /* 0x06C */ s32 offset;
    /* 0x070 */ u8 unk_70[0x10];
    /* 0x080 */ s32 selected;
    /* 0x084 */ u8 unk_84[0xBC];
    /* 0x140 */ Entry_004C48D0 entries[42];
    /* 0x728 */ u8 p7A8[0x740 - 0x140 - 42 * 0x24];
    /* 0x740 */ s32 count;
} Menu_004C48D0;
extern s32 vendor_ship_list_x[];
void vendor_ship_list_draw(void) __attribute__((register_precision(s0, 128)));
/* Draws the ship upgrade screen's scrolling column of icons with its pulsing selection box.
   Entries with no icon id are drawn as a color swatch. */
void vendor_ship_list_draw(void) {
    extern void packet_set_scissor(s32,s32,s32,s32);
    extern s32 colour_lerp(s32,s32,f32);
    extern void DrawFramebufferRect(s32,s32,s32,s32,s32,s32,s32);
    extern s32 hud_get_texture(s32,s32);
    extern void hud_draw_sprite_gradient(s32,s32,s32,s32,s32,u32 *);
    Menu_004C48D0 *vendor;
    s32 pulse, highlight_color, i, row_y, icon_texture, top_alpha, bottom_alpha;
    s32 *list_x;
    u32 rgb;
    u32 colors[4];
    f64 d;
    packet_set_scissor(58,456,(s32)(vendor_y_scale*292.0f+0.5f),
       (s32)(vendor_y_scale*382.0f+0.5f)+(*(s32 *)display_is_50hz ? 4:0));
    { Menu_004C48D0 *o=(Menu_004C48D0 *)&vendor_screen;
    if(o->offset<0) o->offset+=4;
    else if(o->offset>0) o->offset-=4; }
    vendor=(Menu_004C48D0 *)&vendor_screen;
    pulse=abs_asm(((vendor->timer*4)&63)-32);
    pulse+=64;
    rgb=0x66CCFF;
    highlight_color=colour_lerp(0x331465B7,0,0.8f);
    DrawFramebufferRect(229,(s32)(vendor_y_scale*297.0f+0.5f)+(*(s32 *)display_is_50hz?4:0),285,(s32)(vendor_y_scale*353.0f+0.5f)+(*(s32 *)display_is_50hz?4:0),screen_width,screen_height,(pulse*0x10202)|0x80000000);
    DrawFramebufferRect(231,(s32)(vendor_y_scale*299.0f+0.5f)+(*(s32 *)display_is_50hz?4:0),283,(s32)(vendor_y_scale*351.0f+0.5f)+(*(s32 *)display_is_50hz?4:0),screen_width,screen_height,highlight_color);
    list_x=vendor_ship_list_x;
    /* FAKEMATCH: statement-expression pin of m->offset to $v0 (retail's y temp; py's hidden HIGH took $v0) */
    row_y=({ register s32 t __asm__("$2") = vendor->offset; t; })-45;
    for(i=-5;i<7;i++,row_y+=56) {
        s32 n=i+((Menu_004C48D0 *)&vendor_screen)->selected;
        if(n>=0 && n<((Menu_004C48D0 *)&vendor_screen)->count) {
            Entry_004C48D0 *e=&((Menu_004C48D0 *)&vendor_screen)->entries[n];
            /* FAKEMATCH: y+2 pinned to $s4, so e gets $s3 as in retail and the shadow arm can use rac2's shape */
            register s32 y2 __asm__("$20")=row_y+2;
            icon_texture=hud_get_texture(0xEA97,e->frame);
            d=256.0f-(f32)(y2);
            if(d<0.0) d=0.0-d;
            top_alpha=128-(s32)(d*0.75);
            d=256.0f-(f32)(row_y+40);
            if(d<0.0) d=0.0-d;
            bottom_alpha=128-(s32)(d*0.75);
            if(top_alpha<0) top_alpha=0;
            if(bottom_alpha<0) bottom_alpha=0;
            top_alpha<<=24;
            bottom_alpha<<=24;
            if(e->frame==0) {
                s32 swatch_texture;
                rgb=((Menu_004C48D0 *)&vendor_screen)->entries[n].rgb;
                swatch_texture=hud_get_texture(0xEA97,1);
{
                    /* FAKEMATCH: asm body: retail issues the colors[2]/[0] stores and the shadow arg move before
                     * lui %hi(`display_is_50hz`); sched2 here sees the stack stores as aliasing *py and hoists the lui
                     * (pins below keep the asm operands in retail's registers; the C between the asm blocks
                     * keeps the FP ops in their retail slots with their real latencies).
                     * C version:
                     *   u32 c0=a|rgb, c1=b|rgb; colors[0]=c0; colors[2]=c0; colors[1]=c1; colors[3]=c1;
                     *   `hud_draw_sprite_gradient`(shadow,y2,(s32)((f32)(*py)*`vendor_y_scale`+0.5f)+(*(s32 *)`display_is_50hz`?4:0),
                     *                 40,(s32)(`vendor_y_scale`*40.0f+0.5f),colors);
                     */
                    register u32 c0 __asm__("$3")=top_alpha|rgb;
                    register f32 p __asm__("$f1")=(f32)(*list_x);
                    register f32 d __asm__("$f0")=vendor_y_scale;
                    register f32 w __asm__("$f2");
                    register s32 a0 __asm__("$4");
                    register s32 hi __asm__("$5");
                    register s32 fl __asm__("$10");
                    register u32 c1 __asm__("$5");
                    /* FAKEMATCH: asm body: colors[2]=c0 issued before the D*40 mul */
                    __asm__ volatile("sw %1,%0" : "=m"(colors[2]) : "r"(c0) : "memory");
                    w=d*40.0f;
                    /* FAKEMATCH: asm body: shadow arg move, colors[0]=c0, then lui %hi(`display_is_50hz`) into $a1 */
                    __asm__ volatile(
                        "move %1,%4\n\t"
                        "sw %3,%0\n\t"
                        "lui %2,%%hi(D_00143950)"
                        : "=m"(colors[0]), "=&r"(a0), "=&r"(hi)
                        : "r"(c0), "r"(swatch_texture), "f"(w)
                        : "memory");
                    p=p*d;
                    {
                    register u32 rh __asm__("$18");
                    /* FAKEMATCH: asm body: flag load and w+0.5f, with c1 ($a1) and rgb's new high ($s2) after it */
                    __asm__ volatile(
                        "lw %0,%%lo(D_00143950)(%2)\n\t"
                        "add.s %1,%1,%3"
                        : "=r"(fl), "+f"(w)
                        : "r"(hi), "f"(0.5f));
                    __asm__ volatile(
                        "or %1,%3,%4\n\t"
                        "sw %1,%0\n\t"
                        "lui %2,0xf0"
                        : "=m"(colors[3]), "=r"(c1), "=r"(rh)
                        : "r"(bottom_alpha), "r"(rgb)
                        : "memory");
                    p=p+0.5f;
                    /* FAKEMATCH: asm body: colors[1]=c1 after p+0.5f */
                    __asm__ volatile("sw %1,%0" : "=m"(colors[1]) : "r"(c1) : "memory");
                    {
                    register s32 wi __asm__("$8")=(s32)w;
                    register s32 a1v __asm__("$5")=y2;
                    register s32 a3v __asm__("$7")=40;
                    register u32 *t1v __asm__("$9")=colors;
                    /* FAKEMATCH: call args pinned to $a1/$a3/$t1 behind an empty barrier, so their moves come before cvt.w.s of p as in retail */
                    __asm__ volatile("" : "+r"(a1v), "+r"(a3v), "+r"(t1v));
                    hud_draw_sprite_gradient(a0,a1v,(s32)p+(fl?4:0),a3v,wi,t1v);
                    }
                    rgb=rh|0xF0B0;
                    }
                }
            }
            {
                /* FAKEMATCH: c0/c1 pinned to $v0/$v1 (retail computes a|rgb first into $v0; stores come out 8,c,0,4) */
                register u32 c0 __asm__("$2")=top_alpha|rgb;
                register u32 c1 __asm__("$3")=bottom_alpha|rgb;
                /* FAKEMATCH: empty asm on y2 ($s4, no copy) fills the sched2 slot beside the last store, so move $a0/$a1 land one cycle later as in retail */
                __asm__("" : "+r"(y2));
                colors[0]=c0;
                colors[1]=c1;
                colors[2]=c0;
                colors[3]=c1;
            }
            hud_draw_sprite_gradient(icon_texture,y2,(s32)((f32)(*list_x)*vendor_y_scale+0.5f)+(*(s32 *)display_is_50hz?4:0),40,(s32)(vendor_y_scale*40.0f+0.5f),colors);
        }
    }
}
/* localdecomp:end func_L01_004C48D0 */

/* localdecomp:start func_L01_004C4D90 */
extern u8 vendor_skin_gui_table[];


/* Fades the skin screen's element table in over 15 frames, or out when `closing` is set. */
void vendor_skin_screen_fade(s32 closing) {
    f32 t;

    vendor_is_fading = 1;
    ((void (*)(s32 a0, s32 a1, s32 a2))gui_element_set_flags)(0x48000C, 1, 0);
    t = (f32)vendor_fade_frame / 15.0f;
    if (closing != 0) {
        t = 1.0f - t;
    }
    if (1.0f < t) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    gui_table_set_alpha((s32)(quad_ease_out(t) * 128.0f), vendor_skin_gui_table);
}
/* localdecomp:end func_L01_004C4D90 */

/* localdecomp:start func_L01_004C4E60 */
extern struct SkinTable skin_table[];
extern s32 vendor_armor_entry_chosen;
extern s32 vendor_skin_worn;
extern u8 vendor_wearing_skin;
__asm__(".extern D_L01_001DABD0, 4");
__asm__(".extern D_L01_001DABCC, 4");
__asm__(".extern D_L01_001DABC9, 1");
extern char *list_widget_cell(s32, s32, s32);
extern void list_widget_set_row_state(s32, s32, s32);
/* Fills the skin list widget from the skin table: each offered skin gets its name, a state
   (locked or not) and, for the one being worn or no skin at all, the worn mark. */
void vendor_skin_list_fill(void) {
    struct SkinTable *table = (struct SkinTable *)skin_table;
    s32 row = 0;
    s32 offset = 0;
    s32 not_offered = 0xFF;
    do {
        if (((struct SkinTable *)((u8 *)table + offset))->unk_08 != not_offered) {
            char *label = list_widget_cell(list_widget_get(0), 0, row);
            ((void (*)(char *, char *, char *))libc_sprintf)(label, vendor_label_format, text_get(((struct SkinTable *)((u8 *)skin_table + offset))->unk_00));
            if (skin_available(((struct SkinTable *)((u8 *)skin_table + offset))->unk_0C)) {
                list_widget_set_row_state(list_widget_get(0), row, 0);
            } else {
                list_widget_set_row_state(list_widget_get(0), row, 2);
            }
            if (vendor_armor_entry_chosen < 5 && ((struct SkinTable *)((u8 *)skin_table + offset))->unk_0C == -1) {
                vendor_wearing_skin = 0;
                vendor_skin_worn = 0;
                list_widget_set_row_state(list_widget_get(0), row, 3);
            } else if (((struct SkinTable *)((u8 *)skin_table + offset))->unk_0C == vendor_armor_entry_chosen) {
                vendor_skin_worn = ((struct SkinTable *)((u8 *)skin_table + offset))->unk_0C;
                vendor_wearing_skin = 1;
                list_widget_set_row_state(list_widget_get(0), row, 3);
            }
            row++;
        }
        offset += 16;
    } while ((struct SkinTable *)((u8 *)skin_table + offset) < table + SKIN_COUNT);
}
/* localdecomp:end func_L01_004C4E60 */

/* localdecomp:start func_L01_004C4FE8 */
/* Returns the GUI manager at `gui_manager_l01`, fetching it through `gui_manager_init` when it is not
   set up yet. */
static __inline__ s32 *root_004C4FE8(void) {
    extern s32 *gui_manager_init(void);
    if (gui_manager_l01[1] == 0) return gui_manager_init();
    return gui_manager_l01;
}
/* Opens the skin screen: creates its GUI elements, loads the pictures, sets up the preview
   frames and the popup box, then fills the screen. */
void vendor_skin_screen_open(void) {
    extern void moby_empty_update_20_004C4FE8(s32);
    extern s32 hud_health_dismiss(void);
    extern s32 hud_bolts_hide(void);
    extern s32 hud_weapon_dismiss(void);
    extern void gui_table_create(void *);
    extern s32 gui_slot_assign(s32, s32);
    extern void gui_table_set_alpha(s32, u8 *);
    extern ImageLoader *image_loader_get(s32);
    extern s32 image_loader_configure(void *, s32, s32, s32, s32);
    extern s32 *gui_manager_init(void);
    extern void *gui_manager_current_page(s32 *);
    extern struct GuiSpriteElement *gui_page_find_element(void *, s32);
    extern s32 gui_element_set_sprite(s32, s32);
    extern s32 gui_element_set_flags(s32, s32, s32);
    extern void gui_model_set_frame(s32, f32);
    extern void gui_element_set_flags_level(s32, s32, s32);
    extern void popup_init(s32, s32, s32, s32, s32, s32, f32);
    extern void vendor_skin_screen_update(void);
    extern void vendor_skin_confirm_update(void);
    struct GuiSpriteElement *element;
    s32 *manager;
    moby_empty_update_20_004C4FE8(1);
    hud_health_dismiss();
    hud_bolts_hide();
    hud_weapon_dismiss();
    gui_table_create(vendor_skin_gui_table);
    gui_slot_assign(27, 0x480000);
    gui_table_set_alpha(0, vendor_skin_gui_table);
    moby_empty_update_20_004C4FE8(0);
    image_loader_configure(image_loader_get(0), (s32)vendor_image_buffer, 0, disc_toc[0].base_sector, (s32)disc_toc[0].unk_6A38);
    manager = root_004C4FE8();
    element = gui_page_find_element(gui_manager_current_page(manager), 0x480019);
    if (element == 0 || !element->methods->is_kind(element, gui_sprite_type_id_l01)) element = 0;
    element->loader = image_loader_get(0);
    if (disc_read_state[0] == 0) gui_element_set_sprite(0x480019, 42);
    gui_element_set_flags(0x480019, 0x8000, 1);
    gui_model_set_frame(0x480004, 8.1f);
    gui_model_set_frame(0x480005, 8.1f);
    gui_model_set_frame(0x480006, 8.1f);
    gui_model_set_frame(0x480007, 8.1f);
    gui_element_set_flags_level(0x480012, 2, 3);
    gui_element_set_flags_level(0x480012, 1, 3);
    popup_init(0x480033, 0x480034, 0x480035, 0x480036, 0x480037, 0x480032, 0.03f);
    vendor_skin_screen_update();
    vendor_skin_confirm_update();
}
/* localdecomp:end func_L01_004C4FE8 */

/* localdecomp:start func_L01_004C51E0 */


extern s32 titanium_bolts_left(void);
extern void gui_element_set_colour_004C51E0(s32, u32);
extern void vendor_skin_screen_fade(s32);

/* Updates the skin screen for the selected skin: name, description, price in titanium bolts
   against those left, and the owned text when the price is 0. A price of 255 means it cannot be
   bought. */
void vendor_skin_screen_update(void) {
    G_4C1638 *vendor;
    s32 skin;
    s32 price;
    s32 affordable;
    s32 for_sale;
    s32 n;
    u32 price_color;
    f32 price_y;
    f32 edge_x;
    f32 y;

    vendor = &(*(G_4C1638 *)&vendor_screen);
    price_color = 0x80707070;
    price_y = 0.563f;
    skin = vendor->ent[vendor->sel].idx;
    ((void (*)(s32, s32))gui_element_set_text)(0x48000B, ((s32 (*)(s32))text_get)(skin_table[skin].unk_00));
    ((void (*)(s32, s32))gui_element_set_text)(0x48000C, ((s32 (*)(s32))text_get)(skin_table[skin].unk_04));
    popup_update();
    n = titanium_bolts_left();
    ((void (*)(u8 *, s32))format_number_grouped)(vendor_balance_text, n);
    gui_l01_element_get_bounds(0x480011, &edge_x, &y, &y, &y);
    ((s32 (*)(s32, f32, f32))gui_element_set_position)(0x48001B, edge_x - 0.015f, 0.64f);
    price = vendor->ent[vendor->sel].val;
    affordable = titanium_bolts_left() >= price;
    if (price == 255) {
        affordable = 0;
    }
    ((void (*)(u8 *, s32))format_number_grouped)(vendor_price_text, price);
    gui_l01_element_get_bounds(0x48000E, &y, &y, &edge_x, &y);
    ((s32 (*)(s32, f32, f32))gui_element_set_position)(0x48001A, edge_x + 0.012f, price_y);
    gui_l01_element_get_bounds(0x48001A, &y, &y, &edge_x, &y);
    ((s32 (*)(s32, f32, f32))gui_element_set_position)(0x48000F, edge_x + 0.01f, price_y);
    if (affordable) {
        price_color = 0x8066CCFF;
    }
    gui_element_set_colour_004C51E0(0x48001A, price_color);
    gui_element_set_colour_004C51E0(0x48000F, price_color);
    n = vendor->unk_04;
    if (n < 15) {
        vendor_fade_frame = n;
        vendor_skin_screen_fade(0);
        ((void (*)(s32, s32, s32))gui_element_set_flags)(0x48000C, 1, 0);
    } else {
        vendor_is_fading = 0;
        ((void (*)(s32, s32, s32))gui_element_set_flags)(0x48000C, 1, 1);
    }
#ifdef VERSION_KR
    ((s32 (*)(s32, f32, f32))gui_element_set_position)(0x480012, 0.1f, 0.93f);
#endif
    if (price == 0) {
        ((s32 (*)(s32, s32))gui_element_set_visible)(0x480012, 1);
        ((void (*)(s32, s32))gui_element_set_text)(0x480012, ((s32 (*)(s32))text_get)(268));
#ifdef VERSION_KR
        ((s32 (*)(s32, f32, f32))gui_element_set_position)(0x480012, 0.05f, 0.93f);
#endif
    } else {
        ((s32 (*)(s32, s32))gui_element_set_visible)(0x480012, 0);
    }
    for_sale = price != 0;
    ((s32 (*)(s32, s32))gui_element_set_visible)(0x480011, for_sale);
    ((s32 (*)(s32, s32))gui_element_set_visible)(0x48001B, for_sale);
    ((s32 (*)(s32, s32))gui_element_set_visible)(0x48000E, for_sale);
    ((s32 (*)(s32, s32))gui_element_set_visible)(0x48001A, for_sale);
    ((s32 (*)(s32, s32))gui_element_set_visible)(0x48000F, for_sale);
    if (price == 255) {
        ((s32 (*)(s32, s32))gui_element_set_visible)(0x480011, 0);
        ((s32 (*)(s32, s32))gui_element_set_visible)(0x48001B, 0);
        ((s32 (*)(s32, s32))gui_element_set_visible)(0x48000E, 0);
        ((s32 (*)(s32, s32))gui_element_set_visible)(0x48001A, 0);
        ((s32 (*)(s32, s32))gui_element_set_visible)(0x48000F, 0);
    }
    if (price != 0) {
        ((s32 (*)(s32, s32))gui_element_set_visible)(0x480012, affordable);
    }
}
/* localdecomp:end func_L01_004C51E0 */

/* localdecomp:start func_L01_004C5530 */

/* Sets the skin screen's button labels: the plain ones while browsing, or the yes/no question
   (or the cannot-afford message) while confirming a purchase. */
void vendor_skin_confirm_update(void) {
    S_4C01C8 *vendor = ((S_4C01C8 *)&vendor_screen);
    s32 price = vendor->e[vendor->unk_80].price;

    if (vendor->unk_84 == 0) {
        if (price != 0) {
            ((s32 (*)(s32, s32))gui_element_set_text)(0x480012, ((s32 (*)(s32))text_get)(2252));
        }
        ((s32 (*)(s32, s32))gui_element_set_text)(0x480013, ((s32 (*)(s32))text_get)(256));
        gui_element_set_flags(0x48000D, 1, 0);
        if (vendor_is_fading == 0) {
            gui_element_set_flags(0x48000C, 1, 1);
        }
    } else {
        if (titanium_bolts_left() >= price) {
            ((s32 (*)(s32, s32))gui_element_set_text)(0x480012, ((s32 (*)(s32))text_get)(ASIA_OR(0x1FEA, 0x8E2)));
            ((s32 (*)(s32, s32))gui_element_set_text)(0x480013, ((s32 (*)(s32))text_get)(2271));
            ((s32 (*)(s32, s32))gui_element_set_text)(0x48000D, ((s32 (*)(s32))text_get)(2256));
        } else {
            ((s32 (*)(s32, s32))gui_element_set_text)(0x48000D, ((s32 (*)(s32))text_get)(2255));
        }
        gui_element_set_flags(0x48000D, 1, 1);
        gui_element_set_flags(0x48000C, 1, 0);
    }
}
/* localdecomp:end func_L01_004C5530 */

LINKER_REMNANT("asm/levels", func_L01_004C5688);
