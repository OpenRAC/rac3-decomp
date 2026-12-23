#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003F08C8 (src/levels/shared/L01_003EB9C8.c). */
#include "common.h"
#include "vu0.h"
extern s32 level_current_us;
extern s32 (**func_L01_0043B568(s32, s32, s32))(void *);
#include "vu0.h"
extern s32 game_mode_current_us;
extern s32 game_mode_current_us;
#include "vu0.h"
extern s32 level_current_us;
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_003EE988 */
typedef struct { u8 b0; u8 pad1[0xF]; s32 w10; u8 pad14[0xF0 - 0x14]; } Row_3F08C8;
typedef struct { u8 pad0[0x14]; s32 w14; u8 pad18[0x40 - 0x18]; s16 h40; } Obj142660_3F08C8;
typedef struct { u8 pad0[0x18]; s32 w18; u8 pad1C[0x26 - 0x1C]; s16 h26; s16 h28; s16 h2A; s16 h2C; u8 pad2E[2]; s32 w30; } Obj16C580_3F08C8;
typedef struct { u8 pad0[0x1228]; s32 w1228; u8 pad122C[0x25F2 - 0x122C]; u8 b25F2; } Obj1A4BE0_3F08C8;
extern s32 D_001D4B60;
extern s32 wrench_current_look_us;
extern s32 clank_texture_state_us;
extern s32 equipped_gun_us;
extern u8 cheat_big_clank_us[8];
extern u16 ship_paint_config_us;
extern s32 ship_config_us;
extern s32 D_001D4CF0_sda;
__asm__(".extern D_001D4CF0_sda, 4");
extern s32 level_current_us;
extern u8 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 1");
extern u8 level_visited_us[8];
extern Obj1A4BE0_3F08C8 hero_us;
extern Obj16C580_3F08C8 D_0016C580;
extern Obj142660_3F08C8 player_bolts_us;
extern u8 item_weapon_rows_us[];
extern Row_3F08C8 weapon_table_l01_us[];
extern s32 display_is_50hz_us[];
extern u8 map_record_buffers_us[];
extern u8 D_00142724[];
extern unsigned long frame_timer_total_us;
extern s32 game_mode_current_us;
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
extern void func_L01_003F07A0();
extern void func_00380AB0();
extern void func_00383A90();
extern void func_L01_004017F8();
extern void func_L01_00401820();
extern void func_L01_00401848();
extern void overlay_screen_draw_frame();
extern void draw_frame_blacked_out();
extern void func_L01_00401918();
extern void func_00385B60();
extern void func_00386210();
extern void func_L01_00405580();
extern void func_0038DA80();
extern void func_0038DB98();
extern void func_0038DF10();
extern void func_003DCD08();
extern s32 item_9_level_tier();
extern void hud_widgets_init();
extern void level_state_reset();
extern void func_L01_00420360();
extern void func_L01_00420380();
extern void func_00393A18();
extern void wrench_load(s32);
extern void func_00393DC8();
extern void func_00393E90();
extern void clank_texture_load();
extern void level_load_core();
extern void func_00395C48();
extern void map_init();
extern void func_0039AAF0();
extern void func_00395FF0();
extern void func_00397490();
extern void func_003A9EF0();
extern void hud_create();
extern void func_00399F90();
extern void hero_item_request();
extern void message_show();
extern void game_mode_apply_us();
extern void game_mode_cooldown_tick();
extern void func_0039BEC0_003EE988();
extern void func_0039C8A8();
extern void music_Pause();
extern void func_0039CC78();
extern s32 func_0039D6C8();
extern void pads_update_all();
extern void play_time_tick();
extern void gui_setup_us();
extern void func_003AE368();
extern void pause_menu_frame_update_us();
extern void ship_sequence_update();
extern void ship_sequence_draw();
extern void func_003A2460();
extern void func_003A30E0();
extern void func_003A35C0();
extern void func_003E0068();
extern void gameplay_update_us();
extern void game_mode_7_update();
extern void scripted_scene_update();
extern void vendor_frame_us();
extern void vendor_render();
extern void func_003A3BB8_003EE988();
extern void func_003A3C00();
extern void func_003A3C80();
extern void func_003A3DA0();
extern void upgrade_backdrop_draw();
extern void weapon_upgrade_frame();
void main_loop_us(void) {
    s32 a;
    s32 b;
    s32 old;
    s32 x;
    s32 flag;
    s32 v;
    level_bss_clear();
    func_003A30E0();
    game_mode_current_us = 0;
    game_mode_requested_us = -2;
    game_mode_previous_l01_us = 0;
    game_mode_frames_us = 0;
    level_state_reset();
    if (D_001D4B60 != player_bolts_us.h40) {
        func_00393A18(player_bolts_us.h40);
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
    if (D_0016C580.w30 != (v & 0x1F)) {
        func_00393E90(v & 0x1F);
    }
    x = ship_config_us & 3;
    if (D_0016C580.w18 != x) {
        func_00393DC8(x);
    }
    if (weapon_table_l01_us[item_weapon_rows_us[hero_us.w1228]].b0 == 0) {
        hero_item_request(9);
    }
    level_load_core(1, 0);
    map_init();
    hud_widgets_init();
    hud_create();
    gui_setup_us();
    rumble_clear_all();
    if (D_0016C580.h2C != 0) {
        func_00385B60(10);
        D_0016C580.h2C = 0;
    }
    moby_update_step();
    D_0016C580.h2A = 1;
    if (D_0016C580.h28 != 0) {
        D_0016C580.h28 = 0;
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
    D_0016C580.h26 = 0;
    D_001D52E8_sda = 0;
    if (level_current_us < 0x25) {
        if (level_visited_us[level_current_us] == 0) {
            level_visited_us[level_current_us] = 1;
            func_00399F90();
        }
    }
    func_00385B60(4);
    D_L01_001DF9C8 = 0;
    func_0039C8A8(0, 1, 0x400);
    music_Pause(0);
    func_0013CA20();
    func_0039D6C8(1);
    {
        Row_3F08C8 *r = &weapon_table_l01_us[item_weapon_rows_us[equipped_gun_us]];
        func_00395C48(r->w10);
    }
    func_0039D6C8(1);
    {
        Row_3F08C8 *r = &weapon_table_l01_us[item_weapon_rows_us[player_bolts_us.w14]];
        func_00395C48(r->w10);
    }
    func_0039D6C8(1);
    game_mode_apply_us();
    if (game_mode_current_us == 0) {
        func_0039CC78();
    }
    while (level_exit_requested_us == 0) {
        frame_timer_total_us += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        D_L01_001DFBD4 = 0;
        a = 0;
        b = 0;
        old = D_L01_001D6694_001D6694;
        func_L01_00405580();
        func_003A3C80();
        func_003A3C00();
        func_0038DB98();
        if (game_mode_current_us == 0 || game_mode_current_us == 2) {
            func_0038DF10(1);
        } else {
            func_0038DF10(1);
        }
        func_0038DA80();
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
                func_L01_004017F8();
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
            func_L01_00401820();
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        case 18:
            func_003AE368();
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
            func_003A9EF0();
            func_003E0068();
            func_00380AB0();
            func_L01_004017F8();
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        case 1:
            func_003A35C0();
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        case 2:
            pads_update_all();
            scripted_scene_update();
            func_L01_00401848();
            func_00386210();
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        case 3:
            pads_update_all();
            pause_menu_frame_update_us();
            func_L01_00401918();
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        case 4:
            pads_update_all();
            func_003DCD08();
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
            ship_sequence_update();
            ship_sequence_draw();
            game_mode_frames_us = game_mode_frames_us + 1;
            break;
        case 9:
            pads_update_all();
            func_L01_00420360();
            func_L01_00420380();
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
            func_L01_003F07A0();
        }
        func_00397490();
        func_00395FF0();
        memory_card_icon_update_us();
        func_003A3DA0(1);
        frame_load_ratio_l01_us = (f32)*(volatile u32 *)0x10000800 / (display_is_50hz_us[0] != 0 ? 11520.0f : 9600.0f);
        if (hero_us.b25F2 == 0 && D_L01_001DFBD4_001DFB54 == 0) {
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
        func_00383A90();
        if (game_mode_current_us == 0 && hero_us.b25F2 != 0) {
            a = 1;
            if (hero_us.b25F2 != 2) {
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
    func_0039AAF0(map_record_buffers_us + (level_current_us << 11));
    if (travel_destination_level_us != level_current_us) {
        D_00142724[0] = D_001D545C_sda;
    }
    func_003A2460();
}
/* localdecomp:end func_L01_003EE988 */
