#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00575CC8 (src/levels/shared/L39_00575CC8.c) */
/* localdecomp:start func_L39_00574F88 */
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
extern MatchStartSettings *mp_match_settings_ptr_us;
extern unsigned long frame_clock_mp_us;
extern GameCameraSlot mp_game_cameras_us[];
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
extern TransitionStart mp_transition_state_us;
extern NetStartState mp_network_state_us;
extern NetPlayerSlot net_players_us[8];
extern u8 D_001A4854[];
extern s32 mp_player_settings_us[];
extern s32 mp_player_objects_us[8] __attribute__((section(".sdata")));

extern void level_bss_clear(void);
extern s32 func_L39_00576AD8(void);
extern void mp_level_init_us(void);
extern void level_state_reset_mp(void);
extern void level_load_resources(s32, s32);
extern void hud_widgets_init(void);
extern void mp_hud_gui_init_us(void);
extern void mp_gui_setup_us(void);
extern void rumble_clear_all(void);
extern void fade_to_black_mp(s32);
extern void moby_update_step(void);
extern void mp_round_init_us(void);
extern void music_play_random_mp(s32, s32, s32);
extern void music_Pause(s32);
extern void func_00194758(void);
extern void game_mode_apply_pending_mp(void);
extern void func_0039CC78(void);
extern void screen_copy_regions_process_mp(void);
extern void display_list_send(void);
extern void func_003A3C00(void);
extern void func_0038DB98(void);
extern void func_0038DF10(s32);
extern void gfx_put_draw_env_mp(void);
extern s32 func_00193680(void);
extern void pads_update_all(void);
extern void func_0019C288(void);
extern void mp_gameplay_update_us(void);
extern void func_L01_004017F8(void);
extern void split_screen_loop_mp(void);
extern void weapon_upgrade_frame_mp(void);
extern void upgrade_backdrop_draw(void);
extern void func_L01_00401820(void);
extern s32 game_mode_stacked(void);
extern s32 func_00195AE8(void);
extern void func_003AE368(void);
extern void mp_net_setup_update(void);
extern void func_L01_0047C810_00574F88(void);
extern void func_L39_00679F08_00574F88(void);
extern void func_L39_005EF018(void);
extern void mp_menu_update_step_us(void);
extern void game_mode_7_update(void);
extern void draw_frame_blacked_out(void);
extern s32 camera_match_start_is_done_mp_us(s32);
extern s32 game_mode_push_mp(s32, s32, s32, s32, s32);
extern void camera_match_start_fade_out_mp_us(void);
extern void func_001999B8(void *);
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);
extern s32 func_00388398(void *);
extern void message_show(s32, s32, s32);
extern void hud_gui_run_frame_hooks_mp(void);
extern void mp_frame_counters_update_us(void);
extern void camera_update_all_mp(void);
extern void mp_movie_mode_update_us(void);
extern void func_L39_005F9EF0(void);
extern void func_L01_00401848(void);
extern void letterbox_bars_draw_mp(void);
extern void overlay_update_mp(void);
extern void overlay_screen_draw_frame(void);
extern void func_L01_0047C5A8_00574F88(void);
extern void func_L01_0047C620_00574F88(void);
extern void game_mode_cooldown_tick(void);
extern void func_L39_00577308(void);
extern void memcard_l39_update(void);
extern void save_l39_screen_update(void);
extern void memcard_icon_draw_mp(void);
extern void func_003A3DA0(s32);
extern void frame_end_vsync_mp_us(void);
extern void func_L39_005D3E98(void);
extern void frame_end_vsync_cutscene_mp_us(void);
extern s32 func_00139E08(s32);
extern void func_00383A90(void);
extern void func_003A3BB8(void);
extern void video_mode_apply_mp_us(void);
extern void func_L39_00595F80(s32, s32, s32, s32, s32, s32);
extern void func_003D3DC8(void);
extern void func_L39_00619C88(void);
extern void func_L39_005F1758(void);

void level_main_loop_mp(void) {
    s32 saved;
    s32 i;
    s32 a, b, c;
    s32 j;
    s32 cnt;
    s32 n;
    s32 ok;
    MatchStartSettings *p;
    SpawnReadyMessage ev;
    s32 old;
    MatchStartSettings *np;
    MatchStartSettings *r;
    s32 *level = &current_level_mp_us;

    level_bss_clear();
    if (*level != 0x27 && func_L39_00576AD8()) {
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
    level_load_resources(1, 0);
    hud_widgets_init();
    mp_hud_gui_init_us();
    mp_gui_setup_us();
    rumble_clear_all();
    if (mp_transition_state_us.h2C != 0) {
        fade_to_black_mp(10);
        mp_transition_state_us.h2C = 0;
    }
    moby_update_step();
    mp_transition_state_us.h2A = 1;
    if (mp_transition_state_us.h28 != 0) {
        mp_transition_state_us.h28 = 0;
    }
    if (func_L39_00576AD8() && current_level_mp_us != 0x27) {
        mp_round_init_us();
        D_L39_002412A8 = 0x11;
    }
    fade_to_black_mp(4);
    mp_menu_frame_count_us = 0;
    if (current_level_mp_us == 0x27) {
        music_play_random_mp(0, 0, 0x400);
    } else {
        music_play_random_mp(4, 0xD, 0x400);
    }
    music_Pause(0);
    func_00194758();
    game_mode_apply_pending_mp();
    func_0039CC78();

    while (level_exit_requested_mp_us == 0) {
        frame_clock_mp_us += (*(volatile u32 *)0x10000800);
        (*(volatile u32 *)0x10000800) = 0;
        D_L39_0024BC50_00574F88 = 0;
        saved = D_L39_002412A8;
        screen_copy_regions_process_mp();
        display_list_send();
        func_003A3C00();
        func_0038DB98();
        switch (D_L39_002412A8) {
        case 0:
        case 2:
            func_0038DF10(1);
            break;
        default:
            func_0038DF10(1);
            break;
        }
        gfx_put_draw_env_mp();
        func_00193680();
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
                func_0019C288();
                mp_gameplay_update_us();
                func_0019C288();
                if (D_001D6330_sda_00574F88 == 1) {
                    frame_clock_mp_us += (*(volatile u32 *)0x10000800);
                    (*(volatile u32 *)0x10000800) = 0;
                    pads_update_all();
                    mp_gameplay_update_us();
                    func_0019C288();
                }
                func_L01_004017F8();
                func_0019C288();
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
            func_L01_00401820();
            break;
        case 18:
            if (game_mode_stacked() == 0xC) {
                func_00195AE8();
            }
            func_003AE368();
            break;
        case 11:
            pads_update_all();
            mp_net_setup_update();
            func_L39_00679F08_00574F88();
            func_L39_005EF018();
            break;
        case 10:
            pads_update_all();
            func_L01_0047C810_00574F88();
            func_L39_00679F08_00574F88();
            func_L39_005EF018();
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
            func_0019C288();
            ok = 0;
            func_00195AE8();
            if (mp_network_state_us.f170 != 0 && camera_match_start_is_done_mp_us(1)) {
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
            } else if (mp_network_state_us.b168 != 0) {
                if (mp_match_settings_ptr_us->b[0] != 8) {
                    p = mp_match_settings_ptr_us;
                    n = 0;
                    for (a = 1; a < 8; a++) {
                        if (p->a[a] != mp_network_state_us.f8 && p->a[a] != -1 && p->b[a] == 8) {
                            n++;
                        }
                    }
                    ok = n == mp_match_settings_ptr_us->f178 - *mp_local_player_count_us;
                }
            }
            for (i = 0; i < 8; i++) {
                NetPlayerSlot *q = &net_players_us[i];
                if (q->h1A2 != 0 && q->h1A6 == 0 && q->h1A0 == 0) {
                    func_001999B8(q);
                }
            }
            if (camera_match_start_is_done_mp_us(1) &&
                ((mp_network_state_us.b168 == 0 && D_001D6338_sda_00574F88 == 0) || ok)) {
                np = mp_match_settings_ptr_us;
                cnt = 0;
                for (b = 0; b < 8; b++) {
                    if (mp_player_objects_us[b] != 0) {
                        cnt++;
                    }
                }
                if (cnt == np->f178) {
                    D_001D6338_sda_00574F88 = 1;
                    if (mp_network_state_us.b168 != 0) {
                        np->f170 = mp_network_state_us.f128 + 0x226;
                        for (c = 0; c < 8; c++) {
                            if (mp_match_settings_ptr_us->a[c] == mp_network_state_us.f8) {
                                mp_match_settings_ptr_us->b[c] = 8;
                            }
                        }
                    }
                    for (i = 0; i < mp_network_state_us.fC; i++) {
                        ev.b6 = 8;
                        ev.i = i;
                        if (mp_network_state_us.f170 == 0) {
                            func_0014AD08(mp_network_state_us.b7D4 | 0x40, mp_network_state_us.f4, mp_network_state_us.f16C, D_001D4F30_sda_00574F88, 0x20, &ev);
                        }
                    }
                }
            }
            if (func_00388398(&D_001D633C_sda_00574F88)) {
                mp_match_settings_ptr_us->b[0] = 8;
                mp_match_settings_ptr_us->f170 = mp_network_state_us.f128;
                D_001D633C_sda_00574F88 = 0x1518;
            }
            if (camera_match_start_is_done_mp_us(1)) {
                r = mp_match_settings_ptr_us;
                if (r->b[0] == 8 &&
                    (mp_network_state_us.f128 >= r->f170 || mp_network_state_us.f128 + 0x258 < r->f170)) {
                    if (D_001D6340_sda_00574F88 != 0) {
                        if (camera_match_start_is_done_mp_us(0)) {
                            D_001D6338_sda_00574F88 = 0;
                            D_001D633C_sda_00574F88 = 0x1518;
                            game_mode_push_mp(0, 2, 0, 0, 0);
                            for (j = 0; j < *mp_local_player_count_us; j++) {
                                mp_game_cameras_us[j].f458 = 2;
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
            func_L01_004017F8();
            *mp_local_player_count_us = old;
            break;
        case 1:
            mp_movie_mode_update_us();
            break;
        case 2:
            pads_update_all();
            func_L39_005F9EF0();
            func_L01_00401848();
            letterbox_bars_draw_mp();
            break;
        case 4:
            if (game_mode_stacked() == 0xC || game_mode_stacked() == 0x12) {
                func_00195AE8();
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
            func_L39_00577308();
        }
        memcard_l39_update();
        save_l39_screen_update();
        memcard_icon_draw_mp();
        func_003A3DA0(1);
        frame_time_fraction_mp_us = (f32)(*(volatile u32 *)0x10000800) / (mp_player_settings_us[0] != 0 ? 11520.0f : 9600.0f);
        if (D_L39_0024BC50_00574F88 == 0) {
            if (D_L39_002412A8 == 0) {
                frame_end_vsync_mp_us();
                func_L39_005D3E98();
            } else if (D_L39_002412A8 == 2) {
                frame_end_vsync_cutscene_mp_us();
                func_L39_005D3E98();
            } else {
                func_00139E08(0);
                D_001D6330_sda_00574F88 = 0;
                D_001D6334_sda_00574F88 = 0;
                mp_menu_frame_count_us = mp_menu_frame_count_us + 1;
                func_L39_005D3E98();
            }
            if (D_L39_002412A8 != 3) {
                D_001D729E_sda_00574F88 = 0;
            }
        }
        func_00383A90();
        game_mode_apply_pending_mp();
        if (D_L39_002412A8 != saved) {
            mp_menu_frame_count_l39_us = 0;
        }
        if (D_L39_0024BC50_00574F88 != 0) {
            func_003A3BB8();
        }
        if (applied_video_mode_mp_us != video_mode_flag_mp_us) {
            applied_video_mode_mp_us = video_mode_flag_mp_us;
            video_mode_apply_mp_us();
            if (video_mode_flag_mp_us != 0) {
                func_L39_00595F80(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
            } else {
                func_L39_00595F80(0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
            }
            func_003D3DC8();
        }
    }
    if (requested_level_mp_us != current_level_mp_us) {
        D_001A4854[0] = *(u8 *)&current_level_mp_us;
    }
    if (current_level_mp_us != 0x27 && func_L39_00576AD8()) {
        func_L39_00619C88();
    }
    func_L39_005F1758();
}
/* localdecomp:end func_L39_00574F88 */
