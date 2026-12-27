#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

extern struct MpNetworkState mp_network_state_us[];
s32 net_get_request_status_us(void);
s32 net_get_request_status_us(void);
s32 net_get_request_status_us(void);
s32 net_get_request_status_us(void);
s32 net_get_request_status_us(void);
s32 net_get_request_status_us(void);
s32 net_get_request_status_us(void);
extern s32 net_get_request_status_us(void);

/* localdecomp:start func_L39_006D6030 */
s32 net_get_request_status_us(void);
s32 net_session_is_open_us(void);
s32 net_get_world_id_us(void);
s32 mp_news_retry(void *);
s32 mp_buddies_retry(void *);
s32 mp_clan_retry_lists(void *);
s32 mp_ignore_retry(u8 *);
s32 mp_ladder_retry(void *);
s32 mp_cities_retry(u8 *);
s32 mp_game_list_poll(void *);
s32 mp_game_poll(void *);
s32 mp_channel_poll(void *);

typedef struct UpdateLobby {
    u8 pad0[0x10];
    s32 error;
    s32 first_error;
    u8 pad18[0x34 - 0x18];
    void *buddies;
    void *clan;
    void *game;
    void *ignored;
    void *ladder;
    u8 pad48[0x4C - 0x48];
    void *channels;
    u8 pad50[0x54 - 0x50];
    void *service;
    u8 pad58[0x70 - 0x58];
    void *game_list;
    u8 has_game_list;
    u8 pad75[0x78 - 0x75];
    void *cities;
    u8 pad7C[0x80 - 0x7C];
    s32 counter;
    s32 counter2;
} UpdateLobby;

/* Updates a menu object: returns 0 if a global flag is clear; if an error or a 0x3C-frame hold
 * occurs sets its status to 8 and returns 0; updates its child widgets and returns the result of
 * the last child check. */
s32 mp_lobby_update_us(UpdateLobby *menu_obj)
{
    s32 r;
    r = 1;
    if (mp_network_state_us->active == 0) {
        return 0;
    }
    if (net_get_request_status_us() != 0) {
        menu_obj->error = 8;
        if (menu_obj->first_error == 0) {
            menu_obj->first_error = 8;
        }
        r = 0;
    }
    if (mp_network_state_us->error != 0) {
        menu_obj->counter++;
    } else {
        menu_obj->counter = 0;
    }
    if (menu_obj->counter > 0x3C) {
        menu_obj->error = 8;
        if (menu_obj->first_error == 0) {
            menu_obj->first_error = 8;
        }
        r = 0;
    }
    if (net_session_is_open_us() != 0) {
        if (mp_network_state_us->update_status != 0) {
            menu_obj->counter2++;
        } else {
            menu_obj->counter2 = 0;
        }
        if (menu_obj->counter2 > 0x3C) {
            menu_obj->error = 8;
            if (menu_obj->first_error == 0) {
                menu_obj->first_error = 8;
            }
            r = 0;
        }
    }
    if (menu_obj->service != 0) {
        mp_news_retry(menu_obj->service);
    }
    if (menu_obj->buddies != 0) {
        mp_buddies_retry(menu_obj->buddies);
    }
    if (menu_obj->clan != 0) {
        mp_clan_retry_lists(menu_obj->clan);
    }
    if (menu_obj->ignored != 0) {
        mp_ignore_retry(menu_obj->ignored);
    }
    if (menu_obj->ladder != 0) {
        mp_ladder_retry(menu_obj->ladder);
    }
    if (menu_obj->cities != 0) {
        mp_cities_retry(menu_obj->cities);
    }
    if (r != 0) {
        if (menu_obj->has_game_list) {
            r = mp_game_list_poll(menu_obj->game_list);
        }
        if (r != 0) {
            if (menu_obj->game != 0 && ~net_get_world_id_us() != 0) {
                r = mp_game_poll(menu_obj->game);
            }
            if (r != 0 && menu_obj->channels != 0) {
                r = mp_channel_poll(menu_obj->channels);
            }
        }
    }
    return r;
}
/* localdecomp:end func_L39_006D6030 */
