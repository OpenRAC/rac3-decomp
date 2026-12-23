#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_start.h"

typedef struct { int a, b, c; } T;

/* localdecomp:start func_L39_0067C408 */
/*
 * mp_menu_start: Starts the multiplayer menu program after it is loaded. `mp_menu_entry_mode` holds
 * the entry mode (it is reset to -1 here); the function frees the loading arena
 * (`mp_lobby_attach` with 0xC8000 bytes), starts the scene and the screen manager's memory
 * (`mp_menu_manager_start`) and then picks the first screen by writing its id to the screen manager's
 * +0x284 (`mp_menu_manager`): mode 0 is a fresh start (screen 0x18, the ONLINE PLAY / LOCAL PLAY
 * menu), mode 1 a return with the profile already chosen (screen 0, the profiles), mode 2 a
 * plain return, modes 3 to 6 and 9 come back from a match (screen 0x12, the game over screen,
 * or 0x19 online play, or 0x15 the local game setup, according to the mode and the player
 * count), modes 7 and 8 return to the profiles (0x1D). It also copies the chosen profile's name
 * and flags (`mp_network_state`) into the player record and sets the frame function (`mp_menu_net_wait_frame`,
 * `mp_menu_frame` or `mp_menu_frame_simple`) with `net_set_wait_begin` and `net_set_wait_update`. For modes 4 to
 * 9 it first runs the per-player GUI setup (`mp_weapon_hud_dismiss`, `mp_radar_dismiss`,
 * `mp_health_readout_dismiss`, `mp_overlay_screens_hide`, `mp_match_hud_dismiss`) unless `current_level_mp` is 0x27.
 */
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

extern s32 mp_menu_memory_start;
__asm__(".extern D_L39_0024027C, 16");
extern s32 mp_menu_memory_end;
__asm__(".extern D_L39_00240280, 16");
extern s32 mp_menu_entry_mode;
__asm__(".extern D_L39_00241440, 16");
extern s32 current_level_mp;
__asm__(".extern D_L39_002412DC, 16");
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00241120, 16");
extern void *mp_match_settings_ptr;
__asm__(".extern D_L39_00241640, 16");
extern u8 net_local_game_settings_mp[];
extern MpScreenManager *mp_menu_manager;
extern MpMenuState *mp_lobby_context;
__asm__(".extern D_L39_0024D760, 16");
extern MpNetworkProfile mp_network_state;
extern MpMenuState *mp_lobby_context_sda;
void mp_keyboard_polling_start(void);
void gfx_set_fill_color(s32, s32, s32);
void mp_lobby_attach(s32, s32);
void mp_image_buffers_init(void);
void mp_menu_manager_start(s32, s32);
void save_slot_screen_set_mode(s32);
void mp_menu_frame_simple(void);
void mp_menu_net_wait_frame(void);
void mp_menu_frame(void);
void net_set_wait_begin(void *);
s32 net_set_wait_update(void *);
void mp_lobby_start(MpMenuState *);
s32 mp_player_record_is_valid(MpPlayerRecord *);
void mp_session_prepare(MpPlayerRecord *);
void mp_weapon_hud_dismiss(s32);
void mp_radar_dismiss(s32);
void mp_health_readout_dismiss(s32);
void mp_overlay_screens_hide(void);
void mp_match_hud_dismiss(void);
void mp_menu_profile_load(void);
void mp_results_return_to_city(void);
void net_reset_room_data(void);
void mp_game_leave(s32);
void *mp_strcpy(void *, void *);

void mp_menu_start(void) {
    s32 entry_mode;
    s32 rest_size;
    s32 flags_1;
    s32 flags_7;
    s32 flags_8;
    s32 word_78;
    s32 word_70;
    s32 arena_size;
    s32 arena_base;
    s32 player;
    MpNetworkProfile *profile;
    MpNetworkProfile *profile_1;
    MpNetworkProfile *profile_7;
    MpNetworkProfile *profile_8;
    MpPlayerRecord *slot;
    MpMenuState *menu_obj;
    u8 byte_180;
    u8 byte_180_1;

    arena_size = 0xC8000;
    mp_keyboard_polling_start();
    gfx_set_fill_color(0, 0, 0);
    arena_base = mp_menu_memory_start;
    rest_size = mp_menu_memory_end - arena_base;
    rest_size -= arena_size;
    entry_mode = mp_menu_entry_mode;
    mp_menu_entry_mode = -1;
    mp_lobby_attach(arena_base, 0xC8000);
    mp_image_buffers_init();
    mp_menu_manager_start(mp_menu_memory_start + arena_size, rest_size);
    save_slot_screen_set_mode(10);
    switch (entry_mode) {
    case 0:
        mp_menu_manager->f284 = 0x18;
        net_set_wait_begin(mp_menu_frame_simple);
        net_set_wait_update(mp_menu_frame_simple);
        break;
    case 1:
        mp_menu_manager->f284 = 0;
        net_set_wait_begin(mp_menu_net_wait_frame);
        net_set_wait_update(mp_menu_net_wait_frame);
        profile_1 = &mp_network_state;
        if (profile_1->w174 == 0) {
            if (profile_1->b2E4 == 0) {
                mp_lobby_start(mp_lobby_context_sda);
            }
            if (profile_1->b2E5 != 0) {
                slot = mp_lobby_context_sda->f50;
                byte_180_1 = profile_1->b180;
                flags_1 = profile_1->w2C4;
                slot->b9D = profile_1->b2E5;
                slot->b98 = byte_180_1;
                mp_strcpy(slot->name, (char *)profile_1->name);
                slot->f94 = flags_1;
                if (mp_player_record_is_valid(slot)) {
                    mp_session_prepare(slot);
                }
            }
            net_set_wait_begin(mp_menu_frame);
            net_set_wait_update(mp_menu_frame);
        } else {
            net_set_wait_begin(mp_menu_frame_simple);
            net_set_wait_update(mp_menu_frame_simple);
        }
        break;
    case 2:
        mp_menu_manager->f284 = 0;
        net_set_wait_begin(mp_menu_frame);
        net_set_wait_update(mp_menu_frame);
        break;
    case 4:
    case 6:
    case 9:
        if (current_level_mp != 0x27) {
            for (player = 0; player < *mp_local_player_count; player++) {
                mp_weapon_hud_dismiss(player);
                mp_radar_dismiss(player);
                mp_health_readout_dismiss(player);
            }
            mp_overlay_screens_hide();
            mp_match_hud_dismiss();
        }
        if (entry_mode == 4) {
            mp_menu_manager->f284 = 0x12;
        }
        if (entry_mode == 9) {
            mp_menu_manager->f284 = 0x19;
        }
        profile = &mp_network_state;
        net_set_wait_begin(mp_menu_net_wait_frame);
        net_set_wait_update(mp_menu_net_wait_frame);
        mp_menu_profile_load();
        profile->w170 = 0;
        if (mp_match_settings_ptr == net_local_game_settings_mp) {
            mp_match_settings_ptr = 0;
        }
        net_set_wait_begin(mp_menu_frame);
        net_set_wait_update(mp_menu_frame);
        if (entry_mode == 6) {
            menu_obj = mp_lobby_context_sda;
            word_78 = profile->w78;
            *menu_obj->f4C = word_78;
            profile->w78 = word_78;
            word_70 = profile->w70;
            *(s32 *)(menu_obj->f30 + 0x28) = word_70;
            profile->w70 = word_70;
            mp_results_return_to_city();
            return;
        }
        if (entry_mode == 4) {
            return;
        }
        net_reset_room_data();
        if (profile->w174 != 0) {
            mp_menu_manager->f284 = 0x15;
        } else {
            mp_game_leave(mp_lobby_context->f3C);
        }
        return;
    case 3:
    case 5:
        if (current_level_mp != 0x27) {
            for (player = 0; player < *mp_local_player_count; player++) {
                mp_weapon_hud_dismiss(player);
                mp_radar_dismiss(player);
                mp_health_readout_dismiss(player);
            }
            mp_overlay_screens_hide();
            mp_match_hud_dismiss();
        }
        if (entry_mode == 5) {
            mp_results_return_to_city();
        } else {
            mp_menu_manager->f284 = 0x12;
        }
        net_set_wait_begin(mp_menu_frame_simple);
        net_set_wait_update(mp_menu_frame_simple);
        break;
    case 8:
        profile_8 = &mp_network_state;
        slot = mp_lobby_context->f50;
        byte_180 = profile_8->b180;
        flags_8 = profile_8->w2C4;
        slot->b9D = profile_8->b2E5;
        slot->b98 = byte_180;
        mp_strcpy(slot->name, (char *)profile_8->name);
        slot->f94 = flags_8;
        if (mp_player_record_is_valid(slot)) {
            mp_session_prepare(slot);
        }
        mp_menu_manager->f284 = 0x1D;
        net_set_wait_begin(mp_menu_frame);
        net_set_wait_update(mp_menu_frame);
        break;
    case 7:
        profile_7 = &mp_network_state;
        slot = mp_lobby_context->f50;
        byte_180 = profile_7->b180;
        flags_7 = profile_7->w2C4;
        slot->b9D = profile_7->b2E5;
        slot->b98 = byte_180;
        mp_strcpy(slot->name, (char *)profile_7->name);
        slot->f94 = flags_7;
        if (mp_player_record_is_valid(slot)) {
            mp_session_prepare(slot);
        }
        mp_menu_manager->f284 = 0x1D;
        net_set_wait_begin(mp_menu_frame_simple);
        net_set_wait_update(mp_menu_frame_simple);
        return;
    default:
        return;
    }
}
/* localdecomp:end func_L39_0067C408 */
