#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"
#include "structs/globals_ui.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_006A5CE0 */
extern struct MpMatchSettings *mp_match_settings_ptr;
extern struct MpMenuManager *mp_menu_manager;
typedef struct InviteConnectionData {
    s32 state;
    s32 connection;
    s32 clientId;
} InviteConnectionData;
extern InviteConnectionData mp_network_state;
extern void mp_invite_send_slot_notices(void *);
extern void mp_invite_refresh_buddies(void *);
extern void mp_invite_refresh_clan(void *);
extern void mp_invite_refresh_recent(void *);
extern void mp_invite_pick_buddy(void *);
extern void mp_invite_pick_member(void *);
extern void mp_invite_pick_recent(void *);
extern void mp_invite_find_player(void *);
extern s32 mp_menu_input(void *, s32);
void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);

typedef struct InviteWidgetMethods {
    u8 pad[0x30];
    void (*getPosition)(void *, f32 *, f32 *);
} InviteWidgetMethods;

/*
 * Check for removal from the game and refresh the three lists before routing Cross to the selected
 * player source. Return 1 for a handled event, 0 otherwise.
 */
s32 mp_invite_input(struct MpTitledListScreen *screen, s32 event)
{
    struct MpWidget *item;
    s32 i;
    s32 j;
    s32 localSlot;
    s32 selection;
    s32 first;
    s32 last;
    s32 flags;
    u8 **items;
    f32 position[2];
    f32 y;

    mp_invite_send_slot_notices(screen);
    localSlot = -1;
    for (i = 0; i < 8; i++) {
        if (mp_match_settings_ptr->clients[i] == mp_network_state.clientId) {
            localSlot = i;
            break;
        }
    }
    if (mp_match_settings_ptr != 0 && localSlot >= 0 && mp_match_settings_ptr->slot_states[localSlot] == 5) {
        mp_menu_manager->goto_id = 0x2C;
        return 1;
    }
    mp_invite_refresh_buddies(screen);
    mp_invite_refresh_clan(screen);
    mp_invite_refresh_recent(screen);
    if (event == 7) {
        switch (screen->state) {
        case 0:
            mp_invite_pick_buddy(screen);
            return 1;
        case 1:
            mp_invite_pick_member(screen);
            return 1;
        case 2:
            mp_invite_pick_recent(screen);
            return 1;
        case 3:
            mp_invite_find_player(screen);
            return 1;
        case 4:
            mp_menu_manager->goto_id = 0x2C;
            return 1;
        }
    }
    if (mp_menu_input(screen, event)) {
        return 1;
    }
    selection = screen->state;
    if (selection == -1) {
        return 0;
    }
    items = (u8 **)(&screen->unk_64[172]);
    item = (struct MpWidget *)*(u8 **)((u8 *)items + (selection << 2));
    (*(InviteWidgetMethods **)&item->vtable)->getPosition(item, &position[0], &position[1]);
    first = -1;
    last = -1;
    for (j = 0; j < 5; j++) {
        if (((struct MpWidget *)items[j])->state == 3) {
            if (first == -1) {
                first = j;
            }
            last = j;
        } else if (((struct MpWidget *)items[j])->state == 4) {
            if (first == -1) {
                first = j;
            }
            last = j;
        } else if (((struct MpWidget *)items[j])->state == 5) {
            if (first == -1) {
                first = j;
            }
            last = j;
        }
    }
    flags = screen->state != first;
    if (screen->state != last) {
        flags |= 2;
    }
    y = position[1];
    mp_menu_highlight_move(screen, flags, 3, 3, position[0], y);
    return 0;
}
/* localdecomp:end func_L39_006A5CE0 */
