#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"

extern struct MpHudItemTable mp_hud_item_table_us[];
extern struct MpHero *hero_local_get_us(s32);
#include "vu0.h"
#include "structs/globals_ui.h"
#include "structs/globals_weapons.h"
#include "structs/ui_types.h"
#include "structs/globals_vehicles.h"
extern struct MpRequestSlots mp_request_slots_us[];
extern s32 quick_select_slot_count_mp_us;
extern MpQuickSelectSlot **mp_quick_select_slot_pages_us[] __attribute__((section(".sdata")));
extern s32 D_L39_00246680_00673838[2];
extern struct MpHudGui *mp_hud_gui_us;
extern s32 quick_select_hold_done_mp(s32);

/* localdecomp:start func_L39_00673838 */


extern s32 D_L39_00241298_00673838;
extern s32 *mp_local_player_count_us;
extern struct MpWeaponTable mp_weapon_table_us[];
extern u8 hero_weapon_bits_decode_table_us[];
extern u8 hero_weapon_kills_decode_table_us[];
extern char D_L39_002466C0_00673838[];
extern s32 D_L39_002466E4_00673838;
extern s32 D_L39_002466E8_00673838;
extern s32 quick_select_ammo_divider_bottom_mp_us;
extern s32 quick_select_xp_bar_top_mp_us;
extern s32 quick_select_xp_bar_right_mp_us;
extern s32 quick_select_xp_bar_bottom_mp_us;
extern s32 quick_select_text_x_two_players_mp_us;
extern s32 quick_select_text_y_two_players_mp_us;
extern s32 D_L39_002466B4_00673838;
extern s32 D_L39_002466B8_00673838;
extern s32 D_L39_002466C4_00673838;
extern s32 D_L39_002466C8_00673838;
extern s32 D_L39_002466CC_00673838;
extern s32 D_L39_002466D0_00673838;
extern s32 D_L39_002466D4_00673838;
extern s32 D_L39_002466D8_00673838;
extern s32 quick_select_ammo_divider_left_mp_us;
extern s32 quick_select_xp_bar_left_mp_us;
extern s32 quick_select_name_width_multi_mp_us;
extern f32 quick_select_name_scale_multi_mp_us;
extern s32 quick_select_name_width_two_players_mp_us;
extern f32 quick_select_name_scale_two_players_mp_us;
extern s32 quick_select_name_y_multi_mp_us;
extern s32 quick_select_name_y_two_players_mp_us;
__asm__(".extern D_L39_00246680_00673838, 8");
__asm__(".extern D_L39_00242BD0, 4");
__asm__(".extern D_L39_002412A0, 16");
__asm__(".extern D_L39_002466E4_00673838, 16");
__asm__(".extern D_L39_002466E8_00673838, 16");
__asm__(".extern D_L39_002466EC, 16");
__asm__(".extern D_L39_002466F4, 16");
__asm__(".extern D_L39_002466F8, 16");
__asm__(".extern D_L39_002466FC, 16");
__asm__(".extern D_L39_002466AC, 4");
__asm__(".extern D_L39_002466B0, 4");
__asm__(".extern D_L39_002466B4_00673838, 4");
__asm__(".extern D_L39_002466B8_00673838, 4");
__asm__(".extern D_L39_002466C4_00673838, 4");
__asm__(".extern D_L39_002466C8_00673838, 4");
__asm__(".extern D_L39_002466CC_00673838, 4");
__asm__(".extern D_L39_002466D0_00673838, 4");
__asm__(".extern D_L39_002466D4_00673838, 4");
__asm__(".extern D_L39_002466D8_00673838, 4");
__asm__(".extern D_L39_002466E0, 4");
__asm__(".extern D_L39_002466F0, 4");
__asm__(".extern D_L39_00246700, 4");
__asm__(".extern D_L39_00246704, 4");
__asm__(".extern D_L39_00246708, 4");
__asm__(".extern D_L39_0024670C, 4");
__asm__(".extern D_L39_00246710, 4");
__asm__(".extern D_L39_00246714, 4");

extern s32 func_0038EDE8(void *, s32 *, s32 *);
extern f32 angle_add_us(f32, f32);
extern void weapon_panel_set_highlight_us(u8 *, s32, f32);
extern s32 hero_weapon_upgraded_mp_us(u8 *, s32);
extern s32 mp_sprintf_us(char *, char *, ...);
extern s32 mp_strlen_us(char *);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 text_get_us(s32);
extern void func_L01_005103A8_00673838(void);
extern void font_color_codes_on_level(void);
extern void font_draw_centered_fitted_us(s32, s32, unsigned long, char *, s32, s32, f32);
extern void fx_screen_rect_us(s32, s32, s32, s32, unsigned long);

/* v advanced by the layout's step for the player count: one player, two, three or four */
static __inline__ s32 bymode_006761D0(s32 v, s32 one, s32 two, s32 more) {
    if (*mp_local_player_count_us >= 2) {
        if (*mp_local_player_count_us >= 3) {
            return v + more;
        }
        return v + two;
    }
    return v + one;
}

/* the entry an item id stands for: its alternative when the flag bit for it is set */
static __inline__ struct MpWeaponTable *item_006761D0(u8 *s, s32 id) {
    if (hero_weapon_upgraded_mp_us(s, id)) {
        return &mp_weapon_table_us[mp_weapon_table_us[id].mp_weapon_index2];
    }
    return &mp_weapon_table_us[id];
}

/*
 * Draws the quick select ring of the player whose view is being drawn: the ring itself, the
 * highlighted item's ammo count, maximum and upgrade progress bar, and its name, split over two
 * lines at a hyphen or space. The layout depends on the number of local players. Returns the HUD
 * item's value.
 */
s32 quick_select_draw_mp_us(MpQuickSelectDrawRing *self) {
    s32 idx = (struct MpHudItemTable *)self - mp_hud_item_table_us - 8;
    struct MpHero *s2 = hero_local_get_us(idx);
    char buf[80];
    u32 hb[2];
    s32 px, py;
    s32 w;
    s32 tx, ty;
#ifdef VERSION_ASIA
    s32 show_text; /* the name shows only for one local player */
#endif
    u32 alpha, alpha2;
    s32 col;
    s32 col2, ok;
    struct MpWeaponTable *e;
    s32 i, sel, id, split, wrap, y;
    s32 y1, y2, x1, x2;
    s32 cnt, cur, sh;
    char *str;
    u8 *q;
    f32 a, b, scale;
    u8 *st;

    if (idx != D_L39_00241298_00673838) {
        return self->unk_58;
    }
    st = self->st;
    a = (f32)st[0] * 0.125f;
    if (a > 1.0f) {
        a = 1.0f;
    } else if (a < 0.0f) {
        a = 0.0f;
    }
    b = (f32)st[1] * 0.125f;
    if (b > 1.0f) {
        b = 1.0f;
    } else if (b < 0.0f) {
        b = 0.0f;
    }
    px = self->ring_x;
    py = self->ring_y;
    w = (s32)(a * 128.0f);
    func_0038EDE8(self, &px, &py);
    for (i = 0; i < quick_select_slot_count_mp_us; i++) {
        f32 fi = (f32)i;
        angle_add_us((fi + fi) * 3.1415927f / (f32)quick_select_slot_count_mp_us - 3.1415927f, 1.5707964f);
        if (self->sel == i) {
            if (mp_quick_select_slot_pages_us[idx][D_L39_00246680_00673838[idx]][i].unk_00 != 0 && mp_hud_gui_us != 0) {
                f32 f = fi;
                if (f > 7.0f) {
                    f -= 8.0f;
                }
                {
                    MpQuickSelectMenus *rooms = &mp_hud_gui_us->rooms;
                    weapon_panel_set_highlight_us(rooms->arr[idx], 1, f);
                }
            }
        }
        if (mp_quick_select_slot_pages_us[idx][D_L39_00246680_00673838[idx]][i].unk_00 != 0 && mp_hud_gui_us != 0) {
            ((struct MpHudGui *)mp_hud_gui_us)->unk_24DA4 = quick_select_hold_done_mp(idx) ? (s32)((f32)w * 0.5f) : 0;
        }
    }
    tx = 0;
    ty = 0;
    if (*mp_local_player_count_us >= 2) {
        if (*mp_local_player_count_us >= 3) {
            tx = D_L39_002466B4_00673838;
            ty = D_L39_002466B8_00673838;
        } else {
            tx = quick_select_text_x_two_players_mp_us;
            ty = quick_select_text_y_two_players_mp_us;
        }
    }
    sel = self->sel;
    if (sel >= 0) {
        if (mp_quick_select_slot_pages_us[idx][D_L39_00246680_00673838[idx]][sel].unk_00 != 0) {
            if (mp_request_slots_us[s2->player_index].unk_00 == 0) {
                id = mp_quick_select_slot_pages_us[idx][D_L39_00246680_00673838[idx]][sel].unk_18;
                ok = 1;
                switch (id) {
                case -1:
                case -2:
                case -3:
                case -4:
                    ok = 0;
                    break;
                }
#ifdef VERSION_ASIA
                show_text = *mp_local_player_count_us == 1;
#endif
                if (ok && id > 0) {
                    e = &mp_weapon_table_us[id];
                    if ((e->unk_08 != 0 || id == 12) && e->enabled != 0) {
                        u16 hx;
                        u8 *p;
                        u8 *kp;
                        u32 n, m, base, t, aa, bb, qq;
                        p = (u8 *)(id + (u32)s2);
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
                                *dst++ = hero_weapon_bits_decode_table_us[t * 209 + m];
                            } while (j < 24);
                            aa = hb[0] ^ (u32)kp;
                            bb = hb[1] ^ aa;
                            hb[0] = aa;
                            qq = (bb >> 16) / (((bb ^ (bb >> 16)) << 16) + 1);
                            hb[1] = qq;
                            hx = *(u16 *)&hb[1];
                        }
                        cnt = (s16)hx;
                        cur = item_006761D0(s2, mp_quick_select_slot_pages_us[idx][D_L39_00246680_00673838[idx]][sel].unk_18)->enabled;
                        mp_sprintf_us(buf, D_L39_002466C0_00673838, cnt);
                        if (cnt != 0) {
                            col = colour_lerp_us(0x8066CCFF, 0x8066CCFF, a * b);
                        } else {
                            col = colour_lerp_us(0x4040FF, 0x804040FF, a * b);
                        }
                        y1 = 0;
                        y2 = 0;
                        x1 = 0;
                        x2 = 0;
                        if (*mp_local_player_count_us >= 2) {
                            if (*mp_local_player_count_us >= 3) {
                                y1 = D_L39_002466CC_00673838;
                                y2 = D_L39_002466D0_00673838;
                                x1 = D_L39_002466D4_00673838;
                                x2 = D_L39_002466D8_00673838;
                            } else {
                                y1 = D_L39_002466C4_00673838;
                                y2 = D_L39_002466C8_00673838;
                            }
                        }
                        alpha = col & 0xFF000000;
                        if (*mp_local_player_count_us >= 3 ASIA_ONLY(&& show_text)) {
                            s32 yy = y1 + 0x64;
                            s32 xx = x1 + 0x69;
                            s32 xx2;
                            s32 yy2;
                            font_draw_centered_fitted_us(px + xx, py + yy + 0x14, alpha & 0x80000000, buf, -1, 0x1E, 0.5f);
                            font_draw_centered_fitted_us(px + xx, py + yy + 0x12, col, buf, -1, 0x1E, 0.5f);
                            yy2 = y2 + 0x64;
                            xx2 = x2 + 0x69;
                            mp_sprintf_us(buf, D_L39_002466C0_00673838, cur);
                            font_draw_centered_fitted_us(px + xx2, py + yy2 + 0x26, alpha & 0x80000000, buf, -1, 0x1E, 0.5f);
                            font_draw_centered_fitted_us(px + xx2, py + yy2 + 0x24, col, buf, -1, 0x1E, 0.5f);
                            {
                                s32 r0 = D_L39_002466E4_00673838 + 0x86;
                                s32 r1 = quick_select_ammo_divider_bottom_mp_us + 0x86;
                                s32 r2 = quick_select_ammo_divider_left_mp_us + 0x69;
                                s32 r3 = D_L39_002466E8_00673838 + 0x69;
                                fx_screen_rect_us(py + 2 + r0, py + 2 + r1, px + r2 + 2, px + r3 + 2, alpha & 0x80000000);
                            }
                            {
                                s32 r0 = D_L39_002466E4_00673838 + 0x86;
                                s32 r1 = quick_select_ammo_divider_bottom_mp_us + 0x86;
                                s32 r2 = quick_select_ammo_divider_left_mp_us + 0x69;
                                s32 r3 = D_L39_002466E8_00673838 + 0x69;
                                fx_screen_rect_us(py + r0, py + r1, px + r2, px + r3, col);
                            }
                        }
                        if (mp_weapon_table_us[mp_quick_select_slot_pages_us[idx][0][sel].unk_18].unk_08 != 0) {
                            f32 frac;
                            s32 bit;
                            u16 hx2;
                            u8 *p2;
                            u8 *kp2;
                            u32 n, m, base, t, aa, bb, qq;
                            p2 = (u8 *)(mp_quick_select_slot_pages_us[idx][0][sel].unk_18 + (u32)s2);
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
                                    *dst++ = hero_weapon_kills_decode_table_us[m + t * 129];
                                } while (j < 24);
                                aa = hb[0] ^ (u32)kp2;
                                bb = hb[1] ^ aa;
                                hb[0] = aa;
                                qq = (bb >> 16) / (((bb ^ (bb >> 16)) << 16) + 1);
                                hb[1] = qq;
                                hx2 = *(u16 *)&hb[1];
                            }
                            frac = (s16)hx2;
                            sh = mp_quick_select_slot_pages_us[idx][0][sel].unk_18;
                            {
                                /* `hero_weapon_upgraded_mp_us`'s body */
                                u8 *p3 = &s2->unk_1A41;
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
                                        *dst++ = hero_weapon_bits_decode_table_us[t * 209 + m];
                                    } while (j < 24);
                                    aa = hb[0] ^ (u32)p3;
                                    bb = hb[1] ^ aa;
                                    hb[0] = aa;
                                    qq = (bb >> 16) / (((bb ^ (bb >> 16)) << 16) + 1);
                                    hb[1] = qq;
                                    hx3 = *(u16 *)&hb[1];
                                }
                                bit = ((s16)hx3 >> sh) & 1;
                            }
                            if (bit) {
                                frac = 3.0f;
                            }
                            if (frac > 3.0f) {
                                frac = 3.0f;
                            }
                            {
                                s32 r0 = quick_select_xp_bar_top_mp_us + 0x86;
                                s32 r1 = quick_select_xp_bar_bottom_mp_us + 0x86;
                                s32 r2 = quick_select_xp_bar_left_mp_us + 0x69;
                                s32 r3 = quick_select_xp_bar_right_mp_us + 0x69;
                                {
                                    f32 part = frac / 3.0f;
                                    fx_screen_rect_us(py + r0, py + r1, px + r2, px + r3 + (s32)(part * 92.0f), alpha | 0x6EC8FF);
                                }
                            }
                        }
                    }
                }
                col2 = colour_lerp_us(0x8066CCFF, 0x8066CCFF, a * b);
                split = 0;
                {
                    s32 named = 0;
                    s32 msg;
                    switch (mp_quick_select_slot_pages_us[idx][D_L39_00246680_00673838[idx]][sel].unk_18) {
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
                        msg = item_006761D0(s2, mp_quick_select_slot_pages_us[idx][D_L39_00246680_00673838[idx]][sel].unk_18)->msg;
                        break;
                    }
                    str = (char *)text_get_us(msg);
                    if (str != 0 && mp_strlen_us(str) != 0) {
                        {
                            s32 len;
                            s32 j;
                            q = str;
                            len = mp_strlen_us(str);
                            for (j = 0; j < len; j++) {
                                q++;
                                if (*q == '-') {
                                    q++;
                                    split = j + 2;
                                    break;
                                }
                            }
                            if (split == 0) {
                                q = str;
                                for (j = split; j < len; j++) {
                                    q++;
                                    if (*q == ' ') {
                                        q++;
                                        split = j + 1;
                                        break;
                                    }
                                }
                            }
                        }
                        y = py + 0x64;
                        if (named == 0 &&
                            (mp_quick_select_slot_pages_us[idx][D_L39_00246680_00673838[idx]][sel].unk_18 <= 0 ||
                             item_006761D0(s2, mp_quick_select_slot_pages_us[idx][D_L39_00246680_00673838[idx]][sel].unk_18)->enabled == 0) &&
                            split != 0) {
                            do { y -= 0x19; } while (0);
                        } else {
                            y -= 0x23;
                        }
                        wrap = 0x50;
                        scale = 0.0f;
                        if (*mp_local_player_count_us >= 2) {
                            if (*mp_local_player_count_us >= 3) {
                                wrap = quick_select_name_width_multi_mp_us;
                                scale = quick_select_name_scale_multi_mp_us;
                            } else {
                                wrap = quick_select_name_width_two_players_mp_us;
                                scale = quick_select_name_scale_two_players_mp_us;
                            }
                        }
                        alpha2 = col2 & 0xFF000000;
                        if (split != 0 ASIA_ONLY(&& show_text)) {
                            {
                                s32 x = tx + 0x69;
                                func_L01_005103A8_00673838();
                                font_draw_centered_fitted_us(px + x + 2, y + ty + 2, (u32)(alpha2 & 0x80000000), str, split, wrap, scale);
                                font_color_codes_on_level();
                                font_draw_centered_fitted_us(px + x, y + ty, (unsigned long)col2, str, split, wrap, scale);
                            }
                            /* line height of the 1-, 2- and 3/4-player layouts */
                            y = bymode_006761D0(y, 0x10, 0xC, 0xC);
                            {
                                s32 x = tx + 0x69;
                                func_L01_005103A8_00673838();
                                font_draw_centered_fitted_us(px + x + 2, y + ty + 2, (u32)(alpha2 & 0x80000000), (char *)q, -1, wrap, scale);
                                font_color_codes_on_level();
                                font_draw_centered_fitted_us(px + x, y + ty, (unsigned long)col2, (char *)q, -1, wrap, scale);
                            }
                        } else {
                            s32 x;
                            s32 dy;
                            dy = 0xC;
                            if (*mp_local_player_count_us >= 2) {
                                if (*mp_local_player_count_us >= 3) {
                                    dy = quick_select_name_y_multi_mp_us;
                                } else {
                                    dy = quick_select_name_y_two_players_mp_us;
                                }
                            }
#ifdef VERSION_ASIA
                            if (show_text) {
#endif
                            func_L01_005103A8_00673838();
                            x = tx + 0x69;
                            font_draw_centered_fitted_us(px + x + 2, y + ty + dy + 2, (u32)(alpha2 & 0x80000000), str, -1, wrap, scale);
                            font_color_codes_on_level();
                            font_draw_centered_fitted_us(px + x, y + ty + dy, col2, str, -1, wrap, scale);
#ifdef VERSION_ASIA
                            }
#endif
                        }
                    }
                }
            }
        }
    }
    return self->unk_58;
}
/* localdecomp:end func_L39_00673838 */
