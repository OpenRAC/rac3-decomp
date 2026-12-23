#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006DB750 (src/levels/39_multiplayer_menu/L39_006D8E90.c) */
typedef struct MpLobbyContextHead {
    u8 pad00[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0x38];
    s32 f50;
    s32 f54;
} MpLobbyContextHead;
extern MpLobbyContextHead *mp_lobby_context_us;
extern MpLobbyContextHead *mp_lobby_context_us;
s32 func_001206F4(void *, s32);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
void func_001962D8(void *);
s32 func_001962E8(void);
void func_00195500(void);
extern s32 net_request_check_timeout_us(void *);
s32 func_001206F4(void *, s32);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
void func_001962D8(void *);
s32 func_001962E8(void);
void func_00195500(void);
extern s32 net_request_check_timeout_us(void *);
s32 func_001206F4(void *, s32);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
void func_001962D8(void *);
s32 func_001962E8(void);
void func_00195500(void);
extern s32 net_request_check_timeout_us(void *);
s32 func_001206F4(void *, s32);
void func_001962D8(void *);
s32 func_001962E8(void);
extern u16 mp_channel_message_id_us[];
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void func_001962D8(void *);
extern s32 func_001962E8(void);
extern u16 mp_channel_message_id_us[];
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void func_001962D8(void *);
extern s32 func_001962E8(void);
extern u16 mp_channel_message_id_us[];
extern void func_00195500(void);
extern s32 net_request_check_timeout_us(void *);

/* localdecomp:start func_L39_006D8BF8 */
typedef struct {
    u16 f00;
    u8 pad02[0x26];
    s32 f28;
    u8 pad2C[4];
} GetInfoRequest;
typedef struct {
    u8 pad00[0xF4];
    u8 fF4;
    u8 padF5[3];
    u8 fF8[0x18];
    s32 f110;
} GetInfoState;
typedef struct {
    u8 f00;
    u8 f01;
    u8 pad02[6];
    s32 f08;
    u8 pad0C[4];
    s32 f10;
    s32 f14;
    u8 pad18[4];
    u8 f1C;
    u8 pad1D[0x33];
    s32 f50;
} GetInfoLobby;
typedef struct {
    u8 pad[0x2DC];
    s32 f2DC;
} GetInfoNetwork;

extern s32 func_001206F4(void *, s32);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_0017EC28(void *, void *, s32);
extern void func_001962D8(void *);
extern s32 func_001962E8(void);
extern void func_00195500(void);
extern s32 net_request_check_timeout_us(void *);
extern u16 mp_channel_message_id_us[];
extern u8 mp_channel_info_reply_forwarder_us[];
extern GetInfoNetwork mp_network_state_us;
extern MpLobbyContextHead *mp_lobby_context_us __attribute__((section(".data")));

/* Starts an operation with a request block and waits for it in a polling loop (error code 0x4A on
 * error or timeout); returns the result pointer at +0xF8, or 0 when it failed or +0x110 is set. */
void *mp_channel_get_info_us(GetInfoState *arg0, s32 arg1) {
    GetInfoRequest loc;
    GetInfoLobby *p = (GetInfoLobby *)mp_lobby_context_us;
    s32 ok;
    s32 x;
    void *r;

    x = p->f50;
    loc.f00 = mp_channel_message_id_us[0];
    func_001206F4((u8 *)&loc + 0x15, x);
    loc.f28 = arg1;
    arg0->fF4 = 1;
    p->f01 = 1;
    ok = 1;
    p->f08 = func_00130760(func_0012DCB0(), 0x24000);
    func_001962D8(func_0017EC28(&loc, mp_channel_info_reply_forwarder_us, 0));
    while (arg0->fF4 != 0) {
        if (func_001962E8() != 0 || mp_network_state_us.f2DC != 0) {
            p->f10 = 0x4A;
            if (p->f14 == 0) {
                p->f14 = 0x4A;
            }
            ok = 0;
            break;
        }
        p->f1C = 1;
        func_00195500();
        p->f1C = 0;
        if (net_request_check_timeout_us(p) == 0) {
            ok = 0;
            break;
        }
    }
    p->f01 = 0;
    arg0->fF4 = 0;
    r = 0;
    if (ok != 0) {
        r = arg0->f110 != 0 ? 0 : arg0->fF8;
    }
    return r;
}
/* localdecomp:end func_L39_006D8BF8 */
