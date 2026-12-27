#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
extern void net_set_request_status_us(s32);
extern s32 net_get_request_status_us(void);
long timer_ticks_us(void);
long divide_u64_us(long, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
extern u16 mp_clan_message_id_us[];

/* localdecomp:start func_L39_006CE160 */
typedef struct RequestMembersRequest {
    u16 unk_00;
    u8 pad2[0x16];
    s32 clan_id;
    s32 unk_1C;
    s32 unk_20;
    u8 pad24[0xC];
    u8 unk_30[16];
} RequestMembersRequest;
extern u8 net_clan_member_list_callback_us[];
void dme_get_time_us(void *);
s32 medius_send_clan_member_list_us(void *, void *, s32);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);

/* Sends a small network request holding the id stored in arg0 when its flag at 0x3B4 is set, and
 * polls until it finishes; returns 0 on error, else 1. */
s32 mp_clan_request_members_us(struct MpClanRequestRecord *clan) {
    RequestMembersRequest buf;
    s32 r = 1;

    if (clan->unk_3B4 != 0) {
        buf.unk_00 = mp_clan_message_id_us[0];
        buf.clan_id = clan->clan_id;
        clan->unk_3BC = 1;
        buf.unk_1C = 0;
        buf.unk_20 = 0;
        clan->unk_3C0 = divide_u64_us(timer_ticks_us(), 0x24000);
        dme_get_time_us(buf.unk_30);
        net_set_request_status_us(medius_send_clan_member_list_us(&buf, net_clan_member_list_callback_us, 0));
        if (net_get_request_status_us() != 0) {
            r = 0;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CE160 */
