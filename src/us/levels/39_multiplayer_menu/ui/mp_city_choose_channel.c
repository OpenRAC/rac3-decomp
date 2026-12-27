#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"

extern struct MpLobbyContext *mp_lobby_context_us;
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
s32 mp_channel_filter_city(void *, s32);
void mp_channel_request_list_us(void *);
void gui_set_screen_size_forward_marcadia(void *);

/* localdecomp:start func_L39_006BAFA0 */
__asm__(".extern D_L39_0024D860, 16");
extern long divide_u64_us(long arg0, long arg1);
extern void mp_net_pump_us(void);
s32 mp_channel_auto_pick_us(void *, s32, s32, s32, s32);

/* Network setup routine: waits (up to 15000 ticks) for pending flags to clear, then runs up to two
 * attempts of `mp_channel_request_list_us` and `mp_channel_auto_pick_us` on the connection, and sets two status bytes
 * and a 10000 limit; returns 1 on success. */
s32 mp_city_choose_channel_us(struct MpCityScreen *page, s32 arg1, s32 arg2, s32 room) {
    struct MpCityChannels *a = mp_lobby_context_us->channels;
    struct MpCityChooseGames *b = mp_lobby_context_us->browser;
    s32 ok = 1;
    s32 start;
    s32 tries;

    a->enabled = 0;
    b->enabled = 0;
    start = divide_u64_us(timer_ticks_us(), 0x24000);
    (void)&start;
    while (a->unk_199 && b->unk_1C && a->unk_15D) {
        mp_net_pump_us();
        if ((s32)divide_u64_us(timer_ticks_us(), 0x24000) - start > 15000) {
            ok = 0;
            goto end;
        }
    }
    end:;
    if (ok) {
        if (page->unk_318) {
            gui_set_screen_size_forward_marcadia(a);
            page->unk_318 = 0;
        }
        ok = mp_channel_filter_city(a, room);
    }
    for (tries = 2; tries != 0; tries--) {
        if (!ok) {
            continue;
        }
        ok = ((s32 (*)(void *))mp_channel_request_list_us)(a);
        if (!ok) {
            continue;
        }
        start = divide_u64_us(timer_ticks_us(), 0x24000);
        while (a->unk_199) {
            mp_net_pump_us();
            if ((s32)divide_u64_us(timer_ticks_us(), 0x24000) - start >= 15001) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            ok = mp_channel_auto_pick_us(a, room, arg2, -1, 0);
            if (ok) {
                break;
            }
        }
    }
    gui_set_screen_size_forward_marcadia(a);
{
    s32 lim = 10000;
    u8 on = 1;
    a->enabled = on;
    a->interval = lim;
    b->enabled = on;
    b->interval = lim;
}
    return ok;
}
/* localdecomp:end func_L39_006BAFA0 */
