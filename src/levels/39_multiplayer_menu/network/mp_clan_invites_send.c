#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"
#include "structs/network_types.h"
#include "structs/globals_network.h"

/* declared by functions of L39_006C99F0.c, which this file was cut from */
extern s32 *mp_lobby_context;
extern struct MpMenuManager *mp_menu_manager;

/* localdecomp:start func_L39_006CA060 */
extern s32 mp_local_account_id[];
extern u8 mp_clan_invites_empty_text[];
extern s32 text_get(s32);


s32 mp_menu_message_box(struct MpMenuManager *, s32, s32, s32, s32, f32);
s32 mp_ladder_read_stats(void *, s32, s32, void *);
void mp_clan_invite(void *, s32, void *);


/*
 * Check membership and ignore status before inviting someone. Return 1 for a new or existing
 * invitation, 0 for an ineligible or unknown account.
 */
s32 mp_clan_invites_send(struct MpClanInvitesSendScreen *screen, s32 accountId)
{
    u8 stats[0x190];
    struct MpLobbyContext *lobby;
    s32 *clan;
    struct MpClanInvitesSendIgnoreList *ignoreList;
    ClanInvitesHeaderData *page;
    s8 found;
    s32 hit;
    s32 duplicate;
    s32 i;
    s32 j;
    s32 inviteCount;
    struct MpMenuManager *membershipDialog;
    struct MpMenuManager *ignoreDialog;
    struct MpMenuManager *errorDialog;

    if (accountId == mp_local_account_id[0]) {
        return 0;
    }
    lobby = (struct MpLobbyContext *)mp_lobby_context;
    clan = lobby->clan;
    if (mp_ladder_read_stats(lobby->ladder, accountId, 0, stats)) {
        if (((MpClanInvitesSendStats *)stats)->unk_30 == *clan) {
            return 0;
        }
        if (((MpClanInvitesSendStats *)stats)->unk_30 >= 0) {
            membershipDialog = mp_menu_manager;
            mp_menu_message_box(membershipDialog, text_get(0xFA5), text_get(0x1874), 4, 0, 0.6f);
            return 0;
        }
        ignoreList = lobby->ignore_list;
        hit = 0;
        page = 0;
        if (ignoreList->unk_00 != 0 && ignoreList->unk_04 >= 0) {
            page = (ClanInvitesHeaderData *)((u8 *)ignoreList + 0x28 + ignoreList->unk_04 * 12);
        }
        if (page != 0) {
            for (i = 0; i < page->count; i++) {
                if (((ClanInvitesHeaderDataItems *)page->items[i])->unk_1C == accountId) {
                    hit = 1;
                    break;
                }
            }
        }
        found = hit;
        if (found) {
            ignoreDialog = mp_menu_manager;
            mp_menu_message_box(ignoreDialog, text_get(0xFA5), text_get(0x1875), 4, 0, 0.6f);
            return 0;
        }
        inviteCount = screen->invite_count;
        duplicate = 0;
        for (j = 0; j < inviteCount; j++) {
            duplicate |= ((s32 *)((u8 *)screen + 0x2B4))[j] == accountId;
        }
        if (duplicate) {
            return 1;
        }
        mp_clan_invite(clan, accountId, clan + 1);
        screen->unk_2A8 = 1;
        return 1;
    }
    errorDialog = mp_menu_manager;
    mp_menu_message_box(errorDialog, text_get(0xFA5), (s32)mp_clan_invites_empty_text, 4, 0, 0.6f);
    return 0;
}
/* localdecomp:end func_L39_006CA060 */
