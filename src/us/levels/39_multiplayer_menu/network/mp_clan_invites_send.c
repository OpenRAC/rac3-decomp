#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/network_types.h"
#include "structs/globals_network.h"

extern s32 *mp_lobby_context_us;
extern u8 *D_L39_00247A74_006C7570;

/* localdecomp:start func_L39_006C7570 */
extern s32 mp_local_account_id_us[];
extern u8 D_L39_00249A18_006C7570[];
extern s32 text_get_us(s32);
s32 mp_menu_message_box(s32 *, s32, s32, s32, s32, f32);
s32 mp_ladder_read_stats_us(void *, s32, s32, void *);
void mp_clan_invite_us(void *, s32, void *);

typedef struct MpClanInvitesSendClanInvitesHeaderData {
    s32 unk_00;
    s32 n;
    u8 **items;
} MpClanInvitesSendClanInvitesHeaderData;


/* Checks whether an id can be added to a list: returns 0 when it is already current or shown in a
 * list, shows a message popup via `mp_menu_message_box` with text from text_get, otherwise adds it via
 * `mp_clan_invite_us` and returns 1. */
s32 mp_clan_invites_send_us(struct MpClanInvitesSendScreen *screen, s32 account_id)
{
    u8 buf[0x190];
    struct MpLobbyContext *mgr;
    s32 *cur;
    struct MpClanInvitesSendIgnoreList *t;
    MpClanInvitesSendClanInvitesHeaderData *e;
    s8 found;
    s32 hit;
    s32 dup;
    s32 i;
    s32 j;
    s32 n;
    s32 *m1;
    s32 *m2;
    s32 *m3;

    if (account_id == mp_local_account_id_us[0]) {
        return 0;
    }
    mgr = (struct MpLobbyContext *)mp_lobby_context_us;
    cur = mgr->clan;
    if (mp_ladder_read_stats_us(mgr->ladder, account_id, 0, buf)) {
        if (((MpClanInvitesSendStats *)buf)->unk_30 == *cur) {
            return 0;
        }
        if (((MpClanInvitesSendStats *)buf)->unk_30 >= 0) {
            m1 = (s32 *)D_L39_00247A74_006C7570;
            mp_menu_message_box(m1, text_get_us(0xFA5), text_get_us(0x1874), 4, 0, 0.6f);
            return 0;
        }
        t = mgr->ignore_list;
        hit = 0;
        e = 0;
        if (t->unk_00 != 0 && t->unk_04 >= 0) {
            e = (MpClanInvitesSendClanInvitesHeaderData *)((u8 *)t + 0x28 + t->unk_04 * 12);
        }
        if (e != 0) {
            for (i = 0; i < e->n; i++) {
                if (((ClanInvitesHeaderDataItems *)e->items[i])->unk_1C == account_id) {
                    hit = 1;
                    break;
                }
            }
        }
        found = hit;
        if (found) {
            m2 = (s32 *)D_L39_00247A74_006C7570;
            mp_menu_message_box(m2, text_get_us(0xFA5), text_get_us(0x1875), 4, 0, 0.6f);
            return 0;
        }
        n = screen->invite_count;
        dup = 0;
        for (j = 0; j < n; j++) {
            dup |= ((s32 *)((u8 *)screen + 0x2B4))[j] == account_id;
        }
        if (dup) {
            return 1;
        }
        mp_clan_invite_us(cur, account_id, cur + 1);
        screen->unk_2A8 = 1;
        return 1;
    }
    m3 = (s32 *)D_L39_00247A74_006C7570;
    mp_menu_message_box(m3, text_get_us(0xFA5), (s32)D_L39_00249A18_006C7570, 4, 0, 0.6f);
    return 0;
}
/* localdecomp:end func_L39_006C7570 */
