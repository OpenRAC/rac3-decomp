#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/quick_select_update_mp.h"

/* declared by functions of L39_00675830.c, which this file was cut from */
typedef struct MpQuickSelectItem {
    u8 pad0[0x48];
    s16 h48;
    s16 h4A;
    u8 pad4C[0xC];
    s32 w58;
    s32 w5C;
    u8 pad60[0x10];
    s32 w70;
    s32 w74;
    s32 w78;
    u8 pad7C[0x14];
} MpQuickSelectItem;
extern MpQuickSelectItem mp_hud_item_table[];
extern u8 quick_select_second_page_timers_mp[8];
extern u8 *hero_local_get(s32);
extern s32 hero_pad_button_for_mp(s32, s32);
extern void mp_quick_select_fill(u8 *);

/* localdecomp:start func_L39_00675908 */
#include "vu0.h"

typedef struct MpQuickSelectPad {
    u8 pad0[0x148];
    f32 stick_x;
    f32 stick_y;
    u8 pad150[0x70];
    u32 buttons_held;
    u32 buttons_pressed;
    u8 pad1C8[4];
    s32 w1CC;
    u8 pad1D0[8];
    s32 w1D8;
} MpQuickSelectPad;

typedef struct MpQuickSelectHero {
    u8 pad0[0x19E6];
    u8 b19E6;
    u8 pad19E7[0x2A];
    u8 b1A11;
    u8 pad1A12[0xA92];
    u8 b24A4;
    u8 pad24A5[0x8F];
    MpQuickSelectPad *q2534;
    u8 pad2538[0xC];
    s32 port;
} MpQuickSelectHero;

typedef struct MpQuickSelectRing {
    u8 pad0[0x64];
    s32 hud_id;
    u8 pad68[4];
    s32 w6C;
    u8 b70;
    u8 b71;
    u8 pad72[2];
    s32 selected_slot;
    union {
        s32 w;
        s8 b[4];
    } u78;
    s32 w7C;
    u8 pad80[0x10];
} MpQuickSelectRing;

typedef struct MpQuickSelectSlot {
    s32 w0;
    s32 w4;
    s32 left_slot;
    s32 right_slot;
    s32 up_slot;
    s32 down_slot;
    s32 item_id;
} MpQuickSelectSlot;

extern MpQuickSelectSlot mp_request_slots[];
extern u8 hero_value_decode_table[];
extern s32 quick_select_slot_count_mp;
extern MpQuickSelectSlot **mp_quick_select_slot_pages[] __attribute__((section(".sdata")));
extern MpQuickSelectSlot quick_select_center_slot_mp __attribute__((section(".sdata")));
extern s32 camera_requested_mode[] __attribute__((section(".sdata")));
extern s32 quick_select_closed_slot_mp[] __attribute__((section(".sdata")));
extern s32 quick_select_closed_nav_state_mp[] __attribute__((section(".sdata")));
extern s32 quick_select_closed_frame_mp[] __attribute__((section(".sdata")));
extern u32 mp_menu_frame_count;
extern u8 quick_select_second_page_timers_mp[8];
extern s32 quick_select_page_mp[2];
extern f32 quick_select_stick_offset_mp;
typedef struct MpQuickSelectMenus {
    u8 pad0[0x18A0];
    u8 arr[4][0xB50];
} MpQuickSelectMenus;
typedef struct MpQuickSelectGui {
    u8 pad0[0x1FCA8];
    MpQuickSelectMenus rooms;
} MpQuickSelectGui;
extern MpQuickSelectGui *mp_hud_gui;
__asm__(".extern D_L39_00246510, 8");
__asm__(".extern D_L39_00246500, 8");
__asm__(".extern D_L39_00246528, 4");
__asm__(".extern D_L39_00242A50, 4");

extern s32 hero_pad_button_for_mp(s32, s32);
extern void quick_select_hold_start_mp(s32);
extern s32 quick_select_hold_done_mp(s32);
extern void quick_select_hold_reset_mp(s32);
extern void quick_select_cancel_clear_mp(s32);
extern s32 fast_subtract_rotations_cf(void *);
extern void quick_select_close_mp(u8 *, s32);
extern s32 timer_tick_short(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 angle_wrap_front(f32);
extern void level_sound_play_mp(s32, s32, s32);
extern s32 remove_hud_item(s32);
extern void hero_weapon_request_mp(void *, s32);

/* reads a byte value stored scrambled through the `hero_value_decode_table` tables */
static __inline__ u32 decode_00675908(u8 *kp) {
    u8 buf[8];
    u8 b;
    s32 b1;
    s32 k;
    u8 *d;
    u32 base;

    if (*kp == 0) {
        return 0;
    }
    b = *kp;
    b1 = b + 1;
    d = buf;
    base = ((u32)kp - b) & 7;
    for (k = 0; k < 40; k += 5) {
        *d++ = hero_value_decode_table[b1 + ((base + k) & 7) * 255];
    }
    ((u32 *)buf)[0] ^= (u32)kp;
    ((u32 *)buf)[1] ^= ((u32 *)buf)[0];
    return ((u32 *)buf)[1];
}

/* Per-frame update of a player's quick select ring, a HUD item: the left stick or the d-pad
   moves the highlighted slot, the pad mapped to page two swaps the set of entries, and releasing
   triangle applies the chosen entry (equips the item, or for entries -1 to -4 sets a mode byte)
   and closes the ring. The ring also closes when the player dies. */
void quick_select_update_mp(MpQuickSelectRing *ring) {
    s32 player_index = (MpQuickSelectItem *)ring - mp_hud_item_table - 8;
    MpQuickSelectHero *ratchet = (MpQuickSelectHero *)hero_local_get(player_index);
    MpQuickSelectPad *pad;
    s32 blocked = 0;
    s32 visible;
    s32 turn_direction;
    s32 old_slot;
    f32 stick_angle;
    f32 stick_length;
    f32 stick_x;
    f32 stick_y;
    u8 *frame_counts;

    if (mp_request_slots[ratchet->port].w0 != 0 || (decode_00675908(&ratchet->b19E6) ^ 0x14) == 0) {
        blocked = 1;
    }
    frame_counts = &ring->b70;
    visible = 1;
    quick_select_hold_start_mp(player_index);
    if (quick_select_hold_done_mp(player_index) == 0 || blocked) visible = 0;
    if (!blocked && (ratchet->q2534->buttons_held & (hero_pad_button_for_mp(8, ratchet->port) | 2))) {
        if (quick_select_second_page_timers_mp[player_index] == 0) {
            quick_select_second_page_timers_mp[player_index] = 4;
            mp_quick_select_fill((u8 *)ratchet);
        }
    } else if (!blocked && (ratchet->q2534->buttons_held & 0x10)) {
        if (fast_subtract_rotations_cf(&quick_select_second_page_timers_mp[player_index])) {
            mp_quick_select_fill((u8 *)ratchet);
        }
    }
    if (visible && mp_hud_gui != 0) {
        MpQuickSelectMenus *rooms = &mp_hud_gui->rooms;
        quick_select_close_mp(rooms->arr[player_index], 2);
    }
    ring->w7C = 0x96;
    ring->w6C = 0x18;
    if (!blocked && timer_tick_short(&ratchet->b24A4) != 0 && visible) {
        ratchet->q2534->w1CC = 2;
    }
    pad = ratchet->q2534;
    stick_x = pad->stick_x;
    stick_y = pad->stick_y;
    stick_length = sqrt_asm(stick_x * stick_x + stick_y * stick_y);
    if (stick_length != 0.0f) {
        stick_x /= stick_length;
        stick_y /= stick_length;
    }
    stick_angle = fast_atan2(stick_x, stick_y);
    if ((ring->u78.w >> 24) == 0) {
        if ((ratchet->q2534->buttons_pressed & 0xF000) || stick_length < 0.5f || --ring->u78.w == -1) {
            ring->selected_slot = -1;
            ring->u78.w = 0x10000FF;
        }
    }
    turn_direction = 0;
    old_slot = ring->selected_slot;
    if (ring->u78.b[3] == 1 && (ratchet->q2534->buttons_held & 0x10) && visible) {
        pad = ratchet->q2534;
        if (stick_length > 0.9f) {
            f32 pi = 3.1415927f;
            f32 n = (f32)quick_select_slot_count_mp;
            f32 a22 = stick_angle + pi + pi + 1.5707964f + pi / n;
            f32 a20 = (f32)old_slot * 6.2831855f / n - pi;
            f32 a21 = a22 * (n / 6.2831855f);
            if (old_slot == -1 || angle_between(a20, angle_sub(stick_angle, 1.5707964f)) > 0.5890486f) {
                s32 n2 = (s32)a21;
                s32 r = n2 % quick_select_slot_count_mp;
                if ((r ^ 1) & 1) {
                    f32 fr = a21 - (f32)n2;
                    if (fr > 0.8f) r++;
                    else if (fr < 0.2f) r--;
                    r = (r + quick_select_slot_count_mp) % quick_select_slot_count_mp;
                }
                turn_direction = -1;
                ring->selected_slot = r;
                quick_select_stick_offset_mp = angle_wrap_front(a22 - ((f32)r * 0.7853982f + 0.3926991f));
                if (quick_select_stick_offset_mp > 0.0f) turn_direction = 1;
            }
        } else {
            if (pad->w1D8 == 0 && (pad->buttons_pressed & 0xF000)) {
                s32 c2 = old_slot;
                if (pad->buttons_pressed & 0x1000) {
                    c2 = (c2 == -1) ? quick_select_center_slot_mp.up_slot : mp_quick_select_slot_pages[player_index][quick_select_page_mp[player_index]][c2].up_slot;
                }
                if (ratchet->q2534->buttons_pressed & 0x4000) {
                    c2 = (c2 == -1) ? quick_select_center_slot_mp.down_slot : mp_quick_select_slot_pages[player_index][quick_select_page_mp[player_index]][c2].down_slot;
                }
                if (ratchet->q2534->buttons_pressed & 0x8000) {
                    c2 = (c2 == -1) ? quick_select_center_slot_mp.left_slot : mp_quick_select_slot_pages[player_index][quick_select_page_mp[player_index]][c2].left_slot;
                }
                if (ratchet->q2534->buttons_pressed & 0x2000) {
                    c2 = (c2 == -1) ? quick_select_center_slot_mp.right_slot : mp_quick_select_slot_pages[player_index][quick_select_page_mp[player_index]][c2].right_slot;
                }
                ring->selected_slot = c2;
            }
        }
        if (mp_quick_select_slot_pages[player_index][quick_select_page_mp[player_index]][ring->selected_slot].w0 == 0) {
            if (turn_direction != 0) {
                s32 nx = (ring->selected_slot + turn_direction) % quick_select_slot_count_mp;
                if (mp_quick_select_slot_pages[player_index][quick_select_page_mp[player_index]][nx].w0 != 0) ring->selected_slot = nx;
            }
        }
    }
    if (ring->selected_slot != old_slot) {
        frame_counts[1] = 0;
        level_sound_play_mp(3, 0, 0);
    } else {
        if (frame_counts[1] < 8) frame_counts[1]++;
    }
    if ((ratchet->q2534->buttons_held & 0x10) == 0 && !blocked) {
        if (frame_counts[0] == 0 || --frame_counts[0] == 0) {
            if (ring->selected_slot >= 0) {
                s32 e = mp_quick_select_slot_pages[player_index][quick_select_page_mp[player_index]][ring->selected_slot].item_id;
                if (e != 0) {
                    switch (e) {
                    case -1:
                        ratchet->b1A11 = 2;
                        break;
                    case -2:
                        camera_requested_mode[ratchet->port] = 2;
                        break;
                    case -3:
                        camera_requested_mode[ratchet->port] = 1;
                        break;
                    case -4:
                        camera_requested_mode[ratchet->port] = 0;
                        break;
                    default:
                        hero_weapon_request_mp(ratchet, e);
                        break;
                    }
                }
            }
        }
        quick_select_hold_reset_mp(player_index);
        quick_select_cancel_clear_mp(player_index);
    } else {
        if (frame_counts[0] < 8) frame_counts[0]++;
    }
    if (frame_counts[0] == 0 || blocked) {
        quick_select_closed_slot_mp[player_index] = ring->selected_slot;
        quick_select_closed_nav_state_mp[player_index] = ring->u78.w;
        remove_hud_item(ring->hud_id);
        ring->w6C = -6;
        quick_select_closed_frame_mp[player_index] = mp_menu_frame_count;
    }
}
/* localdecomp:end func_L39_00675908 */

/* localdecomp:start func_L39_006761D0 */
typedef struct {
    u8 pad0[0x50];
    s32 x50;
    s32 x54;
    s32 x58;
    u8 pad5C[0x14];
    u8 st[2];
    u8 pad72[2];
    s32 sel;
    u8 pad78[0x90 - 0x78];
} MpQuickSelectDrawRing;

typedef struct {
    u8 pad0[2];
    s16 msg;
    u8 pad4[4];
    u8 b8;
    u8 pad9[0x1E - 9];
    s16 h1E;
    u8 pad20;
    s8 alt;
    u8 pad22[0x80 - 0x22];
} MpQuickSelectWeapon;

typedef struct {
    u8 pad0[0x24DA4];
    s32 w24DA4;
} MpQuickSelectGuiAlpha;

extern s32 split_screen_view_index;
extern s32 *mp_local_player_count;
extern MpQuickSelectWeapon mp_weapon_table[];
extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_weapon_kills_decode_table[];
extern char quick_select_ammo_format_mp[];
extern s32 quick_select_ammo_divider_top_mp;
extern s32 quick_select_ammo_divider_right_mp;
extern s32 quick_select_ammo_divider_bottom_mp;
extern s32 quick_select_xp_bar_top_mp;
extern s32 quick_select_xp_bar_right_mp;
extern s32 quick_select_xp_bar_bottom_mp;
extern s32 quick_select_text_x_two_players_mp;
extern s32 quick_select_text_y_two_players_mp;
extern s32 quick_select_text_x_multi_mp;
extern s32 quick_select_text_y_multi_mp;
extern s32 quick_select_ammo_y_two_players_mp;
extern s32 quick_select_max_ammo_y_two_players_mp;
extern s32 quick_select_ammo_y_multi_mp;
extern s32 quick_select_max_ammo_y_multi_mp;
extern s32 quick_select_ammo_x_multi_mp;
extern s32 quick_select_max_ammo_x_multi_mp;
extern s32 quick_select_ammo_divider_left_mp;
extern s32 quick_select_xp_bar_left_mp;
extern s32 quick_select_name_width_multi_mp;
extern f32 quick_select_name_scale_multi_mp;
extern s32 quick_select_name_width_two_players_mp;
extern f32 quick_select_name_scale_two_players_mp;
extern s32 quick_select_name_y_multi_mp;
extern s32 quick_select_name_y_two_players_mp;
__asm__(".extern D_L39_00246500, 8");
__asm__(".extern D_L39_00242A50, 4");
__asm__(".extern D_L39_00241120, 16");
__asm__(".extern D_L39_00246564, 16");
__asm__(".extern D_L39_00246568, 16");
__asm__(".extern D_L39_0024656C, 16");
__asm__(".extern D_L39_00246574, 16");
__asm__(".extern D_L39_00246578, 16");
__asm__(".extern D_L39_0024657C, 16");
__asm__(".extern D_L39_0024652C, 4");
__asm__(".extern D_L39_00246530, 4");
__asm__(".extern D_L39_00246534, 4");
__asm__(".extern D_L39_00246538, 4");
__asm__(".extern D_L39_00246544, 4");
__asm__(".extern D_L39_00246548, 4");
__asm__(".extern D_L39_0024654C, 4");
__asm__(".extern D_L39_00246550, 4");
__asm__(".extern D_L39_00246554, 4");
__asm__(".extern D_L39_00246558, 4");
__asm__(".extern D_L39_00246560, 4");
__asm__(".extern D_L39_00246570, 4");
__asm__(".extern D_L39_00246580, 4");
__asm__(".extern D_L39_00246584, 4");
__asm__(".extern D_L39_00246588, 4");
__asm__(".extern D_L39_0024658C, 4");
__asm__(".extern D_L39_00246590, 4");
__asm__(".extern D_L39_00246594, 4");

extern s32 hud_apply_anchor(void *, s32 *, s32 *);
extern f32 angle_add(f32, f32);
extern void weapon_panel_set_highlight(u8 *, s32, f32);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern s32 mp_sprintf(char *, char *, ...);
extern s32 mp_strlen(char *);
extern s32 colour_lerp(s32, s32, f32);
extern s32 text_get(s32);
extern void hero_riding_vehicle_kind_0(void);
extern void font_color_codes_on_level(void);
extern void font_draw_centered_fitted(s32, s32, unsigned long, char *, s32, s32, f32);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);

/* v advanced by the layout's step for the player count: one player, two, three or four */
static __inline__ s32 bymode_006761D0(s32 v, s32 one, s32 two, s32 more) {
    if (*mp_local_player_count >= 2) {
        if (*mp_local_player_count >= 3) {
            return v + more;
        }
        return v + two;
    }
    return v + one;
}

/* the entry an item id stands for: its alternative when the flag bit for it is set */
static __inline__ MpQuickSelectWeapon *item_006761D0(u8 *s, s32 id) {
    if (hero_weapon_upgraded_mp(s, id)) {
        return &mp_weapon_table[mp_weapon_table[id].alt];
    }
    return &mp_weapon_table[id];
}

/* Draws the quick select ring of the player whose view is being drawn: the ring itself, the
   highlighted item's ammo count, maximum and upgrade progress bar, and its name, split over two
   lines at a hyphen or space. The layout depends on the number of local players. Returns the HUD
   item's value at +0x58. */
s32 quick_select_draw_mp(MpQuickSelectDrawRing *ring) {
    s32 player_index = (MpQuickSelectItem *)ring - mp_hud_item_table - 8;
    u8 *ratchet = hero_local_get(player_index);
    char buf[80];
    u32 hb[2];
    s32 ring_x, ring_y;
    s32 ring_alpha;
    s32 tx, ty;
    s32 single_player;
    u32 alpha, alpha2;
    s32 ammo_color;
    s32 name_color, ok;
    MpQuickSelectWeapon *item;
    s32 i, selected_slot, item_id, split_at, wrap_width, y;
    s32 y1, y2, x1, x2;
    s32 ammo, max_ammo, sh;
    char *item_name;
    u8 *q;
    f32 open_fade, change_fade, text_scale;
    u8 *st;

    if (player_index != split_screen_view_index) {
        return ring->x58;
    }
    st = ring->st;
    open_fade = (f32)st[0] * 0.125f;
    if (open_fade > 1.0f) {
        open_fade = 1.0f;
    } else if (open_fade < 0.0f) {
        open_fade = 0.0f;
    }
    change_fade = (f32)st[1] * 0.125f;
    if (change_fade > 1.0f) {
        change_fade = 1.0f;
    } else if (change_fade < 0.0f) {
        change_fade = 0.0f;
    }
    ring_x = ring->x50;
    ring_y = ring->x54;
    ring_alpha = (s32)(open_fade * 128.0f);
    hud_apply_anchor(ring, &ring_x, &ring_y);
    for (i = 0; i < quick_select_slot_count_mp; i++) {
        f32 fi = (f32)i;
        angle_add((fi + fi) * 3.1415927f / (f32)quick_select_slot_count_mp - 3.1415927f, 1.5707964f);
        if (ring->sel == i) {
            if (mp_quick_select_slot_pages[player_index][quick_select_page_mp[player_index]][i].w0 != 0 && mp_hud_gui != 0) {
                f32 f = fi;
                if (f > 7.0f) {
                    f -= 8.0f;
                }
                {
                    MpQuickSelectMenus *rooms = &mp_hud_gui->rooms;
                    weapon_panel_set_highlight(rooms->arr[player_index], 1, f);
                }
            }
        }
        if (mp_quick_select_slot_pages[player_index][quick_select_page_mp[player_index]][i].w0 != 0 && mp_hud_gui != 0) {
            ((MpQuickSelectGuiAlpha *)mp_hud_gui)->w24DA4 = quick_select_hold_done_mp(player_index) ? (s32)((f32)ring_alpha * 0.5f) : 0;
        }
    }
    tx = 0;
    ty = 0;
    if (*mp_local_player_count >= 2) {
        if (*mp_local_player_count >= 3) {
            tx = quick_select_text_x_multi_mp;
            ty = quick_select_text_y_multi_mp;
        } else {
            tx = quick_select_text_x_two_players_mp;
            ty = quick_select_text_y_two_players_mp;
        }
    }
    selected_slot = ring->sel;
    if (selected_slot >= 0) {
        if (mp_quick_select_slot_pages[player_index][quick_select_page_mp[player_index]][selected_slot].w0 != 0) {
            if (mp_request_slots[*(s32 *)(ratchet + 0x2544)].w0 == 0) {
                item_id = mp_quick_select_slot_pages[player_index][quick_select_page_mp[player_index]][selected_slot].item_id;
                ok = 1;
                switch (item_id) {
                case -1:
                case -2:
                case -3:
                case -4:
                    ok = 0;
                    break;
                }
                single_player = *mp_local_player_count == 1;
                if (ok && item_id > 0) {
                    item = &mp_weapon_table[item_id];
                    if ((item->b8 != 0 || item_id == 12) && item->h1E != 0) {
                        u16 hx;
                        u8 *p;
                        u8 *kp;
                        u32 n, m, base, t, aa, bb, qq;
                        p = (u8 *)(item_id + (u32)ratchet);
                        p += 0x1A52;
                        kp = p;
                        if (*kp == 0) {
                            hx = 0;
                        } else {
                            u8 *dst;
                            s32 j;
                            n = *kp;
                            m = n + 1;
                            base = ((u32)kp - n) & 7;
                            dst = (u8 *)hb;
                            j = 0;
                            do {
                                t = (base + j) & 7;
                                j += 3;
                                *dst++ = hero_weapon_bits_decode_table[t * 209 + m];
                            } while (j < 24);
                            aa = hb[0] ^ (u32)kp;
                            bb = hb[1] ^ aa;
                            hb[0] = aa;
                            qq = (bb >> 16) / (((bb ^ (bb >> 16)) << 16) + 1);
                            hb[1] = qq;
                            hx = *(u16 *)(hb + 1);
                        }
                        ammo = (s16)hx;
                        max_ammo = item_006761D0(ratchet, mp_quick_select_slot_pages[player_index][quick_select_page_mp[player_index]][selected_slot].item_id)->h1E;
                        mp_sprintf(buf, quick_select_ammo_format_mp, ammo);
                        if (ammo != 0) {
                            ammo_color = colour_lerp(0x8066CCFF, 0x8066CCFF, open_fade * change_fade);
                        } else {
                            ammo_color = colour_lerp(0x4040FF, 0x804040FF, open_fade * change_fade);
                        }
                        y1 = 0;
                        y2 = 0;
                        x1 = 0;
                        x2 = 0;
                        if (*mp_local_player_count >= 2) {
                            if (*mp_local_player_count >= 3) {
                                y1 = quick_select_ammo_y_multi_mp;
                                y2 = quick_select_max_ammo_y_multi_mp;
                                x1 = quick_select_ammo_x_multi_mp;
                                x2 = quick_select_max_ammo_x_multi_mp;
                            } else {
                                y1 = quick_select_ammo_y_two_players_mp;
                                y2 = quick_select_max_ammo_y_two_players_mp;
                            }
                        }
                        alpha = ammo_color & 0xFF000000;
                        if (*mp_local_player_count >= 3 && single_player) {
                            s32 yy = y1 + 0x64;
                            s32 xx = x1 + 0x69;
                            s32 xx2;
                            font_draw_centered_fitted(ring_x + xx, ring_y + yy + 0x14, alpha & 0x80000000, buf, -1, 0x1E, 0.5f);
                            font_draw_centered_fitted(ring_x + xx, ring_y + yy + 0x12, ammo_color, buf, -1, 0x1E, 0.5f);
                            y = y2 + 0x64;
                            xx2 = x2 + 0x69;
                            mp_sprintf(buf, quick_select_ammo_format_mp, max_ammo);
                            font_draw_centered_fitted(ring_x + xx2, ring_y + y + 0x26, alpha & 0x80000000, buf, -1, 0x1E, 0.5f);
                            font_draw_centered_fitted(ring_x + xx2, ring_y + y + 0x24, ammo_color, buf, -1, 0x1E, 0.5f);
                            {
                                s32 r0 = quick_select_ammo_divider_top_mp + 0x86;
                                s32 r1 = quick_select_ammo_divider_bottom_mp + 0x86;
                                s32 r2 = quick_select_ammo_divider_left_mp + 0x69;
                                s32 r3 = quick_select_ammo_divider_right_mp + 0x69;
                                fx_screen_rect(ring_y + 2 + r0, ring_y + 2 + r1, ring_x + r2 + 2, ring_x + r3 + 2, alpha & 0x80000000);
                            }
                            {
                                s32 r0 = quick_select_ammo_divider_top_mp + 0x86;
                                s32 r1 = quick_select_ammo_divider_bottom_mp + 0x86;
                                s32 r2 = quick_select_ammo_divider_left_mp + 0x69;
                                s32 r3 = quick_select_ammo_divider_right_mp + 0x69;
                                fx_screen_rect(ring_y + r0, ring_y + r1, ring_x + r2, ring_x + r3, ammo_color);
                            }
                        }
                        if (mp_weapon_table[mp_quick_select_slot_pages[player_index][0][selected_slot].item_id].b8 != 0) {
                            f32 upgrade_progress;
                            s32 is_upgraded;
                            u16 hx2;
                            u8 *p2;
                            u8 *kp2;
                            u32 n, m, base, t, aa, bb, qq;
                            p2 = (u8 *)(mp_quick_select_slot_pages[player_index][0][selected_slot].item_id + (u32)ratchet);
                            p2 += 0x1A62;
                            kp2 = p2;
                            if (*kp2 == 0) {
                                hx2 = 0;
                            } else {
                                u8 *dst;
                                s32 j;
                                n = *kp2;
                                m = n + 1;
                                base = ((u32)kp2 - n) & 7;
                                dst = (u8 *)hb;
                                j = 0;
                                do {
                                    t = (base + j) & 7;
                                    j += 3;
                                    *dst++ = hero_weapon_kills_decode_table[m + t * 129];
                                } while (j < 24);
                                aa = hb[0] ^ (u32)kp2;
                                bb = hb[1] ^ aa;
                                hb[0] = aa;
                                qq = (bb >> 16) / (((bb ^ (bb >> 16)) << 16) + 1);
                                hb[1] = qq;
                                hx2 = *(u16 *)(hb + 1);
                            }
                            upgrade_progress = (s16)hx2;
                            sh = mp_quick_select_slot_pages[player_index][0][selected_slot].item_id;
                            {
                                /* `hero_weapon_upgraded_mp`'s body */
                                u8 *p3 = ratchet + 0x1A41;
                                u16 hx3;
                                if (*p3 == 0) {
                                    hx3 = 0;
                                } else {
                                    u32 n = *p3, m, base, t, aa, bb, qq;
                                    u8 *dst;
                                    s32 j;
                                    m = n + 1;
                                    base = ((u32)p3 - n) & 7;
                                    dst = (u8 *)hb;
                                    j = 0;
                                    do {
                                        t = (base + j) & 7;
                                        j += 3;
                                        *dst++ = hero_weapon_bits_decode_table[t * 209 + m];
                                    } while (j < 24);
                                    aa = hb[0] ^ (u32)p3;
                                    bb = hb[1] ^ aa;
                                    hb[0] = aa;
                                    qq = (bb >> 16) / (((bb ^ (bb >> 16)) << 16) + 1);
                                    hb[1] = qq;
                                    hx3 = *(u16 *)(hb + 1);
                                }
                                is_upgraded = ((s16)hx3 >> sh) & 1;
                            }
                            if (is_upgraded) {
                                upgrade_progress = 3.0f;
                            }
                            if (upgrade_progress > 3.0f) {
                                upgrade_progress = 3.0f;
                            }
                            {
                                s32 r0 = quick_select_xp_bar_top_mp + 0x86;
                                s32 r1 = quick_select_xp_bar_bottom_mp + 0x86;
                                s32 r2 = quick_select_xp_bar_left_mp + 0x69;
                                s32 r3 = quick_select_xp_bar_right_mp + 0x69;
                                fx_screen_rect(ring_y + r0, ring_y + r1, ring_x + r2, ring_x + r3 + (s32)(upgrade_progress / 3.0f * 92.0f), alpha | 0x6EC8FF);
                            }
                        }
                    }
                }
                name_color = colour_lerp(0x8066CCFF, 0x8066CCFF, open_fade * change_fade);
                split_at = 0;
                {
                    s32 named = 0;
                    s32 msg;
                    switch (mp_quick_select_slot_pages[player_index][quick_select_page_mp[player_index]][selected_slot].item_id) {
                    case -1:
                        msg = 0x1163;
                        break;
                    case -2:
                        msg = 0x1357;
                        named = 1;
                        break;
                    case -3:
                        msg = 0x1358;
                        named = 1;
                        break;
                    case -4:
                        msg = 0x1359;
                        named = 1;
                        break;
                    default:
                        msg = item_006761D0(ratchet, mp_quick_select_slot_pages[player_index][quick_select_page_mp[player_index]][selected_slot].item_id)->msg;
                        break;
                    }
                    item_name = (char *)text_get(msg);
                    if (item_name != 0 && mp_strlen(item_name) != 0) {
                        {
                            s32 len;
                            s32 j;
                            q = item_name;
                            len = mp_strlen(item_name);
                            for (j = 0; j < len; j++) {
                                q++;
                                if (*q == '-') {
                                    q++;
                                    split_at = j + 2;
                                    break;
                                }
                            }
                            if (split_at == 0) {
                                q = item_name;
                                for (j = split_at; j < len; j++) {
                                    q++;
                                    if (*q == ' ') {
                                        q++;
                                        split_at = j + 1;
                                        break;
                                    }
                                }
                            }
                        }
                        y = ring_y + 0x64;
                        if (named == 0 &&
                            (mp_quick_select_slot_pages[player_index][quick_select_page_mp[player_index]][selected_slot].item_id <= 0 ||
                             item_006761D0(ratchet, mp_quick_select_slot_pages[player_index][quick_select_page_mp[player_index]][selected_slot].item_id)->h1E == 0) &&
                            split_at != 0) {
                            y -= 0x19;
                        } else {
                            y -= 0x23;
                        }
                        wrap_width = 0x50;
                        text_scale = 0.0f;
                        if (*mp_local_player_count >= 2) {
                            if (*mp_local_player_count >= 3) {
                                wrap_width = quick_select_name_width_multi_mp;
                                text_scale = quick_select_name_scale_multi_mp;
                            } else {
                                wrap_width = quick_select_name_width_two_players_mp;
                                text_scale = quick_select_name_scale_two_players_mp;
                            }
                        }
                        alpha2 = name_color & 0xFF000000;
                        if (split_at != 0 && single_player) {
                            {
                                s32 x = tx + 0x69;
                                hero_riding_vehicle_kind_0();
                                font_draw_centered_fitted(ring_x + x + 2, y + ty + 2, (u32)(alpha2 & 0x80000000), item_name, split_at, wrap_width, text_scale);
                                font_color_codes_on_level();
                                font_draw_centered_fitted(ring_x + x, y + ty, (unsigned long)name_color, item_name, split_at, wrap_width, text_scale);
                            }
                            /* line height of the 1-, 2- and 3/4-player layouts */
                            y = bymode_006761D0(y, 0x10, 0xC, 0xC);
                            {
                                s32 x = tx + 0x69;
                                hero_riding_vehicle_kind_0();
                                font_draw_centered_fitted(ring_x + x + 2, y + ty + 2, (u32)(alpha2 & 0x80000000), (char *)q, -1, wrap_width, text_scale);
                                font_color_codes_on_level();
                                font_draw_centered_fitted(ring_x + x, y + ty, (unsigned long)name_color, (char *)q, -1, wrap_width, text_scale);
                            }
                        } else {
                            s32 x;
                            s32 dy;
                            dy = 0xC;
                            if (*mp_local_player_count >= 2) {
                                if (*mp_local_player_count >= 3) {
                                    dy = quick_select_name_y_multi_mp;
                                } else {
                                    dy = quick_select_name_y_two_players_mp;
                                }
                            }
                            if (single_player) {
                                hero_riding_vehicle_kind_0();
                                x = tx + 0x69;
                                font_draw_centered_fitted(ring_x + x + 2, y + ty + dy + 2, (u32)(alpha2 & 0x80000000), item_name, -1, wrap_width, text_scale);
                                font_color_codes_on_level();
                                font_draw_centered_fitted(ring_x + x, y + ty + dy, name_color, item_name, -1, wrap_width, text_scale);
                            }
                        }
                    }
                }
            }
        }
    }
    return ring->x58;
}
/* localdecomp:end func_L39_006761D0 */
