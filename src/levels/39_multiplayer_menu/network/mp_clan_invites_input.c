#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_clan_invites_input.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"
#include "structs/mp_widgets.h"

/* localdecomp:start func_L39_006C93C8 */
typedef struct {
    u8 pad0[0x110];
    struct MpWidget *items[0x60];
    s32 focus;
    u8 pad294[0x2B0 - 0x294];
    s32 inviteCount;
    s32 inviteIds[0x42];
    s32 buddyCount;
    s32 buddyIds[1];
} ClanInvitesScreen;
typedef struct {
    u8 pad0[0x18];
    s32 account_id;
} ClanInvitesData;

extern struct MpLobbyServices *mp_lobby_services;
extern s32 mp_menu_manager_l39;
extern u8 mp_clan_invites_input_empty_text[];
extern void mp_clan_invites_refresh_outgoing(void *);
extern void mp_clan_invites_refresh_buddies(void *);
extern void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, u32);
extern s32 mp_clan_invites_check_access(void *);
extern s32 mp_clan_invites_navigate(void *, s32);
extern s32 mp_menu_input(void *, s32);
extern void level_sound_play_now(s32, s32, s32);
extern u8 *text_get(s32);
extern void mp_sprintf(u8 *, u8 *, ...);
extern s32 mp_menu_message_box(s32, u8 *, u8 *, s32, s32, f32);
extern s32 mp_menu_text_input(s32, u8 *, u8 *, s32, s32, s32, s32);
extern ClanInvitesData *mp_player_lookup_account_by_name(s32, u8 *);
extern void mp_clan_invites_revoke(void *, s32);
extern void mp_clan_invites_send(void *, s32);
extern void mp_menu_select_item(void *, s32, s32);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* Return one for an entry with a nonnegative id, otherwise zero. */
static __inline__ s32 valid_006C93C8(ClanInvitesData *entry)
{
    s32 ok = 0;
    if (entry) ok = entry->account_id >= 0;
    return ok;
}

/*
 * Refresh outstanding invitations and buddies. Confirm revocation, invite a buddy or look up a
 * typed player name. Return 1 for a handled event, 0 otherwise.
 */
s32 mp_clan_invites_input(ClanInvitesScreen *screen, s32 event)
{
    u8 prompt[0x30];
    u8 message[0xD0];
    f32 invite_row_x, invite_row_y, buddy_row_x, buddy_row_y, widget_x, widget_y;
    s32 lookup_service = mp_lobby_services->unk_48;
    s32 selection;

    mp_clan_invites_refresh_outgoing(screen);
    mp_clan_invites_refresh_buddies(screen);
    mp_menu_row_bars_set(screen, 0, screen->inviteCount < 5 ? screen->inviteCount : 4, 0.29100001f, 0.24349999f, 0.049000002f, 0.36200001f, 0x331465B7);
    mp_menu_row_bars_set(screen, 1, screen->buddyCount < 5 ? screen->buddyCount : 4, 0.29100001f, 0.56950003f, 0.049000002f, 0.36200001f, 0x331465B7);
    if (mp_clan_invites_check_access(screen) || mp_clan_invites_navigate(screen, event) || mp_menu_input(screen, event)) return 1;
    if (event == 7 KOREA_ONLY(|| event == 6)) {
        level_sound_play_now(4, 0, 0);
        switch (screen->focus) {
        case 0: {
            struct MpWidget *item = screen->items[0];
            s32 row = item->vtable->get_cursor(item);
            s32 accountId;
            u8 *format;
            if (row < 0) break;
            accountId = screen->inviteIds[row];
            if (accountId < 0) return 1;
            format = text_get(0x1B76);
            item = screen->items[0];
            mp_sprintf(prompt, format, item->vtable->get_selected_text(item));
            if (mp_menu_message_box(mp_menu_manager_l39, prompt, mp_clan_invites_input_empty_text, 3, 0, 0.6f) == 1) {
                mp_clan_invites_revoke(screen, accountId);
            }
            return 1;
        }
        case 1: {
            struct MpWidget *item = screen->items[1];
            s32 row = item->vtable->get_cursor(item);
            s32 accountId;
            if (row < 0) break;
            accountId = screen->buddyIds[row];
            if (accountId < 0) return 1;
            mp_clan_invites_send(screen, accountId);
            break;
        }
        case 2:
            if (screen->inviteCount > 0) {
                struct MpWidget *item;
                item = screen->items[0]; item->vtable->set_active(item, 1);
                item = screen->items[0]; item->vtable->notify_state(item, 3, 0);
                item = screen->items[0]; item->vtable->set_always_active(item, 1);
                item = screen->items[0]; item->vtable->set_cursor(item, 0);
                mp_menu_select_item(screen, 0, 0);
            }
            return 1;
        case 3:
            if (screen->buddyCount > 0) {
                struct MpWidget *item;
                item = screen->items[1]; item->vtable->set_active(item, 1);
                item = screen->items[1]; item->vtable->notify_state(item, 3, 0);
                item = screen->items[1]; item->vtable->set_always_active(item, 1);
                item = screen->items[1]; item->vtable->set_cursor(item, 0);
                mp_menu_select_item(screen, 1, 0);
            }
            return 1;
        /* The last command looks up an account by a typed name. */
        case 4: {
            u8 *title = mp_clan_invites_input_empty_text;
            prompt[0] = 0;
            mp_menu_text_input(mp_menu_manager_l39, title, prompt, 0, 0x20, 0, 0);
            if (prompt[0]) {
                ClanInvitesData *account = mp_player_lookup_account_by_name(lookup_service, prompt);
                s32 accountId;
                u8 found;
                if (account) accountId = account->account_id;
                found = valid_006C93C8(account);
                if (found) {
                    mp_clan_invites_send(screen, accountId);
                    break;
                }
                mp_sprintf(message, text_get(0x1175), prompt);
                mp_menu_message_box(mp_menu_manager_l39, message, title, 4, 0, 0.6f);
            }
            break;
        }
        default:
            goto draw;
        }
        return 1;
    }
draw:
    selection = screen->focus;
    if (selection == 0) {
        struct MpWidget **items = screen->items;
        struct MpWidget *item = screen->items[0];
        s32 row, arrows;
        item->vtable->set_text_position(item, &invite_row_x, &invite_row_y);
        items += screen->focus;
        item = *items;
        row = item->vtable->get_cursor(item);
        arrows = 0;
        if (row > 0) arrows |= 1;
        if (row < screen->inviteCount - 1) arrows |= 2;
        mp_menu_highlight_set(screen, arrows, 3, 3, 0.29100001f, invite_row_y + -0.001f, 0.36200001f, 0.032f, 0.04f, 1.0f);
    } else if (selection == 1) {
        struct MpWidget **items = screen->items;
        struct MpWidget *item = screen->items[1];
        s32 row, arrows;
        item->vtable->set_text_position(item, &buddy_row_x, &buddy_row_y);
        items += screen->focus;
        item = *items;
        row = item->vtable->get_cursor(item);
        arrows = 0;
        if (row > 0) arrows |= 1;
        if (row < screen->buddyCount - 1) arrows |= 2;
        mp_menu_highlight_set(screen, arrows, 3, 3, 0.29100001f, buddy_row_y + -0.001f, 0.36200001f, 0.032f, 0.04f, 1.0f);
    } else {
        struct MpWidget *item = screen->items[selection];
        item->vtable->get_position(item, &widget_x, &widget_y);
        mp_menu_highlight_set(screen, 0, 3, 3, widget_x, widget_y + (screen->focus != 4 ? 0.005f : 0.0f), 0.382f, 0.045f, 0.041f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L39_006C93C8 */
