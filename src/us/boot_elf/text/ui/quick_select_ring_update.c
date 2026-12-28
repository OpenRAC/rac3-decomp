#include "names/us/boot_elf.h"
#include "structs/hero.h"
#include "common.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/weapon.h"
#include "structs/ui_types.h"

extern u8 item_weapon_rows_us[];
extern s32 quick_select_page_us;

/* localdecomp:start func_U_00393F50 */
/* the copy of `quick_select_ring_update` */
#include "vu0.h"

extern s32 D_U_0031D0D0[];
extern struct DisplayIs50hz display_is_50hz_us;
extern s32 hud_gui_us;
extern s32 frame_counter_60hz_us;
extern s32 quick_select_second_ring_timer_us;
extern u8 quick_select_committed_us;
extern f32 quick_select_stick_slot_offset_us;
extern struct Pad *hero_pad_us;
extern u8 quick_select_input_delay_us[];
extern s32 ring_slot_count_us;
extern struct RingSlotTables **ring_slot_tables_us;
/* nav defaults {6, 2, 0, 4} at D_001D5D00..0C, read as [2]..[5] (from rac2-decomp's func_0028BE00, D_001A8D90[2..5]) */
extern s32 quick_select_nav_defaults_us[] __attribute__((section(".sdata")));
extern struct WeaponRow weapon_table_us[];
extern s16 disc_read_state_us[];
extern struct Hero hero_us;
extern QuickSelectRingUpdateView usage_records_us;
extern s32 item_ammo_us[];
extern s32 play_time_ticks_us;
extern s32 level_current;
extern s32 ring_closed_timer_us;
extern s32 ring_closed_selection_us;
extern s32 ring_closed_frame_us;
extern s32 frame_counter_total_us;
__asm__(".extern D_U_001D5C98, 4");
__asm__(".extern D_U_001D5D5C, 4");
__asm__(".extern D_U_001D5D58, 1");
__asm__(".extern D_U_001D5CAC, 4");
extern s32 quick_select_pause_active(void);
extern void quick_select_pause_start_countdown_front(void);
extern void quick_select_pause_close(void);
extern void weapon_panel_reset_wheel_front(void *, s32);
extern s32 pad_button_for(s32, s32);
extern s32 level_sound_play(s32, s32, s32);
extern s32 timer_tick_short(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 angle_wrap_front(f32);
extern void disc_read_cancel(void);
extern s32 gadget_is_ready(s32);
extern void gadget_prefetch(s32);
extern void func_U_00381BE0(s32);
extern void func_U_00381CA8(s32);
extern s32 remove_hud_item(s32);
extern void quick_select_request_start_front(void);
extern s32 quick_select_request_is_done_front(void);
extern void quick_select_request_reset_front(void);
extern void rotated_quad_flag_clear(void);
extern void quick_select_fill_slots(s32);

/* from rac2-decomp's InfoOf (func_0028BE00): an item's entry in the `weapon_table_us` table */
static __inline__ struct WeaponRow *info_00394020(s32 id) {
    return &weapon_table_us[item_weapon_rows_us[id]];
}

/* Updates the quick-select ring each frame: switches to the second ring on request, lets the
   stick or d-pad choose a slot (nudging off empty ones), preloads the chosen gadget and, once the
   button is released, equips it and closes the widget. */
void quick_select_ring_update_boot_us(QuickSelectRingUpdateQuickSelectRing *o) {
    s32 active;
    u8 *st;
    u8 *st0;
    s32 old;
    s32 dir;
    s32 sel;
    s32 id;
    s32 t;
    f32 x;
    f32 y;
    f32 len;
    f32 a;

    if (D_U_0031D0D0[0] != 0) {
        return;
    }
    {
        s32 ok = 0;
        if (display_is_50hz_us.unk_B6 == 0 || quick_select_pause_active() != 0 || display_is_50hz_us.unk_B6 == 0) {
            ok = 1;
        }
        active = ok;
    }
    if (display_is_50hz_us.unk_B6 == 0) {
        quick_select_request_start_front();
        if (quick_select_request_is_done_front() == 0) {
            active = 0;
        }
    }
    st0 = o->st;
    if (active && hud_gui_us != 0) {
        void *p = (u8 *)hud_gui_us + 0x21548;
        weapon_panel_reset_wheel_front(p, quick_select_pause_active() ? frame_counter_60hz_us : 2);
        quick_select_pause_start_countdown_front();
    }
    if (hero_pad_us->menu_held & 0x10) {
        if (hero_pad_us->menu_held & pad_button_for(8, 0)) {
            quick_select_second_ring_timer_us = 15;
        }
        quick_select_fill_slots(quick_select_second_ring_timer_us > 0);
        if (quick_select_committed_us) {
            quick_select_committed_us = 0;
            level_sound_play(0x15, 0, 0);
        }
    }
    t = quick_select_second_ring_timer_us;
    quick_select_second_ring_timer_us = (--t < 0) ? 0 : t;
    o->unk_7C = 180;
    o->unk_6C = 0x18;
    if (timer_tick_short(quick_select_input_delay_us) && display_is_50hz_us.unk_B6 == 0) {
        hero_pad_us->input_block = 2;
    }
    x = hero_pad_us->lx_unblocked;
    y = hero_pad_us->ly_unblocked;
    len = sqrt_asm(x * x + y * y);
    if (len != 0.0f) {
        x /= len;
        y /= len;
    }
    a = fast_atan2(x, y);
    if ((o->timer >> 24) == 0) {
        if ((hero_pad_us->menu_pressed & 0xF000) || len < 0.5f || --o->timer == -1) {
            o->sel = -1;
            o->timer = 0x10000FF;
        }
    }
    dir = 0;
    old = o->sel;
    if ((o->timer >> 24) == 1 && (hero_pad_us->menu_held & 0x10) && active) {
        struct Pad *pad = hero_pad_us;
        struct RingSlotTables *row;
        if (0.9f < len) {
            f32 n = (f32)ring_slot_count_us;
            f32 b = a + 3.1415927f + 3.1415927f + 1.5707964f + 3.1415927f / n;
            f32 pos = b * (n / 6.2831855f);
            f32 c = (f32)old * 6.2831855f / n - 3.1415927f;
            if (old == -1 || DEG_TO_RAD(33.75f) < angle_between(c, angle_sub(a, 1.5707964f))) {
                s32 i = (s32)pos;
                s32 m = i % ring_slot_count_us;
                if ((m ^ 1) & 1) {
                    f32 frac = pos - (f32)i;
                    if (0.8f < frac) {
                        m++;
                    } else if (frac < 0.2f) {
                        m--;
                    }
                    m = (m + ring_slot_count_us) % ring_slot_count_us;
                }
                dir = -1;
                o->sel = m;
                quick_select_stick_slot_offset_us = angle_wrap_front(b - ((f32)m * DEG_TO_RAD(45.0f) + DEG_TO_RAD(22.5f)));
                if (0.0f < quick_select_stick_slot_offset_us) {
                    dir = 1;
                }
            }
        } else if (pad->stick_moved == 0) {
            if (pad->menu_pressed & 0xF000) {
                s32 s = old;
                s32 t;
                if (hero_pad_us->menu_pressed & 0x1000) {
                    if (s == -1) t = quick_select_nav_defaults_us[4]; else t = ring_slot_tables_us[quick_select_page_us][s].unk_10;
                    s = t;
                }
                if (hero_pad_us->menu_pressed & 0x4000) {
                    if (s == -1) t = quick_select_nav_defaults_us[5]; else t = ring_slot_tables_us[quick_select_page_us][s].unk_14;
                    s = t;
                }
                if (hero_pad_us->menu_pressed & 0x8000) {
                    if (s == -1) t = quick_select_nav_defaults_us[2]; else t = ring_slot_tables_us[quick_select_page_us][s].unk_08;
                    s = t;
                }
                if (hero_pad_us->menu_pressed & 0x2000) {
                    if (s == -1) t = quick_select_nav_defaults_us[3]; else t = ring_slot_tables_us[quick_select_page_us][s].unk_0C;
                    s = t;
                }
                o->sel = s;
            }
        }
        row = ring_slot_tables_us[quick_select_page_us];
        sel = o->sel;
        if (row[sel].icon_id == 0 && dir != 0) {
            t = (sel + dir) % ring_slot_count_us;
            if (row[t].icon_id != 0) {
                o->sel = t;
            }
        }
    }
    st = o->st;
    if (o->sel != old) {
        disc_read_cancel();
        st[1] = 0;
        level_sound_play(3, 0, 0);
    } else if (st[1] < 8) {
        st[1]++;
    }
    if (o->sel >= 0 && gadget_is_ready(info_00394020(ring_slot_tables_us[quick_select_page_us][o->sel].item_weapon_row_index)->moby_class[0]) == 0) {
        gadget_prefetch(info_00394020(ring_slot_tables_us[quick_select_page_us][o->sel].item_weapon_row_index)->moby_class[0]);
    } else {
        if (!(hero_pad_us->menu_held & 0x10) && disc_read_state_us[0] == 0) {
            if (st[0] == 0 || --st[0] == 0) {
                if (o->sel >= 0 && ring_slot_tables_us[quick_select_page_us][o->sel].item_weapon_row_index != 0) {
                    if (quick_select_committed_us == 0) {
                        level_sound_play(4, 0, 0);
                    }
                    id = ring_slot_tables_us[quick_select_page_us][o->sel].item_weapon_row_index;
                    quick_select_second_ring_timer_us = 0;
                    switch (id) {
                    case 0x24:
                        display_is_50hz_us.view_setting = 0;
                        func_U_00381BE0(0);
                        break;
                    case 0x25:
                        display_is_50hz_us.view_setting = 2;
                        func_U_00381BE0(2);
                        break;
                    case 0x26:
                        display_is_50hz_us.view_setting = 1;
                        func_U_00381BE0(1);
                        break;
                    default: {
                        struct WeaponRow *t;
                        u32 v;
                        if (hero_us.item_slots[0].item != id) {
                            if (usage_records_us.counter < 0xFFFF) {
                                usage_records_us.counter++;
                            }
                        }
                        v = play_time_ticks_us;
                        if (usage_records_us.unk_F4 < v) {
                            usage_records_us.unk_F4 = v;
                        }
                        usage_records_us.unk_F8 = usage_records_us.unk_F8 | (1 << level_current) | 0x80000000;
                        hero_us.pending_item_0 = id;
                        func_U_00381CA8(id);
                        t = info_00394020(id);
                        if (t->round_price != 0) {
                            if (t->max_ammo < item_ammo_us[id]) {
                                item_ammo_us[id] = t->max_ammo;
                            }
                        }
                        break;
                    }
                    }
                }
            }
            if (display_is_50hz_us.unk_B6 != 0) {
                quick_select_pause_close();
            } else {
                quick_select_request_reset_front();
                rotated_quad_flag_clear();
            }
            quick_select_committed_us = 1;
        } else if (st[0] < 8) {
            st[0]++;
        }
    }
    if (st0[0] == 0) {
        ring_closed_selection_us = o->sel;
        ring_closed_timer_us = o->timer;
        remove_hud_item(o->unk_64);
        o->unk_6C = -6;
        ring_closed_frame_us = frame_counter_total_us;
    }
}
/* localdecomp:end func_U_00393F50 */
