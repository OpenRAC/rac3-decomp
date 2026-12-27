#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
extern s32 level_current_us;
#include "vu0.h"
extern s32 game_mode_current_us;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/globals_gameplay.h"
#include "structs/camera_types.h"

/* localdecomp:start func_L01_003EE988 */
extern s32 D_001D4B60;
extern s32 wrench_current_look_us;
extern s32 clank_texture_state_us;
extern s32 equipped_gun_us;
extern u8 cheat_big_clank_us[8];
extern u16 ship_paint_config_us;
extern s32 ship_config_us;
extern s32 D_001D4CF0_sda;
__asm__(".extern D_001D4CF0_sda, 4");
extern u8 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 1");
extern u8 level_visited_us[8];
extern struct Hero hero_us;
extern CameraScriptedInitObj16C580 D_0016C580;
extern struct PlayerBolts player_bolts_us;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern s32 display_is_50hz_us[];
extern u8 map_record_buffers_us[];
extern u8 D_00142724[];
extern unsigned long frame_timer_total_us;
extern s32 D_L01_001D6694_001D6694;
__asm__(".extern D_L01_001D6694_001D6694, 4");
extern s32 game_mode_requested_us;
extern s32 game_mode_previous_l01_us;
extern s32 split_screen_extra_views;
extern s32 travel_destination_level_us;
extern f32 frame_load_ratio_l01_us;
extern s32 D_L01_001DFBD4;
extern s32 D_L01_001DFBD4_001DFB54;
__asm__(".extern D_L01_001DFBD4_001DFB54, 4");
extern s32 game_mode_frames_us;
extern s32 level_exit_requested_us;
extern s32 D_L01_001DF9C8_001DF948;
extern s32 D_L01_001DF9C8;
__asm__(".extern D_L01_001DF9C8, 4");
extern u8 pause_menu_idle_timed_out_us;
__asm__(".extern D_L01_001D672E, 1");
extern s32 D_001D56C0_sda;
__asm__(".extern D_001D56C0_sda, 4");
extern s32 D_001D56C4_sda;
__asm__(".extern D_001D56C4_sda, 4");
extern s32 D_001D52E8_sda;
__asm__(".extern D_001D52E8_sda, 4");
extern s32 D_001D52F0_sda;
__asm__(".extern D_001D52F0_sda, 4");
extern s32 D_001D52F4_sda;
__asm__(".extern D_001D52F4_sda, 4");
extern s32 sce_gs_sync_v(s32);
extern void snd_Pump(void);
extern void func_0013CA20();
extern void level_bss_clear();
extern void memory_card_icon_update_us();
extern void frame_end_paced();
extern void frame_end_scripted_scene();
extern void level_restart();
extern void split_screen_loop();
extern void moby_update_step();
extern void rumble_clear_all();
extern void pad_rumble_update_mp_l01();
extern void camera_manager_update_us();
extern void set_display_registers_us();
extern void draw_frame_layers_100ff();
extern void draw_frame_layers_50();
extern void draw_frame_layers_7f_cleared();
extern void overlay_screen_draw_frame();
extern void draw_frame_blacked_out();
extern void draw_frame_fixed_chain();
extern void fade_to_black_us();
extern void update_letterbox_us();
extern void pixel_queries_read_back();
extern void gfx_put_draw_env_us();
extern void gfx_queue_second_draw_env_us();
extern void gfx_queue_display_copy_us();
extern void overlay_update_us();
extern s32 item_9_level_tier();
extern void hud_widgets_init();
extern void level_state_reset();
extern void text_screen_update_callback();
extern void text_screen_draw_callback();
extern void armor_load_us();
extern void wrench_load(s32);
extern void ship_load_us();
extern void texture_slot_load_us();
extern void clank_texture_load();
extern void level_load_core();
extern void gadget_prefetch_us();
extern void map_init();
extern void map_mask_store_us();
extern void save_card_run_state_us();
extern void memcard_update_us();
extern void gui_update_hooks_us();
extern void hud_create();
extern void objectives_refresh_all_us();
extern void hero_item_request();
extern void message_show();
extern void game_mode_apply_us();
extern void game_mode_cooldown_tick();
extern void func_0039BEC0_003EE988();
extern void music_restart_track_us();
extern void music_Pause();
extern void stream_resume_us();
extern s32 disc_read_update_us();
extern void pads_update_all();
extern void play_time_tick();
extern void gui_setup_us();
extern void card_screen_update_us();
extern void pause_menu_frame_update_us();
extern void ship_sequence_update_us();
extern void ship_sequence_draw();
extern void level_change_us();
extern void reset_buffer_upload_us();
extern void run_movie_session_us();
extern void level_frame_count_update_us();
extern void gameplay_update_us();
extern void game_mode_7_update();
extern void scripted_scene_update_us();
extern void vendor_frame_us();
extern void vendor_render();
extern void func_003A3BB8_003EE988();
extern void packet_buffer_swap_us();
extern void func_003A3C80();
extern void packet_wait_flags_us();
extern void upgrade_backdrop_draw();
extern void weapon_upgrade_frame();
/* The game loop for a loaded level: loads anything the player's equipment changed, resets the
   level's systems, then runs one frame per iteration according to the game mode until a level
   change is asked for, and shuts the level down. */
void main_loop_us(void) {
    s32 a;
    s32 b;
    s32 old;
    s32 x;
    s32 flag;
    s32 v;
    level_bss_clear();
    reset_buffer_upload_us();
    game_mode_current_us = 0;
    game_mode_requested_us = -2;
    game_mode_previous_l01_us = 0;
    game_mode_frames_us = 0;
    level_state_reset();
    if (D_001D4B60 != player_bolts_us.worn_armor) {
        armor_load_us(player_bolts_us.worn_armor);
    }
    {
        s32 status = item_9_level_tier();
        if (wrench_current_look_us != status) {
            wrench_load(status);
        }
    }
    if (clank_texture_state_us != cheat_big_clank_us[5]) {
        clank_texture_load(cheat_big_clank_us[5]);
    }
    v = ship_paint_config_us;
    if (D_0016C580.unk_30 != (v & 0x1F)) {
        texture_slot_load_us(v & 0x1F);
    }
    x = ship_config_us & 3;
    if (D_0016C580.unk_18 != x) {
        ship_load_us(x);
    }
    if (weapon_table_l01_us[item_weapon_rows_us[((struct Hero *)&hero_us)->item_slots[0].item]].is_weapon == 0) {
        hero_item_request(9);
    }
    level_load_core(1, 0);
    map_init();
    hud_widgets_init();
    hud_create();
    gui_setup_us();
    rumble_clear_all();
    if (D_0016C580.unk_2C != 0) {
        fade_to_black_us(10);
        D_0016C580.unk_2C = 0;
    }
    moby_update_step();
    D_0016C580.unk_2A = 1;
    if (D_0016C580.unk_28 != 0) {
        D_0016C580.unk_28 = 0;
    }
    x = level_current_us;
    flag = 1;
    if (x == 1 || x >= 0x17 || x == 0xC || x == 0x12 || x == 0x14) {
        flag = 0;
    }
    if (level_visited_us[x] == 0) {
        if (x == 9 || x == 0xD) {
            flag = 0;
        }
    }
    if (x == 3) {
        if (level_visited_us[3] == 0 || (u32)(D_001D4CF0_sda - 0x1F) < 5) {
            flag = 0;
        }
    }
    if (flag != 0) {
        func_0039BEC0_003EE988(6, 1, 6, 0, 0);
    }
    D_0016C580.unk_26 = 0;
    D_001D52E8_sda = 0;
    if (level_current_us < 0x25) {
        if (level_visited_us[level_current_us] == 0) {
            level_visited_us[level_current_us] = 1;
            objectives_refresh_all_us();
        }
    }
    fade_to_black_us(4);
    D_L01_001DF9C8 = 0;
    music_restart_track_us(0, 1, 0x400);
    music_Pause(0);
    func_0013CA20();
    disc_read_update_us(1);
    {
        struct WeaponRow *r = &weapon_table_l01_us[item_weapon_rows_us[equipped_gun_us]];
        gadget_prefetch_us(r->moby_class[0]);
    }
    disc_read_update_us(1);
    {
        struct WeaponRow *r = &weapon_table_l01_us[item_weapon_rows_us[player_bolts_us.item_weapon_row_index]];
        gadget_prefetch_us(r->moby_class[0]);
    }
    disc_read_update_us(1);
    game_mode_apply_us();
    if (game_mode_current_us == 0) {
        stream_resume_us();
    }
    while (level_exit_requested_us == 0) {
        frame_timer_total_us += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        D_L01_001DFBD4 = 0;
        a = 0;
        b = 0;
        old = D_L01_001D6694_001D6694;
        pixel_queries_read_back();
        func_003A3C80();
        packet_buffer_swap_us();
        gfx_queue_second_draw_env_us();
        if (game_mode_current_us == 0 || game_mode_current_us == 2) {
            gfx_queue_display_copy_us(1);
        } else {
            gfx_queue_display_copy_us(1);
        }
        gfx_put_draw_env_us();
        snd_Pump();
        v = game_mode_current_us;
        switch (v) {
        case -1:
        case 0:
            switch (split_screen_extra_views) {
            case 0:
                D_001D52F4_sda = 0;
                D_001D52F0_sda = 0;
                pads_update_all();
                gameplay_update_us();
                if (D_001D56C0_sda == 1) {
                    frame_timer_total_us += *(volatile u32 *)0x10000800;
                    *(volatile u32 *)0x10000800 = 0;
                    pads_update_all();
                    gameplay_update_us();
                }
                draw_frame_layers_100ff();
                break;
            case 1:
            case 2:
            case 3:
                split_screen_loop();
                break;
            }
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        case 8:
            pads_update_all();
            weapon_upgrade_frame();
            upgrade_backdrop_draw();
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        case 14:
            pads_update_all();
            gameplay_update_us();
            draw_frame_layers_50();
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        case 18:
            card_screen_update_us();
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        case 10:
        case 11:
        case 12:
        case 16:
            pads_update_all();
            func_0039BEC0_003EE988(0, 2, 0, 0, 0);
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        case 7:
            pads_update_all();
            game_mode_7_update();
            draw_frame_blacked_out();
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        case 17:
            if (game_mode_frames_us >= 0x1F5) {
                message_show(0x1DB2, 2, 0);
            }
            gui_update_hooks_us();
            level_frame_count_update_us();
            camera_manager_update_us();
            draw_frame_layers_100ff();
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        case 1:
            run_movie_session_us();
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        case 2:
            pads_update_all();
            scripted_scene_update_us();
            draw_frame_layers_7f_cleared();
            update_letterbox_us();
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        case 3:
            pads_update_all();
            pause_menu_frame_update_us();
            draw_frame_fixed_chain();
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        case 4:
            pads_update_all();
            overlay_update_us();
            overlay_screen_draw_frame();
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        case 5:
            pads_update_all();
            vendor_frame_us();
            vendor_render();
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        case 6:
            pads_update_all();
            ship_sequence_update_us();
            ship_sequence_draw();
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        case 9:
            pads_update_all();
            text_screen_update_callback();
            text_screen_draw_callback();
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        case -2:
        case 13:
        case 15:
        case 19:
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        default:
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        }
        game_mode_cooldown_tick();
        if (game_mode_current_us == 0) {
            pad_rumble_update_mp_l01();
        }
        memcard_update_us();
        save_card_run_state_us();
        memory_card_icon_update_us();
        packet_wait_flags_us(1);
        frame_load_ratio_l01_us = (f32)*(volatile u32 *)0x10000800 / (display_is_50hz_us[0] != 0 ? 11520.0f : 9600.0f);
        if (hero_us.fall_fade_pending == 0 && D_L01_001DFBD4_001DFB54 == 0) {
            if (D_L01_001D6694_001D6694 == 0) {
                frame_end_paced();
                play_time_tick();
            } else if (D_L01_001D6694_001D6694 == 2) {
                frame_end_scripted_scene();
                play_time_tick();
            } else {
                sce_gs_sync_v(0);
                D_001D56C0_sda = 0;
                D_001D56C4_sda = 0;
                D_L01_001DF9C8 = D_L01_001DF9C8_001DF948 + 1;
                play_time_tick();
            }
            if (game_mode_current_us != 3) {
                pause_menu_idle_timed_out_us = 0;
            }
        }
        set_display_registers_us();
        if (game_mode_current_us == 0 && hero_us.fall_fade_pending != 0) {
            a = 1;
            if (hero_us.fall_fade_pending != 2) {
                b = a;
            }
        }
        if (a != 0) {
            level_restart(b);
        } else {
            game_mode_apply_us();
            if (game_mode_current_us != old) {
                game_mode_frames_us = 0;
            }
            if (D_L01_001DFBD4 != 0) {
                func_003A3BB8_003EE988();
            }
        }
    }
    map_mask_store_us(map_record_buffers_us + (level_current_us << 11));
    if (travel_destination_level_us != level_current_us) {
        D_00142724[0] = D_001D545C_sda;
    }
    level_change_us();
}
/* localdecomp:end func_L01_003EE988 */
