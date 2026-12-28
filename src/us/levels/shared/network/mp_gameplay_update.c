#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "common.h"
#include "version.h"
#include "structs/shared_audio_records.h"
#include "structs/globals_network.h"
#include "structs/network_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_005F9780 */
extern s32 game_mode_update_count_get_mp(void);
#include "vu0.h"
extern s32 D_L39_002412A8;
extern s32 *mp_local_player_count_us;
extern u32 card_dialog_flags_mp_us;
extern u8 D_L39_00242B2D;
extern s32 mp_menu_frame_count_l39_us;
extern s32 D_L39_0024BD28;
extern s32 net_session_dropped_mp_us;
extern s32 mp_last_local_player_index_us;
extern s32 split_screen_alternate_mp_us;
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern s32 D_L39_002417C4;
extern vu0_q D_L39_002435F0 __attribute__((section(".sdata")));
extern u8 net_local_player_data_mp_us[];
extern u8 net_local_game_settings_mp_us[];
extern struct MpNetworkState mp_network_state_us;
extern u8 mp_help_messages_enabled_us[];
extern s32 game_mode_push_mp(s32, s32, s32, s32, s32);
extern u8 quick_select_tap_get(void);
extern s32 save_screen_is_step_3(void);
extern s32 frame_update_is_skipped(void);
extern struct MpHero *hero_local_get_us(s32);
extern void mp_screen_fade_set(s32, s32);
extern void quick_select_hold_update_mp(s32);
extern s32 timer_tick_byte(void *);
extern void mp_menu_open(s32);
extern void mp_request_slots_update(void);
extern s32 mission_controller_get(void);
extern void game_mode_set_apply_delay(s32);
extern void draw_requests_clear_mp(void);
extern void copy_memory_aligned_us(void *, void *, s32);
extern s32 func_00195AE8(void);
extern void net_keep_client_us(s32);
extern void net_leave_session_us(void);
extern void net_clear_kept_client_us(void);
extern void func_L01_0047B558(void);
extern void count_expired_mobys(void);
extern void moby_update_all_us(void);
extern void sound_update_emitters_mp(void);
extern void gadget_page_pre_draw(void);
extern void particle_update_all_us(void);
extern void camera_update_all_mp(void);
extern void sound_update_splitscreen_mp_us(void);
extern void sound_update_mp_us(void);
extern void lights_update_us(void);
extern void shadow_direction_update_mp(void);
extern void hud_widgets_update_mp_us(s32);
extern void hud_gui_run_frame_hooks_mp(void);
extern void gui_sources_update(void);
extern void front_gui_update_context_us(s32);
extern void help_update_mp_us(void);
extern void mp_frame_counters_update_us(void);

/* One frame of multiplayer gameplay: opens another game mode when a player asks for it, updates
   the local players and the network, drops the session if the network timer passes 1500, then
   updates mobys, particles, sound and the rest of the world. */
void mp_gameplay_update_us(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 m;

    if (D_L39_002412A8 == 0 && D_L39_00242B2D == 0 && (card_dialog_flags_mp_us & 1)
        ASIA_ONLY(&& game_mode_update_count_get_mp() >= 0xB)) {
        game_mode_push_mp(4, 1, 1, 0, 0);
        return;
    }
    if (quick_select_tap_get() != 0 && D_L39_002412A8 == 0 && (card_dialog_flags_mp_us & 0x600)) {
        if (game_mode_push_mp(4, 1, 1, 0, 0) == 0) {
            return;
        }
    }
    if (save_screen_is_step_3() != 0 && D_L39_002412A8 == 0 && quick_select_tap_get() != 0) {
        if (game_mode_push_mp(4, 1, 1, 0, 0) == 0) {
            return;
        }
    }
    if (frame_update_is_skipped() != 0) {
        return;
    }
    for (i = 0; i < *mp_local_player_count_us; i++) {
        struct MpHero *o = hero_local_get_us(i);
        if (mp_menu_frame_count_l39_us >= 8 && (((struct MenuReadButtonsRepeatRecord *)o->pad)->unk_1A4 & 0x800) && D_L39_002412A8 == 0) {
            mp_screen_fade_set(i, 1);
            o->unk_2519 = 15;
        }
        quick_select_hold_update_mp(i);
        if (o->unk_2518 != 0 && timer_tick_byte(&o->unk_2519) == 2) {
            mp_menu_open(i);
        }
    }
    mp_request_slots_update();
    if (D_L39_0024BD28 != 0 && game_mode_push_mp(6, 1, 0, 0, 0) == 0) {
        game_mode_set_apply_delay(mission_controller_get() != 0);
        D_L39_0024BD28 = 0;
        return;
    }
    draw_requests_clear_mp();
    func_00195AE8();
    if ((f32)mp_network_state_us.errors > 1500.0f && mp_network_state_us.offline == 0) {
        switch (mp_network_state_us.error) {
        case 0:
            break;
        case 2:
        case 5:
        default:
            net_session_dropped_mp_us = 1;
            mp_help_messages_enabled_us[0] = 0;
            for (j = 0; j < *mp_local_player_count_us; j++) {
                struct MpHero *o = hero_local_get_us(j);
                NetPlayerBlock *p;
                if (o != 0 && (p = (NetPlayerBlock *)o->net_data) != 0 && p->unk_04 != 0) {
                    copy_memory_aligned_us(net_local_player_data_mp_us + j * 0x90, p->unk_04, 0x90);
                }
            }
            copy_memory_aligned_us(net_local_game_settings_mp_us, mp_match_settings_ptr_us, 0x1A4);
            mp_match_settings_ptr_us = net_local_game_settings_mp_us;
            net_keep_client_us(mp_network_state_us.client);
            net_leave_session_us();
            net_clear_kept_client_us();
            mp_network_state_us.offline = 1;
            mp_network_state_us.host = 1;
            for (k = 0; k < *mp_local_player_count_us; k++) {
                struct MpHero *o = hero_local_get_us(k);
                NetPlayerBlock *p;
                if (o != 0 && (p = (NetPlayerBlock *)o->net_data) != 0) {
                    p->unk_04 = net_local_player_data_mp_us + k * 0x90;
                    ((NetPlayerBlock *)o->net_data)->unk_1A4 = 0;
                    D_L39_002417C4--;
                }
            }
            break;
        }
    }
    func_L01_0047B558();
    count_expired_mobys();
    moby_update_all_us();
    sound_update_emitters_mp();
    gadget_page_pre_draw();
    particle_update_all_us();
    qzero(&D_L39_002435F0);
    if (*mp_local_player_count_us == 1) {
        camera_update_all_mp();
    }
    if (mp_last_local_player_index_us != 0) {
        if (split_screen_alternate_mp_us != 0) {
            sound_update_splitscreen_mp_us();
        }
    } else {
        sound_update_mp_us();
    }
    lights_update_us();
    shadow_direction_update_mp();
    if (split_screen_alternate_mp_us != 0) {
        hud_widgets_update_mp_us(1);
        hud_gui_run_frame_hooks_mp();
        gui_sources_update();
        for (m = 0; m < *mp_local_player_count_us; m++) {
            front_gui_update_context_us(m);
        }
        if (*mp_local_player_count_us >= 2) {
            front_gui_update_context_us(4);
        }
    }
    help_update_mp_us();
    mp_frame_counters_update_us();
}
/* localdecomp:end func_L39_005F9780 */
