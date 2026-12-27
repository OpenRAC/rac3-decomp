#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_network.h"

/* declared by functions of L39_006BA5C0.c, which this file was cut from */
void mp_game_settings_dispose(void *, s32);

/* declared by functions of L39_006BBB38.c, which this file was cut from */
extern struct MpLobbyContext *mp_lobby_context;

/* localdecomp:start func_L39_006BD988 */
__asm__(".extern D_L39_0024D760, 16");
extern u8 mp_network_state[];
extern long timer_ticks(void);
extern long divide_u64(long, long);
s32 mp_channel_filter_city(void *, s32);
void mp_channel_request_list(void *);
s32 mp_channel_neighbors(void *, s32, void *, void *);
void gui_set_screen_size_forward_marcadia(void *);

/*
 * Refresh channel choices for the saved city and update the previous and next links when the list
 * arrives.
 */
void mp_city_poll_channels(struct MpCityScreen *screen) {
    struct MpNetworkState *network = mp_network_state;
    struct MpCityPollRecord *channels = mp_lobby_context->channels;
    u8 *games = mp_lobby_context->browser;

    if ((u32)(network->city_id_7C - 0x28) < 0x3C) {
        if (mp_city_is_active(screen)) {
            if (screen->unk_318 == 0
                && (s32)divide_u64(timer_ticks(), 0x24000) - channels->unk_1A0 >= 0x3A99
                && channels->unk_199 == 0 && games[0x1C] == 0 && channels->unk_15D == 0) {
                screen->unk_318 = 1;
                if (mp_channel_filter_city(channels, network->city_id_7C)) {
                    mp_channel_request_list(channels);
                } else {
                    screen->unk_318 = 0;
                }
            } else if (channels->unk_199 == 0 && screen->unk_318 != 0) {
                screen->unk_2F8 = mp_channel_neighbors(channels, screen->world_id, screen->has_previous, screen->has_next);
                gui_set_screen_size_forward_marcadia(channels);
                screen->unk_318 = 0;
            }
        }
    }
}
/* localdecomp:end func_L39_006BD988 */

/* localdecomp:start func_L39_006BDAB8 */
__asm__(".extern D_L39_0024D760, 16");
extern long divide_u64(long arg0, long arg1);
extern void mp_net_pump(void);
s32 mp_channel_auto_pick(void *, s32, s32, s32, s32);

/*
 * Wait for channel requests and retry selection once. Return success and restore periodic updates
 * on success.
 */
s32 mp_city_choose_channel(struct MpCityScreen *screen, s32 unused, s32 channelOut, s32 cityId) {
    struct MpCityChannels *channels = mp_lobby_context->channels;
    struct MpCityChooseGames *games = mp_lobby_context->browser;
    s32 ok = 1;
    s32 start;
    s32 tries;

    channels->enabled = 0;
    games->enabled = 0;
    start = divide_u64(timer_ticks(), 0x24000);
    (void)&start;
    while (channels->unk_199 && games->unk_1C && channels->unk_15D) {
        mp_net_pump();
        if ((s32)divide_u64(timer_ticks(), 0x24000) - start > 15000) {
            ok = 0;
            goto end;
        }
    }
    end:;
    if (ok) {
        if (screen->unk_318) {
            gui_set_screen_size_forward_marcadia(channels);
            screen->unk_318 = 0;
        }
        ok = mp_channel_filter_city(channels, cityId);
    }
    for (tries = 2; tries != 0; tries--) {
        if (!ok) {
            continue;
        }
        ok = ((s32 (*)(void *))mp_channel_request_list)(channels);
        if (!ok) {
            continue;
        }
        start = divide_u64(timer_ticks(), 0x24000);
        while (channels->unk_199) {
            mp_net_pump();
            if ((s32)divide_u64(timer_ticks(), 0x24000) - start >= 15001) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            ok = mp_channel_auto_pick(channels, cityId, channelOut, -1, 0);
            if (ok) {
                break;
            }
        }
    }
    gui_set_screen_size_forward_marcadia(channels);
{
    s32 interval = 10000;
    u8 enabled = 1;
    channels->enabled = enabled;
    channels->interval = interval;
    games->enabled = enabled;
    games->interval = interval;
}
    return ok;
}
/* localdecomp:end func_L39_006BDAB8 */

/* localdecomp:start func_L39_006BDCC8 */
__asm__(".extern D_L39_00247914, 16");
extern s32 *mp_menu_manager;
extern void mp_city_set_channel(s32);

/* from rac4-decomp's func_01EEFA5C */
/* Refresh the city page from the current channel and return 1. */
s32 mp_city_reload_channel(void) {
    mp_city_set_channel(mp_menu_manager[0xE0 / 4]);
    return 1;
}
/* localdecomp:end func_L39_006BDCC8 */
