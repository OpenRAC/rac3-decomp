#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/gameplay/challenge_mode_reset.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 text_get(s32);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 text_get();
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 popup_update_input(void);
extern s32 popup_get_result(void);
extern s32 popup_open();
extern void popup_reset(void);
extern void popup_draw();
extern void challenge_mode_reset(s32);
extern s32 gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32);


/* localdecomp:start func_003B8A38 */
/* the copy of func_003B8DF0 */
typedef struct { s32 f0; u8 p4[0x2E]; u8 f32; u8 p33[5]; s32 f38; s32 f3C; u8 p40[2]; s16 f42; s32 f44; u8 p48[0x12]; u8 f5A; u8 f5B; u8 p5C[0x24]; } ChallengeBoltsBlock;
typedef struct { u8 b[8]; } ChallengeClockStamp;
typedef struct { u8 p[0x120]; u16 f120; } S1A7E18_003B8A38;
typedef struct { u8 p[0x2884]; s16 f2884; } S1A4BE0_003B8A38;
typedef struct { u8 p[0x8A]; u16 f8A; u8 q[0xF0 - 0x8C]; } ChallengeWeaponRow;
typedef struct { s32 f0; u8 p[0x18]; } ChallengeSaveSlotEntry;
typedef struct { u8 p0[0x18]; s16 f18; u8 p1a[0x16]; ChallengeSaveSlotEntry e[10]; u8 p148[0x148 - 0x30 - 10 * 0x1C]; s32 f148; u8 p14c[0x174 - 0x14C]; s32 f174; } ChallengeSaveCardView;

extern u8 story_flags[];
extern ChallengeBoltsBlock old_save_bonus_record;
extern S1A7E18_003B8A38 help_slots;
extern S1A4BE0_003B8A38 hero;
extern ChallengeWeaponRow weapon_table[];
extern ChallengeSaveCardView memory_card_state;
extern ChallengeClockStamp rtc_clock_now;
extern s32 D_001D5528;
extern s32 play_time_ticks;
extern s32 ship_config;
extern u8 item_owned[];
extern s32 item_xp[];
extern u8 item_weapon_rows[];
extern s32 item_ammo[];
extern u8 item_flags[];
extern u8 D_00142B00[];
extern u8 skill_point_flags[] __attribute__((section(".sdata")));
extern u8 cheat_option_values[] __attribute__((section(".sdata")));
extern u8 D_001D5498[] __attribute__((section(".sdata")));
extern u16 vidcomic_best_times[] __attribute__((section(".sdata")));
extern u8 vidcomic_token_totals[] __attribute__((section(".sdata")));
extern u16 vendor_stock[] __attribute__((section(".sdata")));
extern u8 D_001BBB18[];
extern s32 front_quick_select_items[] __attribute__((section(".sdata")));
extern s32 front_quick_select_items_second[] __attribute__((section(".sdata")));
extern u8 game_settings[];
__asm__(".extern D_001D8A9C, 4");
extern s32 save_data_buffer;
extern void copy_memory_aligned(void *, void *, s32);
extern void fill_words(void *, s32, s32);
extern void set_screen_message(s32);
extern void game_reset_to_new(void);
extern s32 func_00381D80(s32, s32);
extern void save_data_build(s32);

/* Resets the game to a new one while carrying over weapons, experience, bolts and other progress
   (probably the start of challenge mode). With slot >= 0 it also packs the result into the save
   buffer as that slot, marked as being on level 1. */
void challenge_mode_reset(s32 slot) {
    s32 item_owned_copy[0x9C];
    s32 item_xp_copy[0x9C];
    s32 weapon_rows_copy[0x9C];
    s32 b3[0x20];
    u8 item_flags_copy[0x9C];
    u8 b5[5];
    s32 vendor_stock_copy[0x20];
    u16 b7[6];
    u8 b8[6];
    s32 b9[0x13];
    s32 b10[0x13];
    ChallengeBoltsBlock bolts_copy;
    ChallengeClockStamp s8;
    u8 client_data_copy[0x1E0];
    s32 n5 = 5;
    s32 n15 = 15;
    s32 ship_config_copy = 0;
    s32 tmp[n15];
    u8 c3e = story_flags[0x3E];
    u8 c8 = story_flags[0xC8];
    u8 c1 = story_flags[0xC1];
    u16 h120 = help_slots.f120;
    s32 v5528 = 0, v4c38 = 0;
    u8 c45 = 0;
    s32 i = 0;
    s32 j = 0;
    s32 *slot_level = 0;
    s32 saved_level = 0;

    old_save_bonus_record.f32++;
    old_save_bonus_record.f0 += 2;
    old_save_bonus_record.f5A = 0;
    old_save_bonus_record.f5B = 0;
    bolts_copy = old_save_bonus_record;
    v5528 = D_001D5528;
    v4c38 = play_time_ticks;
    s8 = rtc_clock_now;
    for (i = 0; i < n15; i++) tmp[i] = story_flags[0xB0 + i];
    for (i = 0; i < 0x9C; i++) {
        item_owned_copy[i] = item_owned[i];
        item_xp_copy[i] = item_xp[i];
        weapon_rows_copy[i] = item_weapon_rows[i];
    }
    ship_config_copy = ship_config;
    for (i = 0; i < n5; i++) b5[i] = story_flags[0xC3 + i];
    for (i = 0; i < 0x20; i++) b3[i] = skill_point_flags[i];
    for (i = 0; i < 0x13; i++) {
        b9[i] = cheat_option_values[i];
        b10[i] = D_001D5498[i];
    }
    for (i = 0; i < 6; i++) {
        b7[i] = vidcomic_best_times[i];
        b8[i] = vidcomic_token_totals[i];
    }
    /* These items are not carried over. */
    item_owned_copy[27] = 0;
    item_owned_copy[14] = 0;
    item_owned_copy[11] = 0;
    item_owned_copy[24] = 0;
    item_owned_copy[30] = 0;
    item_owned_copy[15] = 0;
    item_owned_copy[2] = 0;
    item_owned_copy[3] = 0;
    item_owned_copy[4] = 0;
    item_owned_copy[13] = 0;
    item_owned_copy[8] = 0;
    item_owned_copy[31] = 0;
    item_owned_copy[18] = 0;
    item_owned_copy[33] = 0;
    item_owned_copy[34] = 0;
    copy_memory_aligned(client_data_copy, D_001BBB18, 0x128);
    c45 = story_flags[0x45];
    for (i = 0; i < 0x9C; i++) item_flags_copy[i] = item_flags[i];
    for (j = 0; j < 0x20; j++) vendor_stock_copy[j] = vendor_stock[j];
    set_screen_message(text_get(0xBB7));
    game_reset_to_new();
    for (j = 0; j < 0x20; j++) vendor_stock[j] = vendor_stock_copy[j];
    story_flags[0x3E] = c3e;
    story_flags[0xC8] = c8;
    story_flags[0xC1] = c1;
    copy_memory_aligned(D_001BBB18, client_data_copy, 0x128);
    story_flags[0x45] = c45;
    for (i = 0; i < 6; i++) vidcomic_best_times[i] = b7[i];
    for (i = 0; i < n15; i++) story_flags[0xB0 + i] = tmp[i];
    fill_words(D_00142B00, 0, 0x9C);
    for (i = 0; i < 0x9C; i++) item_flags[i] = item_flags_copy[i];
    for (i = 0; i < 8; i++) {
        front_quick_select_items[i] = 0;
        front_quick_select_items_second[i] = 0;
    }
    D_001D5528 = v5528;
    play_time_ticks = v4c38;
    rtc_clock_now = s8;
    old_save_bonus_record = bolts_copy;
    old_save_bonus_record.f42 = 0;
    old_save_bonus_record.f44 = 0;
    old_save_bonus_record.f38 = 0;
    old_save_bonus_record.f3C = 0;
    game_settings[4] = 0;
    game_settings[5] = 0;
    if (h120 != 0 && help_slots.f120 == 0) help_slots.f120 = 1;
    for (i = 0; i < n5; i++) story_flags[0xC3 + i] = b5[i];
    for (i = 0; i < 0x9C; i++) {
        item_owned[i] = item_owned_copy[i];
        item_xp[i] = item_xp_copy[i];
        item_weapon_rows[i] = weapon_rows_copy[i];
        { ChallengeWeaponRow *e = &weapon_table[item_weapon_rows[i]]; item_ammo[i] = e->f8A; }
    }
    for (i = 0; i < 0x20; i++) skill_point_flags[i] = b3[i];
    for (i = 0; i < 0x13; i++) {
        cheat_option_values[i] = b9[i];
        D_001D5498[i] = b10[i];
    }
    game_settings[5] = 0;
    game_settings[4] = 0;
    func_00381D80(9, 3);
    hero.f2884 = 1;
    ship_config = ship_config_copy;
    if (slot >= 0) {
        memory_card_state.f18 = slot;
        slot_level = &memory_card_state.e[slot].f0;
        saved_level = *slot_level;
        *slot_level = 1;
        save_data_build(save_data_buffer);
        *slot_level = saved_level;
        memory_card_state.f174 = save_data_buffer;
        memory_card_state.f148 = 0;
    }
}
/* localdecomp:end func_003B8A38 */
