#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_004C2A80 (src/levels/shared/L01_004C21D0.c) */
typedef struct {
    s32 w0;
    u8 b4;
    u8 pad5[15];
} E_004BF8A0;
typedef struct {
    u8 pad0[92];
    s32 w92;
    u8 pad96[32];
    s32 w128;
    s32 w132;
    u8 pad136[184];
    E_004BF8A0 e[1];
} G_004BF8A0;
typedef struct {
    u8 pad0[132];
    u16 h132;
    u16 h134;
    u8 pad136[104];
} M_004BF8A0;

/* localdecomp:start func_L01_004BEED8 */
typedef struct {
    u8 p0;
    u8 level;         /* 0x01 */
    u8 p2[2];
    s32 name;         /* 0x04 */
    u8 p8[0x30];
    u16 icon;         /* 0x38 */
    u8 p3A[4];
    s16 desc;         /* 0x3E */
    u8 p40[0x44];
    u16 round_price;  /* 0x84 */
    u16 h86;
    u8 p88[2];
    u16 max_ammo;     /* 0x8A */
    u8 p8C[0x48];
    s16 hD4;          /* 0xD4 */
    s16 hD6;          /* 0xD6 */
    u8 pD8[0x18];
} WeaponRow;
typedef struct {
    s32 id;
    u8 kind;          /* 0x04: 1 = rounds row */
    u8 p5[12];
    u8 x11;
    u8 buy_all;       /* 0x12 */
    u8 x13;
} VendorEntry;
typedef struct {
    u8 p0[4];
    s32 timer;        /* 0x04 */
    u8 p8[0x48];
    s32 w50;          /* 0x50 */
    u8 p54[8];
    s32 w5C;          /* 0x5C */
    u8 p60[0x20];
    s32 sel;          /* 0x80 */
    u8 p84[0xBC];
    VendorEntry e[77]; /* 0x140 */
    s32 w744;         /* 0x744 */
    u8 p748[0xC];
    s32 total;        /* 0x754 */
} VendorScreen;
typedef struct {
    s32 type;
    u8 p4[8];
    s32 val;
    u8 p10[0x90];
} MemoryCardSlot;
typedef struct {
    u8 p0[8];
    MemoryCardSlot pad[2];
    u8 p148[0x14];
    s32 w15C;
    u8 p160[4];
    s32 w164;
} MemoryCardState;

typedef struct {
    u8 p0[4];
    s16 h4;
    u8 p6[0x1A];
} Cam_4C2A80;

__asm__(".extern D_L01_001DAE50, 4");
extern G_004BF8A0 vendor_screen_us;
extern M_004BF8A0 weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern s32 player_bolts_us[];
extern s32 item_ammo_us[];
extern u8 item_owned_us[];
extern u8 display_is_50hz_us[];
extern MemoryCardState memory_card_state;
extern Cam_4C2A80 sound_stream_state_us;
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
extern s32 weapon_row_at_level(WeaponRow *, s32, s32);
extern void popup_update_us(void);
extern void func_L01_004BB0F0_004BEED8(char *, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern void vendor_weapon_panel_animate(s32);
extern void func_L01_005130C8_004BEED8(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern void gui_element_set_text_scale(s32, f32);
extern void gui_element_set_size(s32, f32, f32);
extern char *func_0037DF98(s32);
extern void libc_strcpy(char *, char *);
extern void libc_sprintf(char *, char *, char *, s32);
extern void gui_element_set_text(s32, char *);
extern s32 vendor_price(void);
extern void gui_element_set_visible(s32, s32);
extern s32 func_003E29B8(s32, s32);
extern void gui_table_set_color(u8 *, s32, u32);
extern void vendor_price_tag_update(s32);

/* vendor_draw_weapons: refreshes the vendor weapon screen for the selected entry: sets its name,
 * description, price and level text, enables or greys the buy buttons by what the player can
 * afford, and tints them. */
void vendor_draw_weapons_us(void)
{
    WeaponRow row;
    s32 can_afford;
    s32 available;
    VendorEntry *e;
    VendorScreen *v;
    VendorScreen *vt;
    VendorScreen *vs;
    s32 id;
    s32 sel;
    s32 i;
    s32 a;
    s32 b;
    u32 color;

    can_afford = 1;
    available = 1;
    e = &((VendorScreen *)&vendor_screen_us)->e[((VendorScreen *)&vendor_screen_us)->sel];
    id = e->id;
    weapon_row_at_level(&row, id, ((WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[id]].level);
    if (e->x11) {
        weapon_row_at_level(&row, e->id, 5);
    }
    /* these callees return a value; the file's void prototypes would change the register allocation */
    ((s32 (*)(void))popup_update_us)();
    func_L01_004BB0F0_004BEED8((char *)vendor_balance_text_us, player_bolts_us[0]);
    if (e->buy_all) {
        gui_element_set_sprite(0x48001F, 0xED41);
    } else if (e->x13) {
        gui_element_set_sprite(0x48001F, 0x755D);
    } else {
        gui_element_set_sprite(0x48001F, row.icon);
    }
    vt = (VendorScreen *)&vendor_screen_us;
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
    v = (VendorScreen *)&vendor_screen_us;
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
                WeaponRow *m = &((WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[i]];
                if (m->round_price != 0) {
                    s32 max = m->max_ammo;
                    s32 ammo = item_ammo_us[i];
                    if (ammo < max) {
                        if (((VendorScreen *)&vendor_screen_us)->w5C != 0) {
                            if (i == 16 || i == 17 || i == 19 || i == 21 || i == 22) {
                                continue;
                            }
                        }
                        ((VendorScreen *)&vendor_screen_us)->total += m->round_price * (max - ammo);
                    }
                }
            }
        }
        libc_strcpy(D_L01_0024DED0_004BEED8, func_0037DF98(0xBF0));
        if (display_is_50hz_us[0xB7] >= 2) {
            gui_element_set_size(0x480023, 0.8f, 0.8f);
        }
        vs = (VendorScreen *)&vendor_screen_us;
        gui_element_set_text(0x480026, func_0037DF98(0x135A));
        gui_element_set_text(0x480027, 0);
        func_L01_004BB0F0_004BEED8((char *)D_L01_001E1070_004BEED8, vs->total);
        if (player_bolts_us[0] < vs->total) {
            can_afford = 0;
        }
        if (vs->total == 0) {
            available = 0;
            D_L01_001E0FF8 = 120;
        }
        if (sound_stream_state_us.h4 == 0) {
            gui_element_set_sprite(0x48001E, 0x29);
        }
    } else if (e->x13 == 1) {
        if (v->w744 != 0) {
            ((s32 (*)(s32, char *))gui_element_set_text)(0x480026, func_0037DF98(0x18CF));
            if (sound_stream_state_us.h4 == 0) {
                gui_element_set_sprite(0x48001E, 0x2E);
            }
            libc_strcpy(D_L01_0024DED0_004BEED8, func_0037DF98(0x1808));
        } else {
            ((s32 (*)(s32, char *))gui_element_set_text)(0x480026, func_0037DF98(0x17FA));
            if (sound_stream_state_us.h4 == 0) {
                gui_element_set_sprite(0x48001E, 0x2D);
            }
            libc_strcpy(D_L01_0024DED0_004BEED8, func_0037DF98(0x1807));
        }
        available = 0;
    } else if (e->kind == 1) {
        if (item_ammo_us[id] >= row.max_ammo) {
            available = 0;
        }
        ((s32 (*)(char *, char *, char *, s32))libc_sprintf)(D_L01_0024DED0_004BEED8, vendor_rounds_name_format_us, func_0037DF98(row.name), (s32)func_0037DF98(0x178));
        gui_element_set_text(0x480026, func_0037DF98(row.desc));
        gui_element_set_text(0x480027, hud_weapon_ammo_buffer_us);
        func_L01_004BB0F0_004BEED8((char *)D_L01_001E1070_004BEED8, ((WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[v->e[v->sel].id]].round_price);
        if (player_bolts_us[0] < ((WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[v->e[v->sel].id]].round_price) {
            can_afford = 0;
        }
        if (id != 0 && sound_stream_state_us.h4 == 0) {
            gui_element_set_sprite(0x48001E, row.hD6 + 1);
        }
    } else {
        libc_strcpy(D_L01_0024DED0_004BEED8, func_0037DF98(row.name));
        gui_element_set_text(0x480026, func_0037DF98(row.desc));
        func_L01_004BB0F0_004BEED8((char *)D_L01_001E1070_004BEED8, vendor_price());
        if (player_bolts_us[0] < vendor_price()) {
            can_afford = 0;
        }
        if (id != 0 && sound_stream_state_us.h4 == 0) {
            gui_element_set_sprite(0x48001E, row.hD4 + 1);
        }
        gui_element_set_text(0x480027, 0);
        D_L01_001E0FF8 = 0;
    }
    gui_element_set_flags(0x480024, 1, available);
    gui_element_set_flags(0x480021, 1, available);
    gui_element_set_flags(0x480025, 1, available);
    gui_element_set_flags(0x48002B, 1, (u8)(available ^ 1));
    if (e->x13) {
        a = 0;
        if (memory_card_state.w15C < 3 && memory_card_state.w164 < 0 && memory_card_state.pad[0].type == 2) {
            a = memory_card_state.pad[0].val != 0;
        }
        b = 0;
        if (memory_card_state.w15C < 3 && memory_card_state.w164 < 0 && memory_card_state.pad[1].type == 2) {
            b = memory_card_state.pad[1].val != 0;
        }
        gui_element_set_visible(0x48002B, a | b);
        func_003E29B8(0x48002B, 1);
        gui_element_set_text(0x48002B, func_0037DF98(0x17FB));
    } else {
        gui_element_set_text(0x48002B, func_0037DF98(0x8CD));
        func_003E29B8(0x48002B, 1);
    }
    if (display_is_50hz_us[0xB7] == 3) {
        gui_element_set_size(0x48002B, 0.75f, 0.9f);
    }
    if (level_current_us == 3 && ((VendorScreen *)&vendor_screen_us)->w5C == 0 && ((VendorScreen *)&vendor_screen_us)->e[((VendorScreen *)&vendor_screen_us)->sel].buy_all == 0 && ((VendorScreen *)&vendor_screen_us)->e[((VendorScreen *)&vendor_screen_us)->sel].x13 == 0
        && ((VendorScreen *)&vendor_screen_us)->e[((VendorScreen *)&vendor_screen_us)->sel].id != 0x67 && ((VendorScreen *)&vendor_screen_us)->e[((VendorScreen *)&vendor_screen_us)->sel].id != 0x16 && ((VendorScreen *)&vendor_screen_us)->w50 == 0) {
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
    gui_table_set_color(vendor_weapons_gui_table_us, 0x480025, color);
    vendor_price_tag_update(available);
}
/* localdecomp:end func_L01_004BEED8 */
