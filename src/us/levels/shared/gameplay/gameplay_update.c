#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/globals_hero.h"
#include "structs/pad.h"

/* localdecomp:start func_L01_004B5368 */
typedef struct {
    /* 0x00 */ u8 pad0[0xAA];
    /* 0xAA */ s16 id;
} Obj;
typedef struct {
    u8 pad0[0x1E0];
    s16 land_lockout;
    u8 pad1E2[0x121C - 0x1E2];
    u8 unk_121C;
    u8 pad121D[0x1228 - 0x121D];
    s32 held_item;
    u8 pad122C[0x19E0 - 0x122C];
    Obj *obj;
    u8 pad19E4[0x25C4 - 0x19E4];
    s32 state;
    u8 pad25C8[4];
    s32 state_type;
    u8 pad25D0[0x25E4 - 0x25D0];
    u8 body_kind;
    u8 pad25E5[0x25F2 - 0x25E5];
    u8 death_reported;
} Hero_004B5368;

extern s32 D_L01_001D6694_004B5368;
extern u8 D_L01_001D672D_004B5368;
extern s32 D_001D4CEC_sda_004B5368;
extern s32 is_level_24(s32);
extern s32 save_screen_flags_us;
extern s32 game_mode_update_count_get(void);
__asm__(".extern D_001D4CEC_sda_004B5368, 4");
extern s32 D_001D6694_sda_004B5368;
__asm__(".extern D_001D6694_sda_004B5368, 4");
extern struct Hero hero_us;
extern struct Pad *hero_pad_us;
extern s32 game_mode_frames_us;
extern s32 D_001DFBC8_sda;
__asm__(".extern D_001DFBC8_sda, 4");
extern s32 D_001DAB6C_sda;
__asm__(".extern D_001DAB6C_sda, 4");
extern u8 D_001DAB70_sda;
__asm__(".extern D_001DAB70_sda, 4");
extern f32 screen_fade_level_us;
extern s32 message_slots_us[];
extern u8 quick_select_pause_us[];
extern s32 D_L01_001DBD00;
extern s32 D_L01_001DBCFC;
extern s32 D_001DBD04_sda;
__asm__(".extern D_001DBD04_sda, 4");
extern u8 hero_pad_not_ready;
extern s32 level_current_us;
extern s32 D_001D545C_sda_004B5368;
__asm__(".extern D_001D545C_sda_004B5368, 4");
extern s32 D_L01_001D673C_004B5368;
extern s32 D_001D6740_sda;
__asm__(".extern D_001D6740_sda, 4");
extern struct UsageRecords usage_records_us[];
extern s32 play_time_ticks_us;
extern s32 D_L01_001DFCA8;
extern s32 split_screen_extra_views;
extern s32 player_bolts_us[];
extern u8 D_L01_001D7EA0[];

extern s32 game_mode_push_us(s32, s32, s32, s32, s32);
extern s32 func_L01_004300C0(void);
extern s32 save_screen_is_step_3(void);
extern s32 func_L01_004B5360_004B5368(void);
extern s32 func_L01_005103A0_004B5368(void);
extern s32 func_L01_005103A8_004B5368(void);
extern s32 hero_riding_vehicle_of_kind(s32);
extern s32 hero_is_in_ride_state_49(void);
extern s32 quick_select_hold_update(void);
extern void quick_select_request_start_us(void);
extern s32 quick_select_request_is_done_us(void);
extern void hero_quick_switch_button_us(void);
extern s32 func_L01_00457230_004B5368(void);
extern s32 is_vidcomic_level(s32);
extern s32 func_L01_003EE980_004B5368(void);
extern void game_mode_set_apply_delay(s32);
extern void func_L01_0047A230_004B5368(void);
extern void message_slot_tick(void);
extern void hud_health_show_us(s32);
extern void hud_bolts_show_us(s32);
extern void front_reset_frame_draw_counts_us(void);
extern void shared_state_update(void);
extern void count_expired_mobys(void);
extern void moby_update_all_us(void);
extern void sound_emitters_update(void);
extern void hero_tick_us(void);
extern void particle_update_all_us(void);
extern void camera_manager_update_us(void);
extern void sound_update(void);
extern void func_0039EE68(void);
extern void lights_update_us(void);
extern void gfx_compute_light_direction(void);
extern void hud_widgets_update_us(s32);
extern void gui_update_hooks_us(void);
extern void gui_sources_update(void);
extern void hud_weapon_fill_us(s32);
extern void help_update_us(void);
extern void level_frame_count_update_us(void);

/*
 * Per-frame gameplay check: runs the quick select update and, from pad buttons and hero state,
 * pushes the pause, map or quick-select game modes via game_mode_push, counting uses in the stats
 * table; also shows the health and bolts HUD.
 */
void gameplay_update_us(void) {
    s32 flag;
    s32 a1;
    s32 b;
    s32 t;
    s32 i;

    if (D_L01_001D6694_004B5368 == 0 && D_L01_001D672D_004B5368 == 0 && (D_001D4CEC_sda_004B5368 & 1)
        ASIA_ONLY(&& game_mode_update_count_get() >= 0xB)) {
        game_mode_push_us(4, 1, 1, 0, 0);
        return;
    }
    if (func_L01_004300C0() && D_001D6694_sda_004B5368 == 0 && (D_001D4CEC_sda_004B5368 & 0x600)) {
        if (game_mode_push_us(4, 1, 1, 0, 0) == 0) return;
    }
    if (save_screen_is_step_3() && D_001D6694_sda_004B5368 == 0 && func_L01_004300C0()) {
        if (game_mode_push_us(4, 1, 1, 0, 0) == 0) return;
    }
    if (func_L01_004B5360_004B5368()) return;

    flag = hero_us.state != 0x31;
    a1 = 0;
    if ((*(Hero_004B5368 *)&hero_us).obj) {
        s32 id = (*(Hero_004B5368 *)&hero_us).obj->id;
        if (id == 0x905 || id == 0x85C || id == 0xEEF || id == 0x10EE) a1 = 1;
    }
    flag |= a1;
    b = 0;
    if ((*(Hero_004B5368 *)&hero_us).obj) b = (*(Hero_004B5368 *)&hero_us).obj->id == 0x1A17;
    flag |= b;
    flag = (flag != 0) | (func_L01_005103A0_004B5368() != 0);
    flag |= hero_riding_vehicle_of_kind(3) != 0;
    flag |= hero_riding_vehicle_of_kind(5) != 0;
    flag |= hero_is_in_ride_state_49() != 0;
    quick_select_hold_update();

    if ((hero_pad_us->raw_held & 0x10) && !(hero_pad_us->pressed & 0x10) && game_mode_frames_us >= 8
        && !hero_us.fall_fade_pending && hero_us.state != 0x74 && hero_us.state != 0x58
        && hero_us.state != 0x39 && hero_us.item_slots[0].unk_3C != 2 && hero_us.state != 0x31 && flag
        && hero_us.state != 0x1C && D_001D6694_sda_004B5368 == 0 && screen_fade_level_us < 0.2f
        && (hero_us.body_kind < 2 || hero_us.body_kind == 3) && message_slots_us[0] == 0
        && quick_select_pause_us[0] != 0) {
        D_001DAB6C_sda = D_001DAB6C_sda + 1;
        if (D_001DAB6C_sda >= 3) D_001DAB6C_sda = 2;
        if (D_001DAB6C_sda >= 2) {
            quick_select_request_start_us();
            if (quick_select_request_is_done_us()) {
                if (hero_us.body_kind != 1) hero_quick_switch_button_us();
                game_mode_push_us(4, 1, 7, 0, 0);
                t = D_L01_001DBD00;
                D_001DBD04_sda = t;
                D_L01_001DBCFC = t;
                goto done;
            }
        }
    } else {
        D_001DAB6C_sda = 0;
    }

    if (!func_L01_00457230_004B5368()
        && ((hero_pad_us->pressed & 0x800) || hero_pad_not_ready) && D_001DFBC8_sda >= 8
        && hero_us.state != 0x74 && hero_us.state != 0x58
        && !(hero_us.item_slots[0].unk_3C == 2 && (*(Hero_004B5368 *)&hero_us).held_item != 9)
        && flag && D_001D6694_sda_004B5368 == 0 && hero_us.land_lockout == 0
        ASIA_ONLY(&& !(save_screen_flags_us & 0x401))) {
#ifdef VERSION_ASIA
        s32 pushed;

        if (D_001DAB70_sda) {
            pushed = game_mode_push_us(3, 1, 8, 0, 0);
        } else if (is_vidcomic_level(D_001D545C_sda_004B5368)) {
            pushed = game_mode_push_us(3, 1, 5, 0, 0);
        } else {
            pushed = game_mode_push_us(3, 1, 1, 0, 0);
        }
        if (pushed >= 0) {
            game_mode_set_apply_delay(func_L01_003EE980_004B5368() != 0);
            func_L01_0047A230_004B5368();
            return;
        }
#else
        if (D_001DAB70_sda) {
            game_mode_push_us(3, 1, 8, 0, 0);
        } else if (is_vidcomic_level(D_001D545C_sda_004B5368)) {
            game_mode_push_us(3, 1, 5, 0, 0);
        } else {
            game_mode_push_us(3, 1, 1, 0, 0);
        }
        game_mode_set_apply_delay(func_L01_003EE980_004B5368() != 0);
        func_L01_0047A230_004B5368();
        return;
#endif
    }

    if (hero_us.land_lockout == 0 && game_mode_frames_us >= 8
        && (hero_pad_us->pressed & 0x500) && hero_us.state_type != 0x16
        && hero_us.state != 0x74 && hero_us.state != 0x58
        && flag
        && hero_us.state != 0x1C
        && hero_us.state != 0xB0 && hero_us.state != 0x16 && hero_us.state != 0x39
        && D_001D6694_sda_004B5368 == 0
        && (!func_L01_005103A0_004B5368() || !func_L01_005103A8_004B5368())
        && !is_vidcomic_level(D_001D545C_sda_004B5368)
        ASIA_ONLY(&& !is_level_24(D_001D545C_sda_004B5368))) {
        if (D_L01_001D673C_004B5368 != 0 && D_001D6740_sda == 0) {
            if (level_current_us == 0x1A || (hero_us.state != 0x5F && hero_us.state != 0x5C))
                game_mode_push_us(4, 1, 6, 0, 0);
            if (usage_records_us[35].count < 0xFFFF) usage_records_us[35].count++;
            if (play_time_ticks_us > usage_records_us[35].maximum) usage_records_us[35].maximum = play_time_ticks_us;
            usage_records_us[35].levels = (usage_records_us[35].levels | (1u << level_current_us)) | 0x80000000u;
        } else {
            game_mode_push_us(3, 1, 2, 0, 0);
            game_mode_set_apply_delay(func_L01_003EE980_004B5368() != 0);
            if (usage_records_us[9].count < 0xFFFF) usage_records_us[9].count++;
            if (play_time_ticks_us > usage_records_us[9].maximum) usage_records_us[9].maximum = play_time_ticks_us;
            usage_records_us[9].levels = (usage_records_us[9].levels | (1u << level_current_us)) | 0x80000000u;
        }
        goto done;
    }

    if (hero_us.state != 0x1C) message_slot_tick();
    if ((hero_pad_us->pressed & 0x200) && hero_us.state != 0x1C && hero_us.state != 0x31
        && hero_us.body_kind != 2) {
        if ((u32)(D_001D545C_sda_004B5368 - 0x1E) >= 6) {
            hud_health_show_us(0x168);
            hud_bolts_show_us(0xB4);
        }
    }
    if (D_L01_001DFCA8) {
        if (!game_mode_push_us(6, 1, 0, 0, 0)) {
            game_mode_set_apply_delay(func_L01_003EE980_004B5368() != 0);
            D_L01_001DFCA8 = 0;
            goto done;
        }
    }
    front_reset_frame_draw_counts_us();
    shared_state_update();
    count_expired_mobys();
    moby_update_all_us();
    sound_emitters_update();
    hero_tick_us();
    particle_update_all_us();
    qzero(D_L01_001D7EA0);
    camera_manager_update_us();
    if (split_screen_extra_views) sound_update(); else func_0039EE68();
    lights_update_us();
    gfx_compute_light_direction();
    if (player_bolts_us[0] > 99999999) player_bolts_us[0] = 99999999;
    hud_widgets_update_us(1);
    gui_update_hooks_us();
    gui_sources_update();
    for (i = 0; i < 1; i++) hud_weapon_fill_us(i);
    help_update_us();
    level_frame_count_update_us();
done:
    return;
}
/* localdecomp:end func_L01_004B5368 */
