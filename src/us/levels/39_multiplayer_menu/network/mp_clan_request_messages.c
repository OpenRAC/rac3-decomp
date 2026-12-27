#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"

extern struct MpLobbyContext *mp_lobby_context_us;
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
extern void net_set_request_status_us(s32);
extern s32 net_get_request_status_us(void);
void *mp_strcpy_us(void *, void *);
long timer_ticks_us(void);
long divide_u64_us(long, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
extern u16 mp_clan_message_id_us[];
extern void *mp_strcpy_us(void *, void *);
void dme_get_time_us(void *);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);

/* localdecomp:start func_L39_006CE648 */
typedef struct {
    u16 unk_00;
    u8 pad2[0x13];
    u8 unk_15[0x13];
    s32 unk_28;
    s32 unk_2C;
} RequestMessagesRequest;
typedef struct {
    u16 unk_00;
    u8 pad2[0x13];
    u8 unk_15[0x13];
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
} RequestMessagesRequest10;
typedef struct {
    s32 clan_id;
    u8 pad4[0x30];
    u8 is_leader;
    u8 pad35[0x3B7];
    u8 messages_active;
    u8 pad3ED[7];
    u8 messages_pending;
    u8 pad3F5[3];
    s32 messages_started_at;
    u8 pad3FC[4];
    s32 messages_capacity;
} RequestMessagesState;
__asm__(".extern D_L39_0024D860, 16");
extern u8 net_clan_all_messages_callback_us[];
extern u8 net_clan_message_list_callback_us[];
extern s32 medius_send_clan_all_messages_us(void *, u8 *, s32);
extern s32 medius_send_clan_message_list_us(void *, u8 *, s32);

/* Request all messages for a leader or this clan's messages for a member. Return 0 on dispatch
   failure, otherwise 1. */
s32 mp_clan_request_messages_us(struct MpClanRecord *clan) {
    RequestMessagesState *p = (RequestMessagesState *)clan;
    s32 r = 1;
    RequestMessagesRequest a;
    RequestMessagesRequest10 b;
    u8 buf[0x10];

    if (p->messages_active != 0) {
        void *n = mp_lobby_context_us->connection;
        p->messages_pending = 1;
        ((s32 (*)(void *))dme_get_time_us)(buf);
        if (p->is_leader != 0) {
            a.unk_00 = mp_clan_message_id_us[0];
            mp_strcpy_us(a.unk_15, n);
            a.unk_28 = 1;
            a.unk_2C = p->messages_capacity;
            p->messages_started_at = divide_u64_us(timer_ticks_us(), 0x24000);
            net_set_request_status_us(medius_send_clan_all_messages_us(&a, net_clan_all_messages_callback_us, 0));
            if (net_get_request_status_us() != 0) {
                r = 0;
            }
        } else {
            b.unk_00 = mp_clan_message_id_us[0];
            mp_strcpy_us(b.unk_15, n);
            b.unk_2C = 1;
            b.unk_28 = p->clan_id;
            b.unk_30 = p->messages_capacity;
            p->messages_started_at = divide_u64_us(timer_ticks_us(), 0x24000);
            net_set_request_status_us(medius_send_clan_message_list_us(&b, net_clan_message_list_callback_us, 0));
            if (net_get_request_status_us() != 0) {
                r = 0;
            }
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CE648 */
