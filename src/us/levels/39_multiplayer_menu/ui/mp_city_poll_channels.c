#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_network.h"

extern struct MpLobbyContext *mp_lobby_context_us;

/* localdecomp:start func_L39_006BAE70 */
__asm__(".extern D_L39_0024D860, 16");
extern u8 mp_network_state_us[];
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
s32 mp_channel_filter_city(void *, s32);
void mp_channel_request_list_us(void *);
s32 mp_channel_neighbors(void *, s32, void *, void *);
void gui_set_screen_size_forward_marcadia(void *);

/*
 * When a global timer is in a window of 0x3C ticks, and `mp_city_is_active` passes, starts or
 * finishes a request in the object depending on elapsed time and several flags, calling
 * `mp_channel_request_list_us` or `mp_channel_neighbors`.
 */
void mp_city_poll_channels_us(struct MpCityScreen *page) {
    struct MpNetworkState *g = mp_network_state_us;
    struct MpCityPollRecord *s1 = mp_lobby_context_us->channels;
    u8 *s2 = mp_lobby_context_us->browser;

    if ((u32)(g->city_id_7C - 0x28) < 0x3C) {
        if (mp_city_is_active(page)) {
            if (page->unk_318 == 0
                && (s32)divide_u64_us(timer_ticks_us(), 0x24000) - s1->unk_1A0 >= 0x3A99
                && s1->unk_199 == 0 && s2[0x1C] == 0 && s1->unk_15D == 0) {
                page->unk_318 = 1;
                if (mp_channel_filter_city(s1, g->city_id_7C)) {
                    mp_channel_request_list_us(s1);
                } else {
                    page->unk_318 = 0;
                }
            } else if (s1->unk_199 == 0 && page->unk_318 != 0) {
                page->unk_2F8 = mp_channel_neighbors(s1, page->world_id, page->has_previous, page->has_next);
                gui_set_screen_size_forward_marcadia(s1);
                page->unk_318 = 0;
            }
        }
    }
}
/* localdecomp:end func_L39_006BAE70 */
