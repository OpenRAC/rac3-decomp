#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006C8F58 */
typedef struct ClanInvitesWidget ClanInvitesWidget;
typedef struct {
    char *labels[2];
} ClanInvitesLabelsRef;


typedef struct {
    char pad0[0x1C];
    void (*setState)(ClanInvitesWidget *, s32, s32);
    char pad20[0x20];
    void (*setFont)(ClanInvitesWidget *, s32);
    void (*setTextOffset)(ClanInvitesWidget *, s32, f32, f32);
    char pad48[0x4];
    void (*setFlags)(ClanInvitesWidget *, s32, s32);
    char pad50[0x1C];
    s32 (*setChoices)(ClanInvitesWidget *, s32, char **);
    char pad70[0x14];
    void (*setListMode)(ClanInvitesWidget *, s32);
    char pad88[0x8];
    void (*setRowHeight)(ClanInvitesWidget *, f32);
    void (*setScale)(ClanInvitesWidget *, f32);
    char pad98[0x4C];
    void (*setListWidth)(ClanInvitesWidget *, f32);
} ClanInvitesWidgetMethods;

struct ClanInvitesWidget {
    char pad[0x60];
    ClanInvitesWidgetMethods *methods;
};

typedef struct {
    char pad0[0x110];
    ClanInvitesWidget *invites;
    ClanInvitesWidget *buddies;
    ClanInvitesWidget *commands[3];
    char pad124[0x184];
    u8 requestInvites;
    char pad2A9[0x10B];
    u8 requestBuddies;
} ClanInvitesScreen;

extern char mp_clan_invites_empty_text[];
char *text_get(s32);
s32 mp_menu_slot_push(s32);
void mp_menu_frame_reset(s32);
void mp_menu_set_footer_left(void *, char *);
void mp_menu_set_footer_right(void *, char *);
void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
void mp_menu_row_text_set(void *, s32, f32, f32, f32, f32, u32);
void mp_menu_enter(void *);
s32 mp_menu_select_item(void *, s32, s32);

/* mp_clan_invites_open: (screen) Screen 10 (Clan Invitations). Prepare the two disabled lists,
 * mark both for refresh and focus the name prompt. */
void mp_clan_invites_open(ClanInvitesScreen *screen)
{
    ClanInvitesLabelsRef choices;
    ClanInvitesLabelsRef inviteLabels;
    ClanInvitesLabelsRef buddyLabels;
    ClanInvitesWidget **items;
    s32 i;

    items = screen->commands;
    mp_menu_slot_push(0x2B0000);
    mp_menu_frame_reset(0);
    mp_menu_set_footer_left(screen, text_get(0x124));
    mp_menu_set_footer_right(screen, text_get(0xCD5));
    mp_menu_scroll_arrow_set(screen, 0, 0.291f, 0.297f, 0.402f, 0.315f, 0x332299DE);
    mp_menu_scroll_arrow_set(screen, 1, 0.291f, 0.623f, 0.402f, 0.315f, 0x332299DE);
    mp_menu_scroll_arrow_set(screen, 2, 0.291f, 0.825f, 0.402f, 0.07f, 0x332299DE);
    mp_menu_scroll_arrow_set(screen, 3, 0.706f, 0.5f, 0.41f, 0.72f, 0x332299DE);
    mp_menu_row_text_set(screen, 0, 0.291f, 0.1945f, 0.245f, 0.38200003f, 0x332299DE);
    mp_menu_row_text_set(screen, 1, 0.291f, 0.5205f, 0.245f, 0.38200003f, 0x332299DE);
    mp_menu_enter(screen);
    inviteLabels.labels[0] = mp_clan_invites_empty_text;
    inviteLabels.labels[1] = text_get(0x100F);
    choices = inviteLabels;
    screen->invites->methods->setChoices(screen->invites, 2, choices.labels);
    screen->invites->methods->setListWidth(screen->invites, 0.35476002f);
    screen->invites->methods->setScale(screen->invites, 0.85f);
    screen->invites->methods->setState(screen->invites, 2, 0);
    screen->invites->methods->setListMode(screen->invites, 1);
    screen->invites->methods->setFont(screen->invites, 1);
    screen->invites->methods->setRowHeight(screen->invites, 0.049000002f);
    buddyLabels.labels[0] = mp_clan_invites_empty_text;
    buddyLabels.labels[1] = text_get(0x100C);
    choices = buddyLabels;
    screen->buddies->methods->setChoices(screen->buddies, 2, choices.labels);
    screen->buddies->methods->setListWidth(screen->buddies, 0.35476002f);
    screen->buddies->methods->setScale(screen->buddies, 0.85f);
    screen->buddies->methods->setState(screen->buddies, 2, 0);
    screen->buddies->methods->setListMode(screen->buddies, 1);
    screen->buddies->methods->setFont(screen->buddies, 1);
    screen->buddies->methods->setRowHeight(screen->buddies, 0.049000002f);
    for (i = 2; i >= 0; i--) {
        (*items)->methods->setState(*items, 3, 0);
        (*items)->methods->setFlags(*items, 0x40, 1);
        (*items)->methods->setTextOffset(*items, 1, 0.382f, 0.0f);
        items++;
    }
    screen->requestInvites = 1;
    screen->requestBuddies = 1;
    mp_menu_select_item(screen, 4, 0);
}
/* localdecomp:end func_L39_006C8F58 */
