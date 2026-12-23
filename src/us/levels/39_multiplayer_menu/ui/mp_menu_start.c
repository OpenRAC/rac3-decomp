#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0067C408 (src/levels/39_multiplayer_menu/L39_0067C408.c) */
/* localdecomp:start func_L39_00679950 */
typedef struct MpPlayerRecord {
    u8 _p0[0x11];
    u8 name[0x83];
    s32 f94;
    u8 b98;
    u8 _p1[4];
    u8 b9D;
} MpPlayerRecord;
typedef struct MpNetworkProfile {
    u8 _p0[0x70];
    s32 w70;
    u8 _p1[4];
    s32 w78;
    u8 _p2[0xF4];
    s32 w170;
    s32 w174;
    u8 _p3[8];
    u8 b180;
    u8 _p4;
    u8 name[0x142];
    s32 w2C4;
    u8 _p5[0x1C];
    u8 b2E4;
    u8 b2E5;
} MpNetworkProfile;
typedef struct MpMenuState {
    u8 _p0[0x30];
    u8 *f30;
    u8 _p1[8];
    s32 f3C;
    u8 _p2[0xC];
    s32 *f4C;
    MpPlayerRecord *f50;
} MpMenuState;
typedef struct MpScreenManager {
    u8 _p0[0x284];
    s32 f284;
} MpScreenManager;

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
extern void *mp_match_settings_ptr_us;
__asm__(".extern D_L39_002417C0, 16");
extern u8 net_local_game_settings_mp_us[];
extern MpScreenManager *D_L39_00247A74_00679950;
extern MpMenuState *mp_lobby_context_us;
__asm__(".extern D_L39_0024D860, 16");
extern MpNetworkProfile mp_network_state_us;
extern MpMenuState *D_001E1FD0_sda;
void mp_keyboard_polling_start_us(void);
void func_0038DA28(s32, s32, s32);
void mp_lobby_attach(s32, s32);
void mp_image_buffers_init(void);
void mp_menu_manager_start(s32, s32);
void save_slot_screen_set_mode(s32);
void mp_menu_frame_simple(void);
void mp_menu_net_wait_frame_us(void);
void mp_menu_frame(void);
void func_001954A8(void *);
s32 func_001954C0(void *);
void mp_lobby_start_us(MpMenuState *);
s32 mp_player_record_is_valid(MpPlayerRecord *);
void mp_session_prepare_us(MpPlayerRecord *);
void mp_weapon_hud_dismiss(s32);
void mp_radar_dismiss(s32);
void mp_health_readout_dismiss(s32);
void mp_overlay_screens_hide(void);
void mp_match_hud_dismiss(void);
void mp_menu_profile_load(void);
void mp_results_return_to_city_us(void);
void func_00199190(void);
void mp_game_leave_us(s32);
void *func_001206F4(void *, void *);

void mp_menu_start(void) {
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
    MpNetworkProfile *p;
    MpNetworkProfile *p1;
    MpNetworkProfile *p7;
    MpNetworkProfile *p8;
    MpPlayerRecord *g;
    MpMenuState *r;
    u8 ta;
    u8 ta1;

    size = 0xC8000;
    mp_keyboard_polling_start_us();
    func_0038DA28(0, 0, 0);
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
        D_L39_00247A74_00679950->f284 = 0x18;
        func_001954A8(mp_menu_frame_simple);
        func_001954C0(mp_menu_frame_simple);
        break;
    case 1:
        D_L39_00247A74_00679950->f284 = 0;
        func_001954A8(mp_menu_net_wait_frame_us);
        func_001954C0(mp_menu_net_wait_frame_us);
        p1 = &mp_network_state_us;
        if (p1->w174 == 0) {
            if (p1->b2E4 == 0) {
                mp_lobby_start_us(D_001E1FD0_sda);
            }
            if (p1->b2E5 != 0) {
                g = D_001E1FD0_sda->f50;
                ta1 = p1->b180;
                c1 = p1->w2C4;
                g->b9D = p1->b2E5;
                g->b98 = ta1;
                func_001206F4(g->name, (char *)p1->name);
                g->f94 = c1;
                if (mp_player_record_is_valid(g)) {
                    mp_session_prepare_us(g);
                }
            }
            func_001954A8(mp_menu_frame);
            func_001954C0(mp_menu_frame);
        } else {
            func_001954A8(mp_menu_frame_simple);
            func_001954C0(mp_menu_frame_simple);
        }
        break;
    case 2:
        D_L39_00247A74_00679950->f284 = 0;
        func_001954A8(mp_menu_frame);
        func_001954C0(mp_menu_frame);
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
            D_L39_00247A74_00679950->f284 = 0x12;
        }
        if (mode == 9) {
            D_L39_00247A74_00679950->f284 = 0x19;
        }
        p = &mp_network_state_us;
        func_001954A8(mp_menu_net_wait_frame_us);
        func_001954C0(mp_menu_net_wait_frame_us);
        mp_menu_profile_load();
        p->w170 = 0;
        if (mp_match_settings_ptr_us == net_local_game_settings_mp_us) {
            mp_match_settings_ptr_us = 0;
        }
        func_001954A8(mp_menu_frame);
        func_001954C0(mp_menu_frame);
        if (mode == 6) {
            r = D_001E1FD0_sda;
            w1 = p->w78;
            *r->f4C = w1;
            p->w78 = w1;
            w2 = p->w70;
            *(s32 *)(r->f30 + 0x28) = w2;
            p->w70 = w2;
            mp_results_return_to_city_us();
            return;
        }
        if (mode == 4) {
            return;
        }
        func_00199190();
        if (p->w174 != 0) {
            D_L39_00247A74_00679950->f284 = 0x15;
        } else {
            mp_game_leave_us(mp_lobby_context_us->f3C);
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
            D_L39_00247A74_00679950->f284 = 0x12;
        }
        func_001954A8(mp_menu_frame_simple);
        func_001954C0(mp_menu_frame_simple);
        break;
    case 8:
        p8 = &mp_network_state_us;
        g = mp_lobby_context_us->f50;
        ta = p8->b180;
        c8 = p8->w2C4;
        g->b9D = p8->b2E5;
        g->b98 = ta;
        func_001206F4(g->name, (char *)p8->name);
        g->f94 = c8;
        if (mp_player_record_is_valid(g)) {
            mp_session_prepare_us(g);
        }
        D_L39_00247A74_00679950->f284 = 0x1D;
        func_001954A8(mp_menu_frame);
        func_001954C0(mp_menu_frame);
        break;
    case 7:
        p7 = &mp_network_state_us;
        g = mp_lobby_context_us->f50;
        ta = p7->b180;
        c7 = p7->w2C4;
        g->b9D = p7->b2E5;
        g->b98 = ta;
        func_001206F4(g->name, (char *)p7->name);
        g->f94 = c7;
        if (mp_player_record_is_valid(g)) {
            mp_session_prepare_us(g);
        }
        D_L39_00247A74_00679950->f284 = 0x1D;
        func_001954A8(mp_menu_frame_simple);
        func_001954C0(mp_menu_frame_simple);
        return;
    default:
        return;
    }
}
/* localdecomp:end func_L39_00679950 */
