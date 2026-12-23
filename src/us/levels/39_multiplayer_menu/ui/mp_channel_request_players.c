#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006DAB18 (src/levels/39_multiplayer_menu/L39_006D8E90.c) */
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
void func_001962D8(void *);
s32 func_001962E8(void);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
void func_001962D8(void *);
s32 func_001962E8(void);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
void func_001962D8(void *);
s32 func_001962E8(void);
void func_001962D8(void *);
s32 func_001962E8(void);
extern u16 mp_channel_message_id_us[];
typedef struct {
    s32 f0;
    u8 pad4[0x158];
    u8 f15C, f15D;
    u8 pad15E[2];
    s32 f160;
    u8 pad164[4];
    u8 f168;
    u8 pad169[3];
    s32 f16C;
    u8 pad170[0x28];
    u8 f198, f199;
    u8 pad19A[2];
    s32 f19C;
    u8 pad1A0[4];
    u8 f1A4;
    u8 pad1A5[3];
    s32 f1A8;
} PollState;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
s32 mp_channel_request_players_us(PollState *);
s32 func_L39_006DAFC8_006D7FC0();

/* localdecomp:start func_L39_006D7FC0 */
typedef struct {
    u16 f00;
    u8 pad02[0x16];
    s32 f18;
    u8 pad1C[4];
    u8 f20[0x10];
} RequestPlayersRequest;
typedef struct {
    s32 f00;
    u8 pad04[0x159];
    u8 f15D;
    u8 pad15E[2];
    s32 f160;
} RequestPlayersState;
typedef struct {
    u8 pad00[0x10];
    s32 f10;
    s32 f14;
} RequestPlayersLobby;

extern void func_0014B008(void *);
extern void *func_0017F948(void *, void *, s32);
extern void func_001962D8(void *);
extern s32 func_001962E8(void);
extern u16 mp_channel_message_id_us[];
extern u8 mp_channel_player_list_reply_forwarder_us[];

/* follows func_L39_006DAFC8_006D7FC0 in this file */
/* Starts a request for an id (arg field 0) when it is not already running: fills a request record,
 * starts it with func_0017F948 and sets the running flag. Returns 0 and sets error code 0x44 or
 * 0x45 on failure, else 1. */
s32 mp_channel_request_players_us(PollState *arg) {
    extern RequestPlayersLobby *D_001E1FD0_sda;
    RequestPlayersState *arg0 = (RequestPlayersState *)arg;
    RequestPlayersRequest loc;
    s32 ret = 1;
    RequestPlayersLobby *d = D_001E1FD0_sda;

    if (arg0->f00 >= 0) {
        if (arg0->f15D == 0) {
            loc.f18 = arg0->f00;
            loc.f00 = mp_channel_message_id_us[0];
            arg0->f15D = 1;
            arg0->f160 = func_00130760(func_0012DCB0(), 0x24000);
            func_0014B008(loc.f20);
            func_001962D8(func_0017F948(&loc, mp_channel_player_list_reply_forwarder_us, 0));
            if (func_001962E8() != 0) {
                d->f10 = 0x44;
                if (d->f14 == 0) {
                    d->f14 = 0x44;
                }
                ret = 0;
            }
        }
    } else {
        d->f10 = 0x45;
        if (d->f14 == 0) {
            d->f14 = 0x45;
        }
        ret = 0;
    }
    return ret;
}
/* localdecomp:end func_L39_006D7FC0 */
