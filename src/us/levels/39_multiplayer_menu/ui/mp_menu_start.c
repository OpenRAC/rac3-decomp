#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/globals_network.h"
#include "structs/hero.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_00679950 */
typedef struct MpMenuState {
    u8 _p0[0x30];
    u8 *unk_30;
    u8 _p1[8];
    s32 unk_3C;
    u8 _p2[0xC];
    s32 *channels;
    struct MpLobbyContextConnection *unk_50;
} MpMenuState;

extern s32 D_L39_002403FC_00679950;
__asm__(".extern D_L39_002403FC_00679950, 16");
extern s32 D_L39_00240400_00679950;
__asm__(".extern D_L39_00240400_00679950, 16");
extern s32 mp_profiles_start_state_us;
__asm__(".extern D_L39_002415C0, 16");
extern s32 current_level_mp_us;
__asm__(".extern D_L39_0024145C, 16");
extern s32 *mp_local_player_count_us;
__asm__(".extern D_L39_002412A0, 16");
extern struct MpMatchSettings *mp_match_settings_ptr_us;
__asm__(".extern D_L39_002417C0, 16");
extern u8 net_local_game_settings_mp_us[];
extern struct MpMenuManager *D_L39_00247A74_00679950;
extern struct MpLobbyContext *mp_lobby_context_us;
__asm__(".extern D_L39_0024D860, 16");
extern struct MpNetworkState mp_network_state_us;
extern MpMenuState *D_001E1FD0_sda;

typedef struct {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ s32 unk_28;
} MpMenuStateUnk30;

void mp_keyboard_polling_start_us(void);
void gfx_set_fill_color_us(s32, s32, s32);
void mp_lobby_attach(s32, s32);
void mp_image_buffers_init(void);
void mp_menu_manager_start(s32, s32);
void save_slot_screen_set_mode(s32);
void mp_menu_frame_simple_us(void);
void mp_menu_net_wait_frame_us(void);
void mp_menu_frame(void);
void net_set_wait_begin_us(void *);
s32 net_set_wait_update_us(void *);
void mp_lobby_start_us(MpMenuState *);
s32 mp_player_record_is_valid(struct MpLobbyContextConnection *);
void mp_session_prepare_us(struct MpLobbyContextConnection *);
void mp_weapon_hud_dismiss(s32);
void mp_radar_dismiss(s32);
void mp_health_readout_dismiss(s32);
void mp_overlay_screens_hide(void);
void mp_match_hud_dismiss(void);
void mp_menu_profile_load_us(void);
void mp_results_return_to_city_us(void);
void net_reset_room_data_us(void);
void mp_game_leave_us(s32);
void *mp_strcpy_us(void *, void *);

/* Starts the multiplayer menu and runs it until it closes. */
void mp_menu_start_us(void) {
    s32 mode;
    s32 t;
    s32 c1;
    s32 c7;
    s32 c8;
    s32 w1;
    s32 w2;
    s32 size;
    s32 base;
    s32 i;
    struct MpNetworkState *p;
    struct MpNetworkState *p1;
    struct MpNetworkState *p7;
    struct MpNetworkState *p8;
    struct MpLobbyContextConnection *g;
    MpMenuState *r;
    u8 ta;
    u8 ta1;

    size = 0xC8000;
    mp_keyboard_polling_start_us();
    gfx_set_fill_color_us(0, 0, 0);
    base = D_L39_002403FC_00679950;
    t = D_L39_00240400_00679950 - base;
    t -= size;
    mode = mp_profiles_start_state_us;
    mp_profiles_start_state_us = -1;
    mp_lobby_attach(base, 0xC8000);
    mp_image_buffers_init();
    mp_menu_manager_start(D_L39_002403FC_00679950 + size, t);
    save_slot_screen_set_mode(10);
    switch (mode) {
    case 0:
        D_L39_00247A74_00679950->goto_id = 0x18;
        net_set_wait_begin_us(mp_menu_frame_simple_us);
        net_set_wait_update_us(mp_menu_frame_simple_us);
        break;
    case 1:
        D_L39_00247A74_00679950->goto_id = 0;
        net_set_wait_begin_us(mp_menu_net_wait_frame_us);
        net_set_wait_update_us(mp_menu_net_wait_frame_us);
        p1 = &mp_network_state_us;
        if (p1->game_type == 0) {
            if (p1->active == 0) {
                mp_lobby_start_us(D_001E1FD0_sda);
            }
            if (p1->unk_2E5 != 0) {
                g = D_001E1FD0_sda->unk_50;
                ta1 = p1->online;
                c1 = p1->port;
                g->unk_9D = p1->unk_2E5;
                g->unk_98 = ta1;
                mp_strcpy_us(g->name, (&p1->unk_182));
                g->unk_94 = c1;
                if (mp_player_record_is_valid(g)) {
                    mp_session_prepare_us(g);
                }
            }
            net_set_wait_begin_us(mp_menu_frame);
            net_set_wait_update_us(mp_menu_frame);
        } else {
            net_set_wait_begin_us(mp_menu_frame_simple_us);
            net_set_wait_update_us(mp_menu_frame_simple_us);
        }
        break;
    case 2:
        D_L39_00247A74_00679950->goto_id = 0;
        net_set_wait_begin_us(mp_menu_frame);
        net_set_wait_update_us(mp_menu_frame);
        break;
    case 4:
    case 6:
    case 9:
        if (current_level_mp_us != 0x27) {
            for (i = 0; i < *mp_local_player_count_us; i++) {
                mp_weapon_hud_dismiss(i);
                mp_radar_dismiss(i);
                mp_health_readout_dismiss(i);
            }
            mp_overlay_screens_hide();
            mp_match_hud_dismiss();
        }
        if (mode == 4) {
            D_L39_00247A74_00679950->goto_id = 0x12;
        }
        if (mode == 9) {
            D_L39_00247A74_00679950->goto_id = 0x19;
        }
        p = &mp_network_state_us;
        net_set_wait_begin_us(mp_menu_net_wait_frame_us);
        net_set_wait_update_us(mp_menu_net_wait_frame_us);
        mp_menu_profile_load_us();
        p->offline = 0;
        if (mp_match_settings_ptr_us == net_local_game_settings_mp_us) {
            mp_match_settings_ptr_us = 0;
        }
        net_set_wait_begin_us(mp_menu_frame);
        net_set_wait_update_us(mp_menu_frame);
        if (mode == 6) {
            r = D_001E1FD0_sda;
            w1 = p->channel_id;
            *r->channels = w1;
            p->channel_id = w1;
            w2 = p->city_id;
            ((MpMenuStateUnk30 *)r->unk_30)->unk_28 = w2;
            p->city_id = w2;
            mp_results_return_to_city_us();
            return;
        }
        if (mode == 4) {
            return;
        }
        net_reset_room_data_us();
        if (p->game_type != 0) {
            D_L39_00247A74_00679950->goto_id = 0x15;
        } else {
            mp_game_leave_us(mp_lobby_context_us->games);
        }
        return;
    case 3:
    case 5:
        if (current_level_mp_us != 0x27) {
            for (i = 0; i < *mp_local_player_count_us; i++) {
                mp_weapon_hud_dismiss(i);
                mp_radar_dismiss(i);
                mp_health_readout_dismiss(i);
            }
            mp_overlay_screens_hide();
            mp_match_hud_dismiss();
        }
        if (mode == 5) {
            mp_results_return_to_city_us();
        } else {
            D_L39_00247A74_00679950->goto_id = 0x12;
        }
        net_set_wait_begin_us(mp_menu_frame_simple_us);
        net_set_wait_update_us(mp_menu_frame_simple_us);
        break;
    case 8:
        p8 = &mp_network_state_us;
        g = mp_lobby_context_us->connection;
        ta = p8->online;
        c8 = p8->port;
        g->unk_9D = p8->unk_2E5;
        g->unk_98 = ta;
        mp_strcpy_us(g->name, (&p8->unk_182));
        g->unk_94 = c8;
        if (mp_player_record_is_valid(g)) {
            mp_session_prepare_us(g);
        }
        D_L39_00247A74_00679950->goto_id = 0x1D;
        net_set_wait_begin_us(mp_menu_frame);
        net_set_wait_update_us(mp_menu_frame);
        break;
    case 7:
        p7 = &mp_network_state_us;
        g = mp_lobby_context_us->connection;
        ta = p7->online;
        c7 = p7->port;
        g->unk_9D = p7->unk_2E5;
        g->unk_98 = ta;
        mp_strcpy_us(g->name, (&p7->unk_182));
        g->unk_94 = c7;
        if (mp_player_record_is_valid(g)) {
            mp_session_prepare_us(g);
        }
        D_L39_00247A74_00679950->goto_id = 0x1D;
        net_set_wait_begin_us(mp_menu_frame_simple_us);
        net_set_wait_update_us(mp_menu_frame_simple_us);
        return;
    default:
        return;
    }
}
/* localdecomp:end func_L39_00679950 */
