#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_clan_lobby_screen_refresh.h"

/* declared by functions of L39_006979B0.c, which this file was cut from */
typedef struct {
    s32 f0;
    char pad[0x30];
    u8 f34;
} S_00697B28_inner;
typedef struct {
    char pad[0x38];
    S_00697B28_inner *f38;
} S_00697B28_outer;
extern S_00697B28_outer *mp_lobby_context;

/* localdecomp:start func_L39_00697E10 */
/*
 * mp_clan_lobby_screen_refresh: Refreshes the header of the clan lobby screen (screen 9) (waits
 * for a countdown, +0x3B8, between updates of 0x2EE frames): sets the screen title to the
 * clan's name, and fills the clan's name line (the text from the lobby tables, or text 0x1328
 * when unknown), the clan tag (4 characters) and the two statistics lines (wins and losses
 * pairs formatted with `mp_clan_record_format`). It also shows or hides the three buttons depending on
 * whether the player is in this clan.
 */
typedef struct MpClanLobbyTextWidget MpClanLobbyTextWidget;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ void (*unk1C)(MpClanLobbyTextWidget *, s32, s32);
    /* 0x20 */ u8 pad20[0x94];
    /* 0xB4 */ void (*unkB4)(MpClanLobbyTextWidget *);
    /* 0xB8 */ void (*unkB8)(MpClanLobbyTextWidget *, char *);
    /* 0xBC */ u8 padBC[0x28];
    /* 0xE4 */ void (*unkE4)(MpClanLobbyTextWidget *, f32);
} MpClanLobbyTextWidgetVtbl;

struct MpClanLobbyTextWidget {
    /* 0x00 */ u8 pad0[0x60];
    /* 0x60 */ MpClanLobbyTextWidgetVtbl *vtbl;
};

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u8 unk4[0x2C];
    /* 0x30 */ char unk30[4];
} MpClanRecord;

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ u8 pad18[0x20];
    /* 0x38 */ MpClanRecord *unk38;
    /* 0x3C */ u8 pad3C[8];
    /* 0x44 */ void *unk44;
} MpClanLobbyServices;

typedef struct {
    /* 0x000 */ s32 unk0;
    /* 0x004 */ s32 unk4;
    /* 0x008 */ s32 unk8;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ u8 pad10[0x180];
} MpClanStats;

typedef struct {
    /* 0x000 */ u8 pad0[0x124];
    /* 0x124 */ MpClanLobbyTextWidget *unk124;
    /* 0x128 */ MpClanLobbyTextWidget *unk128;
    /* 0x12C */ MpClanLobbyTextWidget *unk12C;
    /* 0x130 */ MpClanLobbyTextWidget *unk130;
    /* 0x134 */ u8 pad134[0xC];
    /* 0x140 */ MpClanLobbyTextWidget *unk140;
    /* 0x144 */ MpClanLobbyTextWidget *unk144;
    /* 0x148 */ MpClanLobbyTextWidget *unk148;
    /* 0x14C */ u8 pad14C[0x26C];
    /* 0x3B8 */ s32 unk3B8;
} MpClanLobbyHeaderScreen;

extern char mp_clan_tag_format[];
extern char mp_clan_record_format[];

extern s32 timer_tick(s32 *);
extern s32 mp_clan_refresh(MpClanRecord *, s32);
extern void mp_menu_set_title(MpClanLobbyHeaderScreen *, u8 *);
extern s32 mp_clan_get_opponent(MpClanRecord *, s32 *, s32 *);
extern char *mp_clan_find_by_id(MpClanRecord *, s32, s32);
extern s32 mp_clan_set_opponent(MpClanRecord *, s32, s32);
extern char *text_get(s32);
extern void mp_strncpy(char *, char *, s32);
extern s32 mp_sprintf(char *, char *, ...);
extern s32 mp_ladder_read_stats(void *, s32, s32, MpClanStats *);

void mp_clan_lobby_screen_refresh(MpClanLobbyHeaderScreen *menu) {
    char tag[8];
    char tag_text[0x10];
    MpClanStats stats;
    char stats_text[0x10];
    s32 opponent_clan_id;
    s32 opponent_leader_id;
    MpClanRecord *clan = ((MpClanLobbyServices *)mp_lobby_context)->unk38;
    char *opponent;

    timer_tick(&menu->unk3B8);
    if (menu->unk3B8 > 0) {
        return;
    }
    mp_clan_refresh(clan, 0);
    menu->unk3B8 = 0x2EE;
    mp_menu_set_title(menu, clan->unk4);
    if (mp_clan_get_opponent(clan, &opponent_clan_id, &opponent_leader_id) != 0) {
        opponent = mp_clan_find_by_id(clan, opponent_leader_id, opponent_clan_id);
        if (opponent != 0) {
            menu->unk130->vtbl->unkB8(menu->unk130, opponent + 0x20);
            menu->unk130->vtbl->unkE4(menu->unk130, 0.25f);
            menu->unk140->vtbl->unk1C(menu->unk140, 0, 0);
            menu->unk144->vtbl->unk1C(menu->unk144, 3, 0);
            menu->unk148->vtbl->unk1C(menu->unk148, 3, 0);
        } else {
            ((MpClanLobbyServices *)mp_lobby_context)->unk14 = 0;
            mp_clan_set_opponent(clan, -1, -1);
            menu->unk130->vtbl->unkB8(menu->unk130, text_get(0x1328));
            menu->unk140->vtbl->unk1C(menu->unk140, 3, 0);
            menu->unk144->vtbl->unk1C(menu->unk144, 0, 0);
            menu->unk148->vtbl->unk1C(menu->unk148, 2, 0);
        }
    } else {
        menu->unk140->vtbl->unk1C(menu->unk140, 3, 0);
        menu->unk144->vtbl->unk1C(menu->unk144, 0, 0);
        menu->unk148->vtbl->unk1C(menu->unk148, 2, 0);
        menu->unk130->vtbl->unkB8(menu->unk130, text_get(0x1328));
    }
    mp_strncpy(tag, clan->unk30, 4);
    tag[4] = 0;
    mp_sprintf(tag_text, mp_clan_tag_format, tag);
    menu->unk12C->vtbl->unkB8(menu->unk12C, tag_text);
    if (mp_ladder_read_stats(((MpClanLobbyServices *)mp_lobby_context)->unk44, clan->unk0, 1, &stats) != 0) {
        mp_sprintf(stats_text, mp_clan_record_format, stats.unk8, stats.unkC);
        menu->unk124->vtbl->unkB8(menu->unk124, stats_text);
        mp_sprintf(stats_text, mp_clan_record_format, stats.unk0, stats.unk4);
        menu->unk128->vtbl->unkB8(menu->unk128, stats_text);
    } else {
        menu->unk124->vtbl->unkB4(menu->unk124);
        menu->unk128->vtbl->unkB4(menu->unk128);
    }
}
/* localdecomp:end func_L39_00697E10 */

/* localdecomp:start func_L39_006980F8 */
/*
 * Updates the status line of the highlighted member on the clan lobby screen (screen 9):
 * remembers the highlighted member's id, looks the player up in the lobby tables
 * (`mp_player_lookup_find_by_id`, `mp_player_lookup_account_info`, `mp_ladder_get_position`) and shows the status text (0xFAE
 * for the player's own entry, 0xFAD, 0xF76, 0xFAF, 0xFB0 or 0xFB1 by the state) and the
 * member's level (`mp_game_settings_create` to `mp_game_settings_dispose`).
 */
typedef struct MpClanDetailsWidget MpClanDetailsWidget;
typedef struct {
    char pad[0x8C];
    s32 (*f8C)(MpClanDetailsWidget *);
    char pad90[0xB4 - 0x90];
    void (*fB4)(MpClanDetailsWidget *);
    void (*fB8)(MpClanDetailsWidget *, s32);
} MpClanDetailsWidgetVtbl;
struct MpClanDetailsWidget {
    char pad[0x60];
    MpClanDetailsWidgetVtbl *f60;
};
typedef struct {
    char pad[0x114];
    MpClanDetailsWidget *f114;
    char pad118[4];
    MpClanDetailsWidget *f11C;
    MpClanDetailsWidget *f120;
    char pad124[0x290 - 0x124];
    s32 focus;
    char pad294[0x2B4 - 0x294];
    s32 f2B4[130];
    s32 shown_member_id;
    s32 member_id;
} MpClanDetailsScreen;
typedef struct {
    char pad[0x30];
    s32 *f30;
    char pad34[4];
    u8 *f38;
    void *f3C;
    char pad40[4];
    void *f44;
    void *f48;
} MpClanDetailsServices;
typedef struct {
    char pad[0x40];
    s32 f40;
    s32 f44;
} MpPlayerPresence;
typedef struct {
    char pad[0x1C];
    s32 f1C;
} MpPlayerStatsEntry;

extern MpClanDetailsServices *mp_lobby_context_sda;
extern u8 mp_clan_member_level_format[];
MpPlayerPresence *mp_player_lookup_find_by_id(void *, s32);
extern MpPlayerPresence *mp_player_lookup_account_info(void *, s32);
MpPlayerStatsEntry *mp_ladder_get_position(void *, s32, s32, s32);
void *mp_game_get_info(void *, s32);
void *mp_game_settings_create(void *);
void mp_game_settings_unpack(void *, void *);
s32 mp_game_settings_get(s32 *, s32);
void mp_game_settings_dispose(void *, s32);

void mp_clan_lobby_screen_update_member_details(MpClanDetailsScreen *menu)
{
    MpClanDetailsServices *lobby = (MpClanDetailsServices *)mp_lobby_context;
    void *players = lobby->f48;
    MpPlayerPresence *location;
    MpPlayerPresence *account;
    MpPlayerStatsEntry *rank;
    void *game_info;
    s32 member_status;
    s32 world_id;
    s32 ok;
    s32 limit = 7;
    u8 rank_text[16];
    u8 settings[0x1E0];

    if (menu->focus == 1 && menu->f114->f60->f8C(menu->f114) >= 0) {
        menu->member_id = menu->f2B4[menu->f114->f60->f8C(menu->f114)];
    }
    if (lobby->f38[0x3BC] != 0) {
        return;
    }
    if (menu->member_id < 0) {
        menu->f11C->f60->fB4(menu->f11C);
        menu->f120->f60->fB4(menu->f120);
        return;
    }
    if (menu->member_id == menu->shown_member_id) {
        return;
    }
    member_status = 0;
    location = mp_player_lookup_find_by_id(players, menu->member_id);
    world_id = -1;
    account = mp_player_lookup_account_info(players, menu->member_id);
    menu->shown_member_id = menu->member_id;
    if (location != 0) {
        world_id = location->f44;
        if (location->f40 == 0) {
            member_status = 3;
        } else {
            member_status = (location->f40 == 1) ? 2 : 0;
        }
    } else if (account != 0) {
        member_status = account->f40;
    }
    if (account != 0) {
        rank = mp_ladder_get_position(lobby->f44, menu->member_id, 1, 0);
        if (rank != 0) {
            mp_sprintf(rank_text, mp_clan_member_level_format, rank->f1C);
            menu->f120->f60->fB8(menu->f120, (s32)rank_text);
        } else {
            menu->f120->f60->fB4(menu->f120);
        }
    }
    if (((MpClanDetailsServices *)mp_lobby_context)->f30[0] == menu->member_id) {
        menu->f11C->f60->fB8(menu->f11C, text_get(0xFAE));
    } else if (member_status == 0) {
        menu->f11C->f60->fB8(menu->f11C, text_get(0xFAD));
    } else if (member_status == 1) {
        menu->f11C->f60->fB8(menu->f11C, text_get(0xF76));
    } else if (member_status == 2) {
        menu->f11C->f60->fB8(menu->f11C, text_get(0xFAF));
    } else if (member_status == 3) {
        ok = 1;
        if (world_id >= 0) {
            game_info = mp_game_get_info(lobby->f3C, world_id);
            if (game_info != 0) {
                mp_game_settings_create(settings);
                mp_game_settings_unpack(settings, game_info);
                if (mp_game_settings_get((s32 *)settings, 3) > limit) {
                    ok = 0;
                }
                mp_game_settings_dispose(settings, 2);
            }
        }
        if (ok) {
            menu->f11C->f60->fB8(menu->f11C, text_get(0xFB0));
        } else {
            menu->f11C->f60->fB8(menu->f11C, text_get(0xFB1));
        }
    }
}
/* localdecomp:end func_L39_006980F8 */

/* localdecomp:start func_L39_006983B8 */
/*
 * Handles Cross on the buttons of the clan lobby screen (screen 9): asks the questions of the
 * clan operations (texts 0x1693 to 0x1698, 0x1704 and 0x1705) in message boxes, picks a new
 * leader from the titled list (`mp_menu_titled_list`) and then calls the clan operations
 * (`mp_clan_set_opponent`, `mp_clan_find_by_name`, `mp_channel_join_challenge`) and opens the city lobby (request
 * 0x1F) after leaving.
 */
typedef struct {
    s32 id;
    s32 pad4[9];
} MpClanChallengeContactSlot;

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
    s32 unk20;
} MpClanChallengeListEntry;

typedef struct {
    s32 unk0;
    s32 unk4;
    MpClanChallengeListEntry **unk8;
} MpClanChallengePlayerList;

typedef struct {
    u8 pad0[0x20];
    char unk20[0x20];
    s32 unk40;
} MpClanLookupRecord;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
} MpAccountClanInfo;

typedef struct {
    u8 pad0[0x40];
    s32 unk40;
    u8 pad44[4];
    MpAccountClanInfo unk48;
} MpClanChallengeAccount;

typedef struct {
    u8 unk0;
    u8 pad1[3];
    s32 unk4;
    u8 pad8[0x20];
    MpClanChallengePlayerList unk28[1];
} Src1_006983B8;

typedef struct {
    u8 pad0[0x170];
    s32 unk170;
    u8 pad174[4];
    MpClanChallengePlayerList unk178[1];
} Src2_006983B8;

typedef struct {
    u8 pad0[0x34];
    Src1_006983B8 *unk34;
    MpClanRecord *unk38;
    u8 pad3C[0xC];
    void *unk48;
    Src2_006983B8 *unk4C;
} MpClanChallengeServices;

typedef struct {
    u8 pad0[0xE0];
    void *unkE0;
    u8 padE4[0x1A0];
    s32 unk284;
} MpClanChallengeMenuManager;

__asm__(".extern D_L39_00247914, 16");
extern MpClanChallengeMenuManager *mp_menu_manager;
extern MpClanChallengeContactSlot mp_recent_players[];
extern char mp_clan_challenge_row_texts[][0x20];
extern char *mp_clan_challenge_row_pointers[];
extern char mp_clan_lobby_empty_text[];
extern char mp_clan_challenge_message_format[];
__asm__(".extern D_001DC910_sda, 4");
extern char mp_clan_lobby_empty_text_sda[];

extern void mp_strcpy(void *, void *);
extern s32 mp_strlen(char *);
extern void text_from_utf8_n(char *, char *, s32);
extern s32 mp_menu_titled_list(MpClanChallengeMenuManager *, char *, char **, s32, s32);
extern s32 mp_menu_text_input(MpClanChallengeMenuManager *, char *, u8 *, s32, s32, s32, s32);
extern MpClanChallengeListEntry *mp_clan_find_by_name(MpClanRecord *, u8 *);
extern s32 mp_menu_message_box(MpClanChallengeMenuManager *, char *, char *, s32, s32, f32);
extern s32 mp_player_lookup_send_private(void *, s32, char *, s32);
extern s32 mp_channel_join_challenge(void *, s32, s32, s32 *);
extern void mp_city_set_channel(void *, s32);

static __inline__ u8 valid_006983B8(void *db, s32 id) {
    MpPlayerPresence *p = mp_player_lookup_account_info(db, id);
    u8 ok;
    return ok = p != 0 && p->f40 != 0;
}

/* Issues a clan challenge. Offers a list of other clans whose leader can be reached, gathered
   from player lists, with a first row for typing a clan name. It then messages that clan's
   leader, joins the shared challenge channel, records the opponent and opens the city lobby
   (request 0x1F). Message boxes report an unknown clan, the player's own clan or an unavailable
   leader. */
void mp_clan_lobby_screen_challenge(MpClanLobbyHeaderScreen *menu) {
    s32 clan_ids[20];
    s32 leader_ids[20];
    char name_buffers[20][0x20];
    char *rows[0x20];
    u8 typed_name[0x20];
    char text[0x80];
    s32 world_id;
    s32 choice;
    MpClanChallengePlayerList *list;
    MpClanChallengePlayerList *list2;
    void *players = ((MpClanChallengeServices *)mp_lobby_context)->unk48;
    MpClanRecord *clan = ((MpClanChallengeServices *)mp_lobby_context)->unk38;
    s32 count = 1;
    s32 i;
    s32 target_clan_id;
    s32 target_leader_id;
    s32 k;
    MpClanChallengeListEntry *found_clan;

    list = 0;
    rows[0] = text_get(0x1704);
    clan_ids[0] = -1;
    if (((MpClanChallengeServices *)mp_lobby_context)->unk34->unk0 != 0 && ((MpClanChallengeServices *)mp_lobby_context)->unk34->unk4 >= 0) {
        list = &((MpClanChallengeServices *)mp_lobby_context)->unk34->unk28[((MpClanChallengeServices *)mp_lobby_context)->unk34->unk4];
    }
    if (list != 0) {
        for (i = 0; i < list->unk4 && count < 20; i++) {
            MpClanChallengeListEntry *item = list->unk8[i];
            MpClanChallengeAccount *account;
            MpAccountClanInfo *q;
            MpClanLookupRecord *record;
            if (item != 0 && item->unk1C >= 0) {
                account = (MpClanChallengeAccount *)mp_player_lookup_account_info(players, item->unk1C);
                if (account != 0 && account->unk40 != 0) {
                    q = &account->unk48;
                    if (q->unk24 != clan->unk0 && q->unk24 >= 0) {
                        s32 k;
                        s32 already_listed = 0;
                        for (k = 0; k < count; k++) {
                            already_listed |= clan_ids[k] == q->unk24;
                        }
                        if (!already_listed) {
                            record = (MpClanLookupRecord *)mp_clan_find_by_id(clan, item->unk1C, q->unk24);
                            if (record != 0) {
                                if (record->unk40 == item->unk1C || valid_006983B8(players, record->unk40)) {
                                    rows[count] = name_buffers[count];
                                    clan_ids[count] = q->unk24;
                                    leader_ids[count] = record->unk40;
                                    mp_strcpy(rows[count], record->unk20);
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
        if (mp_recent_players[i].id >= 0) {
            MpClanChallengeAccount *account;
            MpAccountClanInfo *q;
            MpClanLookupRecord *record;
            account = (MpClanChallengeAccount *)mp_player_lookup_account_info(players, mp_recent_players[i].id);
            if (account != 0 && account->unk40 != 0) {
                q = &account->unk48;
                if (q->unk24 != clan->unk0 && q->unk24 >= 0) {
                    s32 k;
                    s32 already_listed = 0;
                    for (k = 0; k < count; k++) {
                        already_listed |= clan_ids[k] == q->unk24;
                    }
                    if (!already_listed) {
                        record = (MpClanLookupRecord *)mp_clan_find_by_id(clan, mp_recent_players[i].id, q->unk24);
                        if (record != 0) {
                            if (record->unk40 == mp_recent_players[i].id || valid_006983B8(players, record->unk40)) {
                                rows[count] = name_buffers[count];
                                clan_ids[count] = q->unk24;
                                leader_ids[count] = record->unk40;
                                mp_strcpy(rows[count], record->unk20);
                                count++;
                            }
                        }
                    }
                }
            }
        }
    }
    list2 = 0;
    if (((MpClanChallengeServices *)mp_lobby_context)->unk4C->unk170 >= 0) {
        list2 = &((MpClanChallengeServices *)mp_lobby_context)->unk4C->unk178[((MpClanChallengeServices *)mp_lobby_context)->unk4C->unk170];
    }
    if (list2 != 0) {
        for (i = 0; i < list2->unk4 && count < 20; i++) {
            MpClanChallengeListEntry *item = list2->unk8[i];
            MpClanChallengeAccount *account;
            MpAccountClanInfo *q;
            MpClanLookupRecord *record;
            if (item != 0 && item->unk1C >= 0) {
                account = (MpClanChallengeAccount *)mp_player_lookup_account_info(players, item->unk1C);
                if (account != 0 && account->unk40 != 0) {
                    q = &account->unk48;
                    if (q->unk24 != clan->unk0 && q->unk24 >= 0) {
                        s32 k;
                        s32 already_listed = 0;
                        for (k = 0; k < count; k++) {
                            already_listed |= clan_ids[k] == q->unk24;
                        }
                        if (!already_listed) {
                            record = (MpClanLookupRecord *)mp_clan_find_by_id(clan, item->unk1C, q->unk24);
                            if (record != 0) {
                                if (record->unk40 == item->unk1C || valid_006983B8(players, record->unk40)) {
                                    rows[count] = name_buffers[count];
                                    clan_ids[count] = q->unk24;
                                    leader_ids[count] = record->unk40;
                                    mp_strcpy(rows[count], record->unk20);
                                    count++;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    target_clan_id = -1;
    target_leader_id = -1;
    if (count >= 2) {
        for (k = 0; k < count; k++) {
            text_from_utf8_n(mp_clan_challenge_row_texts[k], *(rows + k), mp_strlen(*(rows + k)));
            mp_clan_challenge_row_pointers[k] = mp_clan_challenge_row_texts[k];
        }
        {
            MpClanChallengeMenuManager *m = mp_menu_manager;
            choice = mp_menu_titled_list(m, text_get(0x1705), mp_clan_challenge_row_pointers, count, 0);
        }
        if (choice >= 0) {
            target_clan_id = clan_ids[choice];
            target_leader_id = leader_ids[choice];
            mp_strcpy(typed_name, rows[choice]);
        } else {
            return;
        }
    }
    if (target_clan_id < 0) {
        typed_name[0] = 0;
        mp_menu_text_input(mp_menu_manager, mp_clan_lobby_empty_text_sda, typed_name, 0, 0x20, 0, 0);
        if (typed_name[0] == 0) {
            return;
        }
        found_clan = mp_clan_find_by_name(((MpClanDetailsServices *)mp_lobby_context_sda)->f38, typed_name);
        if (found_clan == 0) {
            mp_sprintf(text, text_get(0x1694), typed_name);
            mp_menu_message_box(mp_menu_manager, text, mp_clan_lobby_empty_text_sda, 4, 0, 0.6f);
            return;
        }
        target_clan_id = found_clan->unk1C;
        target_leader_id = found_clan->unk20;
    }
    if (target_clan_id == clan->unk0) {
        {
            MpClanChallengeMenuManager *m = mp_menu_manager;
            mp_menu_message_box(m, text_get(0x1693), mp_clan_lobby_empty_text, 4, 0, 0.6f);
        }
        return;
    }
    if (!valid_006983B8(mp_lobby_context_sda->f48, target_leader_id)) {
        mp_sprintf(text, text_get(0x1695), typed_name);
        mp_menu_message_box(mp_menu_manager, text, mp_clan_lobby_empty_text_sda, 4, 0, 0.6f);
        return;
    }
    world_id = -1;
    mp_sprintf(text, mp_clan_challenge_message_format, 0x43, clan->unk0, clan->unk4);
    if (mp_player_lookup_send_private(((MpClanChallengeServices *)mp_lobby_context)->unk48, target_leader_id, text, 0) == 0) {
        return;
    }
    if (mp_channel_join_challenge(((MpClanChallengeServices *)mp_lobby_context_sda)->unk4C, clan->unk0, target_clan_id, &world_id) == 0) {
        return;
    }
    mp_clan_set_opponent(clan, target_clan_id, target_leader_id);
    {
        MpClanChallengeMenuManager *m = mp_menu_manager;
        mp_menu_message_box(m, text_get(0x1698), mp_clan_lobby_empty_text, 4, 0, 0.6f);
    }
    mp_city_set_channel(mp_menu_manager->unkE0, world_id);
    mp_menu_manager->unk284 = 0x1F;
    menu->unk140->vtbl->unk1C(menu->unk140, 0, 0);
    menu->unk144->vtbl->unk1C(menu->unk144, 3, 0);
    menu->unk148->vtbl->unk1C(menu->unk148, 3, 0);
}
/* localdecomp:end func_L39_006983B8 */

LINKER_REMNANT("asm/levels", func_L39_00698C18);

/* localdecomp:start func_L39_00698C28 */
/*
 * mp_message_box_screen_init: Constructor of the message box screen (screen 11, vtable
 * `mp_message_box_screen_vtable`: the text widget at +0x110 and six buttons at +0x114 to +0x128: Yes, No, OK,
 * Cancel, Retry and Disconnect, texts 0x102B to 0x102F and 0xF5F). Runs the menu base
 * constructor, sets the vtable and arena and builds its items: the text widget and the six
 * buttons with their texts. Sets the default size parameter (+0x2B0) to 0.6 and clears the tall
 * flag (+0x2B4) and the extra flag (+0x2B5).
 */
typedef struct MpMessageBoxItemDesc {
    s32 type;
    char name[0x34];
    f32 x;
    f32 y;
    f32 w;
    f32 h;
} MpMessageBoxItemDesc;
typedef struct MpMessageBoxButtonDesc {
    MpMessageBoxItemDesc h;
    u8 b48;
    s32 f4C;
} MpMessageBoxButtonDesc;
typedef struct MpMessageBoxTextDesc {
    MpMessageBoxItemDesc h;
    u8 b48;
    char _p0[0x407];
} MpMessageBoxTextDesc;
typedef struct MpMessageBoxPageDesc {
    MpMessageBoxItemDesc h;
    s32 f48;
    s32 f4C;
    void *items[0x60];
} MpMessageBoxPageDesc;

extern f32 D_001DC9A4_sda;
__asm__(".extern D_001DC9A4_sda, 4");
extern f32 D_001DC9A8_sda;
__asm__(".extern D_001DC9A8_sda, 4");
extern f32 D_001DC9AC_sda;
__asm__(".extern D_001DC9AC_sda, 4");
extern f32 D_001DC9B0_sda;
__asm__(".extern D_001DC9B0_sda, 4");
extern char mp_message_box_initial_text[];
extern f32 mp_message_box_left_button_x;
extern f32 mp_message_box_middle_button_x;
extern f32 mp_message_box_right_button_x;
extern u8 mp_message_box_screen_vtable[];
void mp_menu_init(void *);
void mp_menu_build_items(void *, void *);
void mp_menu_item_init(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);

static __inline__ void *item_00698C28(void *it, s32 name, f32 x, f32 y, f32 w, f32 h) {
    ((MpMessageBoxItemDesc *)it)->type = 0;
    mp_menu_item_init((u8 *)it, name, x, y, w, h);
    return it;
}

void *mp_message_box_screen_init(void *screen) {
    MpMessageBoxTextDesc message_text;
    MpMessageBoxButtonDesc yes_button;
    MpMessageBoxButtonDesc no_button;
    MpMessageBoxButtonDesc ok_button;
    MpMessageBoxButtonDesc cancel_button;
    MpMessageBoxButtonDesc retry_button;
    MpMessageBoxButtonDesc disconnect_button;
    MpMessageBoxPageDesc page;
    MpMessageBoxButtonDesc *p0, *p1, *p2, *p3, *p4, *p5;
    MpMessageBoxPageDesc *page_ptr;
    s32 label_text;
    f32 x, y, w, h;

    mp_menu_init(screen);
    x = D_001DC9A4_sda;
    y = D_001DC9A8_sda;
    w = D_001DC9AC_sda - 0.02f;
    h = D_001DC9B0_sda - 0.02f;
    *(void **)((u8 *)screen + 0x2A4) = (u8 *)screen + 0x2B8;
    *(void **)((u8 *)screen + 0x60) = mp_message_box_screen_vtable;

    item_00698C28(&message_text, (s32)mp_message_box_initial_text, x, y, w, h);
    message_text.h.type = 9;
    message_text.b48 = 0;

    label_text = (s32)text_get(0x102B);
    p0 = &yes_button;
    item_00698C28(p0, label_text, mp_message_box_left_button_x, 0.6125f, 0.2f, 0.05f);
    yes_button.h.type = 1;
    label_text = (s32)text_get(0x102C);
    p1 = &no_button;
    item_00698C28(p1, label_text, mp_message_box_right_button_x, 0.6125f, 0.2f, 0.05f);
    no_button.h.type = 1;
    label_text = (s32)text_get(0x102D);
    p2 = &ok_button;
    item_00698C28(p2, label_text, mp_message_box_middle_button_x, 0.6125f, 0.2f, 0.05f);
    ok_button.h.type = 1;
    label_text = (s32)text_get(0x102E);
    p3 = &cancel_button;
    item_00698C28(p3, label_text, mp_message_box_left_button_x, 0.6125f, 0.2f, 0.05f);
    cancel_button.h.type = 1;
    label_text = (s32)text_get(0x102F);
    p4 = &retry_button;
    item_00698C28(p4, label_text, mp_message_box_left_button_x, 0.6125f, 0.2f, 0.05f);
    retry_button.h.type = 1;
    label_text = (s32)text_get(0xF5F);
    p5 = &disconnect_button;
    item_00698C28(p5, label_text, mp_message_box_right_button_x, 0.6125f, 0.2f, 0.05f);
    disconnect_button.h.type = 1;

    page_ptr = &page;
    item_00698C28(page_ptr, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page_ptr->f48 = 0x2E;
    page.f4C = 0;
    page.h.x = 0;
    page.h.y = 0;
    page_ptr->h.w = 1.0f;
    page_ptr->h.h = 1.0f;
    *((u8 *)screen + 0x2B5) = 0;
    page.items[1] = p0;
    page.items[2] = p1;
    page.items[3] = p2;
    page.items[4] = p3;
    page.items[5] = p4;
    page.items[6] = p5;
    page.f4C = 7;
    page.items[0] = &message_text;
    mp_menu_build_items(screen, page_ptr);
    *((u8 *)screen + 0x2B4) = 0;
    *(f32 *)((u8 *)screen + 0x2B0) = 0.6f;
    return screen;
}
/* localdecomp:end func_L39_00698C28 */

LINKER_REMNANT("asm/levels", func_L39_00698F48);
