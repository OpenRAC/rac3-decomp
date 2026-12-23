#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00459F60 (src/levels/shared/L01_004596E8.c): the fade-in limit 1.1f and step 0.05f in place of 1.12f/0.06f; data moved */
/* localdecomp:start func_L01_00456C70 */
typedef struct {
    u8 pad0[0x5E];
    s16 h5E;
} PlayingSceneView;

/* The WAD table (as `clank_texture_load` reads it): the level entries of 0x14C bytes from 0x9250 */
typedef struct { s32 sector; s32 size; u8 pad8[0x14C - 0x8]; } LevelWadEntry;
typedef struct {
    u8 pad0[0x921C];
    s32 base;                  /* 0x921C */
    u8 pad9220[0x9250 - 0x9220];
    LevelWadEntry levels[1];    /* 0x9250 */
} LevelWadTable;
extern s32 game_mode_requested_us;
extern s32 game_mode_current_us;
extern s32 game_mode_previous_l01_us;
extern s32 level_exit_requested_us;
extern f32 scene_start_fade_level_us;
extern u8 pause_menu_popup_open_us;
extern s32 level_current_us;
extern s32 save_screen_flags_us;
extern s32 hero_health_us[];
extern u8 disc_toc_us[];
extern s16 ship_sequence_skip_request_us[];
extern s16 D_001CCFD4[];
extern s32 game_mode_apply_delay_frames_us;
extern s32 game_mode_requested_arg_us;
extern s32 game_mode_requested_arg2_us;
extern u8 *game_mode_done_flag;
extern s32 D_L01_001D9760;
extern s32 D_L01_001D9958;
extern s32 ship_sequence_level19_popup_queued_us;
extern s32 ship_sequence_level5_popup_queued_us;
/* a one-element .sdata array: gcc then cannot tell its stores from `scene_start_fade_level_us`, and reloads
   `scene_start_fade_level_us` after the clamp as retail does */
extern f32 screen_fade_level_us[1] __attribute__((section(".sdata")));
extern s32 travel_destination_level_us;
extern s32 D_L01_001DFBD4;
extern s32 dma_packet_buffer_size_veldin_us;
extern PlayingSceneView playing_scene_us;
extern f32 camera_half_fov_tangent_us[];
extern s32 D_L01_001EA9CC[];

extern void held_item_mode_cleanup(void);
extern void pause_menu_close(void);
extern void overlay_screen_close(void);
extern void func_003A3508(void);
extern void scripted_scene_end(void);
extern void func_0037E568(s32, s32, s32, f32, f32, f32, f32);
extern void func_003830E8(void);
extern void ship_sequence_hero_restore_us(void);
extern void vendor_shutdown(void);
extern void game_mode_handler_leave(void);
extern void upgrade_particles_free(void);
extern void func_L01_00420340_00456C70(void);
extern void game_mode_cooldown_start_us(s32);
extern s32 func_L01_00413670_00456C70(void);
extern void pause_menu_open(s32);
extern void overlay_screen_open(s32, s32);
extern void func_003A3368(s32);
extern void music_Pause(s32);
extern void func_0039D6C8(s32);
extern s32 func_003A3220(s32);
extern void func_003A3B00(void);
extern void func_0039D510(s32, s32, s32);
extern void func_003BEBF8(void *, f32, f32);
extern void scripted_scene_start(s32);
extern void level_travel_start(s32);
extern s32 func_0038E5B8();
extern void ship_disembark_sequence_start(void);
extern void ship_boarding_sequence_start(void);
extern void vendor_open(s32);
extern void game_mode_handler_enter(s32, s32);
extern void weapon_upgrade_setup_us(void);
extern void func_003ADC70(s32);
extern void func_L01_00420320_00456C70(void);

/* game_mode_apply: leaves the old game mode (`game_mode_current_us`) for the one asked for (`game_mode_requested_us`). */
/* game_mode_apply */
void game_mode_apply_us(void) {
    s32 prev;
    s32 next;
    s32 stay;

    held_item_mode_cleanup();
    prev = game_mode_current_us;
    next = game_mode_requested_us;
    game_mode_previous_l01_us = prev;
    if (next == -2) {
        return;
    }
    if (game_mode_apply_delay_frames_us > 0) {
        game_mode_apply_delay_frames_us = game_mode_apply_delay_frames_us - 1;
        return;
    }
    if (!((prev == 0 && (save_screen_flags_us & 1)) || (prev == 4 && next == 0))) {
        if (hero_health_us[0] == 0) {
            return;
        }
    }
    switch (game_mode_current_us) {
    case 3:
        if (game_mode_requested_us != 4 || game_mode_requested_arg_us == 8) {
            pause_menu_close();
        }
        break;
    case 4:
        overlay_screen_close();
        break;
    case 1:
        func_003A3508();
        camera_half_fov_tangent_us[0] = 0.62f;
        func_0037E568(0, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
        func_003830E8();
        break;
    case 2:
        scripted_scene_end();
        camera_half_fov_tangent_us[0] = 0.62f;
        func_0037E568(0, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
        func_003830E8();
        break;
    case 6:
        if (game_mode_requested_arg_us != 4) {
            ship_sequence_hero_restore_us();
        }
        break;
    case 5:
        vendor_shutdown();
        break;
    case 7:
        game_mode_handler_leave();
        break;
    case 8:
        upgrade_particles_free();
        break;
    case 9:
        func_L01_00420340_00456C70();
        break;
    case 0: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18:
        break;
    }
    stay = 0;
    game_mode_cooldown_start_us(10);
    switch (game_mode_requested_us) {
    case 3: {
        s32 k = game_mode_previous_l01_us;
        if (k != 4 || func_L01_00413670_00456C70() == 8 || (game_mode_previous_l01_us == k && func_L01_00413670_00456C70() == 11) || pause_menu_popup_open_us != 0) {
            pause_menu_open(game_mode_requested_arg_us);
        }
        stay = 0;
    }
    case 0:
        stay = 0;
        break;
    case 4:
        overlay_screen_open(game_mode_requested_arg_us, game_mode_requested_arg2_us);
        break;
    case 1:
        stay = 0;
        func_003A3368(game_mode_requested_arg2_us);
        break;
    case 2:
        if (game_mode_current_us - 1 >= 2U) {
            if (playing_scene_us.h5E == 0) {
                playing_scene_us.h5E = 1;
                if (screen_fade_level_us[0] > scene_start_fade_level_us) {
                    scene_start_fade_level_us = screen_fade_level_us[0];
                }
                music_Pause(0);
                func_0039D6C8(0);
                if (scene_start_fade_level_us < 0.25f) {
                    s32 idx = func_003A3220(game_mode_requested_arg_us);
                    if (((LevelWadTable *)disc_toc_us)->levels[idx].size > 0) {
                        if (D_001CCFD4[0] != 0) {
                            func_0039D6C8(1);
                        }
                        func_003A3B00();
                        dma_packet_buffer_size_veldin_us -= 0x1000;
                        func_0039D510(D_L01_001EA9CC[0] + dma_packet_buffer_size_veldin_us, ((LevelWadTable *)disc_toc_us)->levels[idx].sector + ((LevelWadTable *)disc_toc_us)->base, 1);
                    }
                }
            }
            func_003BEBF8(&scene_start_fade_level_us, 1.1f, 0.050000004f);
            screen_fade_level_us[0] = scene_start_fade_level_us;
            if (1.0f < scene_start_fade_level_us) {
                screen_fade_level_us[0] = 1.0f;
            }
            if (scene_start_fade_level_us >= 1.1f) {
                stay = 0;
                scene_start_fade_level_us = 1.0f;
                scripted_scene_start(game_mode_requested_arg_us);
            } else {
                stay = 1;
            }
        } else {
            scripted_scene_start(game_mode_requested_arg_us);
        }
        break;
    case 6:
        if (ship_sequence_level5_popup_queued_us != 0) {
            ship_sequence_skip_request_us[0] = 1;
            D_L01_001D9958 = 0;
            ship_sequence_level5_popup_queued_us = 0;
        }
        if (ship_sequence_level19_popup_queued_us != 0) {
            travel_destination_level_us = 6;
            level_travel_start(6);
            ship_sequence_level19_popup_queued_us = 0;
        } else if (game_mode_requested_arg_us == 5) {
            func_0038E5B8(game_mode_requested_arg2_us, 1);
        } else if (game_mode_requested_arg_us == 6) {
            ship_disembark_sequence_start();
        } else if (game_mode_requested_arg_us == 3) {
            level_travel_start(level_current_us);
        } else {
            if (game_mode_previous_l01_us == 3) {
                if (level_exit_requested_us != 0) {
                    level_exit_requested_us = 0;
                    game_mode_requested_arg2_us = travel_destination_level_us;
                }
                level_travel_start(game_mode_requested_arg2_us);
            } else {
                ship_boarding_sequence_start();
            }
            D_L01_001DFBD4 = 1;
        }
        break;
    case 5:
        vendor_open(game_mode_requested_arg_us);
        break;
    case 7:
        {
            s32 alt = D_L01_001D9760;
            s32 mode = game_mode_requested_arg_us;
            game_mode_handler_enter(mode ? mode : alt, game_mode_requested_arg2_us);
        }
        break;
    case 8:
        weapon_upgrade_setup_us();
        break;
    case 18:
        func_003ADC70(game_mode_requested_arg_us);
        break;
    case 9:
        func_L01_00420320_00456C70();
        break;
    case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
        break;
    }
    if (stay == 0) {
        if (game_mode_done_flag != 0) {
            *game_mode_done_flag = 1;
        }
        game_mode_current_us = game_mode_requested_us;
        game_mode_requested_us = -2;
        game_mode_done_flag = 0;
    }
}
/* localdecomp:end func_L01_00456C70 */
