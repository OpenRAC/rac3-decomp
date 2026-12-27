#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/hero.h"
#include "structs/ui_types.h"


/* declared by functions of L39_006D8E90.c, which this file was cut from */
extern struct MpLobbyContext *mp_lobby_context_us;
s32 mp_strcpy_us(void *, s32);
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
extern s32 net_request_check_timeout_us(void *);
void text_to_utf8_n(void *, void *, s32);
extern struct MpLobbyContext *mp_lobby_context_us __attribute__((section(".data")));

s32 func_L39_006DD608_006D78A0(s32, void *, s32);
s32 mp_strcpy_us(void *, s32);
void text_to_utf8_n(void *, void *, s32);
void *func_0017EC38(void *);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
extern u16 mp_channel_message_id_us[];
s32 func_L39_006E16A0_006D78A0(void *, s32, s32, s32);
s32 func_L39_006E16A0_006D78A0(void *, s32, s32, s32);
s32 func_L39_006E1648_006D78A0(s32, s32, s32, s32);
void mp_memset_us(s32, s32, s32);
s32 func_L39_006E16A0_006D78A0(void *, s32, s32, s32);
s32 func_L39_006E16A0_006D78A0(void *, s32, s32, s32);
s32 func_L39_006E1648_006D78A0(s32, s32, s32, s32);
void mp_memset_us(s32, s32, s32);

/* localdecomp:start func_L39_006D78A0 */
typedef struct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ char unk_30[0x40];
    /* 0x70 */ char unk_70[0x20];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ s32 unk_A0;
} Loc;
typedef struct {
    char name[0x40];
    char password[0x20];
    s32 max_players;
    s32 kind;
    s32 unk_68;
    s32 unk_6C;
    s32 unk_70;
    s32 level;
} CreateRecord;
typedef struct {
    u8 pad0[0xC0];
    u8 create_pending;
    u8 padC1[0x1B];
    s32 create_status;
    s32 created_world;
} CreateState;

s32 func_00183CCC_006D78A0(void);
void *func_0017E890_006D78A0(void *, void (*)(void), s32);
void func_00197EC0_006D78A0(void);
void mp_net_pump_us(void);
extern struct MpNetworkState D_001A5E50_006D78A0;

/* Starts a request from a local record built from a source struct (name, ids and 32-byte text),
 * pumps the system until it completes or fails, and returns 1 on success or 0 on failure with an
 * error code such as 0x40 in the global state. */
s32 mp_channel_create_us(CreateState *a0, CreateRecord *a1, s32 *a2) {
    Loc loc;
    JoinLobby *g = (JoinLobby *)mp_lobby_context_us;
    s32 x = g->connection;
    s32 r;
    struct MpNetworkState *p;
    s32 v;

    mp_memset_us((s32)&loc, 0, sizeof(loc));
    loc.unk_00 = mp_channel_message_id_us[0];
    mp_strcpy_us(loc.unk_15, x);
    loc.unk_28 = func_00183CCC_006D78A0();
    loc.unk_2C = a1->max_players;
    loc.unk_90 = a1->kind;
    loc.unk_94 = a1->unk_68;
    loc.unk_98 = a1->unk_6C;
    loc.unk_9C = a1->unk_70;
    loc.unk_A0 = a1->level;
    text_to_utf8_n(loc.unk_30, a1->name, 0x40);
    text_to_utf8_n(loc.unk_70, a1->password, 0x20);
    a0->create_pending = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(func_0017E890_006D78A0(&loc, func_00197EC0_006D78A0, 0));
    p = &D_001A5E50_006D78A0;
    while (a0->create_pending != 0) {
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
    a0->create_pending = 0;
    if (r != 0) {
        v = a0->create_status;
        if (v == -0x3DD) {
            g->error = 0x41;
            if (g->first_error == 0) {
                g->first_error = 0x41;
            }
            r = 0;
        } else if (v != 3 && v != 0 && !(a1->kind == 6 && v == -0x3CE)) {
            g->error = 0x40;
            if (g->first_error == 0) {
                g->first_error = 0x40;
            }
            r = 0;
        }
    }
    if (a2 != 0) {
        if (r != 0 || a0->create_status == -0x3CE) {
            *a2 = a0->created_world;
        } else {
            *a2 = -1;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006D78A0 */
