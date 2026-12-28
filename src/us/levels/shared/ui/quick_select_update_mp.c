#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/globals_vehicles.h"

extern struct MpHudItemTable mp_hud_item_table_us[];
extern u8 quick_select_second_page_timers_mp_us[8];
extern u8 *hero_local_get_us(s32);
extern s32 hero_pad_button_for_mp_us(s32, s32);
extern void mp_quick_select_fill(u8 *);

/* localdecomp:start func_L39_00672F70 */
#include "vu0.h"

typedef struct MpQuickSelectPad {
    u8 pad0[0x148];
    f32 stick_x;
    f32 stick_y;
    u8 pad150[0x70];
    u32 menu_held;
    u32 menu_pressed;
    u8 pad1C8[4];
    s32 input_block;
    u8 pad1D0[8];
    s32 unk_1D8;
} MpQuickSelectPad;

typedef struct MpQuickSelectHero {
    u8 pad0[0x19E6];
    u8 unk_19E6;
    u8 pad19E7[0x2A];
    u8 pickup_instant;
    u8 pad1A12[0xA92];
    u8 timer;
    u8 pad24A5[0x8F];
    MpQuickSelectPad *unk_2534;
    u8 pad2538[0xC];
    s32 player_index;
} MpQuickSelectHero;

typedef struct MpQuickSelectRing {
    u8 pad0[0x64];
    s32 hud_id;
    u8 pad68[4];
    s32 unk_6C;
    u8 frame_counts;
    u8 unk_71;
    u8 pad72[2];
    s32 selected_slot;
    union {
        s32 w;
        s8 b[4];
    } unk_78;
    s32 unk_7C;
    u8 pad80[0x10];
} MpQuickSelectRing;


extern struct MpRequestSlots mp_request_slots_us[];
extern u8 hero_value_decode_table_us[];
extern s32 quick_select_slot_count_mp_us;
extern MpQuickSelectSlot **mp_quick_select_slot_pages_us[] __attribute__((section(".sdata")));
extern MpQuickSelectSlot quick_select_center_slot_mp_us __attribute__((section(".sdata")));
extern s32 camera_requested_mode_us[] __attribute__((section(".sdata")));
extern s32 D_L39_0024D0D8_00672F70[] __attribute__((section(".sdata")));
extern s32 D_L39_0024D0C8_00672F70[] __attribute__((section(".sdata")));
extern s32 quick_select_closed_frame_mp_us[] __attribute__((section(".sdata")));
extern u32 mp_menu_frame_count_us;
extern s32 D_L39_00246680_00672F70[2];
extern f32 D_L39_002466A8_00672F70;
extern struct MpHudGui *mp_hud_gui_us;
__asm__(".extern D_L39_00246690, 8");
__asm__(".extern D_L39_00246680_00672F70, 8");
__asm__(".extern D_L39_002466A8_00672F70, 4");
__asm__(".extern D_L39_00242BD0, 4");

extern void quick_select_hold_start_mp(s32);
extern s32 quick_select_hold_done_mp(s32);
extern void quick_select_hold_reset_mp(s32);
extern void quick_select_cancel_clear_mp(s32);
extern s32 timer_tick_byte(void *);
extern void quick_select_close_mp(u8 *, s32);
extern s32 timer_tick_short_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 angle_wrap_us(f32);
extern void level_sound_play_mp(s32, s32, s32);
extern s32 func_0038EC80(s32);
extern void hero_weapon_request_mp(void *, s32);

/* reads a byte value stored scrambled through the `hero_value_decode_table_us` tables */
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
        *d++ = hero_value_decode_table_us[b1 + ((base + k) & 7) * 255];
    }
    ((u32 *)buf)[0] ^= (u32)kp;
    ((u32 *)buf)[1] ^= ((u32 *)buf)[0];
    return ((u32 *)buf)[1];
}

/* The ring also closes when the player dies. */
void quick_select_update_mp_us(MpQuickSelectRing *p) {
    s32 i = (struct MpHudItemTable *)p - mp_hud_item_table_us - 8;
    MpQuickSelectHero *s = (MpQuickSelectHero *)hero_local_get_us(i);
    MpQuickSelectPad *q;
    s32 flag = 0;
    s32 g;
    s32 h;
    s32 cur;
    f32 ang;
    f32 len;
    f32 x;
    f32 y;
    u8 *t;

    if (mp_request_slots_us[s->player_index].unk_00 != 0 || (decode_00675908(&s->unk_19E6) ^ 0x14) == 0) {
        flag = 1;
    }
    t = &p->frame_counts;
    g = 1;
    quick_select_hold_start_mp(i);
    if (quick_select_hold_done_mp(i) == 0 || flag) g = 0;
    if (!flag && (s->unk_2534->menu_held & (hero_pad_button_for_mp_us(8, s->player_index) | 2))) {
        if (quick_select_second_page_timers_mp_us[i] == 0) {
            quick_select_second_page_timers_mp_us[i] = 5;
            mp_quick_select_fill((u8 *)s);
        }
    } else if (!flag && (s->unk_2534->menu_held & 0x10)) {
        if (timer_tick_byte(&quick_select_second_page_timers_mp_us[i])) {
            mp_quick_select_fill((u8 *)s);
        }
    }
    if (g && mp_hud_gui_us != 0) {
        MpQuickSelectMenus *rooms = &mp_hud_gui_us->rooms;
        quick_select_close_mp(rooms->arr[i], 2);
    }
    p->unk_7C = 0xB4;
    p->unk_6C = 0x18;
    if (!flag && timer_tick_short_us(&s->timer) != 0 && g) {
        s->unk_2534->input_block = 2;
    }
    q = s->unk_2534;
    x = q->stick_x;
    y = q->stick_y;
    len = sqrt_asm(x * x + y * y);
    if (len != 0.0f) {
        x /= len;
        y /= len;
    }
    ang = fast_atan2_us(x, y);
    if ((p->unk_78.w >> 24) == 0) {
        if ((s->unk_2534->menu_pressed & 0xF000) || len < 0.5f || --p->unk_78.w == -1) {
            p->selected_slot = -1;
            p->unk_78.w = 0x10000FF;
        }
    }
    h = 0;
    cur = p->selected_slot;
    if (p->unk_78.b[3] == 1 && (s->unk_2534->menu_held & 0x10) && g) {
        q = s->unk_2534;
        if (len > 0.9f) {
            f32 pi = 3.1415927f;
            f32 n = (f32)quick_select_slot_count_mp_us;
            f32 a22 = ang + pi + pi + 1.5707964f + pi / n;
            f32 a20 = (f32)cur * 6.2831855f / n - pi;
            f32 a21 = a22 * (n / 6.2831855f);
            if (cur == -1 || angle_between_us(a20, angle_sub_us(ang, 1.5707964f)) > DEG_TO_RAD(33.75f)) {
                s32 n2 = (s32)a21;
                s32 r = n2 % quick_select_slot_count_mp_us;
                if ((r ^ 1) & 1) {
                    f32 fr = a21 - (f32)n2;
                    if (fr > 0.8f) r++;
                    else if (fr < 0.2f) r--;
                    r = (r + quick_select_slot_count_mp_us) % quick_select_slot_count_mp_us;
                }
                h = -1;
                p->selected_slot = r;
                D_L39_002466A8_00672F70 = angle_wrap_us(a22 - ((f32)r * DEG_TO_RAD(45.0f) + DEG_TO_RAD(22.5f)));
                if (D_L39_002466A8_00672F70 > 0.0f) h = 1;
            }
        } else {
            if (q->unk_1D8 == 0 && (q->menu_pressed & 0xF000)) {
                s32 c2 = cur;
                if (q->menu_pressed & 0x1000) {
                    c2 = (c2 == -1) ? quick_select_center_slot_mp_us.unk_10 : mp_quick_select_slot_pages_us[i][D_L39_00246680_00672F70[i]][c2].unk_10;
                }
                if (s->unk_2534->menu_pressed & 0x4000) {
                    c2 = (c2 == -1) ? quick_select_center_slot_mp_us.unk_14 : mp_quick_select_slot_pages_us[i][D_L39_00246680_00672F70[i]][c2].unk_14;
                }
                if (s->unk_2534->menu_pressed & 0x8000) {
                    c2 = (c2 == -1) ? quick_select_center_slot_mp_us.unk_08 : mp_quick_select_slot_pages_us[i][D_L39_00246680_00672F70[i]][c2].unk_08;
                }
                if (s->unk_2534->menu_pressed & 0x2000) {
                    c2 = (c2 == -1) ? quick_select_center_slot_mp_us.unk_0C : mp_quick_select_slot_pages_us[i][D_L39_00246680_00672F70[i]][c2].unk_0C;
                }
                p->selected_slot = c2;
            }
        }
        if (mp_quick_select_slot_pages_us[i][D_L39_00246680_00672F70[i]][p->selected_slot].unk_00 == 0) {
            if (h != 0) {
                s32 nx = (p->selected_slot + h) % quick_select_slot_count_mp_us;
                if (mp_quick_select_slot_pages_us[i][D_L39_00246680_00672F70[i]][nx].unk_00 != 0) p->selected_slot = nx;
            }
        }
    }
    if (p->selected_slot != cur) {
        t[1] = 0;
        level_sound_play_mp(3, 0, 0);
    } else {
        if (t[1] < 8) t[1]++;
    }
    if ((s->unk_2534->menu_held & 0x10) == 0 && !flag) {
        if (t[0] == 0 || --t[0] == 0) {
            if (p->selected_slot >= 0) {
                s32 e = mp_quick_select_slot_pages_us[i][D_L39_00246680_00672F70[i]][p->selected_slot].unk_18;
                if (e != 0) {
                    switch (e) {
                    case -1:
                        s->pickup_instant = 2;
                        break;
                    case -2:
                        camera_requested_mode_us[s->player_index] = 2;
                        break;
                    case -3:
                        camera_requested_mode_us[s->player_index] = 1;
                        break;
                    case -4:
                        camera_requested_mode_us[s->player_index] = 0;
                        break;
                    default:
                        hero_weapon_request_mp(s, e);
                        break;
                    }
                }
            }
        }
        quick_select_hold_reset_mp(i);
        quick_select_cancel_clear_mp(i);
    } else {
        if (t[0] < 8) t[0]++;
    }
    if (t[0] == 0 || flag) {
        D_L39_0024D0D8_00672F70[i] = p->selected_slot;
        D_L39_0024D0C8_00672F70[i] = p->unk_78.w;
        func_0038EC80(p->hud_id);
        p->unk_6C = -6;
        quick_select_closed_frame_mp_us[i] = mp_menu_frame_count_us;
    }
}
/* localdecomp:end func_L39_00672F70 */
