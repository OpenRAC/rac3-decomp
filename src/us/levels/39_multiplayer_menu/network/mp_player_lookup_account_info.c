#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/network_types.h"

extern struct MpLobbyContext *mp_lobby_context_us;

/* localdecomp:start func_L39_006D67D0 */
__asm__(".extern D_L39_0024D860, 16");
typedef struct {
    u8 info_pending;
    u8 pad1[3];
    u8 info_reply[0x18];
    s32 status;
    u8 pad20[0x2C];
    u8 stats[0x28];
    u32 unk_74;
    u32 unk_78;
    u8 unk_7C;
} AccountInfoState;
typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 account_id;
    /* 0x2C */ s32 unk_2C;
} AccountInfoRequest;
typedef struct {
    u8 pad00;
    u8 pending;
    u8 pad02[6];
    s32 started_at;
    u8 pad0C[4];
    s32 error;
    s32 first_error;
    u8 pad18[4];
    u8 pumping;
    u8 pad1D[0x13];
    s32 *account;
    u8 pad34[0x1C];
    s32 connection;
} AccountInfoLobby;
typedef union {
    u32 w[2];
    u8 b[8];
} AccountInfoBlock;

s32 mp_strcpy_us(void *, s32);
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
void *medius_send_account_info_us(void *, void *, s32);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
extern s32 net_request_check_timeout_us(void *);
extern u8 mp_network_state_us[];
extern u16 mp_lookup_message_id_us[];
extern u8 mp_channel_set_filter_reply_forwarder[];
__asm__(".extern D_L39_0024BAC8, 16");
extern u32 mp_menu_frame_count_us;
__asm__(".extern D_001D59B0_sda_006D67D0, 4");
__asm__(".extern D_L39_00240590, 16");
__asm__(".extern D_L39_00240598, 16");
__asm__(".extern D_L39_002405A0, 16");
__asm__(".extern D_L39_00241241, 16");
__asm__(".extern D_L39_00241240, 16");
extern u8 D_L39_00240590;
extern u8 career_second_stat_slot_mp_us;
extern u8 career_flag_slot_mp_us;
extern u8 mp_scrambled_stat_store_us;
extern u8 mp_scrambled_stat_free_slot_us;
extern u8 D_001D59B0_sda_006D67D0;

static __inline__ void hide_006D9328(u8 *slot, AccountInfoBlock *buf, u32 v, s32 size, s32 step) {
    u8 *q = slot;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*slot == 0) {
        *slot = D_001D59B0_sda_006D67D0 = mp_scrambled_stat_store_us + 1;
    } else {
        s32 t = *slot;
        *slot = mp_scrambled_stat_free_slot_us;
        mp_scrambled_stat_free_slot_us = t;
    }
    if (size == 1) {
        buf->b[4] = v;
    } else {
        buf->w[1] = ~v;
    }
    v = buf->w[1];
    key = ((u32 *)&mp_scrambled_stat_store_us)[((u32)slot * mp_menu_frame_count_us) % 8];
    k = ((u32)q - *q) & 7;
    buf->w[0] = (u32)q ^ key;
    buf->w[1] = ((v & 0xFFFF) | (v << 16)) ^ key;
    m = *q + 1;
    d = buf->b;
    for (i = 0; i < step * 8; i += step) {
        s32 o = ((k + i) & 7) * 4;

        (&mp_scrambled_stat_store_us)[m + o] = *d++;
    }
}

/* Request account details and cache local stat fields for the signed-in player. Return the reply
   or null on failure. */
void *mp_player_lookup_account_info_us(AccountInfoState *players, s32 account_id) {
    AccountInfoRequest loc;
    AccountInfoLobby *g;
    struct MpNetworkState *p;
    s32 r;
    s32 x;
    void *ret;

    g = (AccountInfoLobby *)mp_lobby_context_us;
    x = g->connection;
    loc.unk_00 = mp_lookup_message_id_us[0];
    mp_strcpy_us(loc.unk_15, x);
    loc.account_id = account_id;
    players->info_pending = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_account_info_us(&loc, mp_channel_set_filter_reply_forwarder, 0));
    p = (struct MpNetworkState *)mp_network_state_us;
    while (players->info_pending != 0) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0x40;
            if (g->first_error == 0) {
                g->first_error = 0x40;
            }
            r = 0;
            break;
        }
        g->pumping = 1;
        mp_net_pump_us();
        g->pumping = 0;
        if (net_request_check_timeout_us(g) == 0) {
            r = 0;
            break;
        }
    }
    g->pending = 0;
    players->info_pending = 0;
    ret = 0;
    if (r != 0) {
        u32 poly = 0xF12477CD;
        if (players->status == -0x3DD) {
            g->error = 0x3B;
            if (g->first_error == 0) {
                g->first_error = 0x3B;
            }
            r = 0;
        } else if (players->status != 0) {
            g->error = 0x3C;
            if (g->first_error == 0) {
                g->first_error = 0x3C;
            }
            r = 0;
        }
        if (r != 0) {
            ret = players->info_reply;
            if (*g->account == account_id) {
                s32 crc = -1;
                struct MpPlayerLookupStats *s = players->stats;
                u8 *c;
                s32 j;
                AccountInfoBlock buf;

                poly = ~poly << 4;
                for (c = s; c < (u8 *)&s->unk_28; c++) {
                    crc ^= *c;
                    for (j = 7; j >= 0; j--) {
                        if (crc & 1) {
                            crc = (crc >> 1) ^ poly;
                        } else {
                            crc >>= 1;
                        }
                    }
                }
                crc ^= 0x1725DFAD;

                hide_006D9328(&D_L39_00240590, &buf, s->unk_28 ^ (crc & 0xFFFF), 4, 5);
                hide_006D9328(&career_second_stat_slot_mp_us, &buf, s->unk_2C ^ ((crc >> 16) & 0xFFFF), 4, 5);
                hide_006D9328(&career_flag_slot_mp_us, &buf, s->unk_30 == (crc & 0xFF), 1, 3);
            }
        }
    }
    return ret;
}
/* localdecomp:end func_L39_006D67D0 */
