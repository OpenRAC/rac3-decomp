#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/quick_select_ring_update.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 393538.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 quick_select_page;
extern u8 item_weapon_rows[];
extern void quick_select_fill_slots(s32);

/* localdecomp:start func_00393C40 */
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

extern s32 D_0031D050[];
typedef struct { u8 pad0[0xA4]; u8 bA4; u8 padA5[0xB6 - 0xA5]; u8 bB6; } QuickSelectHeroFlags;
extern QuickSelectHeroFlags game_settings;
extern s32 gui_memory_map;
extern s32 D_001D5C98;
extern s32 quick_select_second_ring_timer;
extern u8 quick_select_released;
extern f32 quick_select_stick_offset;
extern QuickSelectPad *pad_player;
extern u8 quick_select_input_delay[];
extern s32 front_ring_slot_count;
extern QuickSelectSlot **ring_slot_tables;
/* nav defaults {6, 2, 0, 4} at `quick_select_default_left`..0C, read as [2]..[5] (from rac2-decomp's func_0028BE00, D_001A8D90[2..5]) */
extern s32 D_001D5CF8_00393C40[] __attribute__((section(".sdata")));
extern WeaponTableRow weapon_table[];
extern s16 front_disc_read_state[];
extern QuickSelectHeroView hero;
extern QuickSelectUseStats usage_records;
extern s32 item_ammo[];
extern s32 play_time_ticks;
extern s32 level_current;
extern s32 front_ring_closed_timer;
extern s32 ring_closed_selection;
extern s32 ring_closed_frame;
extern s32 frame_counter;
__asm__(".extern D_001D5C98, 4");
__asm__(".extern D_001D5D5C, 4");
__asm__(".extern D_001D5D58, 1");
__asm__(".extern D_001D5CAC, 4");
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
extern void func_00381CA8(s32);
extern void func_00381D70(s32);
extern s32 remove_hud_item(s32);
extern void quick_select_request_start_front(void);
extern s32 quick_select_request_is_done_front(void);
extern void quick_select_request_reset_front(void);
extern void func_00397C80(void);
extern void quick_select_fill_slots(s32);

/* from rac2-decomp's InfoOf (func_0028BE00): an item's entry in the `weapon_table` table */
static __inline__ WeaponTableRow *info_00393C40(s32 id) {
    return &weapon_table[item_weapon_rows[id]];
}

/* Updates the quick-select ring each frame: switches to the second ring on request, lets the
   stick or d-pad choose a slot (nudging off empty ones), preloads the chosen gadget and, once
   the button is released, equips it and closes the widget. */
void quick_select_ring_update(QuickSelectRing *ring) {
    s32 active;
    u8 *fade;
    u8 *fade_start;
    s32 old_selection;
    s32 nudge;
    s32 current;
    s32 id;
    s32 t;
    f32 stick_x;
    f32 stick_y;
    f32 stick_length;
    f32 stick_angle;

    if (D_0031D050[0] != 0) {
        return;
    }
    {
        s32 ok = 0;
        if (game_settings.bB6 == 0 || quick_select_pause_active() != 0 || game_settings.bB6 == 0) {
            ok = 1;
        }
        active = ok;
    }
    if (game_settings.bB6 == 0) {
        quick_select_request_start_front();
        if (quick_select_request_is_done_front() == 0) {
            active = 0;
        }
    }
    fade_start = ring->st;
    if (active && gui_memory_map != 0) {
        void *p = (u8 *)gui_memory_map + 0x21548;
        weapon_panel_reset_wheel_front(p, quick_select_pause_active() ? D_001D5C98 : 2);
        quick_select_pause_start_countdown_front();
    }
    if (pad_player->pressed & 0x10) {
        if (pad_player->pressed & pad_button_for(8, 0)) {
            quick_select_second_ring_timer = 0xC;
        }
        quick_select_fill_slots(quick_select_second_ring_timer > 0);
        if (quick_select_released) {
            quick_select_released = 0;
            level_sound_play(0x15, 0, 0);
        }
    }
    t = quick_select_second_ring_timer;
    quick_select_second_ring_timer = (--t < 0) ? 0 : t;
    ring->f7C = 0x96;
    ring->f6C = 0x18;
    if (timer_tick_short(quick_select_input_delay) && game_settings.bB6 == 0) {
        pad_player->f1CC = 2;
    }
    stick_x = pad_player->x;
    stick_y = pad_player->y;
    stick_length = sqrt_asm(stick_x * stick_x + stick_y * stick_y);
    if (stick_length != 0.0f) {
        stick_x /= stick_length;
        stick_y /= stick_length;
    }
    stick_angle = fast_atan2(stick_x, stick_y);
    if ((ring->timer >> 24) == 0) {
        if ((pad_player->held & 0xF000) || stick_length < 0.5f || --ring->timer == -1) {
            ring->sel = -1;
            ring->timer = 0x10000FF;
        }
    }
    nudge = 0;
    old_selection = ring->sel;
    if ((ring->timer >> 24) == 1 && (pad_player->pressed & 0x10) && active) {
        QuickSelectPad *pad = pad_player;
        QuickSelectSlot *row;
        if (0.9f < stick_length) {
            f32 slot_count = (f32)front_ring_slot_count;
            f32 shifted_angle = stick_angle + 3.1415927f + 3.1415927f + 1.5707964f + 3.1415927f / slot_count;
            f32 slot_position = shifted_angle * (slot_count / 6.2831855f);
            f32 old_slot_angle = (f32)old_selection * 6.2831855f / slot_count - 3.1415927f;
            if (old_selection == -1 || 0.58904862f < angle_between(old_slot_angle, angle_sub(stick_angle, 1.5707964f))) {
                s32 i = (s32)slot_position;
                s32 slot = i % front_ring_slot_count;
                if ((slot ^ 1) & 1) {
                    f32 fraction = slot_position - (f32)i;
                    if (0.8f < fraction) {
                        slot++;
                    } else if (fraction < 0.2f) {
                        slot--;
                    }
                    slot = (slot + front_ring_slot_count) % front_ring_slot_count;
                }
                nudge = -1;
                ring->sel = slot;
                quick_select_stick_offset = angle_wrap_front(shifted_angle - ((f32)slot * 0.7853982f + 0.3926991f));
                if (0.0f < quick_select_stick_offset) {
                    nudge = 1;
                }
            }
        } else if (pad->f1D8 == 0) {
            if (pad->held & 0xF000) {
                s32 wanted = old_selection;
                s32 t;
                if (pad_player->held & 0x1000) {
                    if (wanted == -1) t = D_001D5CF8_00393C40[4]; else t = ring_slot_tables[quick_select_page][wanted].nb[2];
                    wanted = t;
                }
                if (pad_player->held & 0x4000) {
                    if (wanted == -1) t = D_001D5CF8_00393C40[5]; else t = ring_slot_tables[quick_select_page][wanted].nb[3];
                    wanted = t;
                }
                if (pad_player->held & 0x8000) {
                    if (wanted == -1) t = D_001D5CF8_00393C40[2]; else t = ring_slot_tables[quick_select_page][wanted].nb[0];
                    wanted = t;
                }
                if (pad_player->held & 0x2000) {
                    if (wanted == -1) t = D_001D5CF8_00393C40[3]; else t = ring_slot_tables[quick_select_page][wanted].nb[1];
                    wanted = t;
                }
                ring->sel = wanted;
            }
        }
        row = ring_slot_tables[quick_select_page];
        current = ring->sel;
        if (row[current].f0 == 0 && nudge != 0) {
            t = (current + nudge) % front_ring_slot_count;
            if (row[t].f0 != 0) {
                ring->sel = t;
            }
        }
    }
    fade = ring->st;
    if (ring->sel != old_selection) {
        disc_read_cancel();
        fade[1] = 0;
        level_sound_play(3, 0, 0);
    } else if (fade[1] < 8) {
        fade[1]++;
    }
    if (ring->sel >= 0 && gadget_is_ready(info_00393C40(ring_slot_tables[quick_select_page][ring->sel].id)->f10) == 0) {
        gadget_prefetch(info_00393C40(ring_slot_tables[quick_select_page][ring->sel].id)->f10);
    } else {
        if (!(pad_player->pressed & 0x10) && front_disc_read_state[0] == 0) {
            if (fade[0] == 0 || --fade[0] == 0) {
                if (ring->sel >= 0 && ring_slot_tables[quick_select_page][ring->sel].id != 0) {
                    if (quick_select_released == 0) {
                        level_sound_play(4, 0, 0);
                    }
                    id = ring_slot_tables[quick_select_page][ring->sel].id;
                    quick_select_second_ring_timer = 0;
                    switch (id) {
                    case 0x24:
                        game_settings.bA4 = 0;
                        func_00381CA8(0);
                        break;
                    case 0x25:
                        game_settings.bA4 = 2;
                        func_00381CA8(2);
                        break;
                    case 0x26:
                        game_settings.bA4 = 1;
                        func_00381CA8(1);
                        break;
                    default: {
                        WeaponTableRow *t;
                        u32 v;
                        if (hero.f1228 != id) {
                            if (usage_records.fF0 < 0xFFFF) {
                                usage_records.fF0++;
                            }
                        }
                        v = (play_time_ticks * 5 + 2) / 6;
                        if (usage_records.fF4 < v) {
                            usage_records.fF4 = v;
                        }
                        usage_records.fF8 = usage_records.fF8 | (1 << level_current) | 0x80000000;
                        hero.f25F8 = id;
                        func_00381D70(id);
                        t = info_00393C40(id);
                        if (t->f84 != 0) {
                            if (t->f8A < item_ammo[id]) {
                                item_ammo[id] = t->f8A;
                            }
                        }
                        break;
                    }
                    }
                }
            }
            if (game_settings.bB6 != 0) {
                quick_select_pause_close();
            } else {
                quick_select_request_reset_front();
                func_00397C80();
            }
            quick_select_released = 1;
        } else if (fade[0] < 8) {
            fade[0]++;
        }
    }
    if (fade_start[0] == 0) {
        ring_closed_selection = ring->sel;
        front_ring_closed_timer = ring->timer;
        remove_hud_item(ring->f64);
        ring->f6C = -6;
        ring_closed_frame = frame_counter;
    }
}
/* localdecomp:end func_00393C40 */
