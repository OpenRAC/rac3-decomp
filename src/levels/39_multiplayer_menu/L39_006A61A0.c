#include "common.h"

typedef struct S_006A5FE0 {
    u8 pad0[0x2B1];
    u8 f2B1;
    u8 pad1[6];
    s32 f2B8;
    s32 f2BC[576];
    s32 fBBC[1];
} S_006A5FE0;

typedef struct S_006A6108 {
    u8 pad0[0xCBC];
    u8 f_CBC;
    u8 pad1[7];
    s32 f_CC4;
    s32 f_CC8[1];
    u8 pad2[0x8FC];
    s32 f_15C8[1];
} S_006A6108;

typedef struct S_L39_006A6078 {
    u8 pad0[0x16CC];
    s32 f16CC;
    s32 f16D0[11];
    s32 f16FC[1];
} S_L39_006A6078;

/* declared by functions of L39_006A5F30.c, which this file was cut from */
extern s32 func_00381FF0(s32);
extern void func_L39_00688340(s32, s32, s32);
extern void func_L39_006A6290(void *, s32, s32);

/* localdecomp:start func_L39_006A61A0 */
typedef struct InviteAccountsData {
    u8 pad0[0x48];
    s32 accounts;
} InviteAccountsData;

extern InviteAccountsData *D_001E2050_sda;
extern u8 D_L39_00248838[];
extern s32 D_L39_00247914_61A0;
extern s32 func_L39_00687450(s32, u8 *, u8 *, s32, s32, s32, s32);
extern InviteAccountsData *func_L39_006D9A40(s32, u8 *);
extern s32 func_00120048(u8 *, s32, ...);
extern void func_L39_006872E8(s32, u8 *, u8 *, s32, s32, f32);

/* mp_invite_find_player: (screen) Ask for a player name and look up its account. Report a
 * failed lookup or try the invitation. */
void func_L39_006A61A0(void *screen) {
    u8 name[0x30];
    u8 notice[0x50];
    InviteAccountsData *player;

    name[0] = 0;
    func_L39_00688340(4, 0, 0);
    func_L39_00687450(D_L39_00247914_61A0, D_L39_00248838, name, 0, 0x21, 0, 0);
    if (name[0] != 0) {
        player = func_L39_006D9A40(D_001E2050_sda->accounts, name);
        if (player != 0 && player->accounts >= 0) {
            ((void (*)(void *, s32, u8 *))func_L39_006A6290)(screen, player->accounts, name);
        } else {
            func_00120048(notice, func_00381FF0(0x1175), name);
            func_L39_006872E8(D_L39_00247914_61A0, notice, D_L39_00248838, 4, 0, 0.6f);
        }
    }
}
/* localdecomp:end func_L39_006A61A0 */


/* localdecomp:start func_L39_006A6290 */
/* best: 38 diff with the file's flags; 10 diff with --mode S --as ps2as (scheduling only:
 * li 0x56 in $v1 vs $v0, and the order of the last call's argument loads). Under the file's mode,
 * retail's 0.6f is lui/ori/mtc1 but mine is a $gp literal; s4/s5 get swapped too. ee29: 44 diff.
 * The flag test written as one && chain fixed the bnel/sltu shape. */
typedef struct InvitePresenceData {
    u8 pad0[0x40];
    s32 presence;
} InvitePresenceData;

typedef struct InviteAccountData {
    u8 pad0[0x30];
    u8 *account;
    u8 pad1[0x14];
    void *accounts;
} InviteAccountData;

__asm__(".extern D_L39_0024D760, 16");
extern InviteAccountData *D_L39_0024D760;
extern u8 D_L39_00248838[];
extern u8 D_L39_00248840[];
extern u8 D_L39_00248848[];
extern u8 D_L39_00248858[];
extern u8 D_L39_001A5DCE[];
extern s32 D_L39_00247914_6290;
extern s32 func_L39_0019B5C8(void);
extern void *func_0011D534(void *, s32, s32);
extern InvitePresenceData *func_L39_006D98C8(void *, s32);
extern InvitePresenceData *func_L39_006D9328(void *, s32);
extern s32 func_L39_006A6938(s32, s32);
extern void func_L39_006D9E68(void *, s32, u8 *, s32);
extern void func_L39_006872E8(s32, u8 *, u8 *, s32, s32, f32);

/* mp_invite_send: (screen, accountId, name) Check presence and room membership before sending
 * the private invitation. Tell the user whether it was sent. */
void func_L39_006A6290(void *screen, s32 accountId, s32 name) {
    u8 invitation[0x40];
    u8 notice[0x50];
    void *accounts;
    InvitePresenceData *location;
    InvitePresenceData *details;
    s32 worldId;
    s32 state;
    s32 canInvite;

    state = 0;
    worldId = func_L39_0019B5C8();
    func_0011D534(invitation, 0x20, 0x40);
    /* The leading V identifies an invitation in private chat. */
    invitation[0] = 0x56;
    func_00120048(invitation + 1, (s32)D_L39_00248840, worldId);
    func_00120048(invitation + 9, (s32)D_L39_00248848, (s32)D_L39_001A5DCE);
    func_00120048(invitation + 0x19, (s32)D_L39_00248858, (s32)(D_L39_0024D760->account + 4));
    accounts = D_L39_0024D760->accounts;
    location = func_L39_006D98C8(accounts, accountId);
    details = func_L39_006D9328(accounts, accountId);
    if (location) {
        if (location->presence == 0) {
            state = 3;
        } else if (location->presence == 1) {
            state = 2;
        } else {
            state = 0;
        }
    } else if (details) {
        state = details->presence;
    }
    canInvite = 0;
    if (!func_L39_006A6938((s32)screen, accountId) && state != 3 && state != 0) {
        canInvite = 1;
    }
    if (canInvite) {
        func_L39_006D9E68((void *)D_001E2050_sda->accounts, accountId, invitation, 0);
        func_00120048(notice, func_00381FF0(0x164A), name);
    } else {
        s32 messageText = func_00381FF0(0x1854);

        if (state == 0) {
            func_00120048(notice, func_00381FF0(0x1855));
        } else {
            func_00120048(notice, messageText, name);
        }
    }
    func_L39_006872E8(D_L39_00247914_6290, notice, D_L39_00248838, 4, 0, 0.6f);
}
/* localdecomp:end func_L39_006A6290 */

/* localdecomp:start func_L39_006A6470 */
typedef struct InviteWidget InviteWidget;
typedef struct {
    s32 (*slots[32])(InviteWidget *, s32, s32);
} InviteWidgetMethods;
struct InviteWidget {
    u8 pad0[0x60];
    InviteWidgetMethods *methods;
};
typedef struct {
    s32 accountId;
    s32 name;
    u8 details[0x20];
} InviteAccountIdData;
typedef struct {
    u8 pad0[0x118];
    InviteWidget *recentItem;
    u8 pad11C[0x194];
    u8 restricted;
    u8 pad2B1[0x16C8 - 0x2B1];
    u8 requestRecent;
    u8 pad16C9[3];
    s32 recentCount;
    s32 recentIds[11];
    u8 *recentNames[11];
} InviteRecentItemData;

extern InviteAccountIdData D_001FD630[];
extern void *D_L39_00241640_006A6470;

/* mp_invite_refresh_recent: (page) Collect up to eleven recent accounts outside the room and
 * enable the action if any remain. */
void func_L39_006A6470(void *page) {
    InviteRecentItemData *screen = page;
    s32 i;

    if (screen->requestRecent == 0 || D_L39_00241640_006A6470 == 0) {
        return;
    }
    if (screen->restricted != 0) {
        screen->recentCount = 0;
        screen->recentItem->methods->slots[8](screen->recentItem, 2, 0);
        return;
    }
    screen->requestRecent = 0;
    screen->recentCount = 0;
    for (i = 0; i < 11; i++) {
        if (D_001FD630[i].accountId >= 0 && func_L39_006A6938((s32)screen, D_001FD630[i].accountId) == 0) {
            screen->recentNames[screen->recentCount] = D_001FD630[i].details;
            screen->recentIds[screen->recentCount] = D_001FD630[i].accountId;
            screen->recentCount++;
        }
    }
    if (screen->recentCount > 0) {
        screen->recentItem->methods->slots[8](screen->recentItem, 3, 0);
    } else {
        screen->recentItem->methods->slots[8](screen->recentItem, 2, 0);
    }
}
/* localdecomp:end func_L39_006A6470 */

/* localdecomp:start func_L39_006A65B8 */
__asm__(".extern D_L39_00241640_006A65B8, 16");
typedef struct InviteWidget12 InviteWidget12;
typedef struct {
    s32 (*slots[32])(InviteWidget12 *, s32, s32);
} InviteWidgetMethods11;
struct InviteWidget12 {
    u8 pad0[0x60];
    InviteWidgetMethods11 *methods;
};
typedef struct {
    s32 header;
    s32 count;
    u8 **list;
} InviteHeaderData;
typedef struct {
    u8 active;
    u8 pad1[3];
    s32 currentGroup;
    u8 pending;
    u8 pad9[7];
    s32 revision;
    u8 pad14[0x14];
    InviteHeaderData groups[1];
} InviteActiveData;
typedef struct {
    u8 pad0[0x34];
    InviteActiveData *buddies;
} InviteBuddiesData;
typedef struct {
    u8 pad0[0x110];
    InviteWidget12 *firstItem;
    u8 pad114[0x19C];
    u8 restricted;
    u8 requestBuddies;
    u8 pad2B2[2];
    s32 buddyRevision;
    s32 buddyCount;
    s32 buddyIds[576];
    u8 *buddyLabels[1];
} InviteScreen;

extern void *D_L39_00241640_006A65B8;
extern void func_L39_006CD768(void *);
extern void func_00120D28(s32, s32, s32);

/* mp_invite_refresh_buddies: (page) Request the buddy list and copy up to 64 eligible names
 * when its revision changes. */
void func_L39_006A65B8(void *page) {
    InviteScreen *screen = page;
    InviteActiveData *buddies;
    InviteHeaderData *group;
    s32 limit;
    s32 i;
    s32 eligible;
    u8 *record;

    buddies = ((InviteBuddiesData *)D_L39_0024D760)->buddies;
    group = 0;
    if (buddies->active != 0 && buddies->currentGroup >= 0) {
        group = &buddies->groups[buddies->currentGroup];
    }
    if (D_L39_00241640_006A65B8 != 0) {
        if (screen->restricted != 0) {
            screen->buddyCount = 0;
            screen->firstItem->methods->slots[8](screen->firstItem, 2, 0);
        } else {
            if (screen->requestBuddies != 0 && buddies->pending == 0) {
                screen->buddyRevision = buddies->revision;
                func_L39_006CD768(buddies);
                screen->requestBuddies = 0;
            }
            if (group != 0 && buddies->revision != screen->buddyRevision) {
                screen->buddyRevision = buddies->revision;
                if (group->count > 0x3F) {
                    limit = 0x40;
                } else {
                    limit = group->count;
                }
                screen->buddyCount = limit;
                eligible = 0;
                for (i = 0; i < screen->buddyCount; i++) {
                    record = group->list[i];
                    if (func_L39_006A6938((s32)screen, *(s32 *)(record + 0x1C)) == 0) {
                        ((u8 *(*)(s32, s32, s32))func_00120D28)((s32)screen->buddyLabels[eligible], (s32)(record + 0x20), 0x20);
                        screen->buddyLabels[eligible][0x1F] = 0;
                        screen->buddyIds[eligible] = *(s32 *)(record + 0x1C);
                        eligible++;
                    }
                }
                screen->buddyCount = eligible;
                if (eligible > 0) {
                    screen->firstItem->methods->slots[8](screen->firstItem, 3, 0);
                } else {
                    screen->firstItem->methods->slots[8](screen->firstItem, 2, 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006A65B8 */

/* localdecomp:start func_L39_006A6778 */
__asm__(".extern D_L39_00241640_006A6778, 16");
typedef struct InviteWidget18 InviteWidget18;
typedef struct {
    s32 (*slots[32])(InviteWidget18 *, s32, s32);
} InviteWidgetMethods17;
struct InviteWidget18 {
    u8 pad0[0x60];
    InviteWidgetMethods17 *methods;
};
typedef struct {
    s32 header;
    s32 count;
    u8 **list;
} InviteHeaderData19;
typedef struct {
    s32 clanId;
    u8 pad4[0x3B0];
    u8 available;
    u8 pad3B5[3];
    s32 currentGroup;
    u8 pending;
    u8 pad3BD[7];
    s32 revision;
    u8 pad3C8[4];
    InviteHeaderData19 groups[1];
} InviteClanIdData;
typedef struct {
    u8 pad0[0x38];
    InviteClanIdData *clan;
} InviteClanData;
typedef struct {
    u8 pad0[0x114];
    InviteWidget18 *clanItem;
    u8 pad118[0xBA4];
    u8 requestClan;
    u8 padCBD[3];
    s32 clanRevision;
    s32 memberCount;
    s32 memberIds[576];
    u8 *memberNames[1];
} InviteClanItemData;

extern void *D_L39_00241640_006A6778;
extern s32 func_L39_006D08E8(void *);
extern void func_00120D28(s32, s32, s32);

/* mp_invite_refresh_clan: (page) Refresh clan members and omit accounts already in the room.
 * Disable the action when the list is empty. */
void func_L39_006A6778(void *page) {
    InviteClanItemData *screen = page;
    InviteClanIdData *clan;
    InviteHeaderData19 *group;
    s32 limit;
    s32 i;
    s32 eligible;
    u8 *record;

    clan = ((InviteClanData *)D_L39_0024D760)->clan;
    group = 0;
    if (clan->available != 0 && clan->currentGroup >= 0) {
        group = &clan->groups[clan->currentGroup];
    }
    if (D_L39_00241640_006A6778 != 0) {
        if (clan->clanId == -1) {
            screen->memberCount = 0;
            screen->clanItem->methods->slots[8](screen->clanItem, 2, 0);
        } else {
            if (screen->requestClan != 0 && clan->pending == 0) {
                screen->clanRevision = clan->revision;
                func_L39_006D08E8(clan);
                screen->requestClan = 0;
            }
            if (group != 0 && clan->revision != screen->clanRevision) {
                screen->clanRevision = clan->revision;
                if (group->count > 0x3F) {
                    limit = 0x40;
                } else {
                    limit = group->count;
                }
                screen->memberCount = limit;
                eligible = 0;
                for (i = 0; i < screen->memberCount; i++) {
                    record = group->list[i];
                    if (func_L39_006A6938((s32)screen, *(s32 *)(record + 0x1C)) == 0) {
                        ((u8 *(*)(s32, s32, s32))func_00120D28)((s32)screen->memberNames[eligible], (s32)(record + 0x20), 0x20);
                        screen->memberNames[eligible][0x1F] = 0;
                        screen->memberIds[eligible] = *(s32 *)(record + 0x1C);
                        eligible++;
                    }
                }
                screen->memberCount = eligible;
                if (eligible > 0) {
                    screen->clanItem->methods->slots[8](screen->clanItem, 3, 0);
                } else {
                    screen->clanItem->methods->slots[8](screen->clanItem, 2, 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006A6778 */

/* localdecomp:start func_L39_006A6938 */
typedef struct { u8 pad0[0xE0]; s16 clientIds[8]; u8 pad1[0x150 - 0xF0]; s32 accountIds[8]; } InviteClientIdsData;
typedef struct { u8 pad0[0x34]; s32 accountId; } InviteAccountIdData24;
extern InviteClientIdsData *D_L39_00241640_006A6938;
extern InviteAccountIdData24 D_001A5CD0;

/* mp_invite_already_present: (unused, accountId) Return 1 for an occupied slot with this
 * account or the console's own account, otherwise 0. */
s32 func_L39_006A6938(s32 unused, s32 accountId)
{
    s32 i;
    for (i = 0; i < 8; i++) {
        if (D_L39_00241640_006A6938->clientIds[i] >= 0 && (D_L39_00241640_006A6938->accountIds[i] == accountId || D_001A5CD0.accountId == accountId)) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006A6938 */

LINKER_REMNANT("asm/levels", func_L39_006A69A0);

/* localdecomp:start func_L39_006A69C0 */
typedef struct ResultsItem {
    s32 type;
    u8 text[0x34];
    f32 bounds[4];
} ResultsItem;

typedef struct ResultsLabel {
    ResultsItem base;
    u8 label[0x50];
} ResultsLabel;

typedef struct ResultsData {
    ResultsItem base;
    u8 pad[8];
} ResultsData;

typedef struct ResultsLabel28 {
    ResultsItem base;
    u8 textMode;
    s32 imageIndex;
} ResultsLabel28;

typedef struct ResultsIcon {
    ResultsItem base;
    s32 u0;
    f32 u1;
    s32 v0;
    f32 v1;
    s32 imageId;
    s32 color;
} ResultsIcon;

typedef struct ResultsPage {
    ResultsItem base;
    s32 pageId;
    s32 itemCount;
    void *items[0x60];
} ResultsPage;

extern u8 D_L39_002488C0[];
extern f32 D_L39_004B0490[4];
extern f32 D_L39_004B04D8[4];
extern f32 D_L39_004B04F0[4];
extern f32 D_L39_004B0520[4];
extern f32 D_L39_004B0568[4];
extern f32 D_L39_004B05C8[12];
extern const f32 D_L39_004B0638[13];
extern u8 D_L39_0047DA80[];
extern void func_L39_00688388(void *);
extern void func_L39_0068CD28(u8 *, s32, f32, f32, f32, f32);
extern void func_00120D28(s32, s32, s32);
extern void func_L39_00689670(void *, void *);

/* set_006A69C0: (item, text, x, y, width, height) Prepare the item description. */
static __inline__ void set_006A69C0(ResultsLabel *item, u8 *text, f32 x, f32 y, f32 width, f32 height) {
    if (text != 0) {
        func_00120D28((s32)item->label, (s32)text, 0x4F);
        item->label[0x4F] = 0;
    } else {
        item->label[0] = 0;
    }
    if (text != 0) {
        func_00120D28((s32)item->base.text, (s32)text, 0x33);
        item->base.text[0x33] = 0;
    } else {
        item->base.text[0] = 0;
    }
    item->base.bounds[0] = x;
    item->base.bounds[1] = y;
    item->base.bounds[2] = width;
    item->base.bounds[3] = height;
}

/* lab_006A69C0: (item, text, x, y, width, height) Prepare the base item description. */
static __inline__ void lab_006A69C0(ResultsItem *item, u8 *text, f32 x, f32 y, f32 width, f32 height) {
    item->type = 0;
    func_L39_0068CD28((u8 *)item, (s32)text, x, y, width, height);
}

/* L7_init_006A69C0: (item, text, x, y, width, height) Prepare the text display description. */
static __inline__ void L7_init_006A69C0(ResultsLabel *item, u8 *text, f32 x, f32 y, f32 width, f32 height) {
    lab_006A69C0(&item->base, text, x, y, width, height);
    item->base.type = 7;
    if (text != 0) {
        func_00120D28((s32)item->label, (s32)text, 0x4F);
        item->label[0x4F] = 0;
    } else {
        item->label[0] = 0;
    }
}

/* L1_init_006A69C0: (item, text, x, y, width, height) Prepare the label description. */
static __inline__ void L1_init_006A69C0(ResultsData *item, u8 *text, f32 x, f32 y, f32 width, f32 height) {
    lab_006A69C0(&item->base, text, x, y, width, height);
    item->base.type = 1;
}

/* L4_init_006A69C0: (item, text, x, y, width, height, selection) Prepare the image panel
 * description. */
static __inline__ void L4_init_006A69C0(ResultsLabel28 *item, u8 *text, f32 x, f32 y, f32 width, f32 height, s32 selection) {
    lab_006A69C0(&item->base, text, x, y, width, height);
    item->base.type = 4;
    item->imageIndex = selection;
    item->textMode = 0;
}

/* R_init_006A69C0: (page) Prepare the page description. */
static __inline__ void R_init_006A69C0(ResultsPage *page) {
    lab_006A69C0(&page->base, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    page->itemCount = 0;
    page->base.bounds[0] = 0;
    page->base.bounds[1] = 0;
    page->base.bounds[2] = 1.0f;
    page->base.bounds[3] = 1.0f;
}

/* H_init_006A69C0: (item, text, x, y, width, height) Prepare the image cell description. */
static __inline__ void H_init_006A69C0(ResultsIcon *item, u8 *text, f32 x, f32 y, f32 width, f32 height) {
    lab_006A69C0(&item->base, text, x, y, width, height);
    item->base.type = 12;
    item->imageId = -1;
    item->v0 = 0;
    item->u0 = 0;
    item->v1 = 1.0f;
    item->u1 = 1.0f;
    item->color = 0x706EC8FF;
}

typedef struct ResultsWidget {
    u8 pad0[0x60];
    u8 *methods;
    u8 pad64[0x2A4 - 0x64];
    u8 *storage;
    u8 pad2A8[0x494 - 0x2A8];
    u8 itemData[1];
} ResultsWidget;

/* mp_results_init: (screen) Screen 18 (Game Over). Build the results table with five headings,
 * eight player rows and team bars. Return the initialized screen. */
void *func_L39_006A69C0(ResultsWidget *const screen) {
    ResultsPage root;
    ResultsLabel title;
    ResultsData subtitle;
    ResultsLabel summary;
    ResultsData caption;
    ResultsLabel28 panel;
    ResultsLabel headings[5];
    ResultsLabel cells[40];
    ResultsIcon bars[16];
    s32 i;
    s32 row;

    func_L39_00688388(screen);
    screen->methods = D_L39_0047DA80;
    screen->storage = screen->itemData;

    R_init_006A69C0(&root);
    L7_init_006A69C0(&title, D_L39_002488C0, D_L39_004B0490[0], D_L39_004B0490[1], D_L39_004B0490[2], D_L39_004B0490[3]);
    root.items[0] = &title;
    L1_init_006A69C0(&subtitle, D_L39_002488C0, D_L39_004B04D8[0], D_L39_004B04D8[1], D_L39_004B04D8[2], D_L39_004B04D8[3]);
    L7_init_006A69C0(&summary, D_L39_002488C0, D_L39_004B04F0[0], D_L39_004B04F0[1], D_L39_004B04F0[2], D_L39_004B04F0[3]);
    root.items[1] = &subtitle;
    root.items[2] = &summary;
    L1_init_006A69C0(&caption, D_L39_002488C0, D_L39_004B0520[0], D_L39_004B0520[1], D_L39_004B0520[2], D_L39_004B0520[3]);
    root.items[3] = &caption;
    L4_init_006A69C0(&panel, D_L39_002488C0, D_L39_004B0568[0], D_L39_004B0568[1], D_L39_004B0568[2], D_L39_004B0568[3], -1);
    root.items[4] = &panel;

    {
        ResultsLabel *item = headings;
        s32 column = 4;
        do {
            L7_init_006A69C0(item, D_L39_002488C0, 1.0f, 1.0f, 1.0f, 1.0f);
            item++;
        } while (--column != -1);
    }
    {
        ResultsLabel *item = cells;
        s32 column = 39;
        do {
            L7_init_006A69C0(item, D_L39_002488C0, 1.0f, 1.0f, 1.0f, 1.0f);
            item++;
        } while (--column != -1);
    }
    {
        ResultsIcon *item = bars;
        s32 column = 15;
        do {
            H_init_006A69C0(item, 0, 1.0f, 1.0f, 1.0f, 1.0f);
            item++;
        } while (--column != -1);
    }
    for (i = 0; i < 16; i++) {
        bars[i].imageId = 0xED3D;
        root.items[5 + i] = &bars[i];
    }
    for (i = 0; i < 5; i++) {
        set_006A69C0(&headings[i], D_L39_002488C0, D_L39_004B05C8[2 + i], D_L39_004B05C8[0], D_L39_004B05C8[7 + i], D_L39_004B05C8[1]);
        root.items[21 + i] = &headings[i];
    }
    for (row = 0; row < 8; row++) {
        f32 y = D_L39_004B0638[0] + D_L39_004B0638[12] * (f32)row;
        for (i = 0; i < 5; i++) {
            set_006A69C0(&cells[row * 5 + i], D_L39_002488C0, D_L39_004B0638[2 + i], y, D_L39_004B0638[7 + i], D_L39_004B0638[1]);
            root.items[row * 5 + 26 + i] = &cells[row * 5 + i];
        }
    }
    root.itemCount = 0x42;
    func_L39_00689670(screen, &root);
    return screen;
}
/* localdecomp:end func_L39_006A69C0 */

LINKER_REMNANT("asm/levels", func_L39_006A6F98);

/* localdecomp:start func_L39_006A6FA0 */
/* Retail stores D_L39_0047DA80 at object+0x60 and tail-calls-like func_L39_00688400; see the report. */
extern u8 D_L39_0047DA80[];
extern void func_L39_00688400(u8 *, s32);

/* mp_results_destroy: (screen, flags) Restore the Game Over method table and call the base
 * destructor with the supplied flags. */
void func_L39_006A6FA0(void *screen, s32 flags)
{
    u8 *base = (u8 *)screen;
    *(void **)(base + 0x60) = D_L39_0047DA80;
    func_L39_00688400(base, flags);
}
/* localdecomp:end func_L39_006A6FA0 */

/* localdecomp:start func_L39_006A6FC8 */
typedef struct ResultsKillsData {
    s16 kills;
    s16 deaths;
} ResultsKillsData;

typedef struct ResultsTeamsData {
    u8 pad0[0x120];
    s32 teams[8];
    ResultsKillsData stats[8];
    u8 pad160[0x48];
    s32 winningTeam;
    u8 pad1AC[0xC];
    s16 suicides[8];
    u8 pad1C8[0x644];
    s32 mode;
} ResultsTeamsData;

typedef struct ResultsTeamPlayData {
    u8 pad0[0x19D];
    s8 teamPlay;
} ResultsTeamPlayData;

typedef struct ResultsScreen {
    u8 pad0[0x2A8];
    u8 names[8][0x10];
} ResultsScreen;

extern ResultsTeamsData D_001FD7E8;
extern ResultsTeamPlayData *D_L39_00241640;
extern s32 func_00120884(u8 *);

/* mp_results_out_of_order: (page, first, second) Return 1 if the second slot ranks ahead. Put
 * empty names last, then favor the winning team, net kills and fewer deaths. Return 0 to keep
 * the order. */
s32 func_L39_006A6FC8(void *page, s32 first, s32 second) {
    ResultsScreen *screen = page;
    s32 firstScore;
    s32 secondScore;
    s32 firstDeaths;
    s32 secondDeaths;

    if (func_00120884(screen->names[first]) == 0 && func_00120884(screen->names[second]) == 0) {
        return 0;
    }
    if (func_00120884(screen->names[first]) == 0) {
        return 1;
    }
    if (func_00120884(screen->names[second]) == 0) {
        return 0;
    }
    firstScore = D_001FD7E8.stats[first].kills - D_001FD7E8.suicides[first];
    secondScore = D_001FD7E8.stats[second].kills - D_001FD7E8.suicides[second];
    firstDeaths = D_001FD7E8.stats[first].deaths;
    secondDeaths = D_001FD7E8.stats[second].deaths;
    if (D_001FD7E8.winningTeam == -1 || (D_001FD7E8.mode == 2 && D_L39_00241640->teamPlay == 0)) {
        /* The displayed score subtracts suicides. Fewer deaths break ties. */
        if (firstScore < secondScore) {
            return 1;
        }
        if (firstScore == secondScore) {
            return secondDeaths < firstDeaths;
        }
        return 0;
    }
    if (D_001FD7E8.teams[first] != D_001FD7E8.winningTeam && D_001FD7E8.teams[second] == D_001FD7E8.winningTeam) {
        return 1;
    }
    if (D_001FD7E8.teams[first] != D_001FD7E8.teams[second]) {
        return 0;
    }
    if (firstScore < secondScore) {
        return 1;
    }
    if (firstScore == secondScore) {
        return secondDeaths < firstDeaths;
    }
    return 0;
}
/* localdecomp:end func_L39_006A6FC8 */

/* localdecomp:start func_L39_006A7178 */
typedef struct ResultsData36 {
    u8 name[0x20];
} ResultsData36;

typedef struct ResultsPlayersData {
    ResultsData36 players[8];
    u8 pad100[0xA8];
    s32 winningTeam;
} ResultsPlayersData;

typedef struct ResultsScreen38 {
    u8 pad0[0x2A8];
    u8 names[8][0x10];
    u8 pad328[0x128];
    s32 order[8];
} ResultsScreen38;

extern ResultsTeamsData D_001FD7E8;
extern void func_001206F4(u8 *, u8 *);
extern s32 func_L39_006A6FC8(void *, s32, s32);

/* mp_results_sort: (screen) Fill the eight name slots and sort their indices for the
 * scoreboard. */
void func_L39_006A7178(ResultsScreen38 *screen) {
    s32 i;
    s32 j;
    s32 slot;

    for (i = 0; i < 8; i++) {
        if (((ResultsPlayersData *)&D_001FD7E8)->players[i].name[0] != 0) {
            func_001206F4(screen->names[i], ((ResultsPlayersData *)&D_001FD7E8)->players[i].name);
        } else {
            screen->names[i][0] = 0;
        }
        screen->order[i] = i;
    }
    if (D_001FD7E8.winningTeam != -1) {
        for (i = 0; i < 8; i++) {
            for (j = i + 1; j < 8; j++) {
                if (func_L39_006A6FC8(screen, screen->order[i], screen->order[j]) != 0) {
                    slot = screen->order[i];
                    screen->order[i] = screen->order[j];
                    screen->order[j] = slot;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006A7178 */

/* localdecomp:start func_L39_006A72B0 */
typedef struct { u8 pad0[0x170]; s32 offline; } ResultsOfflineData;
extern ResultsOfflineData D_001A5CD0_006A72B0;
extern u8 D_L39_00240420;
extern u8 D_L39_00240418;
extern u8 D_L39_002410C0;
extern u32 D_L39_0024B9C8;
extern void func_L39_0067F100(s32);
extern void func_L39_0068AAB8(void *);
extern void func_L39_0068A9B8(s32);
extern void func_L39_006A79C0(void *);
extern void func_L39_006A83B8(void *);
extern void func_L39_006E0B38(void);
extern void func_0019CA28(s32);
extern void func_00196208(void);

/* mp_results_open: (screen) Screen 18 (Game Over). Populate the scores, process online career
 * stats and clear pending rematch ids. */
void func_L39_006A72B0(u8 *screen) {
    u8 statBytes[8];
    ResultsOfflineData *network;
    u32 statAddress;
    u32 firstWord;
    u32 secondWord;
    u32 highBits;
    u32 nextWord;
    s32 i;
    s32 j;
    u8 *source;
    u8 *cursor;
    u8 statValue;
    u8 statIndex;
    u32 nextIndex;
    u32 nextByte;
    u32 statWord;

    func_L39_0067F100(0x330000);
    func_L39_0068AAB8(screen);
    func_L39_0068A9B8(0);
    func_L39_006A79C0(screen);
    network = &D_001A5CD0_006A72B0;
    if (network->offline == 0) {
        func_0019CA28(1);
    }
    func_L39_006A83B8(screen);
    if (network->offline == 0) {
        func_L39_006E0B38();
    }
    statAddress = (u32)&D_L39_00240420;
    if (D_L39_00240420 == 0) {
        statValue = 0;
    } else {
        statIndex = D_L39_00240420;
        nextIndex = statIndex + 1;
        source = statBytes;
        for (i = 0; i < 24; i += 3) {
            *source++ = (&D_L39_002410C0)[nextIndex + (((((statAddress - statIndex) & 7) + i) & 7) << 2)];
        }
        firstWord = ((u32 *)statBytes)[0] ^ statAddress;
        secondWord = ((u32 *)statBytes)[1] ^ firstWord;
        ((u32 *)statBytes)[0] = firstWord;
        highBits = secondWord >> 16;
        nextWord = ((secondWord ^ highBits) << 16) + 1;
        ((u32 *)statBytes)[1] = highBits / nextWord;
        statValue = statBytes[4];
    }
    if (statValue != 0) {
        u32 offset;
        u32 oldByte;
        u32 slotAddress;
        slotAddress = (u32)&D_L39_00240418;
        if (D_L39_00240418 == 0) {
            D_L39_00240418 = D_L39_002410C0 = D_L39_002410C0 + 1;
        } else {
            u8 previousIndex = D_L39_00240418;
            D_L39_00240418 = (&D_L39_002410C0)[1];
            (&D_L39_002410C0)[1] = previousIndex;
        }
        offset = slotAddress * D_L39_0024B9C8;
        oldByte = *(u8 *)slotAddress;
        nextByte = oldByte + 1;
        statWord = ((u32 *)&D_L39_002410C0)[offset & 7];
        ((u32 *)statBytes)[0] = slotAddress ^ statWord;
        ((u32 *)statBytes)[1] = ~statWord;
        cursor = statBytes;
        for (j = 0; j < 40; j += 5) {
            (&D_L39_002410C0)[nextByte + (((((slotAddress - *(u8 *)slotAddress) & 7) + j) & 7) << 2)] = *cursor++;
        }
        func_00196208();
    }
    *(s32 *)(screen + 0x48C) = 0;
    *(s32 *)(screen + 0x478) = -1;
    *(s32 *)(screen + 0x47C) = -1;
    *(s32 *)(screen + 0x470) = -1;
}
/* localdecomp:end func_L39_006A72B0 */
