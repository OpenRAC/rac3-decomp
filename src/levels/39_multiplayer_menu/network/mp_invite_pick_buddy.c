#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "structs/ui_types.h"


/* localdecomp:start func_L39_006A5FE0 */
extern s32 text_get(s32);
extern void level_sound_play_now(s32, s32, s32);
extern s32 mp_menu_titled_list(s32, s32, void *, s32, s32);
extern void mp_invite_send(void *, s32, s32);
extern s32 mp_menu_manager[];

/* Show the buddy picker, invite the selected account and request a fresh list. */
void mp_invite_pick_buddy(MpInviteBuddyView *screen) {
    s32 *names;
    s32 buddyList;
    s32 manager;
    s32 choice;

    level_sound_play_now(4, 0, 0);
    names = screen->unk_BBC;
    buddyList = mp_menu_manager[0];
    manager = text_get(0x1647);
    choice = mp_menu_titled_list(buddyList, manager, names, screen->unk_2B8, 0);
    if (choice >= 0) {
        mp_invite_send(screen, screen->unk_2BC[choice], screen->unk_BBC[choice]);
    }
    screen->unk_2B1 = 1;
}
/* localdecomp:end func_L39_006A5FE0 */

/* localdecomp:start func_L39_006A6078 */

/* Offer recent opponents and invite the selected player if the picker returns an index. */
void mp_invite_pick_recent(MpInviteRecentView *screen) {
    s32 *names;
    s32 manager;
    s32 recentList;
    s32 index;

    level_sound_play_now(4, 0, 0);
    manager = mp_menu_manager[0];
    names = screen->unk_16FC;
    recentList = text_get(0xFD1);
    index = mp_menu_titled_list(manager, recentList, names, screen->unk_16CC, 0);
    if (index >= 0) {
        mp_invite_send(screen, screen->unk_16D0[index], screen->unk_16FC[index]);
    }
}
/* localdecomp:end func_L39_006A6078 */

/* localdecomp:start func_L39_006A6108 */


/* Open the clan member list, invite the selected account and request a refresh. */
void mp_invite_pick_member(MpInviteClanView *screen) {
    s32 manager;
    s32 members;
    s32 choice;

    level_sound_play_now(4, 0, 0);
    manager = mp_menu_manager[0];
    members = text_get(0x1648);
    choice = mp_menu_titled_list(manager, members, screen->unk_15C8, screen->unk_CC4, 0);
    if (choice >= 0) {
        mp_invite_send(screen, screen->unk_CC8[choice], screen->unk_15C8[choice]);
    }
    screen->unk_CBC = 1;
}
/* localdecomp:end func_L39_006A6108 */
