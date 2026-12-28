#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/camera.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_ui.h"
#include "structs/globals_network.h"
#include "structs/gameplay_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_00574F88 */
extern s32 mp_menu_entry_mode_us;

__asm__(".extern D_001D5A0C_sda_00574F88, 4");
__asm__(".extern D_001D5A08_sda_00574F88, 4");
__asm__(".extern D_L39_0024BC40, 4");
__asm__(".extern D_L39_0024B904, 4");
__asm__(".extern D_L39_0024B900, 4");
__asm__(".extern D_001D6330_sda_00574F88, 4");
__asm__(".extern D_001D6334_sda_00574F88, 4");
__asm__(".extern D_001D6340_sda_00574F88, 1");
__asm__(".extern D_001D633C_sda_00574F88, 4");
__asm__(".extern D_001D6338_sda_00574F88, 1");
__asm__(".extern D_001D4F30_sda_00574F88, 4");
__asm__(".extern D_001D729E_sda_00574F88, 1");
extern s32 current_level_mp_us;
extern s32 mp_profiles_start_state_us;
extern s32 mp_pending_game_mode_us;
extern s32 D_L39_002412A8;
extern s32 previous_game_mode_mp_us;
extern s32 mp_menu_frame_count_l39_us;
extern s32 mp_last_local_player_index_us;
extern s32 level_exit_requested_mp_us;
extern s32 D_L39_0024BC50_00574F88;
extern s32 mp_menu_frame_count_us;
extern s32 video_mode_flag_mp_us;
extern s32 *mp_local_player_count_us;
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern unsigned long frame_clock_mp_us;
extern struct GameCamera mp_game_cameras_us[];
extern f32 frame_time_fraction_mp_us;
__asm__(".extern D_L39_0024BC48, 4");
extern s32 D_001D5A0C_sda_00574F88;
extern s32 D_001D5A08_sda_00574F88;
extern s32 requested_level_mp_us;
extern s32 applied_video_mode_set_mp_us;
extern s32 applied_video_mode_mp_us;
extern s32 D_001D6330_sda_00574F88;
extern s32 D_001D6334_sda_00574F88;
extern u8 D_001D6340_sda_00574F88;
extern s32 D_001D633C_sda_00574F88;
extern u8 D_001D6338_sda_00574F88;
extern s32 D_001D4F30_sda_00574F88;
extern s8 D_001D729E_sda_00574F88;
extern struct MpTransitionState mp_transition_state_us;
extern struct MpNetworkState mp_network_state_us;
extern struct NetPlayers net_players_us[8];
extern u8 D_001A4854[];
extern s32 mp_player_settings_us[];
extern s32 mp_player_objects_us[8] __attribute__((section(".sdata")));

extern void level_bss_clear(void);
extern s32 mp_level_has_class_106a(void);
extern void mp_level_init_us(void);
extern void level_state_reset_mp(void);
extern void level_load_resources_us(s32, s32);
extern void hud_widgets_init(void);
extern void mp_hud_gui_init_us(void);
extern void mp_gui_setup_us(void);
extern void rumble_clear_all(void);
extern void fade_to_black_mp_us(s32);
extern void moby_update_step(void);
extern void mp_round_init_us(void);
extern void music_play_random_mp(s32, s32, s32);
extern void music_Pause(s32);
extern void sound_after_pump_stub_us(void);
extern void game_mode_apply_pending_mp(void);
extern void stream_resume_us(void);
extern void screen_copy_regions_process_mp(void);
extern void display_list_send(void);
extern void packet_buffer_swap_us(void);
extern void gfx_queue_second_draw_env_us(void);
extern void gfx_queue_display_copy_us(s32);
extern void gfx_put_draw_env_mp(void);
extern s32 sound_pump_us(void);
extern void pads_update_all(void);
extern void net_service_voice_io_us(void);
extern void mp_gameplay_update_us(void);
extern void draw_frame_layers_100ff(void);
extern void split_screen_loop_mp(void);
extern void weapon_upgrade_frame_mp(void);
extern void upgrade_backdrop_draw(void);
extern void draw_frame_layers_50(void);
extern s32 game_mode_stacked(void);
extern s32 func_00195AE8(void);
extern void card_screen_update_us(void);
extern void mp_net_setup_update_us(void);
extern void func_L01_0047C810_00574F88(void);
extern void func_L39_00679F08_00574F88(void);
extern void sound_update_mp_us(void);
extern void mp_menu_update_step_us(void);
extern void game_mode_7_update(void);
extern void draw_frame_blacked_out(void);
extern s32 camera_match_start_is_done_mp_us(s32);
extern s32 game_mode_push_mp(s32, s32, s32, s32, s32);
extern void camera_match_start_fade_out_mp_us(void);
extern void net_attach_player_us(void *);
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);
extern s32 timer_tick_us(void *);
extern void message_show(s32, s32, s32);
extern void hud_gui_run_frame_hooks_mp(void);
extern void mp_frame_counters_update_us(void);
extern void camera_update_all_mp(void);
extern void mp_movie_mode_update_us(void);
extern void mp_cutscene_update_us(void);
extern void draw_frame_layers_7f_cleared(void);
extern void letterbox_bars_draw_mp_us(void);
extern void overlay_update_mp_us(void);
extern void overlay_screen_draw_frame(void);
extern void func_L01_0047C5A8_00574F88(void);
extern void func_L01_0047C620_00574F88(void);
extern void game_mode_cooldown_tick(void);
extern void rumble_slots_mix_us(void);
extern void memcard_l39_update_us(void);
extern void save_l39_screen_update_us(void);
extern void memcard_icon_draw_mp_us(void);
extern void packet_wait_flags_us(s32);
extern void frame_end_vsync_mp_us(void);
extern void mp_frame_counter_tick_us(void);
extern void frame_end_vsync_cutscene_mp_us(void);
extern s32 mp_sce_gs_sync_v_us(s32);
extern void set_display_registers_us(void);
extern void packet_buffers_reset_us(void);
extern void video_mode_apply_mp_us(void);
extern void setup_fs_aa_buffer(s32, s32, s32, s32, s32, s32);
extern void screen_effects_init_us(void);
extern void mp_net_handlers_reset_us(void);
extern void level_change_load_us(void);

/* The level's main loop: sets up the level and its starting game mode, then each frame reads
   input, updates and draws according to the current mode until an exit is requested, and tears
   down afterwards. Mode 17 (probably the multiplayer wait before spawning) counts ready players
   and sends network messages. */
void level_main_loop_mp_us(void) {
    s32 saved;
    s32 i;
    s32 a, b, c;
    s32 j;
    s32 cnt;
    s32 n;
    s32 ok;
    struct MpMatchSettings *p;
    SpawnReadyMessage ev;
    s32 old;
    struct MpMatchSettings *np;
    struct MpMatchSettings *r;
    s32 *level = &current_level_mp_us;

    level_bss_clear();
    if (*level != 0x27 && mp_level_has_class_106a()) {
        mp_level_init_us();
    }
    if (current_level_mp_us == 0x27) {
        mp_pending_game_mode_us = 0xC;
        D_L39_002412A8 = 0;
        previous_game_mode_mp_us = 0;
        if (mp_profiles_start_state_us != 4 && mp_profiles_start_state_us != 6 && mp_profiles_start_state_us != 3 && mp_profiles_start_state_us != 5 &&
            mp_profiles_start_state_us != 9) {
            mp_profiles_start_state_us = 0;
        }
    } else {
        D_L39_002412A8 = 0x11;
        previous_game_mode_mp_us = 0x11;
        mp_pending_game_mode_us = 0x11;
    }
    mp_menu_frame_count_l39_us = 0;
    level_state_reset_mp();
    level_load_resources_us(1, 0);
    hud_widgets_init();
    mp_hud_gui_init_us();
    mp_gui_setup_us();
    rumble_clear_all();
    if (mp_transition_state_us.timer != 0) {
        fade_to_black_mp_us(10);
        mp_transition_state_us.timer = 0;
    }
    moby_update_step();
    mp_transition_state_us.unk_2A = 1;
    if (mp_transition_state_us.unk_28 != 0) {
        mp_transition_state_us.unk_28 = 0;
    }
    if (mp_level_has_class_106a() && current_level_mp_us != 0x27) {
        mp_round_init_us();
        D_L39_002412A8 = 0x11;
    }
    fade_to_black_mp_us(4);
    mp_menu_frame_count_us = 0;
    if (current_level_mp_us == 0x27) {
#ifdef VERSION_ASIA
        if (mp_menu_entry_mode_us != 3) {
            if (mp_menu_entry_mode_us != 4) {
                music_play_random_mp(0, 0, 0x400);
            }
        }
#else
        music_play_random_mp(0, 0, 0x400);
#endif
    } else {
        music_play_random_mp(4, 0xD, 0x400);
    }
    music_Pause(0);
    sound_after_pump_stub_us();
    game_mode_apply_pending_mp();
    stream_resume_us();

    while (level_exit_requested_mp_us == 0) {
        frame_clock_mp_us += (*(volatile u32 *)0x10000800);
        (*(volatile u32 *)0x10000800) = 0;
        D_L39_0024BC50_00574F88 = 0;
        saved = D_L39_002412A8;
        screen_copy_regions_process_mp();
        display_list_send();
        packet_buffer_swap_us();
        gfx_queue_second_draw_env_us();
        switch (D_L39_002412A8) {
        case 0:
        case 2:
            gfx_queue_display_copy_us(1);
            break;
        default:
            gfx_queue_display_copy_us(1);
            break;
        }
        gfx_put_draw_env_mp();
        sound_pump_us();
        if (applied_video_mode_set_mp_us == 0) {
            applied_video_mode_set_mp_us = 1;
            applied_video_mode_mp_us = video_mode_flag_mp_us;
        }
        switch (D_L39_002412A8) {
        case -1:
        case 0:
            switch (mp_last_local_player_index_us) {
            case 0:
                D_001D5A0C_sda_00574F88 = 0;
                D_001D5A08_sda_00574F88 = 0;
                pads_update_all();
                net_service_voice_io_us();
                mp_gameplay_update_us();
                net_service_voice_io_us();
                if (D_001D6330_sda_00574F88 == 1) {
                    frame_clock_mp_us += (*(volatile u32 *)0x10000800);
                    (*(volatile u32 *)0x10000800) = 0;
                    pads_update_all();
                    mp_gameplay_update_us();
                    net_service_voice_io_us();
                }
                draw_frame_layers_100ff();
                net_service_voice_io_us();
                break;
            case 1:
            case 2:
            case 3:
                split_screen_loop_mp();
                break;
            }
            break;
        case 8:
            pads_update_all();
            weapon_upgrade_frame_mp();
            upgrade_backdrop_draw();
            break;
        case 14:
            pads_update_all();
            mp_gameplay_update_us();
            draw_frame_layers_50();
            break;
        case 18:
            if (game_mode_stacked() == 0xC) {
                func_00195AE8();
            }
            card_screen_update_us();
            break;
        case 11:
            pads_update_all();
            mp_net_setup_update_us();
            func_L39_00679F08_00574F88();
            sound_update_mp_us();
            break;
        case 10:
            pads_update_all();
            func_L01_0047C810_00574F88();
            func_L39_00679F08_00574F88();
            sound_update_mp_us();
            break;
        case 12:
            pads_update_all();
            mp_menu_update_step_us();
            if (level_exit_requested_mp_us == 0) {
                func_L39_00679F08_00574F88();
            }
            break;
        case 7:
            pads_update_all();
            game_mode_7_update();
            draw_frame_blacked_out();
            break;
        case 17:
            net_service_voice_io_us();
            ok = 0;
            func_00195AE8();
            if (mp_network_state_us.offline != 0 && camera_match_start_is_done_mp_us(1)) {
                if (D_001D6340_sda_00574F88 != 0) {
                    if (camera_match_start_is_done_mp_us(0)) {
                        D_001D633C_sda_00574F88 = 0x1518;
                        game_mode_push_mp(0, 2, 0, 0, 0);
                        break;
                    }
                } else {
                    camera_match_start_fade_out_mp_us();
                    D_001D6340_sda_00574F88 = 1;
                }
            } else if (mp_network_state_us.host != 0) {
                if (mp_match_settings_ptr_us->slot_states[0] != 8) {
                    p = mp_match_settings_ptr_us;
                    n = 0;
                    for (a = 1; a < 8; a++) {
                        if (p->clients[a] != mp_network_state_us.client && p->clients[a] != -1 && p->slot_states[a] == 8) {
                            n++;
                        }
                    }
                    ok = n == mp_match_settings_ptr_us->player_count - *mp_local_player_count_us;
                }
            }
            for (i = 0; i < 8; i++) {
                struct NetPlayers *q = &net_players_us[i];
                if (q->active != 0 && q->attached == 0 && q->local == 0) {
                    net_attach_player_us(q);
                }
            }
            if (camera_match_start_is_done_mp_us(1) &&
                ((mp_network_state_us.host == 0 && D_001D6338_sda_00574F88 == 0) || ok)) {
                np = mp_match_settings_ptr_us;
                cnt = 0;
                for (b = 0; b < 8; b++) {
                    if (mp_player_objects_us[b] != 0) {
                        cnt++;
                    }
                }
                if (cnt == np->player_count) {
                    D_001D6338_sda_00574F88 = 1;
                    if (mp_network_state_us.host != 0) {
                        np->time = mp_network_state_us.time + 0x226;
                        for (c = 0; c < 8; c++) {
                            if (mp_match_settings_ptr_us->clients[c] == mp_network_state_us.client) {
                                mp_match_settings_ptr_us->slot_states[c] = 8;
                            }
                        }
                    }
                    for (i = 0; i < mp_network_state_us.local_count; i++) {
                        ev.unk_06 = 8;
                        ev.i = i;
                        if (mp_network_state_us.offline == 0) {
                            dme_send_app_us(mp_network_state_us.reliable | 0x40, mp_network_state_us.connection, mp_network_state_us.host_client, D_001D4F30_sda_00574F88, 0x20, &ev);
                        }
                    }
                }
            }
            if (timer_tick_us(&D_001D633C_sda_00574F88)) {
                mp_match_settings_ptr_us->slot_states[0] = 8;
                mp_match_settings_ptr_us->time = mp_network_state_us.time;
                D_001D633C_sda_00574F88 = 0x1518;
            }
            if (camera_match_start_is_done_mp_us(1)) {
                r = mp_match_settings_ptr_us;
                if (r->slot_states[0] == 8 &&
                    (mp_network_state_us.time >= r->time || mp_network_state_us.time + 0x258 < r->time)) {
                    if (D_001D6340_sda_00574F88 != 0) {
                        if (camera_match_start_is_done_mp_us(0)) {
                            D_001D6338_sda_00574F88 = 0;
                            D_001D633C_sda_00574F88 = 0x1518;
                            game_mode_push_mp(0, 2, 0, 0, 0);
                            for (j = 0; j < *mp_local_player_count_us; j++) {
                                mp_game_cameras_us[j].reset_timer = 2;
                            }
                        }
                    } else {
                        camera_match_start_fade_out_mp_us();
                        D_001D6340_sda_00574F88 = 1;
                    }
                }
            }
            old = *mp_local_player_count_us;
            *mp_local_player_count_us = 1;
            if (mp_menu_frame_count_l39_us >= 0x1F5) {
                message_show(0x1DB2, 2, 0);
            }
            hud_gui_run_frame_hooks_mp();
            mp_frame_counters_update_us();
            camera_update_all_mp();
            draw_frame_layers_100ff();
            *mp_local_player_count_us = old;
            break;
        case 1:
            mp_movie_mode_update_us();
            break;
        case 2:
            pads_update_all();
            mp_cutscene_update_us();
            draw_frame_layers_7f_cleared();
            letterbox_bars_draw_mp_us();
            break;
        case 4:
            if (game_mode_stacked() == 0xC || game_mode_stacked() == 0x12) {
                func_00195AE8();
            }
            pads_update_all();
            overlay_update_mp_us();
            overlay_screen_draw_frame();
            break;
        case 3:
        case 5:
        case 6:
        case 16:
            pads_update_all();
            break;
        case 9:
            pads_update_all();
            func_L01_0047C5A8_00574F88();
            func_L01_0047C620_00574F88();
            break;
        case -2:
        case 19:
        default:
            break;
        }
        mp_menu_frame_count_l39_us = mp_menu_frame_count_l39_us + 1;
        game_mode_cooldown_tick();
        if (D_L39_002412A8 == 0) {
            rumble_slots_mix_us();
        }
        memcard_l39_update_us();
        save_l39_screen_update_us();
        memcard_icon_draw_mp_us();
        packet_wait_flags_us(1);
        frame_time_fraction_mp_us = (f32)(*(volatile u32 *)0x10000800) / (mp_player_settings_us[0] != 0 ? 11520.0f : 9600.0f);
        if (D_L39_0024BC50_00574F88 == 0) {
            if (D_L39_002412A8 == 0) {
                frame_end_vsync_mp_us();
                mp_frame_counter_tick_us();
            } else if (D_L39_002412A8 == 2) {
                frame_end_vsync_cutscene_mp_us();
                mp_frame_counter_tick_us();
            } else {
                mp_sce_gs_sync_v_us(0);
                D_001D6330_sda_00574F88 = 0;
                D_001D6334_sda_00574F88 = 0;
                mp_menu_frame_count_us = mp_menu_frame_count_us + 1;
                mp_frame_counter_tick_us();
            }
            if (D_L39_002412A8 != 3) {
                D_001D729E_sda_00574F88 = 0;
            }
        }
        set_display_registers_us();
        game_mode_apply_pending_mp();
        if (D_L39_002412A8 != saved) {
            mp_menu_frame_count_l39_us = 0;
        }
        if (D_L39_0024BC50_00574F88 != 0) {
            packet_buffers_reset_us();
        }
        if (applied_video_mode_mp_us != video_mode_flag_mp_us) {
            applied_video_mode_mp_us = video_mode_flag_mp_us;
            video_mode_apply_mp_us();
            if (video_mode_flag_mp_us != 0) {
                setup_fs_aa_buffer(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
            } else {
                setup_fs_aa_buffer(0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
            }
            screen_effects_init_us();
        }
    }
    if (requested_level_mp_us != current_level_mp_us) {
        D_001A4854[0] = *(u8 *)&current_level_mp_us;
    }
    if (current_level_mp_us != 0x27 && mp_level_has_class_106a()) {
        mp_net_handlers_reset_us();
    }
    level_change_load_us();
}
/* localdecomp:end func_L39_00574F88 */
