#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "names/variants/levels/shared/gameplay/level_main_loop_mp.h"

/* localdecomp:start func_L39_00575CC8 */
typedef struct { u8 p0[0x28]; s16 h28; s16 h2A; s16 h2C; } TransitionStart;
typedef struct {
    u8 p0[4]; s32 f4; s32 f8; s32 fC; u8 p10[0x118]; s32 f128; u8 p12C[0x3C];
    u8 b168; u8 p169[3]; s32 f16C; s32 f170; u8 p174[0x660]; u8 b7D4;
} NetStartState;
typedef struct {
    u8 p0[0xE0]; s16 a[8]; s16 b[8]; u8 p100[0x70]; s32 f170; u8 p174[4]; s32 f178;
} MatchStartSettings;
typedef struct { u8 p0[0x1A0]; s16 h1A0; s16 h1A2; u8 p1A4[2]; s16 h1A6; u8 p1A8[0xC70 - 0x1A8]; } NetPlayerSlot;
typedef struct { u8 p0[0x458]; s32 f458; u8 p45C[4]; } GameCameraSlot;
typedef struct { s32 i; u8 p4[2]; u8 b6; u8 p7[0x19]; } SpawnReadyMessage;

__asm__(".extern D_001D5A0C_sda, 4");
__asm__(".extern D_001D5A08_sda, 4");
__asm__(".extern D_L39_0024BB40, 4");
__asm__(".extern D_L39_0024B804, 4");
__asm__(".extern D_L39_0024B800, 4");
__asm__(".extern D_001D6330_sda, 4");
__asm__(".extern D_001D6334_sda, 4");
__asm__(".extern D_001D6340_sda, 1");
__asm__(".extern D_001D633C_sda, 4");
__asm__(".extern D_001D6338_sda, 1");
__asm__(".extern D_001D4F30_sda, 4");
__asm__(".extern D_001D729E_sda, 1");
extern s32 current_level_mp;
extern s32 mp_menu_entry_mode;
extern s32 mp_pending_game_mode;
extern s32 mp_current_mode;
extern s32 previous_game_mode_mp;
extern s32 mp_menu_frame_count_l39;
extern s32 mp_last_local_player_index;
extern s32 level_exit_requested;
extern s32 frame_present_skip_mp;
extern s32 mp_menu_frame_count;
extern s32 video_mode_flag_mp;
extern s32 *mp_local_player_count;
extern MatchStartSettings *mp_match_settings_ptr;
extern unsigned long frame_clock_mp;
extern GameCameraSlot mp_game_cameras[];
extern f32 frame_time_fraction_mp;
__asm__(".extern D_L39_0024BB48, 4");
extern s32 frame_step_count_mp;
extern s32 D_001D5A08_sda;
extern s32 requested_level_mp;
extern s32 applied_video_mode_set_mp;
extern s32 applied_video_mode_mp;
extern s32 D_001D6330_sda;
extern s32 D_001D6334_sda;
extern u8 D_001D6340_sda;
extern s32 D_001D633C_sda;
extern u8 D_001D6338_sda;
extern s32 mp_slot_update_channel;
extern s8 D_001D729E_sda;
extern TransitionStart mp_transition_state;
extern NetStartState mp_network_state;
extern NetPlayerSlot net_players[8];
extern u8 D_001A46D4[];
extern s32 mp_player_settings[];
extern s32 mp_player_objects[8] __attribute__((section(".sdata")));

extern void level_bss_clear(void);
extern s32 func_L39_00577818(void);
extern void mp_level_init(void);
extern void level_state_reset_mp(void);
extern void level_load_resources(s32, s32);
extern void hud_widgets_init(void);
extern void hud_gui_create_mp(void);
extern void mp_gui_setup(void);
extern void rumble_clear_all(void);
extern void fade_to_black_mp(s32);
extern void moby_update_step(void);
extern void mp_round_init(void);
extern void music_play_random_mp(s32, s32, s32);
extern void music_Pause(s32);
extern void sound_after_pump_stub(void);
extern void game_mode_apply_pending_mp(void);
extern void stream_resume(void);
extern void screen_copy_regions_process_mp(void);
extern void display_list_send(void);
extern void packet_buffer_swap(void);
extern void gfx_queue_second_draw_env(void);
extern void gfx_queue_display_copy(s32);
extern void gfx_put_draw_env_mp(void);
extern s32 sound_pump(void);
extern void pads_update_all(void);
extern void net_service_voice_io(void);
extern void mp_gameplay_update(void);
extern void func_L01_00403B68(void);
extern void split_screen_loop_mp(void);
extern void weapon_upgrade_frame_mp(void);
extern void upgrade_backdrop_draw(void);
extern void func_L01_00403B90(void);
extern s32 game_mode_stacked(void);
extern s32 net_update(void);
extern void card_screen_update(void);
extern void mp_net_setup_update(void);
extern void pause_menu_save_prompt_update(void);
extern void mp_menu_draw_step(void);
extern void sound_update_mp(void);
extern void mp_menu_update_step(void);
extern void game_mode_7_update(void);
extern void draw_frame_blacked_out(void);
extern s32 camera_match_start_is_done_mp(s32);
extern s32 game_mode_push_mp(s32, s32, s32, s32, s32);
extern void camera_match_start_fade_out_mp(void);
extern void net_attach_player(void *);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern s32 timer_tick(void *);
extern void message_show(s32, s32, s32);
extern void hud_gui_run_frame_hooks_mp(void);
extern void mp_frame_counters_update(void);
extern void camera_update_all_mp(void);
extern void mp_movie_mode_update(void);
extern void mp_cutscene_update(void);
extern void func_L01_00403BB8(void);
extern void letterbox_bars_draw_mp(void);
extern void overlay_update_mp(void);
extern void overlay_screen_draw_frame(void);
extern void pause_menu_main_draw(void);
extern void pause_menu_main_screen_init(void);
extern void game_mode_cooldown_tick(void);
extern void pad_rumble_update_mp(void);
extern void memcard_l39_update(void);
extern void save_l39_screen_update(void);
extern void memcard_icon_draw_mp(void);
extern void packet_wait_flags(s32);
extern void frame_end_vsync_mp(void);
extern void mp_frame_counter_tick(void);
extern void frame_end_vsync_cutscene_mp(void);
extern s32 mp_sce_gs_sync_v(s32);
extern void set_display_registers(void);
extern void packet_buffers_reset(void);
extern void video_mode_apply_mp(void);
extern void func_L39_00597230(s32, s32, s32, s32, s32, s32);
extern void screen_effects_init(void);
extern void mp_level_shutdown(void);
extern void level_change_load(void);

/* The level's main loop: sets up the level and its starting game mode, then each frame reads
   input, updates and draws according to the current mode until an exit is requested, and tears
   down afterwards. Mode 17 (probably the multiplayer wait before spawning) counts ready players
   and sends network messages. */
void level_main_loop_mp(void) {
    s32 previous_mode;
    s32 i;
    s32 a, b, c;
    s32 j;
    s32 cnt;
    s32 n;
    s32 everyone_ready;
    MatchStartSettings *p;
    SpawnReadyMessage message;
    s32 local_player_count;
    MatchStartSettings *np;
    MatchStartSettings *r;
    s32 *level_id = &current_level_mp;

    level_bss_clear();
    if (*level_id != 0x27 && func_L39_00577818()) {
        mp_level_init();
    }
    if (current_level_mp == 0x27) {
        mp_pending_game_mode = 0xC;
        mp_current_mode = 0;
        previous_game_mode_mp = 0;
        if (mp_menu_entry_mode != 4 && mp_menu_entry_mode != 6 && mp_menu_entry_mode != 3 && mp_menu_entry_mode != 5 &&
            mp_menu_entry_mode != 9) {
            mp_menu_entry_mode = 0;
        }
    } else {
        mp_current_mode = 0x11;
        previous_game_mode_mp = 0x11;
        mp_pending_game_mode = 0x11;
    }
    mp_menu_frame_count_l39 = 0;
    level_state_reset_mp();
    level_load_resources(1, 0);
    hud_widgets_init();
    hud_gui_create_mp();
    mp_gui_setup();
    rumble_clear_all();
    if (mp_transition_state.h2C != 0) {
        fade_to_black_mp(8);
        mp_transition_state.h2C = 0;
    }
    moby_update_step();
    mp_transition_state.h2A = 1;
    if (mp_transition_state.h28 != 0) {
        mp_transition_state.h28 = 0;
    }
    if (func_L39_00577818() && current_level_mp != 0x27) {
        mp_round_init();
        mp_current_mode = 0x11;
    }
    fade_to_black_mp(4);
    mp_menu_frame_count = 0;
    if (current_level_mp == 0x27) {
        music_play_random_mp(0, 0, 0x400);
    } else {
        music_play_random_mp(4, 0xD, 0x400);
    }
    music_Pause(0);
    sound_after_pump_stub();
    game_mode_apply_pending_mp();
    stream_resume();

    while (level_exit_requested == 0) {
        /* Adds the hardware timer's count to the running time and restarts the timer. */
        frame_clock_mp += (*(volatile u32 *)0x10000800);
        (*(volatile u32 *)0x10000800) = 0;
        frame_present_skip_mp = 0;
        previous_mode = mp_current_mode;
        screen_copy_regions_process_mp();
        display_list_send();
        packet_buffer_swap();
        gfx_queue_second_draw_env();
        switch (mp_current_mode) {
        case 0:
        case 2:
            gfx_queue_display_copy(1);
            break;
        default:
            gfx_queue_display_copy(1);
            break;
        }
        gfx_put_draw_env_mp();
        sound_pump();
        if (applied_video_mode_set_mp == 0) {
            applied_video_mode_set_mp = 1;
            applied_video_mode_mp = video_mode_flag_mp;
        }
        switch (mp_current_mode) {
        case -1:
        case 0:
            switch (mp_last_local_player_index) {
            case 0:
                frame_step_count_mp = 0;
                D_001D5A08_sda = 0;
                pads_update_all();
                net_service_voice_io();
                mp_gameplay_update();
                net_service_voice_io();
                if (D_001D6330_sda == 1) {
                    frame_clock_mp += (*(volatile u32 *)0x10000800);
                    (*(volatile u32 *)0x10000800) = 0;
                    pads_update_all();
                    mp_gameplay_update();
                    net_service_voice_io();
                }
                func_L01_00403B68();
                net_service_voice_io();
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
            mp_gameplay_update();
            func_L01_00403B90();
            break;
        case 18:
            if (game_mode_stacked() == 0xC) {
                net_update();
            }
            card_screen_update();
            break;
        case 11:
            pads_update_all();
            mp_net_setup_update();
            mp_menu_draw_step();
            sound_update_mp();
            break;
        case 10:
            pads_update_all();
            pause_menu_save_prompt_update();
            mp_menu_draw_step();
            sound_update_mp();
            break;
        case 12:
            pads_update_all();
            mp_menu_update_step();
            if (level_exit_requested == 0) {
                mp_menu_draw_step();
            }
            break;
        case 7:
            pads_update_all();
            game_mode_7_update();
            draw_frame_blacked_out();
            break;
        case 17:
            net_service_voice_io();
            everyone_ready = 0;
            net_update();
            if (mp_network_state.f170 != 0 && camera_match_start_is_done_mp(1)) {
                if (D_001D6340_sda != 0) {
                    if (camera_match_start_is_done_mp(0)) {
                        D_001D633C_sda = 0x1518;
                        game_mode_push_mp(0, 2, 0, 0, 0);
                        break;
                    }
                } else {
                    camera_match_start_fade_out_mp();
                    D_001D6340_sda = 1;
                }
            } else if (mp_network_state.b168 != 0) {
                if (mp_match_settings_ptr->b[0] != 8) {
                    p = mp_match_settings_ptr;
                    n = 0;
                    for (a = 1; a < 8; a++) {
                        if (p->a[a] != mp_network_state.f8 && p->a[a] != -1 && p->b[a] == 8) {
                            n++;
                        }
                    }
                    everyone_ready = n == mp_match_settings_ptr->f178 - *mp_local_player_count;
                }
            }
            for (i = 0; i < 8; i++) {
                NetPlayerSlot *q = &net_players[i];
                if (q->h1A2 != 0 && q->h1A6 == 0 && q->h1A0 == 0) {
                    net_attach_player(q);
                }
            }
            if (camera_match_start_is_done_mp(1) &&
                ((mp_network_state.b168 == 0 && D_001D6338_sda == 0) || everyone_ready)) {
                np = mp_match_settings_ptr;
                cnt = 0;
                for (b = 0; b < 8; b++) {
                    if (mp_player_objects[b] != 0) {
                        cnt++;
                    }
                }
                if (cnt == np->f178) {
                    D_001D6338_sda = 1;
                    if (mp_network_state.b168 != 0) {
                        np->f170 = mp_network_state.f128 + 0x226;
                        for (c = 0; c < 8; c++) {
                            if (mp_match_settings_ptr->a[c] == mp_network_state.f8) {
                                mp_match_settings_ptr->b[c] = 8;
                            }
                        }
                    }
                    for (i = 0; i < mp_network_state.fC; i++) {
                        message.b6 = 8;
                        message.i = i;
                        if (mp_network_state.f170 == 0) {
                            dme_send_app(mp_network_state.b7D4 | 0x40, mp_network_state.f4, mp_network_state.f16C, mp_slot_update_channel, 0x20, &message);
                        }
                    }
                }
            }
            if (timer_tick(&D_001D633C_sda)) {
                mp_match_settings_ptr->b[0] = 8;
                mp_match_settings_ptr->f170 = mp_network_state.f128;
                D_001D633C_sda = 0x1518;
            }
            if (camera_match_start_is_done_mp(1)) {
                r = mp_match_settings_ptr;
                if (r->b[0] == 8 &&
                    (mp_network_state.f128 >= r->f170 || mp_network_state.f128 + 0x258 < r->f170)) {
                    if (D_001D6340_sda != 0) {
                        if (camera_match_start_is_done_mp(0)) {
                            D_001D6338_sda = 0;
                            D_001D633C_sda = 0x1518;
                            game_mode_push_mp(0, 2, 0, 0, 0);
                            for (j = 0; j < *mp_local_player_count; j++) {
                                mp_game_cameras[j].f458 = 2;
                            }
                        }
                    } else {
                        camera_match_start_fade_out_mp();
                        D_001D6340_sda = 1;
                    }
                }
            }
            local_player_count = *mp_local_player_count;
            *mp_local_player_count = 1;
            if (mp_menu_frame_count_l39 >= 0x1A2) {
                message_show(0x1DB2, 2, 0);
            }
            hud_gui_run_frame_hooks_mp();
            mp_frame_counters_update();
            camera_update_all_mp();
            func_L01_00403B68();
            *mp_local_player_count = local_player_count;
            break;
        case 1:
            mp_movie_mode_update();
            break;
        case 2:
            pads_update_all();
            mp_cutscene_update();
            func_L01_00403BB8();
            letterbox_bars_draw_mp();
            break;
        case 4:
            if (game_mode_stacked() == 0xC || game_mode_stacked() == 0x12) {
                net_update();
            }
            pads_update_all();
            overlay_update_mp();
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
            pause_menu_main_draw();
            pause_menu_main_screen_init();
            break;
        case -2:
        case 19:
        default:
            break;
        }
        mp_menu_frame_count_l39 = mp_menu_frame_count_l39 + 1;
        game_mode_cooldown_tick();
        if (mp_current_mode == 0) {
            pad_rumble_update_mp();
        }
        memcard_l39_update();
        save_l39_screen_update();
        memcard_icon_draw_mp();
        packet_wait_flags(1);
        frame_time_fraction_mp = (f32)(*(volatile u32 *)0x10000800) / (mp_player_settings[0] != 0 ? 11520.0f : 9600.0f);
        if (frame_present_skip_mp == 0) {
            if (mp_current_mode == 0) {
                frame_end_vsync_mp();
                mp_frame_counter_tick();
            } else if (mp_current_mode == 2) {
                frame_end_vsync_cutscene_mp();
                mp_frame_counter_tick();
            } else {
                mp_sce_gs_sync_v(0);
                D_001D6330_sda = 0;
                D_001D6334_sda = 0;
                mp_menu_frame_count = mp_menu_frame_count + 1;
                mp_frame_counter_tick();
            }
            if (mp_current_mode != 3) {
                D_001D729E_sda = 0;
            }
        }
        set_display_registers();
        game_mode_apply_pending_mp();
        if (mp_current_mode != previous_mode) {
            mp_menu_frame_count_l39 = 0;
        }
        if (frame_present_skip_mp != 0) {
            packet_buffers_reset();
        }
        if (applied_video_mode_mp != video_mode_flag_mp) {
            applied_video_mode_mp = video_mode_flag_mp;
            video_mode_apply_mp();
            if (video_mode_flag_mp != 0) {
                func_L39_00597230(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
            } else {
                func_L39_00597230(0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
            }
            screen_effects_init();
        }
    }
    if (requested_level_mp != current_level_mp) {
        D_001A46D4[0] = *(u8 *)&current_level_mp;
    }
    if (current_level_mp != 0x27 && func_L39_00577818()) {
        mp_level_shutdown();
    }
    level_change_load();
}
/* localdecomp:end func_L39_00575CC8 */
