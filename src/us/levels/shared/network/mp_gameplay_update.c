#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L39_005FBF18 (src/levels/shared/L39_005FBF18.c). */
#include "common.h"

/* localdecomp:start func_L39_005F9780 */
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
extern s32 D_L39_002412A8;
extern s32 *mp_local_player_count_us;
extern u32 card_dialog_flags_mp_us;
extern u8 D_L39_00242B2D;
extern s32 mp_menu_frame_count_l39_us;
extern s32 D_L39_0024BD28;
extern s32 net_session_dropped_mp_us;
extern s32 mp_last_local_player_index_us;
extern s32 split_screen_alternate_mp_us;
extern void *mp_match_settings_ptr_us;
extern s32 D_L39_002417C4;
extern vu0_q D_L39_002435F0 __attribute__((section(".sdata")));
extern u8 net_local_player_data_mp_us[];
extern u8 net_local_game_settings_mp_us[];
extern NetSessionState mp_network_state_us;
extern u8 mp_help_messages_enabled_us[];
extern s32 game_mode_push_mp(s32, s32, s32, s32, s32);
extern u8 quick_select_tap_get(void);
extern s32 save_screen_is_step_3(void);
extern s32 frame_update_is_skipped(void);
extern u8 *hero_local_get(s32);
extern void mp_screen_fade_set(s32, s32);
extern void quick_select_hold_update_mp(s32);
extern s32 fast_subtract_rotations_cf(void *);
extern void mp_menu_open(s32);
extern void mp_request_slots_update(void);
extern s32 mission_controller_get(void);
extern void game_mode_set_apply_delay(s32);
extern void draw_requests_clear_mp(void);
extern void func_00388550(void *, void *, s32);
extern s32 func_00195AE8(void);
extern void func_00197618(s32);
extern void func_00196128(void);
extern void func_00197628(void);
extern void func_L01_0047B558(void);
extern void func_L01_00435DE0(void);
extern void func_003C7AE8(void);
extern void sound_update_emitters_mp(void);
extern void gadget_page_pre_draw(void);
extern void func_003C7DE0(void);
extern void camera_update_all_mp(void);
extern void func_L39_005EFFE8(void);
extern void func_L39_005EF018(void);
extern void func_003CB5B0(void);
extern void shadow_direction_update_mp(void);
extern void hud_widgets_update_mp(s32);
extern void hud_gui_run_frame_hooks_mp(void);
extern void gui_sources_update(void);
extern void func_003ADAE0(s32);
extern void help_update_mp(void);
extern void mp_frame_counters_update_us(void);

void mp_gameplay_update_us(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 m;

    if (D_L39_002412A8 == 0 && D_L39_00242B2D == 0 && (card_dialog_flags_mp_us & 1)) {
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
        u8 *o = hero_local_get(i);
        if (mp_menu_frame_count_l39_us >= 8 && (*(s32 *)(*(u8 **)(o + 0x2534) + 0x1A4) & 0x800) && D_L39_002412A8 == 0) {
            mp_screen_fade_set(i, 1);
            o[0x2519] = 15;
        }
        quick_select_hold_update_mp(i);
        if (o[0x2518] != 0 && fast_subtract_rotations_cf(o + 0x2519) == 2) {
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
    if ((f32)mp_network_state_us.w2E0 > 1500.0f && mp_network_state_us.w170 == 0) {
        switch (mp_network_state_us.w2DC) {
        case 0:
            break;
        case 2:
        case 5:
        default:
            net_session_dropped_mp_us = 1;
            mp_help_messages_enabled_us[0] = 0;
            for (j = 0; j < *mp_local_player_count_us; j++) {
                u8 *o = hero_local_get(j);
                NetPlayerBlock *p;
                if (o != 0 && (p = *(NetPlayerBlock **)(o + 0x2558)) != 0 && p->p4 != 0) {
                    func_00388550(net_local_player_data_mp_us + j * 0x90, p->p4, 0x90);
                }
            }
            func_00388550(net_local_game_settings_mp_us, mp_match_settings_ptr_us, 0x1A4);
            mp_match_settings_ptr_us = net_local_game_settings_mp_us;
            func_00197618(mp_network_state_us.w8);
            func_00196128();
            func_00197628();
            mp_network_state_us.w170 = 1;
            mp_network_state_us.b168 = 1;
            for (k = 0; k < *mp_local_player_count_us; k++) {
                u8 *o = hero_local_get(k);
                NetPlayerBlock *p;
                if (o != 0 && (p = *(NetPlayerBlock **)(o + 0x2558)) != 0) {
                    p->p4 = net_local_player_data_mp_us + k * 0x90;
                    (*(NetPlayerBlock **)(o + 0x2558))->h1A4 = 0;
                    D_L39_002417C4--;
                }
            }
            break;
        }
    }
    func_L01_0047B558();
    func_L01_00435DE0();
    func_003C7AE8();
    sound_update_emitters_mp();
    gadget_page_pre_draw();
    func_003C7DE0();
    qzero(&D_L39_002435F0);
    if (*mp_local_player_count_us == 1) {
        camera_update_all_mp();
    }
    if (mp_last_local_player_index_us != 0) {
        if (split_screen_alternate_mp_us != 0) {
            func_L39_005EFFE8();
        }
    } else {
        func_L39_005EF018();
    }
    func_003CB5B0();
    shadow_direction_update_mp();
    if (split_screen_alternate_mp_us != 0) {
        hud_widgets_update_mp(1);
        hud_gui_run_frame_hooks_mp();
        gui_sources_update();
        for (m = 0; m < *mp_local_player_count_us; m++) {
            func_003ADAE0(m);
        }
        if (*mp_local_player_count_us >= 2) {
            func_003ADAE0(4);
        }
    }
    help_update_mp();
    mp_frame_counters_update_us();
}
/* localdecomp:end func_L39_005F9780 */
