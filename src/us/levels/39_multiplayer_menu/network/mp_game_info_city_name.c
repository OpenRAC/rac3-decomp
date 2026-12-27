#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006A2DA0 */
typedef struct S_006A55B0_item {
    char pad0[0x18];
    s32 unk_18;
    u8 unk_1C[4];
} S_006A55B0_item;

typedef struct S_006A55B0_list {
    s32 unk_00;
    s32 count;
    S_006A55B0_item **entries;
} S_006A55B0_list;

typedef struct S_006A55B0_net {
    u8 pending;
    char pad1[0xC];
    u8 available;
    char padE[6];
    S_006A55B0_list unk_14;
} S_006A55B0_net;


extern struct MpLobbyContext *mp_lobby_context_us;
extern u8 mp_city_code_detail_format_us[];
extern u8 mp_city_code_format_us[];
extern u8 *mp_channel_get_info_us(void *);
extern s32 sceTtyHandler(void *, void *, ...);
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
extern void mp_cities_request_us(S_006A55B0_net *);
extern void mp_net_pump_us(void);
extern void mp_lobby_update_us(struct MpLobbyContext *);

/* Looks up a name record, parses two numbers from its text, then waits (up to about 15000 ticks)
 * for the list to load and returns the entry whose id matches the first number plus 0x28, or 0. */
u8 *mp_game_info_city_name_us(void)
{
    s32 x;
    s32 y;
    S_006A55B0_net *net;
    S_006A55B0_list *list;
    u8 *r;
    u8 *name;
    s32 id;
    s32 start;
    s32 i;
    u8 c;
    s32 *px;
    s32 *py;

    net = (struct S_006A55B0_net *)mp_lobby_context_us->cities;
    list = net->available ? &net->unk_14 : 0;
    r = mp_channel_get_info_us(mp_lobby_context_us->channels);
    if (r == 0) {
        return 0;
    }
    name = r + 0x1C;
    px = &x;
    py = &y;
    if (name[0] == 'C') {
        c = name[1];
        if (c == 'Y' || c == 'R') {
            sceTtyHandler(r + 0x1E, mp_city_code_detail_format_us, px, py);
        } else if (c == 'C') {
            sceTtyHandler(r + 0x1E, mp_city_code_format_us, px);
        }
    } else if (name[0] == 'H') {
        sceTtyHandler(r + 0x1E, mp_city_code_detail_format_us, px, py);
    }
    id = x + 0x28;
    start = divide_u64_us(timer_ticks_us(), 0x24000);
    while (list == 0) {
        mp_cities_request_us(net);
        c = net->pending;
        if (c) {
            do {
                mp_net_pump_us();
                if ((s32)divide_u64_us(timer_ticks_us(), 0x24000) - start > 15000) {
                    return 0;
                }
                if (mp_lobby_context_us != 0) {
                    mp_lobby_update_us(mp_lobby_context_us);
                }
            } while (net->pending);
        }
        list = net->available ? &net->unk_14 : 0;
    }
    for (i = 0; i < list->count; i++) {
        if (list->entries[i]->unk_18 == id) {
            return list->entries[i]->unk_1C;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006A2DA0 */
