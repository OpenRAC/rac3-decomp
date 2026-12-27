#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/network_types.h"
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

/* localdecomp:start func_L39_006CEED0 */
__asm__(".extern D_L39_0024D860, 16");
typedef struct {
    u8 pad0[0x424];
    u8 sent_active;
    u8 pad425[7];
    u8 sent_pending;
    u8 pad42D[3];
    s32 sent_started_at;
    u8 pad434[4];
    s32 sent_capacity;
} RequestSentInvitesState;
extern u8 net_clan_invitations_sent_callback_us[];
extern void dme_get_time_us(void *);
extern s32 medius_send_clan_invitations_sent_us(void *, u8 *, s32);

/* When p->f424 is set, builds a request block (`medius_send_clan_invitations_sent_us`) and starts it with `net_set_request_status_us`,
 * sets f42C = 1 and returns 0 if `net_get_request_status_us` reports an error; otherwise returns 1. */
s32 mp_clan_request_sent_invites_us(struct MpClanRequestClans *clan) {
    RequestSentInvitesState *p = (RequestSentInvitesState *)clan;
    s32 r = 1;
    RequestInvitationsRequest x;

    if (p->sent_active != 0) {
        void *n = mp_lobby_context_us->connection;
        x.unk_00 = mp_clan_message_id_us[0];
        mp_strcpy_us(x.unk_15, n);
        p->sent_pending = 1;
        x.unk_28 = 1;
        x.unk_2C = p->sent_capacity;
        p->sent_started_at = divide_u64_us(timer_ticks_us(), 0x24000);
        dme_get_time_us(x.unk_30);
        net_set_request_status_us(medius_send_clan_invitations_sent_us(&x, net_clan_invitations_sent_callback_us, 0));
        if (net_get_request_status_us() != 0) {
            r = 0;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CEED0 */
