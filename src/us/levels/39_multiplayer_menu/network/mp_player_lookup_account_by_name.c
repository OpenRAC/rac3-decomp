#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

typedef struct MpPrivateMessageRequest {
    s16 f00;
    u8 pad02[0x26];
    s32 f28;
    s32 f2C;
    u8 f30[0x40];
} MpPrivateMessageRequest;
typedef struct MpLobbyContextHead {
    u8 pad00[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0x38];
    s32 f50;
    s32 f54;
} MpLobbyContextHead;

extern MpLobbyContextHead *mp_lobby_context_us;
typedef struct {
    char pad0[0x24];
    void (*f24)(void);
} S_6D8EC0;
s32 func_L01_00521C90(s32, s32);
void *func_L39_006CCC58(void *arg0);
void *func_L39_006CD540(void *arg0);
u32 func_L39_006D8F98(u32 arg0);
void *func_L39_006CE930(void *arg0);
u32 func_L39_006D9000(u32 arg0);
s32 func_L01_00521C90(s32, s32);
void *func_L39_006D3440(void *arg0);
u32 func_L39_006D9068(u32 arg0);
s32 func_L01_00521C90(s32, s32);
void *func_L39_006D6520(void *arg0);
u32 func_L39_006D90D0(u32 arg0);
s32 func_L01_00521C90(s32, s32);
void *func_L39_006D5B40(void *arg0);
u32 func_L39_006D9138(u32 arg0);
s32 func_L01_00521C90(s32, s32);
void *func_L39_006D9300(void *);
u32 func_L39_006D91A0(u32 arg0);
s32 func_L01_00521C90(s32, s32);
void *func_L39_006D9FD8_006D91C8(void *);
s32 func_L01_00521C90(s32, s32);
void *func_L39_006DC788(void *arg0);
s32 func_L01_00521C90(s32, s32);
s32 func_L39_006DD400(s32);
typedef struct { u8 f0; u8 pad[0x14B]; u8 f14C; u8 pad2[0x73]; u8 f1C0; } S_006D9318;
extern MpLobbyContextHead *mp_lobby_context_us;
typedef struct {
    u8 f0;
    u8 pad1[3];
    u8 f4[0x18];
    s32 f1C;
    u8 pad20[0x2C];
    u8 f4C[0x28];
    u32 f74;
    u32 f78;
    u8 f7C;
} AccountInfoState;
typedef struct {
    s16 f00;
    u8 pad02[0x26];
    s32 f28;
    s32 f2C;
} AccountInfoRequest;
typedef struct {
    u8 pad00;
    u8 f1;
    u8 pad02[6];
    s32 f8;
    u8 pad0C[4];
    s32 f10;
    s32 f14;
    u8 pad18[4];
    u8 f1C;
    u8 pad1D[0x13];
    s32 *f30;
    u8 pad34[0x1C];
    s32 f50;
} AccountInfoLobby;
typedef struct {
    u8 pad00[0x2DC];
    s32 f2DC;
} AccountInfoNetwork;
typedef union { u32 w[2]; u8 b[8]; } AccountInfoBlock;
s32 func_001206F4(void *, s32);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
void *func_0017EA38(void *, void *, s32);
void func_001962D8(void *);
s32 func_001962E8(void);
void func_00195500(void);
extern s32 net_request_check_timeout_us(void *);
extern u8 D_001A5CD0[];
extern u16 mp_lookup_message_id_us[];
extern u8 net_forward_game_list_filter_add_callback_us[];
extern u32 D_L39_0024B9C8;
extern u8 mp_level_chunk_buffer;
extern u8 D_L39_00240418;
extern u8 D_L39_00240420;
extern u8 D_L39_002410C0;
extern u8 D_L39_002410C1;
extern u8 D_001D59B0_sda;
extern MpLobbyContextHead *mp_lobby_context_us;
typedef struct { s32 w[0x52]; } S_006D9808;
typedef struct {
    s16 f00;
    u8 pad02[0x26];
    s32 f28;
    s32 f2C;
    u8 pad30[0x20];
} FindByIdRequest;
typedef struct {
    u8 pad00[0x14C];
    u8 f14C;
    u8 pad14D[3];
    u8 f150[0x18];
    s32 f168;
} FindByIdState;
typedef struct {
    u8 pad00;
    u8 f1;
    u8 pad02[6];
    s32 f8;
    u8 pad0C[4];
    s32 f10;
    s32 f14;
    u8 pad18[4];
    u8 f1C;
    u8 pad1D[0x33];
    s32 f50;
} FindByIdLobby;
typedef struct {
    u8 pad00[0x2DC];
    s32 f2DC;
} FindByIdNetwork;
s32 func_001206F4(void *, s32);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
void *func_0017EBB8(void *, void *, s32);
void func_001962D8(void *);
s32 func_001962E8(void);
void func_00195500(void);
extern s32 net_request_check_timeout_us(void *);
extern u8 D_001A5CD0_006D98C8[];
extern u16 mp_lookup_message_id_us[];
extern u8 mp_game_request_info_callback_us[];
typedef struct {
    s16 f00;
    u8 pad02[0x26];
    s32 f28;
    s32 f2C;
    u8 pad30[0x20];
} FindByNameRequest;
typedef struct {
    u8 pad00[0x14C];
    u8 f14C;
    u8 pad14D[3];
    u8 f150[0x18];
    s32 f168;
} FindByNameState;
typedef struct {
    u8 pad00;
    u8 f1;
    u8 pad02[6];
    s32 f8;
    u8 pad0C[4];
    s32 f10;
    s32 f14;
    u8 pad18[4];
    u8 f1C;
    u8 pad1D[0x33];
    s32 f50;
} FindByNameLobby;
typedef struct {
    u8 pad00[0x2DC];
    s32 f2DC;
} FindByNameNetwork;
s32 func_001206F4(void *, s32);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
void *func_0017EBB8(void *, void *, s32);
void func_001962D8(void *);
s32 func_001962E8(void);
void func_00195500(void);
void text_to_utf8_n(void *, void *, s32);
extern s32 net_request_check_timeout_us(void *);
extern u8 D_001A5CD0_006D9A40[];
extern u16 mp_lookup_message_id_us[];
extern u8 mp_game_request_info_callback_us[];
extern MpLobbyContextHead *mp_lobby_context_us __attribute__((section(".data")));
typedef struct { u8 b[0x70]; } Blob_006D9BC0;


/* localdecomp:start func_U_L39_006D7138 */
typedef struct {
    s16 f00;
    u8 pad02[0x26];
    s32 f28;
    s32 f2C;
    u8 pad30[0x20];
} Loc_006D9C90;
typedef struct {
    u8 pad00[0x1C0];
    u8 f1C0;
    u8 pad1C1[3];
    u8 f1C4[0x1C];
    s32 f1E0;
} S_006D9C90;
typedef struct {
    u8 pad00;
    u8 f1;
    u8 pad02[6];
    s32 f8;
    u8 pad0C[4];
    s32 f10;
    s32 f14;
    u8 pad18[4];
    u8 f1C;
    u8 pad1D[0x33];
    s32 f50;
} G_006D9C90;
typedef struct {
    u8 pad00[0x2DC];
    s32 f2DC;
} P_006D9C90;

s32 func_001206F4(void *, s32);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
void *func_0017F558(void *, void *, s32);
void func_001962D8(void *);
s32 func_001962E8(void);
void func_00195500(void);
void text_to_utf8_n(void *, void *, s32);
extern s32 net_request_check_timeout_us(void *);
extern u8 mp_network_state_us[];
__asm__(".extern D_L39_0024D860, 16");
extern u16 mp_lookup_message_id_us[];
extern u8 D_00197790[];

void *func_U_L39_006D7138(S_006D9C90 *arg0, void *arg1) {
    Loc_006D9C90 loc;
    G_006D9C90 *g;
    P_006D9C90 *p;
    s32 r;
    s32 x;
    void *ret;

    g = (G_006D9C90 *)mp_lobby_context_us;
    x = g->f50;
    loc.f00 = mp_lookup_message_id_us[0];
    func_001206F4((u8 *)&loc + 0x15, x);
    text_to_utf8_n((u8 *)&loc + 0x26, arg1, 0x20);
    arg0->f1C0 = 1;
    g->f1 = 1;
    r = 1;
    g->f8 = func_00130760(func_0012DCB0(), 0x24000);
    func_001962D8(func_0017F558(&loc, D_00197790, 0));
    p = (P_006D9C90 *)mp_network_state_us;
    while (arg0->f1C0 != 0) {
        if (func_001962E8() != 0 || p->f2DC != 0) {
            g->f10 = 0x3E;
            if (g->f14 == 0) {
                g->f14 = 0x3E;
            }
            r = 0;
            break;
        }
        g->f1C = 1;
        func_00195500();
        g->f1C = 0;
        if (net_request_check_timeout_us((u8 *)g) == 0) {
            r = 0;
            break;
        }
    }
    g->f1 = 0;
    arg0->f1C0 = 0;
    ret = 0;
    if (r != 0) {
        if (arg0->f1E0 == -0x3DD) {
            g->f10 = 0x3D;
            if (g->f14 == 0) {
                g->f14 = 0x3D;
            }
            r = 0;
        } else if (arg0->f1E0 != 0) {
            g->f10 = 0x3E;
            if (g->f14 == 0) {
                g->f14 = 0x3E;
            }
            r = 0;
        }
        ret = r ? arg0->f1C4 : 0;
    }
    return ret;
}
/* localdecomp:end func_U_L39_006D7138 */
