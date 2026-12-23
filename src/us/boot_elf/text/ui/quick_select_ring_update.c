#include "names/us/boot_elf.h"
/* NTSC-U counterpart of func_00394020 (src/boot_elf/text/394020.c). */
#include "common.h"

extern u8 item_weapon_rows_us[];
extern s32 quick_select_page_us;

/* localdecomp:start func_U_00393F50 */
/* the copy of func_00393C40 */
#include "vu0.h"
typedef struct {
    s32 f0;
    s32 f4;
    s32 nb[4];
    s32 id;
} QuickSelectSlot;
typedef struct {
    u8 pad0[0x64];
    s32 f64;
    u8 pad68[4];
    s32 f6C;
    u8 st[4];
    s32 sel;
    s32 timer;
    s32 f7C;
} QuickSelectRing;
typedef struct {
    u8 pad0[0x148];
    f32 x;
    f32 y;
    u8 pad150[0x1C0 - 0x150];
    s32 pressed;
    s32 held;
    u8 pad1C8[4];
    s32 f1CC;
    u8 pad1D0[8];
    s32 f1D8;
} QuickSelectPad;
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x84 - 0x14];
    u16 f84;
    u8 pad86[4];
    u16 f8A;
    u8 pad8C[0xF0 - 0x8C];
} WeaponTableRow;
typedef struct { u8 pad0[0x1228]; s32 f1228; u8 pad122C[0x25F8 - 0x122C]; s32 f25F8; } QuickSelectHeroView;
typedef struct { u8 pad0[0xF0]; u16 fF0; u8 padF2[2]; u32 fF4; u32 fF8; } X_00394020;

extern s32 D_U_0031D0D0[];
typedef struct { u8 pad0[0xA4]; u8 bA4; u8 padA5[0xB6 - 0xA5]; u8 bB6; } N_00394020;
extern N_00394020 display_is_50hz_us;
extern s32 hud_gui_us;
extern s32 frame_counter_60hz_us;
extern s32 quick_select_second_ring_timer_us;
extern u8 quick_select_committed_us;
extern f32 quick_select_stick_slot_offset_us;
extern QuickSelectPad *hero_pad_us;
extern u8 quick_select_input_delay_us[];
extern s32 ring_slot_count_us;
extern QuickSelectSlot **ring_slot_tables_us;
/* nav defaults {6, 2, 0, 4} at D_001D5D00..0C, read as [2]..[5] (from rac2-decomp's func_0028BE00, D_001A8D90[2..5]) */
extern s32 quick_select_nav_defaults_us[] __attribute__((section(".sdata")));
extern WeaponTableRow weapon_table_us[];
extern s16 disc_read_state_us[];
extern QuickSelectHeroView hero_us;
extern X_00394020 usage_records_us;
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
extern void func_U_00397F78(void);
extern void quick_select_fill_slots(s32);

/* from rac2-decomp's InfoOf (func_0028BE00): an item's entry in the `weapon_table_us` table */
static __inline__ WeaponTableRow *info_00394020(s32 id) {
    return &weapon_table_us[item_weapon_rows_us[id]];
}

void quick_select_ring_update_boot_us(QuickSelectRing *o) {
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
        if (display_is_50hz_us.bB6 == 0 || quick_select_pause_active() != 0 || display_is_50hz_us.bB6 == 0) {
            ok = 1;
        }
        active = ok;
    }
    if (display_is_50hz_us.bB6 == 0) {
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
    if (hero_pad_us->pressed & 0x10) {
        if (hero_pad_us->pressed & pad_button_for(8, 0)) {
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
    o->f7C = 180;
    o->f6C = 0x18;
    if (timer_tick_short(quick_select_input_delay_us) && display_is_50hz_us.bB6 == 0) {
        hero_pad_us->f1CC = 2;
    }
    x = hero_pad_us->x;
    y = hero_pad_us->y;
    len = sqrt_asm(x * x + y * y);
    if (len != 0.0f) {
        x /= len;
        y /= len;
    }
    a = fast_atan2(x, y);
    if ((o->timer >> 24) == 0) {
        if ((hero_pad_us->held & 0xF000) || len < 0.5f || --o->timer == -1) {
            o->sel = -1;
            o->timer = 0x10000FF;
        }
    }
    dir = 0;
    old = o->sel;
    if ((o->timer >> 24) == 1 && (hero_pad_us->pressed & 0x10) && active) {
        QuickSelectPad *pad = hero_pad_us;
        QuickSelectSlot *row;
        if (0.9f < len) {
            f32 n = (f32)ring_slot_count_us;
            f32 b = a + 3.1415927f + 3.1415927f + 1.5707964f + 3.1415927f / n;
            f32 pos = b * (n / 6.2831855f);
            f32 c = (f32)old * 6.2831855f / n - 3.1415927f;
            if (old == -1 || 0.58904862f < angle_between(c, angle_sub(a, 1.5707964f))) {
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
                quick_select_stick_slot_offset_us = angle_wrap_front(b - ((f32)m * 0.7853982f + 0.3926991f));
                if (0.0f < quick_select_stick_slot_offset_us) {
                    dir = 1;
                }
            }
        } else if (pad->f1D8 == 0) {
            if (pad->held & 0xF000) {
                s32 s = old;
                s32 t;
                if (hero_pad_us->held & 0x1000) {
                    if (s == -1) t = quick_select_nav_defaults_us[4]; else t = ring_slot_tables_us[quick_select_page_us][s].nb[2];
                    s = t;
                }
                if (hero_pad_us->held & 0x4000) {
                    if (s == -1) t = quick_select_nav_defaults_us[5]; else t = ring_slot_tables_us[quick_select_page_us][s].nb[3];
                    s = t;
                }
                if (hero_pad_us->held & 0x8000) {
                    if (s == -1) t = quick_select_nav_defaults_us[2]; else t = ring_slot_tables_us[quick_select_page_us][s].nb[0];
                    s = t;
                }
                if (hero_pad_us->held & 0x2000) {
                    if (s == -1) t = quick_select_nav_defaults_us[3]; else t = ring_slot_tables_us[quick_select_page_us][s].nb[1];
                    s = t;
                }
                o->sel = s;
            }
        }
        row = ring_slot_tables_us[quick_select_page_us];
        sel = o->sel;
        if (row[sel].f0 == 0 && dir != 0) {
            t = (sel + dir) % ring_slot_count_us;
            if (row[t].f0 != 0) {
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
    if (o->sel >= 0 && gadget_is_ready(info_00394020(ring_slot_tables_us[quick_select_page_us][o->sel].id)->f10) == 0) {
        gadget_prefetch(info_00394020(ring_slot_tables_us[quick_select_page_us][o->sel].id)->f10);
    } else {
        if (!(hero_pad_us->pressed & 0x10) && disc_read_state_us[0] == 0) {
            if (st[0] == 0 || --st[0] == 0) {
                if (o->sel >= 0 && ring_slot_tables_us[quick_select_page_us][o->sel].id != 0) {
                    if (quick_select_committed_us == 0) {
                        level_sound_play(4, 0, 0);
                    }
                    id = ring_slot_tables_us[quick_select_page_us][o->sel].id;
                    quick_select_second_ring_timer_us = 0;
                    switch (id) {
                    case 0x24:
                        display_is_50hz_us.bA4 = 0;
                        func_U_00381BE0(0);
                        break;
                    case 0x25:
                        display_is_50hz_us.bA4 = 2;
                        func_U_00381BE0(2);
                        break;
                    case 0x26:
                        display_is_50hz_us.bA4 = 1;
                        func_U_00381BE0(1);
                        break;
                    default: {
                        WeaponTableRow *t;
                        u32 v;
                        if (hero_us.f1228 != id) {
                            if (usage_records_us.fF0 < 0xFFFF) {
                                usage_records_us.fF0++;
                            }
                        }
                        v = play_time_ticks_us;
                        if (usage_records_us.fF4 < v) {
                            usage_records_us.fF4 = v;
                        }
                        usage_records_us.fF8 = usage_records_us.fF8 | (1 << level_current) | 0x80000000;
                        hero_us.f25F8 = id;
                        func_U_00381CA8(id);
                        t = info_00394020(id);
                        if (t->f84 != 0) {
                            if (t->f8A < item_ammo_us[id]) {
                                item_ammo_us[id] = t->f8A;
                            }
                        }
                        break;
                    }
                    }
                }
            }
            if (display_is_50hz_us.bB6 != 0) {
                quick_select_pause_close();
            } else {
                quick_select_request_reset_front();
                func_U_00397F78();
            }
            quick_select_committed_us = 1;
        } else if (st[0] < 8) {
            st[0]++;
        }
    }
    if (st0[0] == 0) {
        ring_closed_selection_us = o->sel;
        ring_closed_timer_us = o->timer;
        remove_hud_item(o->f64);
        o->f6C = -6;
        ring_closed_frame_us = frame_counter_total_us;
    }
}
/* localdecomp:end func_U_00393F50 */
