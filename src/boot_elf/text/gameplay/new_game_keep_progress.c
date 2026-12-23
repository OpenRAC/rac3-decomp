#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_001d4bc4.h"
#include "names/variants/boot_elf/text/gameplay/new_game_keep_progress.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void challenge_mode_reset(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B6CD8.c's earlier functions (tools/port_from_us.py) */
extern void temp_buffer_set_override(s32);
extern void save_data_build(s32);
extern void buffer_pool_init(s32);
extern s32 buffer_pool_take(s32);
extern s32 save_data_block;
extern s32 save_data_buffer;
extern s32 save_temp_block;
extern s32 save_temp_buffer;
extern s32 save_backup_block;
extern s32 save_backup_buffer;
extern u8 front_end_active[];
extern u8 front_end_active_003B6DB0[];
extern s32 level_sound_play(s32, s32, s32);
typedef struct { u8 on; u8 pad[7]; } F;
typedef struct { void (*fn)(); s32 pad; } T;
extern s32 save_screen_mode_003B6E78;
extern F D_001D8A48_003B6E78[1];
extern T save_slot_action_handlers[1];
typedef struct { s32 a[7]; } R;
extern R memory_card_state[];
extern void save_slot_new_game();
extern void save_slot_load();
extern void save_slot_save();
extern void save_slot_save_level_1();
extern void save_slot_action_empty();
extern f32 save_row_spacing;
extern f32 save_rows_top;
extern f32 save_name_x;
extern f32 save_name_y;
extern f32 save_date_x;
extern f32 save_date_y;
extern f32 save_time_x;
extern f32 save_time_y;
extern f32 save_bolts_x;
extern f32 save_bolts_y;
extern f32 save_row_icon_y;
extern f32 save_highlight_x;
extern f32 save_row_panel_y;
extern f32 save_picture_left;
extern f32 save_picture_right;
extern f32 save_panel_height;
extern f32 save_picture_panel_width;
extern f32 save_info_panel_width;
extern s32 save_counter_text[2];
extern void save_screen_text_buffers_init(void);
extern void gui_container_create_by_id();
extern s32 save_screen_text_buffer(u32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_element_set_shadow_enabled(s32, s32);
extern s32 gui_element_set_alignment(s32, s32, s32);
extern s32 gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_container_add_seven(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_container_add_four(s32, s32, s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_sprite_set_image_loader_by_id(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 save_screen_mode_003B7640;
extern s32 text_get();
extern s32 gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32);
typedef struct { u8 p0[0x4954]; s32 f4954; u8 p4958[0x7080 - 0x4958]; u8 f7080[4]; } SaveDiscToc;
extern s32 save_preview_first_buffers[2];
extern s32 save_preview_second_buffers[2];
extern s32 save_preview_blocks[2];
extern u8 front_end_active_003B7B58;
extern SaveDiscToc disc_toc[];
extern s32 save_card_next_step;
extern s32 buffer_pool_take(s32);
extern void *menu_buffer(s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);
extern void *image_loader_get(s32);
extern void save_screen_alloc_buffers(void);
extern void save_screen_build_frame(void);
extern void save_screen_build_rows(void);
extern void save_slot_actions_assign();
typedef struct { u8 p[0x1C4]; u32 f1C4; } SaveListPad;
typedef struct { u8 on; u8 pad[7]; } SaveSlotEnabled;
typedef struct { void (*fn)(); s32 pad; } SaveSlotAction;
extern SaveListPad *hero_pad_003B7C90;
extern SaveSlotEnabled D_001D8A48_003B7C90[1];
extern SaveSlotAction save_slot_action_handlers_003B7C90[1];
extern s32 save_slot_selected;
extern u8 front_end_active_003B7C90;
extern u8 D_001D5BDD;
extern void *main_menu_screen_003B7C90(void);
extern void gui_empty_screen_ensure(s32);
extern void main_menu_screen_get_with_arg(void);
extern s32 *gui_empty_screen_get_003B7C90(void);
extern s32 gui_screen_queue_next_003B7C90(s32);
extern void gui_screen_stop_003B7C90(s32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern void gui_highlight_step_pulse();
extern void gui_highlight_apply_pulse(s32);
extern void save_screen_recheck_card(void);
extern s32 save_screen_create_data(void);
extern s32 save_screen_create_data_alt(void);
extern s32 save_screen_mode;
extern s8 save_card_is_load;
extern s32 save_card_next_step;
extern s32 save_card_step[];
extern void save_slot_actions_assign(s32);
extern void save_screen_refresh_slots(void);
extern void save_screen_handle_input(s32);
extern s32 save_card_next_step;
extern s32 save_card_step[];
extern s32 save_card_next_step;
extern u8 save_write_started;
extern s32 save_card_step_003B8040;
extern void save_screen_check_ready(void);
extern void save_screen_update_list(s32);
extern void save_screen_start_card_work();
extern void save_screen_handle_card_dialog(void);
extern void front_end_idle_reset(void);
extern s32 boot_front_end_done;
extern u8 front_end_active_003B8040;
extern u8 D_001D5BDD;
extern void front_end_combo_cooldown_start(void);
extern void *main_menu_screen();
extern void main_menu_screen_get_with_arg_003B8040();
extern s32 *gui_empty_screen_get();
extern void gui_empty_screen_ensure_003B8040();
extern s32 save_screen_request_is(s32);
extern void request_level_change(s32, s32);
extern s32 gui_screen_queue_next();
extern void gui_screen_stop(void *);
extern s32 save_screen_close_requested(void);
extern void save_screen_clear_close_request(void);
typedef struct { s32 p0; void *vt; } SaveGuiObject;
extern s32 save_data_block;
extern s32 save_backup_block;
extern s32 save_temp_block;
extern s32 save_preview_blocks[2];
extern u8 front_end_active[];
extern u8 front_end_active[];
extern u8 front_end_active[];
extern s32 save_card_next_step_g;
extern void fill_screen_rgba(s32, s32, s32, s32);
extern void save_screen_draw_card_dialog(void);
extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 save_screen_gui_ready;
extern s32 save_screen_gui[2];
extern void save_screen_enter();
extern void save_screen_exit();
extern void save_screen_update();
extern void save_screen_draw_first(void);
extern void save_screen_draw();
typedef struct {
    s16 f0;
    u16 f2;
    s16 f4, f6, f8, fA, fC, fE;
    s16 f10;
    u16 f12;
    s16 f14, f16, f18, f1A;
} SaveMessageBoxLayout;
extern s32 save_card_step_003B8390;
extern u8 save_card_is_load_003B8390;
extern u8 front_end_active_003B8390;
extern u8 D_001D5BDD;
extern u16 screen_height;
extern char save_dialog_empty_message[];
extern char save_message_format[];
extern char save_message_buffer[];
extern void text_get_alternate(s32);
extern s32 func_0011A264(void *, s32, s32);
extern void gui_draw_framed_message(void *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
extern s32 libc_sprintf();
typedef struct { u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, rest:21; } SaveScreenFlagBits;
typedef struct { u8 pad[0x1A4]; s32 f1A4; } SaveDialogPad;
extern SaveScreenFlagBits save_screen_flags;
extern u8 save_card_is_load_003B87E8;
extern s32 save_backup_buffer;
extern u8 front_end_active_003B87E8;
extern s32 save_card_step_003B87E8;
extern SaveDialogPad *hero_pad_003B87E8;
extern u8 D_001D5BDD;
extern void save_card_answer_no(void);
extern void save_card_clear_requests(void);
extern void save_card_answer_yes(void);
extern void save_data_restore(s32);
extern void message_screen_preset_clear(void);
extern u8 save_card_take_trouble_flag(void);
extern void save_card_dismiss_message(void);
extern s32 save_card_request_create(s32, s32);
extern void request_level_1(void);
extern void save_screen_new_game_done();
extern s32 memory_card_type[];

/* localdecomp:start func_003B8DF0 */
typedef struct { s32 f0; u8 p4[0x2E]; u8 f32; u8 p33[5]; s32 f38; s32 f3C; u8 p40[2]; s16 f42; s32 f44; u8 p48[0x12]; u8 f5A; u8 f5B; u8 p5C[0x24]; } ChallengeBoltsBlock;
typedef struct { u8 b[8]; } ChallengeClockStamp;
typedef struct { u8 p[0x120]; u16 f120; } ChallengeHelpView;
typedef struct { u8 p[0x2884]; s16 f2884; } ChallengeHeroView;
typedef struct { u8 p[0x8A]; u16 f8A; u8 q[0xF0 - 0x8C]; } ChallengeWeaponRow;
typedef struct { s32 f0; u8 p[0x18]; } ChallengeSaveSlotEntry;
typedef struct { u8 p0[0x18]; s16 f18; u8 p1a[0x16]; ChallengeSaveSlotEntry e[10]; u8 p148[0x148 - 0x30 - 10 * 0x1C]; s32 f148; u8 p14c[0x174 - 0x14C]; s32 f174; } ChallengeSaveCardView;

extern u8 story_flags[];
extern ChallengeBoltsBlock player_bolts;
extern ChallengeHelpView help_slots;
extern ChallengeHeroView hero;
extern ChallengeWeaponRow weapon_table[];
extern ChallengeSaveCardView memory_card_state_003B8DF0;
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
extern s32 save_data_buffer;
extern void copy_memory_aligned(void *, void *, s32);
extern void fill_words(void *, s32, s32);
extern void set_screen_message(s32);
extern void game_reset_to_new(void);
extern s32 func_00381C90_003B8DF0(s32, s32);
extern void save_data_build(s32);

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
    u16 help_count = help_slots.f120;
    s32 v5528 = 0, v4c38 = 0;
    u8 c45 = 0;
    s32 i = 0;
    s32 j = 0;
    s32 *slot_flag = 0;
    s32 old_flag = 0;

    player_bolts.f32++;
    player_bolts.f0 += 2;
    player_bolts.f5A = 0;
    player_bolts.f5B = 0;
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
    player_bolts.f42 = 0;
    player_bolts.f44 = 0;
    player_bolts.f38 = 0;
    player_bolts.f3C = 0;
    display_is_50hz[4] = 0;
    display_is_50hz[5] = 0;
    if (help_count != 0 && help_slots.f120 == 0) help_slots.f120 = 1;
    for (i = 0; i < n5; i++) story_flags[0xC3 + i] = b5[i];
    for (i = 0; i < 0x9C; i++) {
        item_owned[i] = owned_items[i];
        item_xp[i] = kept_xp[i];
        item_weapon_rows[i] = item_rows[i];
        { ChallengeWeaponRow *e = &weapon_table[item_weapon_rows[i]]; item_ammo[i] = e->f8A; }
    }
    for (i = 0; i < 0x20; i++) skill_point_flags[i] = skill_points[i];
    for (i = 0; i < 0x13; i++) {
        cheat_option_values[i] = saved_5468[i];
        D_001D5498[i] = saved_5498[i];
    }
    display_is_50hz[5] = 0;
    display_is_50hz[4] = 0;
    func_00381C90_003B8DF0(9, 3);
    hero.f2884 = 1;
    ship_config = kept_ship;
    if (save_slot >= 0) {
        memory_card_state_003B8DF0.f18 = save_slot;
        slot_flag = &memory_card_state_003B8DF0.e[save_slot].f0;
        old_flag = *slot_flag;
        *slot_flag = 1;
        save_data_build(save_data_buffer);
        *slot_flag = old_flag;
        memory_card_state_003B8DF0.f174 = save_data_buffer;
        memory_card_state_003B8DF0.f148 = 0;
    }
}
/* localdecomp:end func_003B8DF0 */
