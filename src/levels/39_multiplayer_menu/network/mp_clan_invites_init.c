#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_006C87E8.c, which this file was cut from */
extern s32 text_get(s32);

/* localdecomp:start func_L39_006C8BE0 */
typedef struct ClanInvitesItem {
    s32 type;
    char name[0x34];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
} ClanInvitesItem;
typedef struct ClanInvitesLabel {
    ClanInvitesItem base;
    s32 textMode;
    s32 imageIndex;
} ClanInvitesLabel;
typedef struct ClanInvitesList {
    ClanInvitesLabel base;
    s32 rowText;
    s32 visibleRows;
    s32 rowCount;
    s32 scroll;
    s32 selection;
    s32 rowOffset;
    u8 pad68[8];
} ClanInvitesList;
typedef struct ClanInvitesPage {
    ClanInvitesLabel base;
    ClanInvitesLabel *items[96];
} ClanInvitesPage;
extern u8 mp_clan_invites_methods[];
extern u8 mp_clan_invites_empty_text[];
extern void *mp_menu_init(void *);
extern void mp_menu_item_init(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void mp_menu_build_items(void *, void *);

/* the item constructor: clears the type word, then the base constructor */
/* ctor_006C8BE0: (item, text, x, y, width, height) Prepare the base item description. */
static __inline__ void ctor_006C8BE0(ClanInvitesItem *item, s32 text, f32 x, f32 y, f32 width, f32 height)
{
    item->type = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
}

/* mp_clan_invites_init: (screen) Screen 10 (Clan Invitations). Set up five visible rows apiece
 * for outgoing invites and buddies, plus headings, a name prompt and a picture. Return the
 * initialized screen. */
void *mp_clan_invites_init(u8 *screen)
{
    ClanInvitesList invites;
    ClanInvitesList buddies;
    ClanInvitesLabel inviteHeading;
    ClanInvitesLabel buddyHeading;
    ClanInvitesLabel enterName;
    ClanInvitesLabel panel;
    ClanInvitesPage list;
    s32 kind = 0x23;
    s32 inviteTitle;
    s32 buddyTitle;
    s32 enterNameText;
    s32 name0;
    s32 label0;
    s32 name1;
    s32 label1;
    ClanInvitesList *buddyList;
    ClanInvitesLabel *firstHeading;
    ClanInvitesLabel *secondHeading;
    ClanInvitesLabel *nameCommand;
    ClanInvitesLabel *image;
    ClanInvitesPage *page;

    mp_menu_init(screen);
    *(void **)(screen + 0x60) = mp_clan_invites_methods;
    *(u8 **)(screen + 0x2A4) = screen + 0x4C0;

    name0 = text_get(0xFC9);
    label0 = text_get(0x101D);
    ctor_006C8BE0((ClanInvitesItem *)&invites, name0, 0.291f, 0.323f, 0.36200002f, 0.245f);
    invites.base.base.type = 5;
    invites.rowText = label0;
    invites.visibleRows = 5;
    invites.selection = -1;
    invites.base.textMode = 0;
    invites.base.imageIndex = 0;
    invites.rowCount = 0;
    invites.scroll = 0;
    invites.rowOffset = 0;

    name1 = text_get(0x132C);
    label1 = text_get(0x101A);
    buddyList = &buddies;
    ctor_006C8BE0((ClanInvitesItem *)buddyList, name1, 0.291f, 0.649f, 0.36200002f, 0.245f);
    buddies.rowText = label1;
    buddies.base.base.type = 5;
    buddies.base.textMode = 0;
    buddies.base.imageIndex = 0;
    buddyList->visibleRows = 5;
    buddies.rowCount = 0;
    buddies.scroll = 0;
    buddyList->selection = -1;
    buddies.rowOffset = 0;

    inviteTitle = text_get(0x132D);
    firstHeading = &inviteHeading;
    ctor_006C8BE0((ClanInvitesItem *)firstHeading, inviteTitle, 0.291f, 0.1645f, 0.382f, 0.05f);
    inviteHeading.base.type = 1;
    buddyTitle = text_get(0x132C);
    secondHeading = &buddyHeading;
    ctor_006C8BE0((ClanInvitesItem *)secondHeading, buddyTitle, 0.291f, 0.49050003f, 0.382f, 0.05f);
    buddyHeading.base.type = 1;
    enterNameText = text_get(0xFD1);
    nameCommand = &enterName;
    ctor_006C8BE0((ClanInvitesItem *)nameCommand, enterNameText, 0.291f, 0.825f, 0.382f, 0.05f);
    enterName.base.type = 1;
    image = &panel;
    ctor_006C8BE0((ClanInvitesItem *)image, (s32)mp_clan_invites_empty_text, 0.706f, 0.5f, 0.39f, 0.70000005f);
    panel.base.type = 4;
    image->imageIndex = kind;
    *(u8 *)&panel.textMode = 0;

    page = &list;
    ctor_006C8BE0((ClanInvitesItem *)page, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->base.textMode = 0x2E;
    list.base.imageIndex = 0;
    list.base.base.x = 0.0f;
    list.base.base.y = 0.0f;
    page->base.base.width = 1.0f;
    page->base.base.height = 1.0f;
    list.base.imageIndex = 6;
    list.items[0] = (ClanInvitesLabel *)&invites;
    list.items[1] = (ClanInvitesLabel *)buddyList;
    list.items[2] = firstHeading;
    list.items[3] = secondHeading;
    list.items[4] = nameCommand;
    list.items[5] = image;
    mp_menu_build_items(screen, &list);
    return screen;
}
/* localdecomp:end func_L39_006C8BE0 */

LINKER_REMNANT("asm/levels", func_L39_006C8F28);
