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
    s32 unk_00;
    u8 unk_04[0x24];
    s32 unk_28[3];
    u8 unk_34;
    u8 unk_35;
    u8 pad36[2];
    s32 unk_38;
    u8 unk_3C[0x20];
    u8 unk_5C;
    u8 pad5D[3];
    s32 unk_60;
} RefreshReplyMembership;
typedef struct {
    u8 pad0[0x18];
    s32 unk_18;
    s32 unk_1C;
    u8 pad20[4];
    u8 unk_24[0x20];
    s32 unk_44;
    u8 unk_48[0x20];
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
    s32 on = a->unk_18;

    t->unk_60 = on;
    if (on != 0) {
        struct MpNetworkState *s = (struct MpNetworkState *)mp_network_state_us;
        s->clan_id = -1;
        t->unk_00 = -1;
        mp_strcpy_us(t->unk_04, D_L39_00249D60);
        mp_strcpy_us(s->unk_3C, D_L39_00249D60);
        t->unk_34 = 0;
        s->unk_3C[33] = 0;
        t->unk_35 = 0;
        mp_memset_us(t->unk_28, 0, 0xC);
        t->unk_38 = -1;
        t->unk_3C[0] = D_L39_00249D60[0];
        s->unk_AC = -1;
        s->clan_tag = 0;
        s->unk_A8[1] = 0;
        net_request_player_report_us();
    } else {
        struct MpNetworkState *s = (struct MpNetworkState *)mp_network_state_us;
        s32 id = a->unk_1C;
        s->clan_id = id;
        t->unk_00 = id;
        text_from_utf8_n((s32)buf, (s32)a->unk_24, 0x20);
        mp_strcpy_us(t->unk_04, buf);
        mp_strcpy_us(s->unk_3C, buf);
        if (a->unk_44 == *cur) {
            t->unk_34 = 1;
            s->unk_3C[33] = 1;
        } else {
            t->unk_34 = 0;
            s->unk_3C[33] = 0;
        }
        mp_clan_parse_metadata((u8 *)a->text, t->unk_28);
        t->unk_38 = a->unk_44;
        mp_strcpy_us(t->unk_3C, a->unk_48);
    }
    t->unk_5C = 0;
}
/* localdecomp:end func_L39_006CC600 */
