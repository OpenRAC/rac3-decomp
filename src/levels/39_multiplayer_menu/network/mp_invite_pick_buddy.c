#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"

typedef struct MpInviteBuddyView {
    u8 pad0[0x2B1];
    u8 f2B1;
    u8 pad1[6];
    s32 f2B8;
    s32 f2BC[576];
    s32 fBBC[1];
} MpInviteBuddyView;

typedef struct MpInviteClanView {
    u8 pad0[0xCBC];
    u8 f_CBC;
    u8 pad1[7];
    s32 f_CC4;
    s32 f_CC8[1];
    u8 pad2[0x8FC];
    s32 f_15C8[1];
} MpInviteClanView;

typedef struct MpInviteRecentView {
    u8 pad0[0x16CC];
    s32 f16CC;
    s32 f16D0[11];
    s32 f16FC[1];
} MpInviteRecentView;

/* localdecomp:start func_L39_006A5FE0 */
extern s32 text_get(s32);
extern void level_sound_play_now(s32, s32, s32);
extern s32 mp_menu_titled_list(s32, s32, void *, s32, s32);
extern void mp_invite_send(void *, s32, s32);
extern s32 mp_menu_manager[];

/* mp_invite_pick_buddy: (screen) Show the buddy picker, invite the selected account and request
 * a fresh list. */
void mp_invite_pick_buddy(MpInviteBuddyView *screen) {
    s32 *names;
    s32 buddyList;
    s32 manager;
    s32 choice;

    level_sound_play_now(4, 0, 0);
    names = screen->fBBC;
    buddyList = mp_menu_manager[0];
    manager = text_get(0x1647);
    choice = mp_menu_titled_list(buddyList, manager, names, screen->f2B8, 0);
    if (choice >= 0) {
        mp_invite_send(screen, screen->f2BC[choice], screen->fBBC[choice]);
    }
    screen->f2B1 = 1;
}
/* localdecomp:end func_L39_006A5FE0 */

/* localdecomp:start func_L39_006A6078 */
extern s32 text_get(s32);
extern void level_sound_play_now(s32, s32, s32);
extern s32 mp_menu_titled_list(s32, s32, void *, s32, s32);
extern void mp_invite_send(void *, s32, s32);
extern s32 mp_menu_manager[];

/* mp_invite_pick_recent: (screen) Offer recent opponents and invite the selected player if the
 * picker returns an index. */
void mp_invite_pick_recent(MpInviteRecentView *screen) {
    s32 *names;
    s32 manager;
    s32 recentList;
    s32 index;

    level_sound_play_now(4, 0, 0);
    manager = mp_menu_manager[0];
    names = screen->f16FC;
    recentList = text_get(0xFD1);
    index = mp_menu_titled_list(manager, recentList, names, screen->f16CC, 0);
    if (index >= 0) {
        mp_invite_send(screen, screen->f16D0[index], screen->f16FC[index]);
    }
}
/* localdecomp:end func_L39_006A6078 */

/* localdecomp:start func_L39_006A6108 */
extern s32 mp_menu_manager[];


/* mp_invite_pick_member: (screen) Open the clan member list, invite the selected account and
 * request a refresh. */
void mp_invite_pick_member(MpInviteClanView *screen) {
    s32 manager;
    s32 members;
    s32 choice;

    level_sound_play_now(4, 0, 0);
    manager = mp_menu_manager[0];
    members = text_get(0x1648);
    choice = mp_menu_titled_list(manager, members, screen->f_15C8, screen->f_CC4, 0);
    if (choice >= 0) {
        mp_invite_send(screen, screen->f_CC8[choice], screen->f_15C8[choice]);
    }
    screen->f_CBC = 1;
}
/* localdecomp:end func_L39_006A6108 */
