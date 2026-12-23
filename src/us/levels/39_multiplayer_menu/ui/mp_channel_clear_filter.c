#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006DB5D0 (src/levels/39_multiplayer_menu/L39_006D8E90.c) */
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
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
void func_001962D8(void *);
s32 func_001962E8(void);
void func_00195500(void);
extern s32 net_request_check_timeout_us(void *);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
void func_001962D8(void *);
s32 func_001962E8(void);
void func_00195500(void);
extern s32 net_request_check_timeout_us(void *);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
void func_001962D8(void *);
s32 func_001962E8(void);
void func_00195500(void);
extern s32 net_request_check_timeout_us(void *);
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

/* localdecomp:start func_L39_006D8A78 */
typedef struct {
    u16 f00;
    u8 pad02[0x16];
    u32 f18;
    u32 f1C;
    u32 f20;
    u32 f24;
    s32 f28;
    s32 f2C;
} ClearFilterRequest;
typedef struct {
    u8 pad00[0xEC];
    u8 fEC;
    u8 padED[3];
    s32 fF0;
} ClearFilterState;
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
} ClearFilterLobby;
typedef struct {
    u8 pad[0x2DC];
    s32 f2DC;
} ClearFilterNetwork;

extern void *func_0017FCB8(void *, void *, s32);
extern void func_00195500(void);
extern s32 net_request_check_timeout_us(void *);
extern u8 mp_channel_clear_filter_reply_forwarder_us[];
extern ClearFilterNetwork D_001A5E50_006D8A78;
extern MpLobbyContextHead *mp_lobby_context_us __attribute__((section(".data")));

/* Starts an asynchronous request with an all-ones location record and waits for it in a loop,
 * recording error code 0x47 in the global state on failure or non-zero result. Returns 1 on
 * success, else 0. */
s32 mp_channel_clear_filter_us(ClearFilterState *o) {
    ClearFilterRequest loc;
    ClearFilterLobby *p = (ClearFilterLobby *)mp_lobby_context_us;
    s32 ok;

    loc.f00 = mp_channel_message_id_us[0];
    loc.f18 = 0xFFFFFFFF;
    loc.f1C = 0xFFFFFFFF;
    loc.f20 = 0xFFFFFFFF;
    loc.f24 = 0xFFFFFFFF;
    loc.f28 = 0;
    loc.f2C = 0x20;
    o->fEC = 1;
    p->f01 = 1;
    p->f08 = func_00130760(func_0012DCB0(), 0x24000);
    func_001962D8(func_0017FCB8(&loc, mp_channel_clear_filter_reply_forwarder_us, 0));
    ok = 1;
    while (o->fEC != 0) {
        if (func_001962E8() != 0 || D_001A5E50_006D8A78.f2DC != 0) {
            p->f10 = 0x47;
            if (p->f14 == 0) {
                p->f14 = 0x47;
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
    o->fEC = 0;
    if (ok != 0 && o->fF0 != 0) {
        p->f10 = 0x47;
        if (p->f14 == 0) {
            p->f14 = 0x47;
        }
        ok = 0;
    }
    return ok;
}
/* localdecomp:end func_L39_006D8A78 */
