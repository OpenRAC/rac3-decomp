#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"

/*
 * NTSC-U version of `mp_city_set_channel` in src/levels/39_multiplayer_menu/ui/mp_city_input.c:
 * NTSC-U core and level addresses only.
 */
/* localdecomp:start func_L39_006BA8F0 */
typedef struct {
    char _p0[0x2A8];
    s32 channel_id;
    char title[0x2EB - 0x2AC];
    u8 flag;
    char _p2EC[0x2F0 - 0x2EC];
    s32 channel_type;
    s32 city_id;
    char _p2F8[0x304 - 0x2F8];
    s32 clan_id;
    s32 opponent_out;
    s32 leader_out;
} CityScreen4;
typedef struct {
    s32 unk_00;
    s32 n;
    s32 **list;
} CityHeaderData;
typedef struct {
    u8 pending;
    char _p1[0xD - 0x1];
    u8 available;
    char _pE[0x14 - 0xE];
    CityHeaderData unk_14;
} CityPendingData;
typedef struct {
    s32 clan_id;
    char name[1];
} CityIdData;
typedef struct {
    char _p0[0x78];
    CityPendingData *unk_78;
} CityCitiesData;

__asm__(".extern D_L39_0024D860, 16");
extern struct MpLobbyContext *mp_lobby_context_us;
extern struct MpNetworkState mp_network_state_us[];
extern CityCitiesData *D_001E1FD0_sda;
extern char mp_city_id_format_us[];
extern char mp_city_id_pair_format_us[];
extern char mp_city_versus_title_format_us[];
extern u8 *mp_channel_get_info_us(s32 *, s32);
extern s32 sceTtyHandler(void *, char *, ...);
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
extern void mp_net_pump_us(void);
extern s32 mp_cities_request_us(void *);
extern void mp_lobby_update_us(void *);
extern void *mp_strncpy_us(void *, void *, s32);
extern s32 mp_clan_refresh_us(void *, s32);
extern s32 mp_clan_get_opponent(void *, s32 *, s32 *);
extern u8 *mp_clan_find_by_id_us(void *, s32, s32);
extern s32 mp_strlen_us(char *);
extern void text_from_utf8_n(char *, char *, s32);
extern s32 mp_snprintf_us(char *, s32, const char *, ...);
extern s32 text_get_us(s32);

/* Decode the CY, CR or CC prefix in the channel name. Resolve the city or clan title and save the
   channel type. */
void mp_city_set_channel_us(void *page, s32 channel_id) {
    CityScreen4 *a = page;
    char buf[0x40];
    s32 x;
    s32 y;
    s32 *px;
    s32 *py;
    u8 *p;
    u8 *q;
    s32 kind;

    a->channel_id = channel_id;
    if (mp_network_state_us->error != 0) {
        return;
    }
    p = mp_channel_get_info_us((s32 *)mp_lobby_context_us->channels, channel_id);
    a->title[0] = 0;
    a->channel_type = 0;
    if (p == 0) {
        return;
    }
    q = p + 0x1C;
    px = &x;
    py = &y;
    kind = 8;
    if (q[0] == 'C') {
        if (q[1] == 'Y') {
            kind = 1;
            sceTtyHandler(p + 0x1E, mp_city_id_format_us, px, py);
        } else if (q[1] == 'R') {
            kind = 4;
            sceTtyHandler(p + 0x1E, mp_city_id_format_us, px, py);
        } else if (q[1] == 'C') {
            kind = 2;
            sceTtyHandler(p + 0x1E, mp_city_id_pair_format_us, px, py);
        }
    } else if (q[0] == 'H') {
        kind = 6;
        sceTtyHandler(p + 0x1E, mp_city_id_format_us, px, py);
    }
    switch (kind) {
    case 1: {
        CityPendingData *n = D_001E1FD0_sda->unk_78;
        s32 id = x + 0x28;
        CityHeaderData *l = n->available ? &n->unk_14 : 0;
        s32 start = divide_u64_us(timer_ticks_us(), 0x24000);
        s32 i;
        s32 cnt;
        s32 *e;

        while (l == 0) {
            mp_cities_request_us(n);
            while (n->pending != 0) {
                mp_net_pump_us();
                if ((s32)divide_u64_us(timer_ticks_us(), 0x24000) - start >= 0x3A99) {
                    return;
                }
                if (D_001E1FD0_sda != 0) {
                    mp_lobby_update_us(D_001E1FD0_sda);
                }
            }
            l = n->available ? &n->unk_14 : 0;
        }
        for (i = 0; i < l->n; i++) {
            e = l->list[i];
            if (e[0x18 / 4] == id) {
                mp_strncpy_us(a->title, (u8 *)e + 0x1C, 0x40);
                a->city_id = id;
                a->channel_type = 1;
                a->flag = 0;
                break;
            }
        }
        break;
    }
    case 2: {
        CityIdData *m = (void *)mp_lobby_context_us->clan;
        u8 *r;

        if (mp_clan_refresh_us(m, 0) == 0) {
            return;
        }
        a->clan_id = m->clan_id;
        if (mp_clan_get_opponent(m, &a->opponent_out, &a->leader_out) != 0) {
            r = mp_clan_find_by_id_us(m, a->leader_out, a->opponent_out);
            if (r != 0) {
                text_from_utf8_n(buf, (char *)r + 0x20, mp_strlen_us((char *)r + 0x20));
                mp_snprintf_us(a->title, 0x40, mp_city_versus_title_format_us, m->name, buf);
            } else {
                mp_snprintf_us(a->title, 0x40, m->name);
            }
        } else {
            mp_snprintf_us(a->title, 0x40, m->name);
        }
        a->flag = 0;
        a->channel_type = 3;
        break;
    }
    case 4: {
        CityIdData *m = (void *)mp_lobby_context_us->clan;

        if (mp_clan_refresh_us(m, 0) == 0) {
            return;
        }
        if (m->clan_id == -1) {
            return;
        }
        mp_snprintf_us(a->title, 0x40, (char *)text_get_us(0x14A0), m->name);
        a->channel_type = 2;
        a->flag = 0;
        break;
    }
    }
}
/* localdecomp:end func_L39_006BA8F0 */
