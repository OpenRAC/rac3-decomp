#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"

/* localdecomp:start func_L39_005FBF18 */
#include "vu0.h"
typedef struct {
    u8 pad0[4];
    void *p4;
    u8 pad8[0x1A4 - 8];
    s16 h1A4;
} NetPlayerBlock;
typedef struct {
    u8 pad0[8];
    s32 w8;
    u8 padC[0x168 - 0xC];
    u8 b168;
    u8 pad169[0x170 - 0x169];
    s32 w170;
    u8 pad174[0x2DC - 0x174];
    s32 w2DC;
    s32 w2E0;
} NetSessionState;
extern s32 mp_current_mode;
extern s32 *mp_local_player_count;
extern u32 card_dialog_flags_mp;
extern u8 D_L39_002429AD;
extern s32 mp_menu_frame_count_l39;
extern s32 D_L39_0024BC28;
extern s32 net_session_dropped_mp;
extern s32 mp_last_local_player_index;
extern s32 split_screen_alternate_mp;
extern void *mp_match_settings_ptr;
extern s32 D_L39_00241644;
extern vu0_q D_L39_002434B0 __attribute__((section(".sdata")));
extern u8 net_local_player_data_mp[];
extern u8 net_local_game_settings_mp[];
extern NetSessionState mp_network_state;
extern u8 mp_help_messages_enabled[];
extern s32 game_mode_push_mp(s32, s32, s32, s32, s32);
extern u8 quick_select_tap_get(void);
extern s32 save_screen_is_step_3(void);
extern s32 func_L02_004E49E8_005FBF18(void);
extern u8 *hero_local_get(s32);
extern void mp_screen_fade_set(s32, s32);
extern void quick_select_hold_update_mp(s32);
extern s32 fast_subtract_rotations_cf(void *);
extern void mp_menu_open(s32);
extern void mp_request_slots_update(void);
extern s32 mission_controller_get(void);
extern void game_mode_set_apply_delay(s32);
extern void draw_requests_clear_mp(void);
extern void copy_memory_aligned(void *, void *, s32);
extern s32 net_update(void);
extern void net_keep_client(s32);
extern void net_leave_session(void);
extern void net_clear_kept_client(void);
extern void func_L01_0047EDB8_005FBF18(void);
extern void func_L01_00438EA0(void);
extern void moby_update_all(void);
extern void sound_update_emitters_mp(void);
extern void gadget_page_pre_draw(void);
extern void particle_update_all(void);
extern void camera_update_all_mp(void);
extern void sound_update_splitscreen_mp(void);
extern void sound_update_mp(void);
extern void lights_update(void);
extern void shadow_direction_update_mp(void);
extern void hud_widgets_update_mp(s32);
extern void hud_gui_run_frame_hooks_mp(void);
extern void gui_sources_update(void);
extern void front_gui_update_context(s32);
extern void help_update_mp(void);
extern void mp_frame_counters_update(void);

/* One frame of multiplayer gameplay: opens another game mode when a player asks for it, updates
   the local players and the network, drops the session if the network timer passes 1250, then
   updates mobys, particles, sound and the rest of the world. */
void mp_gameplay_update(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 m;

    if (mp_current_mode == 0 && D_L39_002429AD == 0 && (card_dialog_flags_mp & 1)) {
        game_mode_push_mp(4, 1, 1, 0, 0);
        return;
    }
    if (quick_select_tap_get() != 0 && mp_current_mode == 0 && (card_dialog_flags_mp & 0x600)) {
        if (game_mode_push_mp(4, 1, 1, 0, 0) == 0) {
            return;
        }
    }
    if (save_screen_is_step_3() != 0 && mp_current_mode == 0 && quick_select_tap_get() != 0) {
        if (game_mode_push_mp(4, 1, 1, 0, 0) == 0) {
            return;
        }
    }
    if (func_L02_004E49E8_005FBF18() != 0) {
        return;
    }
    for (i = 0; i < *mp_local_player_count; i++) {
        u8 *ratchet = hero_local_get(i);
        if (mp_menu_frame_count_l39 >= 8 && (*(s32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A4) & 0x800) && mp_current_mode == 0) {
            mp_screen_fade_set(i, 1);
            ratchet[0x2519] = 15;
        }
        quick_select_hold_update_mp(i);
        if (ratchet[0x2518] != 0 && fast_subtract_rotations_cf(ratchet + 0x2519) == 2) {
            mp_menu_open(i);
        }
    }
    mp_request_slots_update();
    if (D_L39_0024BC28 != 0 && game_mode_push_mp(6, 1, 0, 0, 0) == 0) {
        game_mode_set_apply_delay(mission_controller_get() != 0);
        D_L39_0024BC28 = 0;
        return;
    }
    draw_requests_clear_mp();
    /* Past the time limit the match settings and each player's block are copied to static
       buffers so they survive leaving the session. */
    net_update();
    if ((f32)mp_network_state.w2E0 > 1250.0f && mp_network_state.w170 == 0) {
        switch (mp_network_state.w2DC) {
        case 0:
            break;
        case 2:
        case 5:
        default:
            net_session_dropped_mp = 1;
            mp_help_messages_enabled[0] = 0;
            for (j = 0; j < *mp_local_player_count; j++) {
                u8 *ratchet = hero_local_get(j);
                NetPlayerBlock *block;
                if (ratchet != 0 && (block = *(NetPlayerBlock **)(ratchet + 0x2558)) != 0 && block->p4 != 0) {
                    copy_memory_aligned(net_local_player_data_mp + j * 0x90, block->p4, 0x90);
                }
            }
            copy_memory_aligned(net_local_game_settings_mp, mp_match_settings_ptr, 0x1A4);
            mp_match_settings_ptr = net_local_game_settings_mp;
            net_keep_client(mp_network_state.w8);
            net_leave_session();
            net_clear_kept_client();
            mp_network_state.w170 = 1;
            mp_network_state.b168 = 1;
            for (k = 0; k < *mp_local_player_count; k++) {
                u8 *ratchet = hero_local_get(k);
                NetPlayerBlock *block;
                if (ratchet != 0 && (block = *(NetPlayerBlock **)(ratchet + 0x2558)) != 0) {
                    block->p4 = net_local_player_data_mp + k * 0x90;
                    (*(NetPlayerBlock **)(ratchet + 0x2558))->h1A4 = 0;
                    D_L39_00241644--;
                }
            }
            break;
        }
    }
    func_L01_0047EDB8_005FBF18();
    func_L01_00438EA0();
    moby_update_all();
    sound_update_emitters_mp();
    gadget_page_pre_draw();
    particle_update_all();
    qzero(&D_L39_002434B0);
    if (*mp_local_player_count == 1) {
        camera_update_all_mp();
    }
    if (mp_last_local_player_index != 0) {
        if (split_screen_alternate_mp != 0) {
            sound_update_splitscreen_mp();
        }
    } else {
        sound_update_mp();
    }
    lights_update();
    shadow_direction_update_mp();
    if (split_screen_alternate_mp != 0) {
        hud_widgets_update_mp(1);
        hud_gui_run_frame_hooks_mp();
        gui_sources_update();
        for (m = 0; m < *mp_local_player_count; m++) {
            front_gui_update_context(m);
        }
        if (*mp_local_player_count >= 2) {
            front_gui_update_context(4);
        }
    }
    help_update_mp();
    mp_frame_counters_update();
}
/* localdecomp:end func_L39_005FBF18 */
