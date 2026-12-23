#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_006983B8 (src/levels/39_multiplayer_menu/L39_00697E10.c) */
typedef struct {
    s32 f0;
    char pad[0x30];
    u8 f34;
} S_00697B28_inner;
typedef struct {
    char pad[0x38];
    S_00697B28_inner *f38;
} S_00697B28_outer;
extern S_00697B28_outer *mp_lobby_context_us;
typedef struct MpClanLobbyTextWidget MpClanLobbyTextWidget;
typedef struct {
     u8 pad0[0x1C];
     void (*unk1C)(MpClanLobbyTextWidget *, s32, s32);
     u8 pad20[0x94];
     void (*unkB4)(MpClanLobbyTextWidget *);
     void (*unkB8)(MpClanLobbyTextWidget *, char *);
     u8 padBC[0x28];
     void (*unkE4)(MpClanLobbyTextWidget *, f32);
} MpClanLobbyTextWidgetVtbl;
struct MpClanLobbyTextWidget {
     u8 pad0[0x60];
     MpClanLobbyTextWidgetVtbl *vtbl;
};
typedef struct {
     s32 unk0;
     u8 unk4[0x2C];
     char unk30[4];
} MpClanRecord;
typedef struct {
     u8 pad0[0x124];
     MpClanLobbyTextWidget *unk124;
     MpClanLobbyTextWidget *unk128;
     MpClanLobbyTextWidget *unk12C;
     MpClanLobbyTextWidget *unk130;
     u8 pad134[0xC];
     MpClanLobbyTextWidget *unk140;
     MpClanLobbyTextWidget *unk144;
     MpClanLobbyTextWidget *unk148;
     u8 pad14C[0x26C];
     s32 unk3B8;
} MpClanLobbyHeaderScreen;
extern char *mp_clan_find_by_id_us(MpClanRecord *, s32, s32);
extern s32 mp_clan_set_opponent(MpClanRecord *, s32, s32);
extern char *func_0037DF98(s32);
extern s32 func_00120048(char *, char *, ...);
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
extern MpClanDetailsServices *D_001E1FD0_sda;
extern MpPlayerPresence *mp_player_lookup_account_info_us(void *, s32);

/* localdecomp:start func_L39_00695C88 */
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

__asm__(".extern D_L39_00247A74_00695C88, 16");
extern MpClanChallengeMenuManager *D_L39_00247A74_00695C88;
extern MpClanChallengeContactSlot mp_recent_players_us_l39[];
extern char mp_clan_challenge_row_texts_us[][0x20];
extern char *mp_clan_challenge_row_pointers_us[];
extern char mp_clan_lobby_empty_text_us[];
extern char mp_clan_challenge_message_format_us[];
__asm__(".extern D_001DC8F0_sda, 4");
extern char D_001DC8F0_sda[];

extern void func_001206F4(void *, void *);
extern s32 func_00120884(char *);
extern void text_from_utf8_n(char *, char *, s32);
extern s32 mp_menu_titled_list(MpClanChallengeMenuManager *, char *, char **, s32, s32);
extern s32 mp_menu_text_input(MpClanChallengeMenuManager *, char *, u8 *, s32, s32, s32, s32);
extern MpClanChallengeListEntry *mp_clan_find_by_name_us(MpClanRecord *, u8 *);
extern s32 mp_menu_message_box(MpClanChallengeMenuManager *, char *, char *, s32, s32, f32);
extern s32 mp_player_lookup_send_private_us(void *, s32, char *, s32);
extern s32 mp_channel_join_challenge(void *, s32, s32, s32 *);
extern void mp_city_set_channel_us(void *, s32);

static __inline__ u8 valid_006983B8(void *db, s32 id) {
    MpPlayerPresence *p = mp_player_lookup_account_info_us(db, id);
    u8 ok;
    return ok = p != 0 && p->f40 != 0;
}

void mp_clan_lobby_screen_challenge_us(MpClanLobbyHeaderScreen *this) {
    s32 ids[20];
    s32 vals[20];
    char names[20][0x20];
    char *ptrs[0x20];
    u8 buf[0x20];
    char text[0x80];
    char formatted[0x50];
    s32 sel;
    s32 idx;
    MpClanChallengePlayerList *list;
    MpClanChallengePlayerList *list2;
    void *db = ((MpClanChallengeServices *)mp_lobby_context_us)->unk48;
    MpClanRecord *net = ((MpClanChallengeServices *)mp_lobby_context_us)->unk38;
    s32 count = 1;
    s32 i;
    s32 id;
    s32 val;
    s32 k;
    MpClanChallengeListEntry *found;

    list = 0;
    ptrs[0] = func_0037DF98(0x1704);
    ids[0] = -1;
    if (((MpClanChallengeServices *)mp_lobby_context_us)->unk34->unk0 != 0 && ((MpClanChallengeServices *)mp_lobby_context_us)->unk34->unk4 >= 0) {
        list = &((MpClanChallengeServices *)mp_lobby_context_us)->unk34->unk28[((MpClanChallengeServices *)mp_lobby_context_us)->unk34->unk4];
    }
    if (list != 0) {
        for (i = 0; i < list->unk4 && count < 20; i++) {
            MpClanChallengeListEntry *item = list->unk8[i];
            MpClanChallengeAccount *pl;
            MpAccountClanInfo *q;
            MpClanLookupRecord *name;
            if (item != 0 && item->unk1C >= 0) {
                pl = (MpClanChallengeAccount *)mp_player_lookup_account_info_us(db, item->unk1C);
                if (pl != 0 && pl->unk40 != 0) {
                    q = &pl->unk48;
                    if (q->unk24 != net->unk0 && q->unk24 >= 0) {
                        s32 k;
                        s32 dup = 0;
                        for (k = 0; k < count; k++) {
                            dup |= ids[k] == q->unk24;
                        }
                        if (!dup) {
                            name = (MpClanLookupRecord *)mp_clan_find_by_id_us(net, item->unk1C, q->unk24);
                            if (name != 0) {
                                if (name->unk40 == item->unk1C || valid_006983B8(db, name->unk40)) {
                                    ptrs[count] = names[count];
                                    ids[count] = q->unk24;
                                    vals[count] = name->unk40;
                                    func_001206F4(ptrs[count], name->unk20);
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
            if (pl != 0 && pl->unk40 != 0) {
                q = &pl->unk48;
                if (q->unk24 != net->unk0 && q->unk24 >= 0) {
                    s32 k;
                    s32 dup = 0;
                    for (k = 0; k < count; k++) {
                        dup |= ids[k] == q->unk24;
                    }
                    if (!dup) {
                        name = (MpClanLookupRecord *)mp_clan_find_by_id_us(net, mp_recent_players_us_l39[i].id, q->unk24);
                        if (name != 0) {
                            if (name->unk40 == mp_recent_players_us_l39[i].id || valid_006983B8(db, name->unk40)) {
                                ptrs[count] = names[count];
                                ids[count] = q->unk24;
                                vals[count] = name->unk40;
                                func_001206F4(ptrs[count], name->unk20);
                                count++;
                            }
                        }
                    }
                }
            }
        }
    }
    list2 = 0;
    if (((MpClanChallengeServices *)mp_lobby_context_us)->unk4C->unk170 >= 0) {
        list2 = &((MpClanChallengeServices *)mp_lobby_context_us)->unk4C->unk178[((MpClanChallengeServices *)mp_lobby_context_us)->unk4C->unk170];
    }
    if (list2 != 0) {
        for (i = 0; i < list2->unk4 && count < 20; i++) {
            MpClanChallengeListEntry *item = list2->unk8[i];
            MpClanChallengeAccount *pl;
            MpAccountClanInfo *q;
            MpClanLookupRecord *name;
            if (item != 0 && item->unk1C >= 0) {
                pl = (MpClanChallengeAccount *)mp_player_lookup_account_info_us(db, item->unk1C);
                if (pl != 0 && pl->unk40 != 0) {
                    q = &pl->unk48;
                    if (q->unk24 != net->unk0 && q->unk24 >= 0) {
                        s32 k;
                        s32 dup = 0;
                        for (k = 0; k < count; k++) {
                            dup |= ids[k] == q->unk24;
                        }
                        if (!dup) {
                            name = (MpClanLookupRecord *)mp_clan_find_by_id_us(net, item->unk1C, q->unk24);
                            if (name != 0) {
                                if (name->unk40 == item->unk1C || valid_006983B8(db, name->unk40)) {
                                    ptrs[count] = names[count];
                                    ids[count] = q->unk24;
                                    vals[count] = name->unk40;
                                    func_001206F4(ptrs[count], name->unk20);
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
            text_from_utf8_n(mp_clan_challenge_row_texts_us[k], *(ptrs + k), func_00120884(*(ptrs + k)));
            mp_clan_challenge_row_pointers_us[k] = mp_clan_challenge_row_texts_us[k];
        }
        {
            MpClanChallengeMenuManager *m = D_L39_00247A74_00695C88;
            idx = mp_menu_titled_list(m, func_0037DF98(0x1705), mp_clan_challenge_row_pointers_us, count, 0);
        }
        if (idx >= 0) {
            id = ids[idx];
            val = vals[idx];
            func_001206F4(buf, ptrs[idx]);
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
        found = mp_clan_find_by_name_us(((MpClanDetailsServices *)D_001E1FD0_sda)->f38, buf);
        if (found == 0) {
            func_00120048(text, func_0037DF98(0x1694), buf);
            mp_menu_message_box(D_L39_00247A74_00695C88, text, D_001DC8F0_sda, 4, 0, 0.6f);
            return;
        }
        id = found->unk1C;
        val = found->unk20;
    }
    if (id == net->unk0) {
        {
            MpClanChallengeMenuManager *m = D_L39_00247A74_00695C88;
            mp_menu_message_box(m, func_0037DF98(0x1693), mp_clan_lobby_empty_text_us, 4, 0, 0.6f);
        }
        return;
    }
    if (!valid_006983B8(D_001E1FD0_sda->f48, val)) {
        func_00120048(text, func_0037DF98(0x1695), buf);
        mp_menu_message_box(D_L39_00247A74_00695C88, text, D_001DC8F0_sda, 4, 0, 0.6f);
        return;
    }
    sel = -1;
    text[0] = 'C';
    func_00120048(formatted, func_0037DF98(0x1696), net->unk4);
    func_00120048(text + 1, mp_clan_challenge_message_format_us, net->unk0, formatted);
    if (mp_player_lookup_send_private_us(((MpClanChallengeServices *)mp_lobby_context_us)->unk48, val, text, 0) == 0) {
        return;
    }
    if (mp_channel_join_challenge(((MpClanChallengeServices *)D_001E1FD0_sda)->unk4C, net->unk0, id, &sel) == 0) {
        return;
    }
    mp_clan_set_opponent(net, id, val);
    {
        MpClanChallengeMenuManager *m = D_L39_00247A74_00695C88;
        mp_menu_message_box(m, func_0037DF98(0x1698), mp_clan_lobby_empty_text_us, 4, 0, 0.6f);
    }
    mp_city_set_channel_us(D_L39_00247A74_00695C88->unkE0, sel);
    D_L39_00247A74_00695C88->unk284 = 0x1F;
    this->unk140->vtbl->unk1C(this->unk140, 0, 0);
    this->unk144->vtbl->unk1C(this->unk144, 3, 0);
    this->unk148->vtbl->unk1C(this->unk148, 3, 0);
}
/* localdecomp:end func_L39_00695C88 */
