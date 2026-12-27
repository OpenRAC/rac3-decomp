#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
extern u16 mp_channel_message_id_us[];
typedef struct {
    s32 unk_00;
    u8 pad4[0x158];
    u8 unk_15C, unk_15D;
    u8 pad15E[2];
    s32 unk_160;
    u8 pad164[4];
    u8 unk_168;
    u8 pad169[3];
    s32 unk_16C;
    u8 pad170[0x28];
    u8 unk_198, unk_199;
    u8 pad19A[2];
    s32 unk_19C;
    u8 pad1A0[4];
    u8 unk_1A4;
    u8 pad1A5[3];
    s32 unk_1A8;
} PollState;
s32 mp_channel_request_players_us(PollState *);
s32 func_L39_006DAFC8_006D7FC0();

/* localdecomp:start func_L39_006D7FC0 */
typedef struct {
    u16 unk_00;
    u8 pad02[0x16];
    s32 unk_18;
    u8 pad1C[4];
    u8 unk_20[0x10];
} RequestPlayersRequest;
typedef struct {
    s32 world_id;
    u8 pad04[0x159];
    u8 players_pending;
    u8 pad15E[2];
    s32 players_started_at;
} RequestPlayersState;
typedef struct {
    u8 pad00[0x10];
    s32 error;
    s32 first_error;
} RequestPlayersLobby;

extern void dme_get_time_us(void *);
extern void *medius_send_channel_player_list_us(void *, void *, s32);
extern void net_set_request_status_us(void *);
extern s32 net_get_request_status_us(void);
extern u8 mp_channel_player_list_reply_forwarder_us[];

/* follows func_L39_006DAFC8_006D7FC0 in this file */
/* Starts a request for an id (arg field 0) when it is not already running: fills a request record,
 * starts it with `medius_send_channel_player_list_us` and sets the running flag. Returns 0 and sets error code 0x44 or
 * 0x45 on failure, else 1. */
s32 mp_channel_request_players_us(PollState *channels) {
    extern RequestPlayersLobby *D_001E1FD0_sda;
    RequestPlayersState *arg0 = (RequestPlayersState *)channels;
    RequestPlayersRequest loc;
    s32 ret = 1;
    RequestPlayersLobby *d = D_001E1FD0_sda;

    if (arg0->world_id >= 0) {
        if (arg0->players_pending == 0) {
            loc.unk_18 = arg0->world_id;
            loc.unk_00 = mp_channel_message_id_us[0];
            arg0->players_pending = 1;
            arg0->players_started_at = divide_u64_us(timer_ticks_us(), 0x24000);
            dme_get_time_us(loc.unk_20);
            net_set_request_status_us(medius_send_channel_player_list_us(&loc, mp_channel_player_list_reply_forwarder_us, 0));
            if (net_get_request_status_us() != 0) {
                d->error = 0x44;
                if (d->first_error == 0) {
                    d->first_error = 0x44;
                }
                ret = 0;
            }
        }
    } else {
        d->error = 0x45;
        if (d->first_error == 0) {
            d->first_error = 0x45;
        }
        ret = 0;
    }
    return ret;
}
/* localdecomp:end func_L39_006D7FC0 */
