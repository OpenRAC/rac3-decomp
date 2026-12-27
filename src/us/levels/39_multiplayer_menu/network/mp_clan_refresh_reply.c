#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

extern void *mp_lobby_context_us;
extern u8 mp_network_state_us[];
extern void mp_memset_us(void *, s32, s32);
void *mp_strcpy_us(void *, void *);
void net_request_player_report_us(void);

/* localdecomp:start func_L39_006CC600 */
typedef struct {
    s32 clan_id;
    u8 name[0x24];
    s32 metadata[3];
    u8 is_leader;
    u8 leader_online;
    u8 pad36[2];
    s32 leader_id;
    u8 leader_name[0x20];
    u8 pending;
    u8 pad5D[3];
    s32 status;
} RefreshReplyMembership;
typedef struct {
    u8 pad0[0x18];
    s32 status;
    s32 clan_id;
    u8 pad20[4];
    u8 name[0x20];
    s32 leader_id;
    u8 leader_name[0x20];
    s32 text[3];
} RefreshReply;
__asm__(".extern D_L39_0024D860, 16");
extern u8 D_L39_00249D60[];
extern void *mp_strcpy_us(void *, void *);
extern void net_request_player_report_us(void);
extern void text_from_utf8_n(s32, s32, s32);
extern void mp_clan_parse_metadata(u8 *, s32 *);

/* Selects a menu entry: stores its on state, then either clears the current selection record (name,
 * ids, flags) when off, or copies the entry's id and 32-byte name into it and marks it set when it
 * matches the current one. */
void mp_clan_refresh_reply_us(RefreshReply *a) {
    struct MpLobbyContext *g = mp_lobby_context_us;
    RefreshReplyMembership *t = g->clan;
    s32 *cur = g->account;
    u8 buf[0x20];
    s32 on = a->status;

    t->status = on;
    if (on != 0) {
        struct MpNetworkState *s = (struct MpNetworkState *)mp_network_state_us;
        s->clan_id = -1;
        t->clan_id = -1;
        mp_strcpy_us(t->name, D_L39_00249D60);
        mp_strcpy_us(s->unk_3C, D_L39_00249D60);
        t->is_leader = 0;
        s->unk_3C[33] = 0;
        t->leader_online = 0;
        mp_memset_us(t->metadata, 0, 0xC);
        t->leader_id = -1;
        t->leader_name[0] = D_L39_00249D60[0];
        s->unk_AC = -1;
        s->clan_tag = 0;
        s->unk_A8[1] = 0;
        net_request_player_report_us();
    } else {
        struct MpNetworkState *s = (struct MpNetworkState *)mp_network_state_us;
        s32 id = a->clan_id;
        s->clan_id = id;
        t->clan_id = id;
        text_from_utf8_n((s32)buf, (s32)a->name, 0x20);
        mp_strcpy_us(t->name, buf);
        mp_strcpy_us(s->unk_3C, buf);
        if (a->leader_id == *cur) {
            t->is_leader = 1;
            s->unk_3C[33] = 1;
        } else {
            t->is_leader = 0;
            s->unk_3C[33] = 0;
        }
        mp_clan_parse_metadata((u8 *)a->text, t->metadata);
        t->leader_id = a->leader_id;
        mp_strcpy_us(t->leader_name, a->leader_name);
    }
    t->pending = 0;
}
/* localdecomp:end func_L39_006CC600 */
