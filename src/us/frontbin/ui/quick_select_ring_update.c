#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U counterpart of func_00393C40 (frontbin). */
extern s32 quick_select_page_frontbin_us;
extern u8 item_weapon_rows_us[];
extern void quick_select_fill_slots(s32);

/* localdecomp:start func_U_0038F3F8 */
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
typedef struct { u8 pad0[0xF0]; u16 fF0; u8 padF2[2]; u32 fF4; u32 fF8; } QuickSelectUseStats;

extern s32 D_U_00319090[];
typedef struct { u8 pad0[0xA4]; u8 bA4; u8 padA5[0xB6 - 0xA5]; u8 bB6; } QuickSelectHeroFlags;
extern QuickSelectHeroFlags D_00143950_b_00393C40;
extern s32 D_U_001D5C78_0038F3F8;
extern s32 frame_counter_60hz_us;
extern s32 quick_select_second_ring_timer_us;
extern u8 quick_select_committed_us;
extern f32 quick_select_stick_slot_offset_us;
extern QuickSelectPad *D_001D52FC_0038F3F8;
extern u8 D_001A745E_0038F3F8[];
extern s32 D_U_001D9F68_0038F3F8;
extern QuickSelectSlot **D_U_001D9F70_0038F3F8;
/* nav defaults {6, 2, 0, 4} at `quick_select_start_slot_left_us`..0C, read as [2]..[5] (from rac2-decomp's func_0028BE00, D_001A8D90[2..5]) */
extern s32 D_U_001D5CF8_0038F3F8[] __attribute__((section(".sdata")));
extern WeaponTableRow D_U_001DAAC0_0038F3F8[];
extern s16 D_001CCFD4[];
extern QuickSelectHeroView D_001A4BE0_0038F3F8;
extern QuickSelectUseStats D_001A7C10_0038F3F8;
extern s32 item_ammo_us[];
extern s32 D_001D4C38_0038F3F8;
extern s32 level_current;
extern s32 ring_closed_timer_us;
extern s32 ring_closed_selection_us;
extern s32 ring_closed_frame_us;
extern s32 D_U_001D9C48_0038F3F8;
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
extern void func_U_0037DC50(s32);
extern void func_U_0037DD18(s32);
extern s32 remove_hud_item(s32);
extern void quick_select_request_start_front(void);
extern s32 quick_select_request_is_done_front(void);
extern void quick_select_request_reset_front(void);
extern void func_U_00393420(void);
extern void quick_select_fill_slots(s32);

/* from rac2-decomp's InfoOf (func_0028BE00): an item's entry in the D_001DAA40 table */
static __inline__ WeaponTableRow *info_00393C40(s32 id) {
    return &D_U_001DAAC0_0038F3F8[item_weapon_rows_us[id]];
}

void quick_select_ring_update(QuickSelectRing *o) {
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

    if (D_U_00319090[0] != 0) {
        return;
    }
    {
        s32 ok = 0;
        if (D_00143950_b_00393C40.bB6 == 0 || quick_select_pause_active() != 0 || D_00143950_b_00393C40.bB6 == 0) {
            ok = 1;
        }
        active = ok;
    }
    if (D_00143950_b_00393C40.bB6 == 0) {
        quick_select_request_start_front();
        if (quick_select_request_is_done_front() == 0) {
            active = 0;
        }
    }
    st0 = o->st;
    if (active && D_U_001D5C78_0038F3F8 != 0) {
        void *p = (u8 *)D_U_001D5C78_0038F3F8 + 0x21548;
        weapon_panel_reset_wheel_front(p, quick_select_pause_active() ? frame_counter_60hz_us : 2);
        quick_select_pause_start_countdown_front();
    }
    if (D_001D52FC_0038F3F8->pressed & 0x10) {
        if (D_001D52FC_0038F3F8->pressed & pad_button_for(8, 0)) {
            quick_select_second_ring_timer_us = 0xF;
        }
        quick_select_fill_slots(quick_select_second_ring_timer_us > 0);
        if (quick_select_committed_us) {
            quick_select_committed_us = 0;
            level_sound_play(0x15, 0, 0);
        }
    }
    t = quick_select_second_ring_timer_us;
    quick_select_second_ring_timer_us = (--t < 0) ? 0 : t;
    o->f7C = 0xB4;
    o->f6C = 0x18;
    if (timer_tick_short(D_001A745E_0038F3F8) && D_00143950_b_00393C40.bB6 == 0) {
        D_001D52FC_0038F3F8->f1CC = 2;
    }
    x = D_001D52FC_0038F3F8->x;
    y = D_001D52FC_0038F3F8->y;
    len = sqrt_asm(x * x + y * y);
    if (len != 0.0f) {
        x /= len;
        y /= len;
    }
    a = fast_atan2(x, y);
    if ((o->timer >> 24) == 0) {
        if ((D_001D52FC_0038F3F8->held & 0xF000) || len < 0.5f || --o->timer == -1) {
            o->sel = -1;
            o->timer = 0x10000FF;
        }
    }
    dir = 0;
    old = o->sel;
    if ((o->timer >> 24) == 1 && (D_001D52FC_0038F3F8->pressed & 0x10) && active) {
        QuickSelectPad *pad = D_001D52FC_0038F3F8;
        QuickSelectSlot *row;
        if (0.9f < len) {
            f32 n = (f32)D_U_001D9F68_0038F3F8;
            f32 b = a + 3.1415927f + 3.1415927f + 1.5707964f + 3.1415927f / n;
            f32 pos = b * (n / 6.2831855f);
            f32 c = (f32)old * 6.2831855f / n - 3.1415927f;
            if (old == -1 || 0.58904862f < angle_between(c, angle_sub(a, 1.5707964f))) {
                s32 i = (s32)pos;
                s32 m = i % D_U_001D9F68_0038F3F8;
                if ((m ^ 1) & 1) {
                    f32 frac = pos - (f32)i;
                    if (0.8f < frac) {
                        m++;
                    } else if (frac < 0.2f) {
                        m--;
                    }
                    m = (m + D_U_001D9F68_0038F3F8) % D_U_001D9F68_0038F3F8;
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
                if (D_001D52FC_0038F3F8->held & 0x1000) {
                    if (s == -1) t = D_U_001D5CF8_0038F3F8[4]; else t = D_U_001D9F70_0038F3F8[quick_select_page_frontbin_us][s].nb[2];
                    s = t;
                }
                if (D_001D52FC_0038F3F8->held & 0x4000) {
                    if (s == -1) t = D_U_001D5CF8_0038F3F8[5]; else t = D_U_001D9F70_0038F3F8[quick_select_page_frontbin_us][s].nb[3];
                    s = t;
                }
                if (D_001D52FC_0038F3F8->held & 0x8000) {
                    if (s == -1) t = D_U_001D5CF8_0038F3F8[2]; else t = D_U_001D9F70_0038F3F8[quick_select_page_frontbin_us][s].nb[0];
                    s = t;
                }
                if (D_001D52FC_0038F3F8->held & 0x2000) {
                    if (s == -1) t = D_U_001D5CF8_0038F3F8[3]; else t = D_U_001D9F70_0038F3F8[quick_select_page_frontbin_us][s].nb[1];
                    s = t;
                }
                o->sel = s;
            }
        }
        row = D_U_001D9F70_0038F3F8[quick_select_page_frontbin_us];
        sel = o->sel;
        if (row[sel].f0 == 0 && dir != 0) {
            t = (sel + dir) % D_U_001D9F68_0038F3F8;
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
    if (o->sel >= 0 && gadget_is_ready(info_00393C40(D_U_001D9F70_0038F3F8[quick_select_page_frontbin_us][o->sel].id)->f10) == 0) {
        gadget_prefetch(info_00393C40(D_U_001D9F70_0038F3F8[quick_select_page_frontbin_us][o->sel].id)->f10);
    } else {
        if (!(D_001D52FC_0038F3F8->pressed & 0x10) && D_001CCFD4[0] == 0) {
            if (st[0] == 0 || --st[0] == 0) {
                if (o->sel >= 0 && D_U_001D9F70_0038F3F8[quick_select_page_frontbin_us][o->sel].id != 0) {
                    if (quick_select_committed_us == 0) {
                        level_sound_play(4, 0, 0);
                    }
                    id = D_U_001D9F70_0038F3F8[quick_select_page_frontbin_us][o->sel].id;
                    quick_select_second_ring_timer_us = 0;
                    switch (id) {
                    case 0x24:
                        D_00143950_b_00393C40.bA4 = 0;
                        func_U_0037DC50(0);
                        break;
                    case 0x25:
                        D_00143950_b_00393C40.bA4 = 2;
                        func_U_0037DC50(2);
                        break;
                    case 0x26:
                        D_00143950_b_00393C40.bA4 = 1;
                        func_U_0037DC50(1);
                        break;
                    default: {
                        WeaponTableRow *t;
                        u32 v;
                        if (D_001A4BE0_0038F3F8.f1228 != id) {
                            if (D_001A7C10_0038F3F8.fF0 < 0xFFFF) {
                                D_001A7C10_0038F3F8.fF0++;
                            }
                        }
                        v = D_001D4C38_0038F3F8;
                        if (D_001A7C10_0038F3F8.fF4 < v) {
                            D_001A7C10_0038F3F8.fF4 = v;
                        }
                        D_001A7C10_0038F3F8.fF8 = D_001A7C10_0038F3F8.fF8 | (1 << level_current) | 0x80000000;
                        D_001A4BE0_0038F3F8.f25F8 = id;
                        func_U_0037DD18(id);
                        t = info_00393C40(id);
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
            if (D_00143950_b_00393C40.bB6 != 0) {
                quick_select_pause_close();
            } else {
                quick_select_request_reset_front();
                func_U_00393420();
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
        ring_closed_frame_us = D_U_001D9C48_0038F3F8;
    }
}
/* localdecomp:end func_U_0038F3F8 */
