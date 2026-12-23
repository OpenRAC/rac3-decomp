#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L01_004B5368 */
typedef struct { u8 pad0[0xAA]; s16 id; } Obj_004B5368;
typedef struct {
    u8 pad0[0x1E0];
    s16 land_lockout;
    u8 pad1E2[0x121C - 0x1E2];
    u8 b121C;
    u8 pad121D[0x1228 - 0x121D];
    s32 held_item;
    u8 pad122C[0x19E0 - 0x122C];
    Obj_004B5368 *obj;
    u8 pad19E4[0x25C4 - 0x19E4];
    s32 state;
    u8 pad25C8[4];
    s32 state_type;
    u8 pad25D0[0x25E4 - 0x25D0];
    u8 body_kind;
    u8 pad25E5[0x25F2 - 0x25E5];
    u8 death_reported;
} Hero_004B5368;
typedef struct {
    u8 pad0[0x1A4];
    s32 w1A4;
    u8 pad1A8[8];
    s32 w1B0;
} MenuPadButtons;
typedef struct { u16 count; u16 pad; u32 maximum; u32 levels; } MenuUsageRecords;

extern s32 D_L01_001D6694_004B5368;
extern u8 D_L01_001D672D_004B5368;
extern s32 D_001D4CEC_sda_004B5368;
__asm__(".extern D_001D4CEC_sda_004B5368, 4");
extern s32 D_001D6694_sda_004B5368;
__asm__(".extern D_001D6694_sda_004B5368, 4");
extern Hero_004B5368 hero_us;
extern MenuPadButtons *hero_pad_us;
extern MenuPadButtons *D_001D52FC_sda;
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
extern MenuUsageRecords usage_records_us[];
extern s32 play_time_ticks_us;
extern s32 play_time_ticks_us;
extern s32 D_L01_001DFCA8;
extern s32 split_screen_extra_views;
extern s32 player_bolts_us[];
extern u8 D_L01_001D7EA0[];

extern s32 func_0039BEC0(s32, s32, s32, s32, s32);
extern s32 func_L01_004300C0(void);
extern s32 save_screen_is_step_3(void);
extern s32 func_L01_004B5360_004B5368(void);
extern s32 func_L01_005103A0_004B5368(void);
extern s32 func_L01_005103A8_004B5368(void);
extern s32 hero_riding_vehicle_of_kind(s32);
extern s32 func_L01_005104B8(void);
extern s32 quick_select_hold_update(void);
extern void func_00393430(void);
extern s32 func_00393448(void);
extern void hero_quick_switch_button_us(void);
extern s32 func_L01_00457230_004B5368(void);
extern s32 is_vidcomic_level(s32);
extern s32 func_L01_003EE980_004B5368(void);
extern void game_mode_set_apply_delay(s32);
extern void func_L01_0047A230_004B5368(void);
extern void message_slot_tick(void);
extern void func_003DF7C0(s32);
extern void func_003DFF90(s32);
extern void func_003DFFD0(void);
extern void shared_state_update(void);
extern void func_L01_00435DE0(void);
extern void func_003C7AE8(void);
extern void sound_emitters_update(void);
extern void hero_tick_us(void);
extern void func_003C7DE0(void);
extern void func_00380AB0(void);
extern void sound_update(void);
extern void func_0039EE68(void);
extern void func_003CB5B0(void);
extern void func_L01_00437AB8(void);
extern void func_00391D08(s32);
extern void func_003A9EF0(void);
extern void gui_sources_update(void);
extern void hud_weapon_fill_us(s32);
extern void help_update_us(void);
extern void func_003E0068(void);

/* gameplay_update: Per-frame gameplay check: runs the quick select update and, from pad buttons and
 * hero state, pushes the pause, map or quick-select game modes via game_mode_push, counting uses in
 * the stats table; also shows the health and bolts HUD. */
void gameplay_update_us(void) {
    s32 flag;
    s32 a1;
    s32 b;
    s32 t;
    s32 i;

    if (D_L01_001D6694_004B5368 == 0 && D_L01_001D672D_004B5368 == 0 && (D_001D4CEC_sda_004B5368 & 1)) {
        func_0039BEC0(4, 1, 1, 0, 0);
        return;
    }
    if (func_L01_004300C0() && D_001D6694_sda_004B5368 == 0 && (D_001D4CEC_sda_004B5368 & 0x600)) {
        if (func_0039BEC0(4, 1, 1, 0, 0) == 0) return;
    }
    if (save_screen_is_step_3() && D_001D6694_sda_004B5368 == 0 && func_L01_004300C0()) {
        if (func_0039BEC0(4, 1, 1, 0, 0) == 0) return;
    }
    if (func_L01_004B5360_004B5368()) return;

    flag = hero_us.state != 0x31;
    a1 = 0;
    if (hero_us.obj) {
        s32 id = hero_us.obj->id;
        if (id == 0x905 || id == 0x85C || id == 0xEEF || id == 0x10EE) a1 = 1;
    }
    flag |= a1;
    b = 0;
    if (hero_us.obj) b = hero_us.obj->id == 0x1A17;
    flag |= b;
    flag = (flag != 0) | (func_L01_005103A0_004B5368() != 0);
    flag |= hero_riding_vehicle_of_kind(3) != 0;
    flag |= hero_riding_vehicle_of_kind(5) != 0;
    flag |= func_L01_005104B8() != 0;
    quick_select_hold_update();

    if ((hero_pad_us->w1B0 & 0x10) && !(hero_pad_us->w1A4 & 0x10) && game_mode_frames_us >= 8
        && !hero_us.death_reported && hero_us.state != 0x74 && hero_us.state != 0x58
        && hero_us.state != 0x39 && hero_us.b121C != 2 && hero_us.state != 0x31 && flag
        && hero_us.state != 0x1C && D_001D6694_sda_004B5368 == 0 && screen_fade_level_us < 0.2f
        && (hero_us.body_kind < 2 || hero_us.body_kind == 3) && message_slots_us[0] == 0
        && quick_select_pause_us[0] != 0) {
        D_001DAB6C_sda = D_001DAB6C_sda + 1;
        if (D_001DAB6C_sda >= 3) D_001DAB6C_sda = 2;
        if (D_001DAB6C_sda >= 2) {
            func_00393430();
            if (func_00393448()) {
                if (hero_us.body_kind != 1) hero_quick_switch_button_us();
                func_0039BEC0(4, 1, 7, 0, 0);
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
        && ((hero_pad_us->w1A4 & 0x800) || hero_pad_not_ready) && D_001DFBC8_sda >= 8
        && hero_us.state != 0x74 && hero_us.state != 0x58
        && !(hero_us.b121C == 2 && hero_us.held_item != 9)
        && flag && D_001D6694_sda_004B5368 == 0 && hero_us.land_lockout == 0) {
        if (D_001DAB70_sda) {
            func_0039BEC0(3, 1, 8, 0, 0);
        } else if (is_vidcomic_level(D_001D545C_sda_004B5368)) {
            func_0039BEC0(3, 1, 5, 0, 0);
        } else {
            func_0039BEC0(3, 1, 1, 0, 0);
        }
        game_mode_set_apply_delay(func_L01_003EE980_004B5368() != 0);
        func_L01_0047A230_004B5368();
        return;
    }

    if (hero_us.land_lockout == 0 && game_mode_frames_us >= 8
        && (hero_pad_us->w1A4 & 0x500) && hero_us.state_type != 0x16
        && hero_us.state != 0x74 && hero_us.state != 0x58
        && flag
        && hero_us.state != 0x1C
        && hero_us.state != 0xB0 && hero_us.state != 0x16 && hero_us.state != 0x39
        && D_001D6694_sda_004B5368 == 0
        && (!func_L01_005103A0_004B5368() || !func_L01_005103A8_004B5368())
        && !is_vidcomic_level(D_001D545C_sda_004B5368)) {
        if (D_L01_001D673C_004B5368 != 0 && D_001D6740_sda == 0) {
            if (level_current_us == 0x1A || (hero_us.state != 0x5F && hero_us.state != 0x5C))
                func_0039BEC0(4, 1, 6, 0, 0);
            if (usage_records_us[35].count < 0xFFFF) usage_records_us[35].count++;
            if (play_time_ticks_us > usage_records_us[35].maximum) usage_records_us[35].maximum = play_time_ticks_us;
            usage_records_us[35].levels = (usage_records_us[35].levels | (1u << level_current_us)) | 0x80000000u;
        } else {
            func_0039BEC0(3, 1, 2, 0, 0);
            game_mode_set_apply_delay(func_L01_003EE980_004B5368() != 0);
            if (usage_records_us[9].count < 0xFFFF) usage_records_us[9].count++;
            if (play_time_ticks_us > usage_records_us[9].maximum) usage_records_us[9].maximum = play_time_ticks_us;
            usage_records_us[9].levels = (usage_records_us[9].levels | (1u << level_current_us)) | 0x80000000u;
        }
        goto done;
    }

    if (hero_us.state != 0x1C) message_slot_tick();
    if ((hero_pad_us->w1A4 & 0x200) && hero_us.state != 0x1C && hero_us.state != 0x31
        && hero_us.body_kind != 2) {
        if ((u32)(D_001D545C_sda_004B5368 - 0x1E) >= 6) {
            func_003DF7C0(0x168);
            func_003DFF90(0xB4);
        }
    }
    if (D_L01_001DFCA8) {
        if (!func_0039BEC0(6, 1, 0, 0, 0)) {
            game_mode_set_apply_delay(func_L01_003EE980_004B5368() != 0);
            D_L01_001DFCA8 = 0;
            goto done;
        }
    }
    func_003DFFD0();
    shared_state_update();
    func_L01_00435DE0();
    func_003C7AE8();
    sound_emitters_update();
    hero_tick_us();
    func_003C7DE0();
    qzero(D_L01_001D7EA0);
    func_00380AB0();
    if (split_screen_extra_views) sound_update(); else func_0039EE68();
    func_003CB5B0();
    func_L01_00437AB8();
    if (player_bolts_us[0] > 99999999) player_bolts_us[0] = 99999999;
    func_00391D08(1);
    func_003A9EF0();
    gui_sources_update();
    for (i = 0; i < 1; i++) hud_weapon_fill_us(i);
    help_update_us();
    func_003E0068();
done:
    return;
}
/* localdecomp:end func_L01_004B5368 */
