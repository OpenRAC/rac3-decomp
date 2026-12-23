#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_006A5CE0 */
typedef struct InviteSP {
    u8 pad[0xE0];
    s16 id[8];
    s16 state[8];
} InviteSP;
extern InviteSP *mp_match_settings_ptr;
extern u8 *mp_menu_manager;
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

/* mp_invite_input: (screen, event) Check for removal from the game and refresh the three lists
 * before routing Cross to the selected player source. Return 1 for a handled event, 0
 * otherwise. */
s32 mp_invite_input(u8 *screen, s32 event)
{
    u8 *item;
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
        if (mp_match_settings_ptr->id[i] == mp_network_state.clientId) {
            localSlot = i;
            break;
        }
    }
    if (mp_match_settings_ptr != 0 && localSlot >= 0 && mp_match_settings_ptr->state[localSlot] == 5) {
        *(s32 *)(mp_menu_manager + 0x284) = 0x2C;
        return 1;
    }
    mp_invite_refresh_buddies(screen);
    mp_invite_refresh_clan(screen);
    mp_invite_refresh_recent(screen);
    if (event == 7) {
        switch (*(u32 *)(screen + 0x290)) {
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
            *(s32 *)(mp_menu_manager + 0x284) = 0x2C;
            return 1;
        }
    }
    if (mp_menu_input(screen, event)) {
        return 1;
    }
    selection = *(s32 *)(screen + 0x290);
    if (selection == -1) {
        return 0;
    }
    items = (u8 **)(screen + 0x110);
    item = *(u8 **)((u8 *)items + (selection << 2));
    (*(InviteWidgetMethods **)(item + 0x60))->getPosition(item, &position[0], &position[1]);
    first = -1;
    last = -1;
    for (j = 0; j < 5; j++) {
        if (*(s32 *)(items[j] + 4) == 3) {
            if (first == -1) {
                first = j;
            }
            last = j;
        } else if (*(s32 *)(items[j] + 4) == 4) {
            if (first == -1) {
                first = j;
            }
            last = j;
        } else if (*(s32 *)(items[j] + 4) == 5) {
            if (first == -1) {
                first = j;
            }
            last = j;
        }
    }
    flags = *(s32 *)(screen + 0x290) != first;
    if (*(s32 *)(screen + 0x290) != last) {
        flags |= 2;
    }
    y = position[1];
    mp_menu_highlight_move(screen, flags, 3, 3, position[0], y);
    return 0;
}
/* localdecomp:end func_L39_006A5CE0 */
