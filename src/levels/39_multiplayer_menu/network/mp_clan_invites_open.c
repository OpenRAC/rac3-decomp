#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "structs/mp_widgets.h"

/* localdecomp:start func_L39_006C8F58 */
typedef struct {
    char *labels[2];
} ClanInvitesLabelsRef;


typedef struct {
    char pad0[0x110];
    struct MpWidget *invites;
    struct MpWidget *buddies;
    struct MpWidget *commands[3];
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

/*
 * Screen 10 (Clan Invitations). Prepare the two disabled lists, mark both for refresh and focus
 * the name prompt.
 */
void mp_clan_invites_open(ClanInvitesScreen *screen)
{
    ClanInvitesLabelsRef choices;
    ClanInvitesLabelsRef inviteLabels;
    ClanInvitesLabelsRef buddyLabels;
    struct MpWidget **items;
    s32 i;

    items = screen->commands;
    mp_menu_slot_push(0x2B0000);
    mp_menu_frame_reset(0);
    mp_menu_set_footer_left(screen, text_get(MP_FOOTER_TEXT));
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
    screen->invites->vtable->set_entries(screen->invites, 2, choices.labels);
    screen->invites->vtable->set_clip_width(screen->invites, 0.35476002f);
    screen->invites->vtable->set_text_scale(screen->invites, 0.85f);
    screen->invites->vtable->on_state_change(screen->invites, 2, 0);
    screen->invites->vtable->set_always_active(screen->invites, 1);
    screen->invites->vtable->set_font_mode(screen->invites, 1);
    screen->invites->vtable->set_row_pitch(screen->invites, 0.049000002f);
    buddyLabels.labels[0] = mp_clan_invites_empty_text;
    buddyLabels.labels[1] = text_get(0x100C);
    choices = buddyLabels;
    screen->buddies->vtable->set_entries(screen->buddies, 2, choices.labels);
    screen->buddies->vtable->set_clip_width(screen->buddies, 0.35476002f);
    screen->buddies->vtable->set_text_scale(screen->buddies, 0.85f);
    screen->buddies->vtable->on_state_change(screen->buddies, 2, 0);
    screen->buddies->vtable->set_always_active(screen->buddies, 1);
    screen->buddies->vtable->set_font_mode(screen->buddies, 1);
    screen->buddies->vtable->set_row_pitch(screen->buddies, 0.049000002f);
    for (i = 2; i >= 0; i--) {
        (*items)->vtable->on_state_change(*items, 3, 0);
        (*items)->vtable->set_flags(*items, 0x40, 1);
        (*items)->vtable->set_shrink_to_fit(*items, 1, 0.382f, 0.0f);
        items++;
    }
    screen->requestInvites = 1;
    screen->requestBuddies = 1;
    mp_menu_select_item(screen, 4, 0);
}
/* localdecomp:end func_L39_006C8F58 */
