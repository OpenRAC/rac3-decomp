#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/variants/levels/shared/gameplay/gameplay_update.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_movie.h"
#include "structs/globals_vehicles.h"
#include "structs/pad.h"
#include "structs/gameplay_types.h"
#include "structs/vehicles_types.h"
#include "structs/stream.h"
#include "structs/cutscene.h"


typedef struct {
    u8 pad0[0x64];
    void (*unk_64)(void *);
} GameMode7Handler;

/* localdecomp:start func_L01_004B8EC8 */
/* Always returns 0; the frame updates skip their work if it returns nonzero. */
s32 frame_update_is_skipped(void) {
    return 0;
}
/* localdecomp:end func_L01_004B8EC8 */

/* localdecomp:start func_L01_004B8ED0 */
typedef struct {
    u8 unk_00[0x6C];
    u16 counter;
    u8 unk_6E[2];
    u32 play_time;
    u32 unk_74;
    u8 unk_78[0x12C];
    u16 counter2;
    u8 unk_1A6[2];
    u32 play_time2;
    u32 unk_1AC;
} MenuUsageRecords;
__asm__(".extern D_L01_001DAB2C, 4");
__asm__(".extern D_L01_001DAB30, 1");
extern struct Hero hero_004B8ED0;
extern MenuUsageRecords usage_records;
extern struct Pad *hero_pad;
extern s32 D_001D4CEC_sda;
extern s32 game_mode_current_004B8ED0;
extern u8 pause_menu_popup_open;
extern s32 level_custom_gravity;
extern s32 gravity_cylinder_mode;
extern s32 split_screen_extra_views;
extern s32 quick_select_hold_frames;
extern u8 D_L01_001DAB30;
extern s32 D_L01_001DBCC0;
typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
} S_DBCB8;
extern S_DBCB8 D_L01_001DBCB8;
extern s32 D_L01_001DBCC4_004B8ED0;
extern s32 game_mode_frames;
extern f32 screen_fade_level_004B8ED0[1];
extern s32 message_slots[];
extern u8 quick_select_pause[];
extern u8 hero_pad_not_ready;
extern s32 level_current;
extern s32 play_time_ticks;
extern s32 player_bolts[];
extern s32 ship_sequence_mode_requested;
extern s32 D_L01_001D7EA0[4];
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern s32 func_L01_00432F50(void);
extern s32 save_screen_is_step_3(void);
extern s32 frame_update_is_skipped_004B8ED0(void);
extern s32 func_L01_00514378_004B8ED0(void);
extern s32 hero_riding_vehicle_kind_0(void);
extern s32 hero_riding_vehicle_of_kind(s32);
extern s32 hero_is_in_ride_state_49(void);
extern void quick_select_hold_update(void);
extern s32 game_mode_cooldown_active(void);
extern s32 is_vidcomic_level(s32);
extern s32 func_L01_003F08C0_004B8ED0(void);
extern void game_mode_set_apply_delay(s32);
extern void pause_menu_request_open_sound(void);
extern void quick_select_request_start_front(void);
extern s32 quick_select_request_is_done_front(void);
extern void hero_quick_switch_button(void);
extern void message_slot_tick(void);
extern void hud_health_show(s32);
extern void hud_bolts_show(s32);
extern void front_reset_frame_draw_counts(void);
extern void shared_state_update(void);
extern void count_expired_mobys(void);
extern void moby_update_all(void);
extern void sound_emitters_update(void);
extern void hero_tick(void);
extern void particle_update_all(void);
extern void camera_manager_update(void);
extern void sound_update(void);
extern void front_sound_update(void);
extern void lights_update(void);
extern void gfx_compute_light_direction(void);
extern void hud_widgets_update(s32);
extern void gui_update_hooks(void);
extern void gui_sources_update(void);
extern void hud_weapon_fill(s32);
extern void help_update(void);
extern void level_frame_count_update(void);

/* The per-frame update of normal play: opens the pause menu, quick select and the other menus
   from pad input when the hero's state allows it, then updates sound, mobys, particles, the
   camera and the HUD. */
void gameplay_update(void) {
    s32 menus_allowed;
    s32 i;
    s32 on_moby_1a17;
    s32 on_special_moby;
    s32 prompt_pending;
    struct Pad *pad;
    struct Moby *ground_moby;
    struct Moby *ground_moby_b;

    if (game_mode_current_004B8ED0 == 0 && pause_menu_popup_open == 0 && (D_001D4CEC_sda & 1)) {
        game_mode_push(4, 1, 1, 0, 0);
        return;
    }
    if (func_L01_00432F50() && game_mode_current_004B8ED0 == 0 && (D_001D4CEC_sda & 0x600)) {
        if (game_mode_push(4, 1, 1, 0, 0) == 0) {
            return;
        }
    }
    if (save_screen_is_step_3() && game_mode_current_004B8ED0 == 0 && func_L01_00432F50()) {
        if (game_mode_push(4, 1, 1, 0, 0) == 0) {
            return;
        }
    }
    if (frame_update_is_skipped_004B8ED0() != 0) {
        return;
    }
    menus_allowed = hero_004B8ED0.state != 0x31;
    on_special_moby = 0;
    ground_moby = hero_004B8ED0.vehicle_moby;
    if (ground_moby != 0) {
        s32 h = ground_moby->oclass;
        if (h == 0x905 || h == 0x85C || h == 0xEEF || h == 0x10EE) {
            on_special_moby = 1;
        }
    }
    menus_allowed |= on_special_moby;
    ground_moby_b = hero_004B8ED0.vehicle_moby;
    on_moby_1a17 = 0;
    if (ground_moby_b != 0) {
        on_moby_1a17 = ground_moby_b->oclass == 0x1A17;
    }
    menus_allowed |= on_moby_1a17;
    menus_allowed = (menus_allowed != 0) | (func_L01_00514378_004B8ED0() != 0);
    menus_allowed |= hero_riding_vehicle_of_kind(3) != 0;
    menus_allowed |= hero_riding_vehicle_of_kind(5) != 0;
    menus_allowed |= hero_is_in_ride_state_49() != 0;
    quick_select_hold_update();

    if ((hero_pad->raw_held & 0x10)
        && !(hero_pad->pressed & 0x10)
        && game_mode_frames >= 8
        && hero_004B8ED0.fall_fade_pending == 0
        && hero_004B8ED0.state != 0x74
        && hero_004B8ED0.state != 0x58
        && hero_004B8ED0.state != 0x39
        && hero_004B8ED0.item_slots[0].unk_3C != 2
        && hero_004B8ED0.state != 0x31
        && menus_allowed != 0
        && hero_004B8ED0.state != 0x1C
        && game_mode_current_004B8ED0 == 0
        && screen_fade_level_004B8ED0[0] < 0.2f
        && (hero_004B8ED0.body_kind < 2 || hero_004B8ED0.body_kind == 3)
        && message_slots[0] == 0
        && quick_select_pause[0] != 0) {
        quick_select_hold_frames++;
        if (quick_select_hold_frames >= 3) {
            quick_select_hold_frames = 2;
        }
        if (quick_select_hold_frames >= 2) {
            quick_select_request_start_front();
            if (quick_select_request_is_done_front() != 0) {
                if (hero_004B8ED0.body_kind != 1) {
                    hero_quick_switch_button();
                }
                game_mode_push(4, 1, 7, 0, 0);
                D_L01_001DBCC4_004B8ED0 = D_L01_001DBCC0;
                D_L01_001DBCB8.b = D_L01_001DBCC0;
                return;
            }
        }
    } else {
        quick_select_hold_frames = 0;
    }

    if (game_mode_cooldown_active() == 0) {
        if ((hero_pad->pressed & 0x800) || hero_pad_not_ready != 0) {
            if (game_mode_frames >= 8) {
                if (hero_004B8ED0.state != 0x74 && hero_004B8ED0.state != 0x58) {
                    if (hero_004B8ED0.item_slots[0].unk_3C != 2 || hero_004B8ED0.item_slots[0].item == 9) {
                        if (menus_allowed != 0 && game_mode_current_004B8ED0 == 0 && hero_004B8ED0.land_lockout == 0) {
                            if (D_L01_001DAB30 != 0) {
                                game_mode_push(3, 1, 8, 0, 0);
                            } else if (is_vidcomic_level(level_current) != 0) {
                                game_mode_push(3, 1, 5, 0, 0);
                            } else {
                                game_mode_push(3, 1, 1, 0, 0);
                            }
                            game_mode_set_apply_delay(func_L01_003F08C0_004B8ED0() != 0);
                            pause_menu_request_open_sound();
                            return;
                        }
                    }
                }
            }
        }
    }

    if (hero_004B8ED0.land_lockout == 0 && game_mode_frames >= 8) {
        if ((hero_pad->pressed & 0x500) && hero_004B8ED0.state_type != 0x16) {
            if (hero_004B8ED0.state != 0x74 && hero_004B8ED0.state != 0x58 && menus_allowed != 0 && hero_004B8ED0.state != 0x1C && hero_004B8ED0.state != 0xB0 && hero_004B8ED0.state != 0x16 && hero_004B8ED0.state != 0x39
                && game_mode_current_004B8ED0 == 0 && !(func_L01_00514378_004B8ED0() != 0 && hero_riding_vehicle_kind_0() != 0)
                && is_vidcomic_level(level_current) == 0) {
                if (level_custom_gravity != 0 && gravity_cylinder_mode == 0) {
                    MenuUsageRecords *stats;
                    s32 play_time;
                    if (level_current == 0x1A || (hero_004B8ED0.state != 0x5F && hero_004B8ED0.state != 0x5C)) {
                        game_mode_push(4, 1, 6, 0, 0);
                    }
                    stats = &usage_records;
                    if (stats->counter2 <= 0xFFFE) {
                        stats->counter2++;
                    }
                    play_time = play_time_ticks;
                    play_time = (play_time * 5 + 2) / 6;
                    if (stats->play_time2 < play_time) {
                        stats->play_time2 = play_time;
                    }
                    stats->unk_1AC = stats->unk_1AC | (1 << level_current) | 0x80000000;
                    return;
                } else {
                    MenuUsageRecords *stats;
                    s32 play_time;
                    game_mode_push(3, 1, 2, 0, 0);
                    game_mode_set_apply_delay(func_L01_003F08C0_004B8ED0() != 0);
                    stats = &usage_records;
                    if (stats->counter <= 0xFFFE) {
                        stats->counter++;
                    }
                    play_time = play_time_ticks;
                    play_time = (play_time * 5 + 2) / 6;
                    if (stats->play_time < play_time) {
                        stats->play_time = play_time;
                    }
                    stats->unk_74 = stats->unk_74 | (1 << level_current) | 0x80000000;
                    return;
                }
            }
        }
    }
    if (hero_004B8ED0.state != 0x1C) {
        message_slot_tick();
    }
    pad = hero_pad;
    if ((pad->pressed & 0x200) && hero_004B8ED0.state != 0x1C && hero_004B8ED0.state != 0x31
        && hero_004B8ED0.body_kind != 2 && (u32)(level_current - 0x1E) >= 6) {
        hud_health_show(300);
        hud_bolts_show(150);
    }
    prompt_pending = ship_sequence_mode_requested;
    if (prompt_pending != 0) {
        if (game_mode_push(6, 1, 0, 0, 0) == 0) {
            game_mode_set_apply_delay(func_L01_003F08C0_004B8ED0() != 0);
            ship_sequence_mode_requested = 0;
            return;
        }
    }
    front_reset_frame_draw_counts();
    shared_state_update();
    count_expired_mobys();
    moby_update_all();
    sound_emitters_update();
    hero_tick();
    particle_update_all();
    qzero(D_L01_001D7EA0);
    camera_manager_update();
    if (split_screen_extra_views != 0) {
        sound_update();
    } else {
        front_sound_update();
    }
    lights_update();
    gfx_compute_light_direction();
    if (player_bolts[0] > 99999999) {
        player_bolts[0] = 99999999;
    }
    hud_widgets_update(1);
    gui_update_hooks();
    gui_sources_update();
    for (i = 0; i <= 0; i++) {
        hud_weapon_fill(i);
    }
    help_update();
    level_frame_count_update();
}
/* localdecomp:end func_L01_004B8ED0 */

/* localdecomp:start func_L01_004B96E8 */
extern s32 game_mode_current_004B96E8;
extern GameMode7Handler *D_L01_001D9730_004B96E8;

extern void gfx_set_fill_color(s32, s32, s32);
extern s32 game_mode_push_004B96E8(s32, s32, s32, s32, u8 *);
extern s32 frame_update_is_skipped_004B96E8(void);
extern void front_reset_frame_draw_counts_004B96E8(void);
extern void front_sound_update_004B96E8(void);
extern void level_frame_count_update_004B96E8(void);
extern void help_update_004B96E8(void);

/* The per-frame update of game mode 7: opens the pause menu on request, otherwise updates sound,
   particles and help and calls the mode handler's callback. */
void game_mode_7_update(void) {
    GameMode7Handler *handler;

    gfx_set_fill_color(0, 0, 0);
    if (game_mode_current_004B96E8 == 0 && (D_001D4CEC_sda & 1)) {
        game_mode_push_004B96E8(4, 1, 1, 0, 0);
        return;
    }
    if (frame_update_is_skipped_004B96E8() != 0) {
        return;
    }
    front_reset_frame_draw_counts_004B96E8();
    front_sound_update_004B96E8();
    particle_update_all();
    count_expired_mobys();
    handler = D_L01_001D9730_004B96E8;
    handler->unk_64(handler);
    level_frame_count_update_004B96E8();
    help_update_004B96E8();
}
/* localdecomp:end func_L01_004B96E8 */

/* localdecomp:start func_L01_004B9798 */
extern struct Moby *moby_array_end;

/* from rac4-decomp's func_004E55C0 */
void whip_rope_set_hidden(s32 hide)
{
    struct Moby *moby = moby_array_end;
    while (moby->state != 255) {
        if (!(moby->state & 128) && (moby->oclass == 0x183A || moby->oclass == 0x183C)) {
            if (hide)
                moby->mode_flags |= 128;
            else
                moby->mode_flags &= 0xFF7F;
        }
        moby++;
    }
}
/* localdecomp:end func_L01_004B9798 */

/* localdecomp:start func_L01_004B9810 */


extern u32 popup_seen_bits[];
extern s32 popup_queue[];
extern CutscenePlayback playing_scene;
extern s32 D_L01_001E14A0;
extern s32 hero_model_scale_layer;
extern u8 hero_model_shrink_layers[][64];
extern s32 big_clank_joint_layer;
extern s32 big_clank_joint_layer_27d;
extern u8 cutscene_joint_layers[][64];
extern s32 dma_packet_buffer_size_veldin;
extern struct LevelLoadContext level_load_context;
extern f32 D_L01_001D6718;
extern s32 D_L01_001D671C;
extern f32 screen_fade_level[1];
extern s32 D_L01_001DF958[1];
extern struct Hero hero;
extern u8 level_fog_red;
extern u8 level_fog_green;
extern u8 level_fog_blue;
extern f32 level_fog_near_dist;
extern f32 level_fog_far_dist;
extern f32 level_fog_near_intensity;
extern f32 level_fog_far_intensity;
extern s32 game_mode_current;
extern s32 scene_start_fade_level;
extern struct Moby *scene_talker_moby;
extern StreamState sound_stream_state;
extern s32 D_L01_001DF95C;
extern s32 D_L01_001DF960;
extern u8 display_is_50hz[];

extern void popup_queue_mark_seen(s32 *);
extern s32 movie_table_index(s32);
extern void music_Pause(s32);
extern void disc_read_update(s32);
extern void fill_words(void *, s32, s32);
extern void help_reset(void);
extern s32 hero_change_state(s32, s32);
extern void set_hero_item_moby_flag_bit0(s32);
extern void sequence_mobys_hide(void);
extern void cutscene_subtitles_read(s32, s32);
extern s32 cutscene_classes_read(s32, s32);
extern s32 cutscene_chunk_read(s32);
extern void cutscene_classes_load(void);
extern void whip_rope_set_hidden(s32);
extern void front_scene_load(void);
extern void memory_copy_quads_backward(s32, s32, s32);
extern void stream_update(void);
extern void stream_voice_request(s32, s32);
extern void func_L01_00460228(void);
extern s32 sce_gs_sync_v(s32);
extern void func_L01_00460200_004B9810(f32);
extern void stream_voice_play_preloaded(void);

/* Starts in-engine scene `scene_number`: marks it as seen, clears the scene buffers, saves and
   overrides settings, loads the scene data and audio, and waits for the stream to start. */
void scripted_scene_start(s32 scene_number) {
    s32 scene_index;
    s32 i;
    s32 j;
    s32 k;
    f32 *pf;
    s32 *pi;
    s32 v;
    s32 w;
    s32 head_bytes;
    s32 tail_bytes;
    s32 r;

    if (scene_number >= 0) {
        u32 *bits = &popup_seen_bits[(u32)scene_number >> 2];
        *bits |= 1 << (scene_number & 0x1F);
    }
    popup_queue_mark_seen(popup_queue);
    scene_index = movie_table_index(scene_number);
    if (scene_index < 0) {
        return;
    }
    if (playing_scene.music_paused == 0) {
        music_Pause(0);
        disc_read_update(0);
    }
    fill_words(&playing_scene, 0, 480);
    fill_words(&D_L01_001E14A0, 0, 64);
    fill_words(&hero_model_scale_layer, 0, 64);
    fill_words(hero_model_shrink_layers[0], 0, 64);
    fill_words(hero_model_shrink_layers[1], 0, 64);
    fill_words(&big_clank_joint_layer, 0, 64);
    fill_words(&big_clank_joint_layer_27d, 0, 64);
    for (j = 0; j < 7; j++) {
        fill_words(cutscene_joint_layers[j], 0, 64);
    }
    D_L01_001D6718 = 1.0f;
    D_L01_001D671C = 0;
    playing_scene.slot = scene_index;
    playing_scene.frame = 0;
    playing_scene.chunk = 0;
    dma_packet_buffer_size_veldin -= 0x90000;
    playing_scene.chunk_data = (s32)level_load_context.data + dma_packet_buffer_size_veldin;
    *(s32 *)&playing_scene.chunk_packed = playing_scene.chunk_data + 0x60000;
    playing_scene.effect_buffer = level_load_context.unk_10 + dma_packet_buffer_size_veldin;
    help_reset();
    pi = D_L01_001DF958;
    pf = screen_fade_level;
    for (k = 0; k < 1; k++) {
        *pf++ = 1.0f;
        *pi++ = 0;
    }
    game_mode_current = 2;
    playing_scene.scene_fog_red = level_fog_red;
    playing_scene.scene_fog_green = level_fog_green;
    playing_scene.scene_fog_blue = level_fog_blue;
    playing_scene.fog_near = level_fog_near_dist;
    playing_scene.fog_far = level_fog_far_dist;
    playing_scene.scene_fog_near_intensity = level_fog_near_intensity;
    playing_scene.scene_fog_far_intensity = level_fog_far_intensity;
    scene_start_fade_level = 0;
    if (hero.body_moby != 0) {
        hero_change_state(101, 2);
        hero.look_cam_ready = 1;
        set_hero_item_moby_flag_bit0(0);
    }
    sequence_mobys_hide();
    if (scene_talker_moby != 0) {
        scene_talker_moby->mode_flags |= 1;
    }
    D_L01_001DF95C = 1;
    D_L01_001DF960 = 52;
    if (sound_stream_state.read_status != 0) {
        disc_read_update(1);
    }
    if (display_is_50hz[6] != 0) {
        cutscene_subtitles_read(level_current, scene_index);
    }
    r = cutscene_classes_read(level_current, scene_index);
    cutscene_chunk_read(0);
    if (r != 0) {
        cutscene_classes_load();
    }
    whip_rope_set_hidden(1);
    if (sound_stream_state.read_status != 0) {
        disc_read_update(1);
    }
    front_scene_load();
    if (playing_scene.head_sectors != 0 && playing_scene.tail_sectors != 0) {
        head_bytes = playing_scene.head_sectors << 11;
        tail_bytes = playing_scene.tail_sectors << 11;
        if (head_bytes <= 0x2FFFF) {
            if (tail_bytes <= 0x5FFFF) {
                v = (s32)level_load_context.data + dma_packet_buffer_size_veldin + 0x90000;
                v -= head_bytes;
                memory_copy_quads_backward(v, (s32)playing_scene.chunk_packed, head_bytes);
                *(s32 *)&playing_scene.chunk_packed = v;
                playing_scene.chunk_data = v - tail_bytes;
                front_scene_load();
                dma_packet_buffer_size_veldin = playing_scene.chunk_data - (s32)level_load_context.data;
                w = playing_scene.effect_buffer - level_load_context.unk_10;
                if (w < dma_packet_buffer_size_veldin) {
                    dma_packet_buffer_size_veldin = w;
                }
            }
        }
    }
    if (sound_stream_state.channels[1].state != 6 && sound_stream_state.channels[1].state != 7) {
        sound_stream_state.channels[1].state = 5;
    }
    if (sound_stream_state.channels[2].state != 6 && sound_stream_state.channels[2].state != 7) {
        sound_stream_state.channels[2].state = 5;
    }
    stream_update();
    stream_voice_request(playing_scene.slot, 0);
    func_L01_00460228();
    i = 0;
    for (;;) {
        front_sound_update();
        sce_gs_sync_v(0);
        if (i > 300) {
            break;
        }
        i++;
        if (sound_stream_state.channels[1].state == 0 && sound_stream_state.channels[2].state == 3 && sound_stream_state.channels[2].track < 7000) {
            break;
        }
    }
    func_L01_00460200_004B9810(0.82f);
    i = 0;
    playing_scene.voice_frame = -3;
    stream_voice_play_preloaded();
    cutscene_chunk_read(1);
    while (playing_scene.voice_frame < i) {
        sce_gs_sync_v(0);
        i--;
    }
}
/* localdecomp:end func_L01_004B9810 */

/* localdecomp:start func_L01_004B9D20 */


extern CutscenePlayback playing_scene_004B9D20;
extern struct Hero hero_004B9D20;
extern f32 D_L01_001DF9F4_sda;
__asm__(".extern D_L01_001DF9F4_sda, 4");
extern f32 camera_half_fov_tangent[];
extern u8 *D_L01_001DFC14[] __attribute__((section(".sdata")));
extern SceneEndCallback D_L01_001D6724_004B9D20;
__asm__(".extern D_L01_001D6724_004B9D20, 16");
extern void *D_L01_001D6728_sda;
__asm__(".extern D_L01_001D6728_sda, 4");
extern s32 D_L01_001EA820[];
extern s32 D_L01_001D6690_sda;
__asm__(".extern D_L01_001D6690_sda, 4");

extern void fade_to_black(s32);
extern void func_L01_00460248(void);
extern void func_L01_00460200_004B9D20(f32);
extern void packet_buffers_set_size(void);
extern void cutscene_classes_unload(void);
extern void screen_fade_in_start(s32, f32);
extern void fog_apply(s32);
extern void view_projection_setup(void);
extern void moby_remove(void *);
extern void hero_change_to_idle(s32);
extern f32 raycast_down_height_front(f32 *, s32, s32, f32);
extern void hero_update_item_visibility(void);
extern void hero_teleport(f32 *, f32 *, s32, s32);
extern void talk_tree_step(void *, void *, s32);
extern void music_set_active_track_value(s32);
extern void sequence_ship_show(void);


/* Ends the in-engine scene: fades, restores the saved settings and camera, removes the scene's
   objects, puts the hero back on the ground and runs any pending completion callback. */
void scripted_scene_end(void) {
    s32 i;

    if (screen_fade_level[0] < 0.5f) {
        fade_to_black(8);
    } else {
        fade_to_black(2);
    }
    if (sound_stream_state.channels[1].state != 6 && sound_stream_state.channels[1].state != 7) {
        sound_stream_state.channels[1].state = 5;
    }
    if (sound_stream_state.channels[2].state != 6 && sound_stream_state.channels[2].state != 7) {
        sound_stream_state.channels[2].state = 5;
    }
    func_L01_00460248();
    func_L01_00460200_004B9D20(1.0f);
    packet_buffers_set_size();
    cutscene_classes_unload();
    D_L01_001DF95C = 0;
    D_L01_001DF960 = 0;
    D_L01_001DF958[0] = 0;
    scene_start_fade_level = 0;
    screen_fade_in_start(0, 12.0f);
    front_reset_frame_draw_counts();
    level_fog_red = playing_scene_004B9D20.scene_fog_red;
    level_fog_green = playing_scene_004B9D20.scene_fog_green;
    level_fog_blue = playing_scene_004B9D20.scene_fog_blue;
    level_fog_near_dist = playing_scene_004B9D20.fog_near;
    level_fog_far_dist = playing_scene_004B9D20.fog_far;
    level_fog_near_intensity = playing_scene_004B9D20.scene_fog_near_intensity;
    D_L01_001DF9F4_sda = playing_scene_004B9D20.scene_fog_far_intensity;
    fog_apply(0);
    camera_half_fov_tangent[0] = 0.62f;
    view_projection_setup();
    for (i = 0; i < playing_scene_004B9D20.actor_count; i++) {
        struct Moby *object = ((struct Moby **)&playing_scene_004B9D20.actors)[i];
        if (object != 0) {
            (*(SceneEndMobyClass **)&object->pclass)->timer--;
            (*(SceneEndMobyClass **)&object->pclass)->unk_48[(*(SceneEndMobyClass **)&object->pclass)->timer] = 0;
            *(s32 *)&object->pvar = 0;
            moby_remove(object);
            ((struct Moby **)&playing_scene_004B9D20.actors)[i] = 0;
        }
    }
    whip_rope_set_hidden(0);
    if (hero_004B9D20.body_moby != 0) {
        hero_change_to_idle(1);
        {
            f32 ground_z = raycast_down_height_front(&hero_004B9D20.pos.x, 0, 0, 0.5f);
            if (ground_z > 2.0f && fabsf(hero_004B9D20.pos.z - ground_z) < 4.5f) {
                hero_004B9D20.pos.z = ground_z;
            }
        }
        hero_004B9D20.look_cam_ready = 0;
        hero_update_item_visibility();
        if (playing_scene_004B9D20.moves_hero != 0) {
            f32 spot_ground_z = raycast_down_height_front(playing_scene_004B9D20.hero_place, 0, 0, 0.5f);
            if (spot_ground_z > 2.0f && fabsf(playing_scene_004B9D20.hero_ground_z - spot_ground_z) < 2.0f) {
                playing_scene_004B9D20.hero_ground_z = spot_ground_z;
            }
            hero_teleport(playing_scene_004B9D20.hero_place, playing_scene_004B9D20.hero_angles, 0, 1);
        }
    }
    if (D_L01_001DFC14[1] != 0) {
        ((DataView *)D_L01_001DFC14[1])->unk_34 &= 0xFFFE;
        if (D_L01_001DFC14[1] != 0) {
            u8 *first_arg = D_L01_001DFC14[1];
            void *second_arg = D_L01_001DFC14[2];
            D_L01_001DFC14[1] = 0;
            D_L01_001DFC14[2] = 0;
            talk_tree_step(first_arg, second_arg, 1);
        }
    }
    music_set_active_track_value(0x19);
    if (D_L01_001D6724_004B9D20.fn != 0 && D_L01_001EA820[0] == 0 && D_L01_001D6690_sda != 2 &&
        D_L01_001D6690_sda != 1) {
        D_L01_001D6724_004B9D20.fn(D_L01_001D6728_sda);
        D_L01_001D6724_004B9D20.fn = 0;
        D_L01_001D6724_004B9D20.arg = 0;
    }
    sequence_ship_show();
}
/* localdecomp:end func_L01_004B9D20 */

LINKER_REMNANT("asm/levels", func_L01_004BA0A0);
