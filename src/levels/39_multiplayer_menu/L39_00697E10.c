#include "common.h"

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
extern S_00697B28_outer *D_L39_0024D760;

/* localdecomp:start func_L39_00697E10 */
/*
 * mp_clan_lobby_screen_refresh: Refreshes the header of the clan lobby screen (screen 9) (waits
 * for a countdown, +0x3B8, between updates of 0x2EE frames): sets the screen title to the
 * clan's name, and fills the clan's name line (the text from the lobby tables, or text 0x1328
 * when unknown), the clan tag (4 characters) and the two statistics lines (wins and losses
 * pairs formatted with D_L39_00248040). It also shows or hides the three buttons depending on
 * whether the player is in this clan.
 */
typedef struct Widget_00697E10 Widget_00697E10;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ void (*unk1C)(Widget_00697E10 *, s32, s32);
    /* 0x20 */ u8 pad20[0x94];
    /* 0xB4 */ void (*unkB4)(Widget_00697E10 *);
    /* 0xB8 */ void (*unkB8)(Widget_00697E10 *, char *);
    /* 0xBC */ u8 padBC[0x28];
    /* 0xE4 */ void (*unkE4)(Widget_00697E10 *, f32);
} WidgetVtbl_00697E10;

struct Widget_00697E10 {
    /* 0x00 */ u8 pad0[0x60];
    /* 0x60 */ WidgetVtbl_00697E10 *vtbl;
};

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u8 unk4[0x2C];
    /* 0x30 */ char unk30[4];
} Net_00697E10;

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ u8 pad18[0x20];
    /* 0x38 */ Net_00697E10 *unk38;
    /* 0x3C */ u8 pad3C[8];
    /* 0x44 */ void *unk44;
} Root_00697E10;

typedef struct {
    /* 0x000 */ s32 unk0;
    /* 0x004 */ s32 unk4;
    /* 0x008 */ s32 unk8;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ u8 pad10[0x180];
} Stats_00697E10;

typedef struct {
    /* 0x000 */ u8 pad0[0x124];
    /* 0x124 */ Widget_00697E10 *unk124;
    /* 0x128 */ Widget_00697E10 *unk128;
    /* 0x12C */ Widget_00697E10 *unk12C;
    /* 0x130 */ Widget_00697E10 *unk130;
    /* 0x134 */ u8 pad134[0xC];
    /* 0x140 */ Widget_00697E10 *unk140;
    /* 0x144 */ Widget_00697E10 *unk144;
    /* 0x148 */ Widget_00697E10 *unk148;
    /* 0x14C */ u8 pad14C[0x26C];
    /* 0x3B8 */ s32 unk3B8;
} S_00697E10;

extern char D_L39_00248030[];
extern char D_L39_00248040[];

extern s32 func_0038CAD0(s32 *);
extern s32 func_L39_006CEA18(Net_00697E10 *, s32);
extern void func_L39_00689BD8(S_00697E10 *, u8 *);
extern s32 func_L39_006D2F18(Net_00697E10 *, s32 *, s32 *);
extern char *func_L39_006D31B8(Net_00697E10 *, s32, s32);
extern s32 func_L39_006D2EF0(Net_00697E10 *, s32, s32);
extern char *func_00381FF0(s32);
extern void func_00120D28(char *, char *, s32);
extern s32 func_00120048(char *, char *, ...);
extern s32 func_L39_006D6E50(void *, s32, s32, Stats_00697E10 *);

void func_L39_00697E10(S_00697E10 *menu) {
    char tag[8];
    char tag_text[0x10];
    Stats_00697E10 stats;
    char stats_text[0x10];
    s32 opponent_clan_id;
    s32 opponent_leader_id;
    Net_00697E10 *clan = ((Root_00697E10 *)D_L39_0024D760)->unk38;
    char *opponent;

    func_0038CAD0(&menu->unk3B8);
    if (menu->unk3B8 > 0) {
        return;
    }
    func_L39_006CEA18(clan, 0);
    menu->unk3B8 = 0x2EE;
    func_L39_00689BD8(menu, clan->unk4);
    if (func_L39_006D2F18(clan, &opponent_clan_id, &opponent_leader_id) != 0) {
        opponent = func_L39_006D31B8(clan, opponent_leader_id, opponent_clan_id);
        if (opponent != 0) {
            menu->unk130->vtbl->unkB8(menu->unk130, opponent + 0x20);
            menu->unk130->vtbl->unkE4(menu->unk130, 0.25f);
            menu->unk140->vtbl->unk1C(menu->unk140, 0, 0);
            menu->unk144->vtbl->unk1C(menu->unk144, 3, 0);
            menu->unk148->vtbl->unk1C(menu->unk148, 3, 0);
        } else {
            ((Root_00697E10 *)D_L39_0024D760)->unk14 = 0;
            func_L39_006D2EF0(clan, -1, -1);
            menu->unk130->vtbl->unkB8(menu->unk130, func_00381FF0(0x1328));
            menu->unk140->vtbl->unk1C(menu->unk140, 3, 0);
            menu->unk144->vtbl->unk1C(menu->unk144, 0, 0);
            menu->unk148->vtbl->unk1C(menu->unk148, 2, 0);
        }
    } else {
        menu->unk140->vtbl->unk1C(menu->unk140, 3, 0);
        menu->unk144->vtbl->unk1C(menu->unk144, 0, 0);
        menu->unk148->vtbl->unk1C(menu->unk148, 2, 0);
        menu->unk130->vtbl->unkB8(menu->unk130, func_00381FF0(0x1328));
    }
    func_00120D28(tag, clan->unk30, 4);
    tag[4] = 0;
    func_00120048(tag_text, D_L39_00248030, tag);
    menu->unk12C->vtbl->unkB8(menu->unk12C, tag_text);
    if (func_L39_006D6E50(((Root_00697E10 *)D_L39_0024D760)->unk44, clan->unk0, 1, &stats) != 0) {
        func_00120048(stats_text, D_L39_00248040, stats.unk8, stats.unkC);
        menu->unk124->vtbl->unkB8(menu->unk124, stats_text);
        func_00120048(stats_text, D_L39_00248040, stats.unk0, stats.unk4);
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
 * (func_L39_006D98C8, func_L39_006D9328, func_L39_006D6CF8) and shows the status text (0xFAE
 * for the player's own entry, 0xFAD, 0xF76, 0xFAF, 0xFB0 or 0xFB1 by the state) and the
 * member's level (func_L39_006CC120 to func_L39_006CC158).
 */
typedef struct O_006980F8 O_006980F8;
typedef struct {
    char pad[0x8C];
    s32 (*f8C)(O_006980F8 *);
    char pad90[0xB4 - 0x90];
    void (*fB4)(O_006980F8 *);
    void (*fB8)(O_006980F8 *, s32);
} V_006980F8;
struct O_006980F8 {
    char pad[0x60];
    V_006980F8 *f60;
};
typedef struct {
    char pad[0x114];
    O_006980F8 *f114;
    char pad118[4];
    O_006980F8 *f11C;
    O_006980F8 *f120;
    char pad124[0x290 - 0x124];
    s32 focus;
    char pad294[0x2B4 - 0x294];
    s32 f2B4[130];
    s32 shown_member_id;
    s32 member_id;
} P_006980F8;
typedef struct {
    char pad[0x30];
    s32 *f30;
    char pad34[4];
    u8 *f38;
    void *f3C;
    char pad40[4];
    void *f44;
    void *f48;
} M_006980F8;
typedef struct {
    char pad[0x40];
    s32 f40;
    s32 f44;
} A_006980F8;
typedef struct {
    char pad[0x1C];
    s32 f1C;
} R_006980F8;

extern M_006980F8 *D_001E2050_sda;
extern u8 D_L39_00248048[];
A_006980F8 *func_L39_006D98C8(void *, s32);
extern A_006980F8 *func_L39_006D9328(void *, s32);
R_006980F8 *func_L39_006D6CF8(void *, s32, s32, s32);
void *func_L39_006D4380(void *, s32);
void *func_L39_006CC120(void *);
void func_L39_006CC4F8(void *, void *);
s32 func_L39_006CC350(s32 *, s32);
void func_L39_006CC158(void *, s32);

void func_L39_006980F8(P_006980F8 *menu)
{
    M_006980F8 *lobby = (M_006980F8 *)D_L39_0024D760;
    void *players = lobby->f48;
    A_006980F8 *location;
    A_006980F8 *account;
    R_006980F8 *rank;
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
    location = func_L39_006D98C8(players, menu->member_id);
    world_id = -1;
    account = func_L39_006D9328(players, menu->member_id);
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
        rank = func_L39_006D6CF8(lobby->f44, menu->member_id, 1, 0);
        if (rank != 0) {
            func_00120048(rank_text, D_L39_00248048, rank->f1C);
            menu->f120->f60->fB8(menu->f120, (s32)rank_text);
        } else {
            menu->f120->f60->fB4(menu->f120);
        }
    }
    if (((M_006980F8 *)D_L39_0024D760)->f30[0] == menu->member_id) {
        menu->f11C->f60->fB8(menu->f11C, func_00381FF0(0xFAE));
    } else if (member_status == 0) {
        menu->f11C->f60->fB8(menu->f11C, func_00381FF0(0xFAD));
    } else if (member_status == 1) {
        menu->f11C->f60->fB8(menu->f11C, func_00381FF0(0xF76));
    } else if (member_status == 2) {
        menu->f11C->f60->fB8(menu->f11C, func_00381FF0(0xFAF));
    } else if (member_status == 3) {
        ok = 1;
        if (world_id >= 0) {
            game_info = func_L39_006D4380(lobby->f3C, world_id);
            if (game_info != 0) {
                func_L39_006CC120(settings);
                func_L39_006CC4F8(settings, game_info);
                if (func_L39_006CC350((s32 *)settings, 3) > limit) {
                    ok = 0;
                }
                func_L39_006CC158(settings, 2);
            }
        }
        if (ok) {
            menu->f11C->f60->fB8(menu->f11C, func_00381FF0(0xFB0));
        } else {
            menu->f11C->f60->fB8(menu->f11C, func_00381FF0(0xFB1));
        }
    }
}
/* localdecomp:end func_L39_006980F8 */

/* localdecomp:start func_L39_006983B8 */
/*
 * Handles Cross on the buttons of the clan lobby screen (screen 9): asks the questions of the
 * clan operations (texts 0x1693 to 0x1698, 0x1704 and 0x1705) in message boxes, picks a new
 * leader from the titled list (func_L39_00687800) and then calls the clan operations
 * (func_L39_006D2EF0, func_L39_006D2FA0, func_L39_006DC228) and opens the city lobby (request
 * 0x1F) after leaving.
 */
typedef struct {
    s32 id;
    s32 pad4[9];
} Slot_006983B8;

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
    s32 unk20;
} Item_006983B8;

typedef struct {
    s32 unk0;
    s32 unk4;
    Item_006983B8 **unk8;
} List_006983B8;

typedef struct {
    u8 pad0[0x20];
    char unk20[0x20];
    s32 unk40;
} Name_006983B8;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
} Q_006983B8;

typedef struct {
    u8 pad0[0x40];
    s32 unk40;
    u8 pad44[4];
    Q_006983B8 unk48;
} Player_006983B8;

typedef struct {
    u8 unk0;
    u8 pad1[3];
    s32 unk4;
    u8 pad8[0x20];
    List_006983B8 unk28[1];
} Src1_006983B8;

typedef struct {
    u8 pad0[0x170];
    s32 unk170;
    u8 pad174[4];
    List_006983B8 unk178[1];
} Src2_006983B8;

typedef struct {
    u8 pad0[0x34];
    Src1_006983B8 *unk34;
    Net_00697E10 *unk38;
    u8 pad3C[0xC];
    void *unk48;
    Src2_006983B8 *unk4C;
} Root_006983B8;

typedef struct {
    u8 pad0[0xE0];
    void *unkE0;
    u8 padE4[0x1A0];
    s32 unk284;
} Menu_006983B8;

__asm__(".extern D_L39_00247914, 16");
extern Menu_006983B8 *D_L39_00247914;
extern Slot_006983B8 D_001FD630[];
extern char D_L39_003742C0[][0x20];
extern char *D_L39_00374540[];
extern char D_L39_00248020[];
extern char D_L39_00248050[];
__asm__(".extern D_001DC910_sda, 4");
extern char D_001DC910_sda[];

extern void func_001206F4(void *, void *);
extern s32 func_00120884(char *);
extern void func_L39_005958F8(char *, char *, s32);
extern s32 func_L39_00687800(Menu_006983B8 *, char *, char **, s32, s32);
extern s32 func_L39_00687450(Menu_006983B8 *, char *, u8 *, s32, s32, s32, s32);
extern Item_006983B8 *func_L39_006D2FA0(Net_00697E10 *, u8 *);
extern s32 func_L39_006872E8(Menu_006983B8 *, char *, char *, s32, s32, f32);
extern s32 func_L39_006D9E68(void *, s32, char *, s32);
extern s32 func_L39_006DC228(void *, s32, s32, s32 *);
extern void func_L39_006BD408(void *, s32);

static __inline__ u8 valid_006983B8(void *db, s32 id) {
    A_006980F8 *p = func_L39_006D9328(db, id);
    u8 ok;
    return ok = p != 0 && p->f40 != 0;
}

/* Issues a clan challenge. Offers a list of other clans whose leader can be reached, gathered
   from player lists, with a first row for typing a clan name. It then messages that clan's
   leader, joins the shared challenge channel, records the opponent and opens the city lobby
   (request 0x1F). Message boxes report an unknown clan, the player's own clan or an unavailable
   leader. */
void func_L39_006983B8(S_00697E10 *menu) {
    s32 clan_ids[20];
    s32 leader_ids[20];
    char name_buffers[20][0x20];
    char *rows[0x20];
    u8 typed_name[0x20];
    char text[0x80];
    s32 world_id;
    s32 choice;
    List_006983B8 *list;
    List_006983B8 *list2;
    void *players = ((Root_006983B8 *)D_L39_0024D760)->unk48;
    Net_00697E10 *clan = ((Root_006983B8 *)D_L39_0024D760)->unk38;
    s32 count = 1;
    s32 i;
    s32 target_clan_id;
    s32 target_leader_id;
    s32 k;
    Item_006983B8 *found_clan;

    list = 0;
    rows[0] = func_00381FF0(0x1704);
    clan_ids[0] = -1;
    if (((Root_006983B8 *)D_L39_0024D760)->unk34->unk0 != 0 && ((Root_006983B8 *)D_L39_0024D760)->unk34->unk4 >= 0) {
        list = &((Root_006983B8 *)D_L39_0024D760)->unk34->unk28[((Root_006983B8 *)D_L39_0024D760)->unk34->unk4];
    }
    if (list != 0) {
        for (i = 0; i < list->unk4 && count < 20; i++) {
            Item_006983B8 *item = list->unk8[i];
            Player_006983B8 *account;
            Q_006983B8 *q;
            Name_006983B8 *record;
            if (item != 0 && item->unk1C >= 0) {
                account = (Player_006983B8 *)func_L39_006D9328(players, item->unk1C);
                if (account != 0 && account->unk40 != 0) {
                    q = &account->unk48;
                    if (q->unk24 != clan->unk0 && q->unk24 >= 0) {
                        s32 k;
                        s32 already_listed = 0;
                        for (k = 0; k < count; k++) {
                            already_listed |= clan_ids[k] == q->unk24;
                        }
                        if (!already_listed) {
                            record = (Name_006983B8 *)func_L39_006D31B8(clan, item->unk1C, q->unk24);
                            if (record != 0) {
                                if (record->unk40 == item->unk1C || valid_006983B8(players, record->unk40)) {
                                    rows[count] = name_buffers[count];
                                    clan_ids[count] = q->unk24;
                                    leader_ids[count] = record->unk40;
                                    func_001206F4(rows[count], record->unk20);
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
        if (D_001FD630[i].id >= 0) {
            Player_006983B8 *account;
            Q_006983B8 *q;
            Name_006983B8 *record;
            account = (Player_006983B8 *)func_L39_006D9328(players, D_001FD630[i].id);
            if (account != 0 && account->unk40 != 0) {
                q = &account->unk48;
                if (q->unk24 != clan->unk0 && q->unk24 >= 0) {
                    s32 k;
                    s32 already_listed = 0;
                    for (k = 0; k < count; k++) {
                        already_listed |= clan_ids[k] == q->unk24;
                    }
                    if (!already_listed) {
                        record = (Name_006983B8 *)func_L39_006D31B8(clan, D_001FD630[i].id, q->unk24);
                        if (record != 0) {
                            if (record->unk40 == D_001FD630[i].id || valid_006983B8(players, record->unk40)) {
                                rows[count] = name_buffers[count];
                                clan_ids[count] = q->unk24;
                                leader_ids[count] = record->unk40;
                                func_001206F4(rows[count], record->unk20);
                                count++;
                            }
                        }
                    }
                }
            }
        }
    }
    list2 = 0;
    if (((Root_006983B8 *)D_L39_0024D760)->unk4C->unk170 >= 0) {
        list2 = &((Root_006983B8 *)D_L39_0024D760)->unk4C->unk178[((Root_006983B8 *)D_L39_0024D760)->unk4C->unk170];
    }
    if (list2 != 0) {
        for (i = 0; i < list2->unk4 && count < 20; i++) {
            Item_006983B8 *item = list2->unk8[i];
            Player_006983B8 *account;
            Q_006983B8 *q;
            Name_006983B8 *record;
            if (item != 0 && item->unk1C >= 0) {
                account = (Player_006983B8 *)func_L39_006D9328(players, item->unk1C);
                if (account != 0 && account->unk40 != 0) {
                    q = &account->unk48;
                    if (q->unk24 != clan->unk0 && q->unk24 >= 0) {
                        s32 k;
                        s32 already_listed = 0;
                        for (k = 0; k < count; k++) {
                            already_listed |= clan_ids[k] == q->unk24;
                        }
                        if (!already_listed) {
                            record = (Name_006983B8 *)func_L39_006D31B8(clan, item->unk1C, q->unk24);
                            if (record != 0) {
                                if (record->unk40 == item->unk1C || valid_006983B8(players, record->unk40)) {
                                    rows[count] = name_buffers[count];
                                    clan_ids[count] = q->unk24;
                                    leader_ids[count] = record->unk40;
                                    func_001206F4(rows[count], record->unk20);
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
            func_L39_005958F8(D_L39_003742C0[k], *(rows + k), func_00120884(*(rows + k)));
            D_L39_00374540[k] = D_L39_003742C0[k];
        }
        {
            Menu_006983B8 *m = D_L39_00247914;
            choice = func_L39_00687800(m, func_00381FF0(0x1705), D_L39_00374540, count, 0);
        }
        if (choice >= 0) {
            target_clan_id = clan_ids[choice];
            target_leader_id = leader_ids[choice];
            func_001206F4(typed_name, rows[choice]);
        } else {
            return;
        }
    }
    if (target_clan_id < 0) {
        typed_name[0] = 0;
        func_L39_00687450(D_L39_00247914, D_001DC910_sda, typed_name, 0, 0x20, 0, 0);
        if (typed_name[0] == 0) {
            return;
        }
        found_clan = func_L39_006D2FA0(((M_006980F8 *)D_001E2050_sda)->f38, typed_name);
        if (found_clan == 0) {
            func_00120048(text, func_00381FF0(0x1694), typed_name);
            func_L39_006872E8(D_L39_00247914, text, D_001DC910_sda, 4, 0, 0.6f);
            return;
        }
        target_clan_id = found_clan->unk1C;
        target_leader_id = found_clan->unk20;
    }
    if (target_clan_id == clan->unk0) {
        {
            Menu_006983B8 *m = D_L39_00247914;
            func_L39_006872E8(m, func_00381FF0(0x1693), D_L39_00248020, 4, 0, 0.6f);
        }
        return;
    }
    if (!valid_006983B8(D_001E2050_sda->f48, target_leader_id)) {
        func_00120048(text, func_00381FF0(0x1695), typed_name);
        func_L39_006872E8(D_L39_00247914, text, D_001DC910_sda, 4, 0, 0.6f);
        return;
    }
    world_id = -1;
    func_00120048(text, D_L39_00248050, 0x43, clan->unk0, clan->unk4);
    if (func_L39_006D9E68(((Root_006983B8 *)D_L39_0024D760)->unk48, target_leader_id, text, 0) == 0) {
        return;
    }
    if (func_L39_006DC228(((Root_006983B8 *)D_001E2050_sda)->unk4C, clan->unk0, target_clan_id, &world_id) == 0) {
        return;
    }
    func_L39_006D2EF0(clan, target_clan_id, target_leader_id);
    {
        Menu_006983B8 *m = D_L39_00247914;
        func_L39_006872E8(m, func_00381FF0(0x1698), D_L39_00248020, 4, 0, 0.6f);
    }
    func_L39_006BD408(D_L39_00247914->unkE0, world_id);
    D_L39_00247914->unk284 = 0x1F;
    menu->unk140->vtbl->unk1C(menu->unk140, 0, 0);
    menu->unk144->vtbl->unk1C(menu->unk144, 3, 0);
    menu->unk148->vtbl->unk1C(menu->unk148, 3, 0);
}
/* localdecomp:end func_L39_006983B8 */

LINKER_REMNANT("asm/levels", func_L39_00698C18);

/* localdecomp:start func_L39_00698C28 */
/*
 * mp_message_box_screen_init: Constructor of the message box screen (screen 11, vtable
 * D_L39_0047CEB0: the text widget at +0x110 and six buttons at +0x114 to +0x128: Yes, No, OK,
 * Cancel, Retry and Disconnect, texts 0x102B to 0x102F and 0xF5F). Runs the menu base
 * constructor, sets the vtable and arena and builds its items: the text widget and the six
 * buttons with their texts. Sets the default size parameter (+0x2B0) to 0.6 and clears the tall
 * flag (+0x2B4) and the extra flag (+0x2B5).
 */
typedef struct H_00698C28 {
    s32 type;
    char name[0x34];
    f32 x;
    f32 y;
    f32 w;
    f32 h;
} H_00698C28;
typedef struct I50_00698C28 {
    H_00698C28 h;
    u8 b48;
    s32 f4C;
} I50_00698C28;
typedef struct I450_00698C28 {
    H_00698C28 h;
    u8 b48;
    char _p0[0x407];
} I450_00698C28;
typedef struct M_00698C28 {
    H_00698C28 h;
    s32 f48;
    s32 f4C;
    void *items[0x60];
} M_00698C28;

extern f32 D_001DC9A4_sda;
__asm__(".extern D_001DC9A4_sda, 4");
extern f32 D_001DC9A8_sda;
__asm__(".extern D_001DC9A8_sda, 4");
extern f32 D_001DC9AC_sda;
__asm__(".extern D_001DC9AC_sda, 4");
extern f32 D_001DC9B0_sda;
__asm__(".extern D_001DC9B0_sda, 4");
extern char D_L39_002480C8[];
extern f32 D_L39_002480D0;
extern f32 D_L39_002480D4;
extern f32 D_L39_002480D8;
extern u8 D_L39_0047CEB0[];
void func_L39_00688388(void *);
void func_L39_00689670(void *, void *);
void func_L39_0068CD28(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);

static __inline__ void *item_00698C28(void *it, s32 name, f32 x, f32 y, f32 w, f32 h) {
    ((H_00698C28 *)it)->type = 0;
    func_L39_0068CD28((u8 *)it, name, x, y, w, h);
    return it;
}

void *func_L39_00698C28(void *screen) {
    I450_00698C28 message_text;
    I50_00698C28 yes_button;
    I50_00698C28 no_button;
    I50_00698C28 ok_button;
    I50_00698C28 cancel_button;
    I50_00698C28 retry_button;
    I50_00698C28 disconnect_button;
    M_00698C28 page;
    I50_00698C28 *p0, *p1, *p2, *p3, *p4, *p5;
    M_00698C28 *page_ptr;
    s32 label_text;
    f32 x, y, w, h;

    func_L39_00688388(screen);
    x = D_001DC9A4_sda;
    y = D_001DC9A8_sda;
    w = D_001DC9AC_sda - 0.02f;
    h = D_001DC9B0_sda - 0.02f;
    *(void **)((u8 *)screen + 0x2A4) = (u8 *)screen + 0x2B8;
    *(void **)((u8 *)screen + 0x60) = D_L39_0047CEB0;

    item_00698C28(&message_text, (s32)D_L39_002480C8, x, y, w, h);
    message_text.h.type = 9;
    message_text.b48 = 0;

    label_text = (s32)func_00381FF0(0x102B);
    p0 = &yes_button;
    item_00698C28(p0, label_text, D_L39_002480D0, 0.6125f, 0.2f, 0.05f);
    yes_button.h.type = 1;
    label_text = (s32)func_00381FF0(0x102C);
    p1 = &no_button;
    item_00698C28(p1, label_text, D_L39_002480D8, 0.6125f, 0.2f, 0.05f);
    no_button.h.type = 1;
    label_text = (s32)func_00381FF0(0x102D);
    p2 = &ok_button;
    item_00698C28(p2, label_text, D_L39_002480D4, 0.6125f, 0.2f, 0.05f);
    ok_button.h.type = 1;
    label_text = (s32)func_00381FF0(0x102E);
    p3 = &cancel_button;
    item_00698C28(p3, label_text, D_L39_002480D0, 0.6125f, 0.2f, 0.05f);
    cancel_button.h.type = 1;
    label_text = (s32)func_00381FF0(0x102F);
    p4 = &retry_button;
    item_00698C28(p4, label_text, D_L39_002480D0, 0.6125f, 0.2f, 0.05f);
    retry_button.h.type = 1;
    label_text = (s32)func_00381FF0(0xF5F);
    p5 = &disconnect_button;
    item_00698C28(p5, label_text, D_L39_002480D8, 0.6125f, 0.2f, 0.05f);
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
    func_L39_00689670(screen, page_ptr);
    *((u8 *)screen + 0x2B4) = 0;
    *(f32 *)((u8 *)screen + 0x2B0) = 0.6f;
    return screen;
}
/* localdecomp:end func_L39_00698C28 */

LINKER_REMNANT("asm/levels", func_L39_00698F48);
