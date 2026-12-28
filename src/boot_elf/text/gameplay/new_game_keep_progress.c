#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/gameplay/new_game_keep_progress.h"
#include "structs/hero.h"
#include "structs/globals_save.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/weapon.h"
#include "structs/save_types.h"
#include "structs/gameplay_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void challenge_mode_reset(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B6CD8.c's earlier functions (tools/port_from_us.py) */
extern void save_data_build(s32);
extern s32 save_data_buffer;
extern s32 text_get();

/* localdecomp:start func_003B8DF0 */
#ifdef VERSION_ASIA
extern s32 func_003823D0(s32);
typedef struct {
     u8 p[0x120];
     u16 unk_120;
} S1A7E18;

extern u8 story_flags[];
extern ChallengeBoltsBlock old_save_bonus_record;
extern S1A7E18 help_slots;
extern struct Hero hero;
extern struct WeaponRow weapon_table[];
extern struct MemoryCardState memory_card_state;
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
extern void func_0038D068(void *, void *, s32);
extern void func_0038CF58(void *, s32, s32);
extern void func_003C1080(s32);
extern void func_0039C6E0(void);
extern s32 func_00381C90(s32, s32);
extern void func_0039E9C0(s32);
extern u8 save_data_restore_pending;
__asm__(".extern save_data_restore_pending, 1");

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
    s32 n32 = 0x20;
    s32 ship_config_copy = 0;
    s32 tmp[n15];
    u8 c3e = story_flags[0x3E];
    u8 c8 = story_flags[0xC8];
    u8 c1 = story_flags[0xC1];
    u16 h120 = help_slots.unk_120;
    s32 v5528 = 0, v4c38 = 0;
    u8 c45 = 0;
    s32 i = 0;
    s32 j = 0;
    s32 *slot_level = 0;
    s32 saved_level = 0;

    old_save_bonus_record.counter++;
    old_save_bonus_record.unk_00 += 2;
    old_save_bonus_record.unk_5A = 0;
    old_save_bonus_record.unk_5B = 0;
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
    func_0038D068(client_data_copy, D_001BBB18, 0x128);
    c45 = story_flags[0x45];
    for (i = 0; i < 0x9C; i++) item_flags_copy[i] = item_flags[i];
    for (j = 0; j < 0x20; j++) vendor_stock_copy[j] = vendor_stock[j];
    func_003C1080(func_003823D0(0xBB7));
    save_data_restore_pending = 1;
    func_0039C6E0();
    for (j = 0; j < n32; j++) vendor_stock[j] = vendor_stock_copy[j];
    story_flags[0x3E] = c3e;
    story_flags[0xC8] = c8;
    story_flags[0xC1] = c1;
    func_0038D068(D_001BBB18, client_data_copy, 0x128);
    story_flags[0x45] = c45;
    for (i = 0; i < 6; i++) vidcomic_best_times[i] = b7[i];
    for (i = 0; i < n15; i++) story_flags[0xB0 + i] = tmp[i];
    func_0038CF58(D_00142B00, 0, 0x9C);
    for (i = 0; i < 0x9C; i++) item_flags[i] = item_flags_copy[i];
    for (i = 0; i < 8; i++) {
        front_quick_select_items[i] = 0;
        front_quick_select_items_second[i] = 0;
    }
    D_001D5528 = v5528;
    play_time_ticks = v4c38;
    rtc_clock_now = s8;
    old_save_bonus_record = bolts_copy;
    old_save_bonus_record.unk_42 = 0;
    old_save_bonus_record.unk_44 = 0;
    old_save_bonus_record.unk_38 = 0;
    old_save_bonus_record.unk_3C = 0;
    game_settings[4] = 0;
    game_settings[5] = 0;
    if (h120 != 0 && help_slots.unk_120 == 0) help_slots.unk_120 = 1;
    for (i = 0; i < n5; i++) story_flags[0xC3 + i] = b5[i];
    for (i = 0; i < 0x9C; i++) {
        item_owned[i] = item_owned_copy[i];
        item_xp[i] = item_xp_copy[i];
        item_weapon_rows[i] = weapon_rows_copy[i];
        { struct WeaponRow *e = &weapon_table[item_weapon_rows[i]]; item_ammo[i] = e->max_ammo; }
    }
    for (i = 0; i < n32; i++) skill_point_flags[i] = b3[i];
    for (i = 0; i < 0x13; i++) {
        cheat_option_values[i] = b9[i];
        D_001D5498[i] = b10[i];
    }
    game_settings[5] = 0;
    game_settings[4] = 0;
    func_00381C90(9, 3);
    hero.pack_moves_locked = 1;
    ship_config = ship_config_copy;
    if (slot >= 0) {
        memory_card_state.save_slot = slot;
        slot_level = &memory_card_state.slots[slot].state;
        saved_level = *slot_level;
        *slot_level = 1;
        func_0039E9C0(save_data_buffer);
        *slot_level = saved_level;
        memory_card_state.io_buffer = save_data_buffer;
        memory_card_state.job_card2 = 0;
    }
}
#else
typedef struct {
    /* 0x000 */ u8 p[0x120];
    /* 0x120 */ u16 help_count;
} ChallengeHelpView;

extern u8 story_flags[];
extern ChallengeBoltsBlock player_bolts;
extern ChallengeHelpView help_slots;
extern struct Hero hero;
extern struct WeaponRow weapon_table[];
extern struct MemoryCardState memory_card_state;
extern ChallengeClockStamp memcard_save_clock;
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
extern s32 quick_select_rings[] __attribute__((section(".sdata")));
extern s32 front_quick_select_items_second[] __attribute__((section(".sdata")));
extern u8 display_is_50hz[];
__asm__(".extern D_001D8A9C, 4");
extern void copy_memory_aligned(void *, void *, s32);
extern void fill_words(void *, s32, s32);
extern void set_screen_message(s32);
extern void game_reset_to_new(void);
extern s32 func_00381C90_003B8DF0(s32, s32);

/* Restarts the game while carrying progress over (probably Challenge Mode): copies the items,
   XP, mods, ammo tables, skill points, shop stock and settings that are kept, reloads the
   new-game data, then writes them back. A few item slots are not carried over, the quick-select
   rings are cleared, and if save_slot is 0 or more the result is serialized for that slot. */
void challenge_mode_reset(s32 save_slot) {
    s32 owned_items[0x9C];
    s32 kept_xp[0x9C];
    s32 item_rows[0x9C];
    s32 skill_points[0x20];
    u8 kept_flags[0x9C];
    u8 b5[5];
    s32 kept_stock[0x20];
    u16 b7[6];
    u8 b8[6];
    s32 saved_5468[0x13];
    s32 saved_5498[0x13];
    ChallengeBoltsBlock player_data;
    ChallengeClockStamp s8;
    u8 static_data[0x1E0];
    s32 n5 = 5;
    s32 n15 = 15;
    s32 kept_ship = 0;
    s32 settings_b0[n15];
    u8 c3e = story_flags[0x3E];
    u8 c8 = story_flags[0xC8];
    u8 c1 = story_flags[0xC1];
    u16 help_count = help_slots.help_count;
    s32 v5528 = 0, v4c38 = 0;
    u8 c45 = 0;
    s32 i = 0;
    s32 j = 0;
    s32 *slot_flag = 0;
    s32 old_flag = 0;

    player_bolts.counter++;
    player_bolts.unk_00 += 2;
    player_bolts.unk_5A = 0;
    player_bolts.unk_5B = 0;
    player_data = player_bolts;
    v5528 = D_001D5528;
    v4c38 = play_time_ticks;
    s8 = memcard_save_clock;
    for (i = 0; i < n15; i++) settings_b0[i] = story_flags[0xB0 + i];
    for (i = 0; i < 0x9C; i++) {
        owned_items[i] = item_owned[i];
        kept_xp[i] = item_xp[i];
        item_rows[i] = item_weapon_rows[i];
    }
    kept_ship = ship_config;
    for (i = 0; i < n5; i++) b5[i] = story_flags[0xC3 + i];
    for (i = 0; i < 0x20; i++) skill_points[i] = skill_point_flags[i];
    for (i = 0; i < 0x13; i++) {
        saved_5468[i] = cheat_option_values[i];
        saved_5498[i] = D_001D5498[i];
    }
    for (i = 0; i < 6; i++) {
        b7[i] = vidcomic_best_times[i];
        b8[i] = vidcomic_token_totals[i];
    }
    /* These item slots are reset to not owned, probably so the new playthrough can hand them out
       again. */
    owned_items[27] = 0;
    owned_items[14] = 0;
    owned_items[11] = 0;
    owned_items[24] = 0;
    owned_items[30] = 0;
    owned_items[15] = 0;
    owned_items[2] = 0;
    owned_items[3] = 0;
    owned_items[4] = 0;
    owned_items[13] = 0;
    owned_items[8] = 0;
    owned_items[31] = 0;
    owned_items[18] = 0;
    owned_items[33] = 0;
    owned_items[34] = 0;
    copy_memory_aligned(static_data, D_001BBB18, 0x128);
    c45 = story_flags[0x45];
    for (i = 0; i < 0x9C; i++) kept_flags[i] = item_flags[i];
    for (j = 0; j < 0x20; j++) kept_stock[j] = vendor_stock[j];
    set_screen_message(text_get(0xBB7));
    /* Loads the new-game data over the current state; the values saved above are put back
       afterwards. */
    game_reset_to_new();
    for (j = 0; j < 0x20; j++) vendor_stock[j] = kept_stock[j];
    story_flags[0x3E] = c3e;
    story_flags[0xC8] = c8;
    story_flags[0xC1] = c1;
    copy_memory_aligned(D_001BBB18, static_data, 0x128);
    story_flags[0x45] = c45;
    for (i = 0; i < 6; i++) vidcomic_best_times[i] = b7[i];
    for (i = 0; i < n15; i++) story_flags[0xB0 + i] = settings_b0[i];
    fill_words(D_00142B00, 0, 0x9C);
    for (i = 0; i < 0x9C; i++) item_flags[i] = kept_flags[i];
    for (i = 0; i < 8; i++) {
        quick_select_rings[i] = 0;
        front_quick_select_items_second[i] = 0;
    }
    D_001D5528 = v5528;
    play_time_ticks = v4c38;
    memcard_save_clock = s8;
    player_bolts = player_data;
    player_bolts.unk_42 = 0;
    player_bolts.unk_44 = 0;
    player_bolts.unk_38 = 0;
    player_bolts.unk_3C = 0;
    display_is_50hz[4] = 0;
    display_is_50hz[5] = 0;
    if (help_count != 0 && help_slots.help_count == 0) help_slots.help_count = 1;
    for (i = 0; i < n5; i++) story_flags[0xC3 + i] = b5[i];
    for (i = 0; i < 0x9C; i++) {
        item_owned[i] = owned_items[i];
        item_xp[i] = kept_xp[i];
        item_weapon_rows[i] = item_rows[i];
        { struct WeaponRow *e = &weapon_table[item_weapon_rows[i]]; item_ammo[i] = e->max_ammo; }
    }
    for (i = 0; i < 0x20; i++) skill_point_flags[i] = skill_points[i];
    for (i = 0; i < 0x13; i++) {
        cheat_option_values[i] = saved_5468[i];
        D_001D5498[i] = saved_5498[i];
    }
    display_is_50hz[5] = 0;
    display_is_50hz[4] = 0;
    func_00381C90_003B8DF0(9, 3);
    hero.pack_moves_locked = 1;
    ship_config = kept_ship;
    if (save_slot >= 0) {
        memory_card_state.save_slot = save_slot;
        slot_flag = &memory_card_state.slots[save_slot].state;
        old_flag = *slot_flag;
        *slot_flag = 1;
        save_data_build(save_data_buffer);
        *slot_flag = old_flag;
        memory_card_state.io_buffer = save_data_buffer;
        memory_card_state.job_card2 = 0;
    }
}
#endif
/* localdecomp:end func_003B8DF0 */
