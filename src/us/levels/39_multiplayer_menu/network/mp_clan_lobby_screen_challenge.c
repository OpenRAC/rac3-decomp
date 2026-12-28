#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/network_types.h"

extern struct MpLobbyContext *mp_lobby_context_us;
typedef struct MpClanLobbyTextWidget MpClanLobbyTextWidget;
extern char *mp_clan_find_by_id_us(MpClanLobbyScreenRefreshMpClanRecord *, s32, s32);
extern s32 mp_clan_set_opponent(MpClanLobbyScreenRefreshMpClanRecord *, s32, s32);
extern char *text_get_us(s32);
extern s32 mp_sprintf_us(char *, char *, ...);
typedef struct {
    char pad[0x30];
    s32 *unk_30;
    char pad34[4];
    u8 *clan;
    void *unk_3C;
    char pad40[4];
    void *unk_44;
    void *unk_48;
} MpClanDetailsServices;
extern MpClanDetailsServices *D_001E1FD0_sda;
extern MpPlayerPresence *mp_player_lookup_account_info_us(void *, s32);

/* localdecomp:start func_L39_00695C88 */


__asm__(".extern D_L39_00247A74_00695C88, 16");
extern struct MpMenuManager *D_L39_00247A74_00695C88;
extern struct MpRecentPlayers mp_recent_players_us_l39[];
extern char mp_clan_challenge_row_texts_us[][0x20];
extern char *mp_clan_challenge_row_pointers_us[];
extern char mp_clan_lobby_empty_text_us[];
extern char mp_clan_challenge_message_format_us[];
__asm__(".extern D_001DC8F0_sda, 4");
extern char D_001DC8F0_sda[];

extern void mp_strcpy_us(void *, void *);
extern s32 mp_strlen_us(char *);
extern void text_from_utf8_n(char *, char *, s32);
extern s32 mp_menu_titled_list(struct Hero *, char *, char **, s32, s32);
extern s32 mp_menu_text_input(struct Hero *, char *, u8 *, s32, s32, s32, s32);
extern MpClanChallengeListEntry *mp_clan_find_by_name_us(MpClanLobbyScreenRefreshMpClanRecord *, u8 *);
extern s32 mp_menu_message_box(struct Hero *, char *, char *, s32, s32, f32);
extern s32 mp_player_lookup_send_private_us(void *, s32, char *, s32);
extern s32 mp_channel_join_challenge(void *, s32, s32, s32 *);
extern void mp_city_set_channel_us(void *, s32);

static __inline__ u8 valid_006983B8(void *db, s32 id) {
    MpPlayerPresence *p = mp_player_lookup_account_info_us(db, id);
    u8 ok;
    return ok = p != 0 && p->member_status != 0;
}

/* Issues a clan challenge. Offers a list of other clans whose leader can be reached, gathered
   from player lists, with a first row for typing a clan name. It then messages that clan's
   leader, joins the shared challenge channel, records the opponent and opens the city lobby
   (request 0x1F). Message boxes report an unknown clan, the player's own clan or an unavailable
   leader. */
void mp_clan_lobby_screen_challenge_us(MpClanLobbyHeaderScreen *this) {
    s32 ids[20];
    s32 vals[20];
    char names[20][0x20];
    char *ptrs[0x20];
    u8 buf[0x20];
    char text[0x80];
#ifndef VERSION_ASIA
    char formatted[0x50];
#endif
    s32 sel;
    s32 idx;
    MpClanChallengePlayerList *list;
    MpClanChallengePlayerList *list2;
    void *db = ((MpClanChallengeServices *)mp_lobby_context_us)->unk_48;
    MpClanLobbyScreenRefreshMpClanRecord *net = ((MpClanChallengeServices *)mp_lobby_context_us)->unk_38;
    s32 count = 1;
    s32 i;
    s32 id;
    s32 val;
    s32 k;
    MpClanChallengeListEntry *found;

    list = 0;
    ptrs[0] = text_get_us(0x1704);
    ids[0] = -1;
    if (((MpClanChallengeServices *)mp_lobby_context_us)->unk_34->unk_00 != 0 && ((MpClanChallengeServices *)mp_lobby_context_us)->unk_34->unk_04 >= 0) {
        list = &((MpClanChallengeServices *)mp_lobby_context_us)->unk_34->unk_28[((MpClanChallengeServices *)mp_lobby_context_us)->unk_34->unk_04];
    }
    if (list != 0) {
        for (i = 0; i < list->unk_04 && count < 20; i++) {
            MpClanChallengeListEntry *item = list->unk_08[i];
            MpClanChallengeAccount *pl;
            MpAccountClanInfo *q;
            MpClanLookupRecord *name;
            if (item != 0 && item->unk_1C >= 0) {
                pl = (MpClanChallengeAccount *)mp_player_lookup_account_info_us(db, item->unk_1C);
                if (pl != 0 && pl->unk_40 != 0) {
                    q = &pl->unk_48;
                    if (q->clan_id != net->first_clan && q->clan_id >= 0) {
                        s32 k;
                        s32 dup = 0;
                        for (k = 0; k < count; k++) {
                            dup |= ids[k] == q->clan_id;
                        }
                        if (!dup) {
                            name = (MpClanLookupRecord *)mp_clan_find_by_id_us(net, item->unk_1C, q->clan_id);
                            if (name != 0) {
                                if (name->unk_40 == item->unk_1C || valid_006983B8(db, name->unk_40)) {
                                    ptrs[count] = names[count];
                                    ids[count] = q->clan_id;
                                    vals[count] = name->unk_40;
                                    mp_strcpy_us(ptrs[count], name->unk_20);
                                    count++;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 11 && count < 20; i++) {
        if (mp_recent_players_us_l39[i].id >= 0) {
            MpClanChallengeAccount *pl;
            MpAccountClanInfo *q;
            MpClanLookupRecord *name;
            pl = (MpClanChallengeAccount *)mp_player_lookup_account_info_us(db, mp_recent_players_us_l39[i].id);
            if (pl != 0 && pl->unk_40 != 0) {
                q = &pl->unk_48;
                if (q->clan_id != net->first_clan && q->clan_id >= 0) {
                    s32 k;
                    s32 dup = 0;
                    for (k = 0; k < count; k++) {
                        dup |= ids[k] == q->clan_id;
                    }
                    if (!dup) {
                        name = (MpClanLookupRecord *)mp_clan_find_by_id_us(net, mp_recent_players_us_l39[i].id, q->clan_id);
                        if (name != 0) {
                            if (name->unk_40 == mp_recent_players_us_l39[i].id || valid_006983B8(db, name->unk_40)) {
                                ptrs[count] = names[count];
                                ids[count] = q->clan_id;
                                vals[count] = name->unk_40;
                                mp_strcpy_us(ptrs[count], name->unk_20);
                                count++;
                            }
                        }
                    }
                }
            }
        }
    }
    list2 = 0;
    if (((MpClanChallengeServices *)mp_lobby_context_us)->channels->unk_170 >= 0) {
        list2 = &((MpClanChallengeServices *)mp_lobby_context_us)->channels->unk_178[((MpClanChallengeServices *)mp_lobby_context_us)->channels->unk_170];
    }
    if (list2 != 0) {
        for (i = 0; i < list2->unk_04 && count < 20; i++) {
            MpClanChallengeListEntry *item = list2->unk_08[i];
            MpClanChallengeAccount *pl;
            MpAccountClanInfo *q;
            MpClanLookupRecord *name;
            if (item != 0 && item->unk_1C >= 0) {
                pl = (MpClanChallengeAccount *)mp_player_lookup_account_info_us(db, item->unk_1C);
                if (pl != 0 && pl->unk_40 != 0) {
                    q = &pl->unk_48;
                    if (q->clan_id != net->first_clan && q->clan_id >= 0) {
                        s32 k;
                        s32 dup = 0;
                        for (k = 0; k < count; k++) {
                            dup |= ids[k] == q->clan_id;
                        }
                        if (!dup) {
                            name = (MpClanLookupRecord *)mp_clan_find_by_id_us(net, item->unk_1C, q->clan_id);
                            if (name != 0) {
                                if (name->unk_40 == item->unk_1C || valid_006983B8(db, name->unk_40)) {
                                    ptrs[count] = names[count];
                                    ids[count] = q->clan_id;
                                    vals[count] = name->unk_40;
                                    mp_strcpy_us(ptrs[count], name->unk_20);
                                    count++;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    id = -1;
    val = -1;
    if (count >= 2) {
        for (k = 0; k < count; k++) {
#ifdef VERSION_ASIA
            /* The first row is a menu text, the others are clan names. */
            if (k == 0) {
                mp_strncpy_us(mp_clan_challenge_row_texts_us[k], ptrs[k], mp_strlen_us(ptrs[k]));
            } else {
                text_from_utf8_n(mp_clan_challenge_row_texts_us[k], *(ptrs + k), mp_strlen_us(*(ptrs + k)));
            }
#else
            text_from_utf8_n(mp_clan_challenge_row_texts_us[k], *(ptrs + k), mp_strlen_us(*(ptrs + k)));
#endif
            mp_clan_challenge_row_pointers_us[k] = mp_clan_challenge_row_texts_us[k];
        }
        {
            struct MpMenuManager *m = D_L39_00247A74_00695C88;
            idx = mp_menu_titled_list(m, text_get_us(0x1705), mp_clan_challenge_row_pointers_us, count, 0);
        }
        if (idx >= 0) {
            id = ids[idx];
            val = vals[idx];
            mp_strcpy_us(buf, ptrs[idx]);
        } else {
            return;
        }
    }
    if (id < 0) {
        buf[0] = 0;
        mp_menu_text_input(D_L39_00247A74_00695C88, D_001DC8F0_sda, buf, 0, 0x20, 0, 0);
        if (buf[0] == 0) {
            return;
        }
        found = mp_clan_find_by_name_us(D_001E1FD0_sda->clan, buf);
        if (found == 0) {
            mp_sprintf_us(text, text_get_us(0x1694), buf);
            mp_menu_message_box(D_L39_00247A74_00695C88, text, D_001DC8F0_sda, 4, 0, 0.6f);
            return;
        }
        id = found->unk_1C;
        val = found->target_leader_id;
    }
    if (id == net->first_clan) {
        {
            struct MpMenuManager *m = D_L39_00247A74_00695C88;
            mp_menu_message_box(m, text_get_us(0x1693), mp_clan_lobby_empty_text_us, 4, 0, 0.6f);
        }
        return;
    }
    if (!valid_006983B8(D_001E1FD0_sda->unk_48, val)) {
        mp_sprintf_us(text, text_get_us(0x1695), buf);
        mp_menu_message_box(D_L39_00247A74_00695C88, text, D_001DC8F0_sda, 4, 0, 0.6f);
        return;
    }
    sel = -1;
#ifdef VERSION_ASIA
    mp_sprintf_us(text, mp_clan_challenge_message_format_us, 'C', net->first_clan, net->title);
#else
    text[0] = 'C';
    mp_sprintf_us(formatted, text_get_us(0x1696), net->title);
    mp_sprintf_us(text + 1, mp_clan_challenge_message_format_us, net->first_clan, formatted);
#endif
    if (mp_player_lookup_send_private_us(((MpClanChallengeServices *)mp_lobby_context_us)->unk_48, val, text, 0) == 0) {
        return;
    }
    if (mp_channel_join_challenge(((MpClanChallengeServices *)D_001E1FD0_sda)->channels, net->first_clan, id, &sel) == 0) {
        return;
    }
    mp_clan_set_opponent(net, id, val);
    {
        struct MpMenuManager *m = D_L39_00247A74_00695C88;
        mp_menu_message_box(m, text_get_us(0x1698), mp_clan_lobby_empty_text_us, 4, 0, 0.6f);
    }
    mp_city_set_channel_us(D_L39_00247A74_00695C88->screens[31], sel);
    D_L39_00247A74_00695C88->goto_id = 0x1F;
    this->unk_140->vtbl->unk_1C(this->unk_140, 0, 0);
    this->unk_144->vtbl->unk_1C(this->unk_144, 3, 0);
    this->unk_148->vtbl->unk_1C(this->unk_148, 3, 0);
}
/* localdecomp:end func_L39_00695C88 */
