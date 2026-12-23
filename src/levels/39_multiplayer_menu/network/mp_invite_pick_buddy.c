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

/* localdecomp:start func_L39_006A5FE0 */
extern s32 func_00381FF0(s32);
extern void func_L39_00688340(s32, s32, s32);
extern s32 func_L39_00687800(s32, s32, void *, s32, s32);
extern void func_L39_006A6290(void *, s32, s32);
extern s32 D_L39_00247914[];

/* mp_invite_pick_buddy: (screen) Show the buddy picker, invite the selected account and request
 * a fresh list. */
void func_L39_006A5FE0(S_006A5FE0 *screen) {
    s32 *names;
    s32 buddyList;
    s32 manager;
    s32 choice;

    func_L39_00688340(4, 0, 0);
    names = screen->fBBC;
    buddyList = D_L39_00247914[0];
    manager = func_00381FF0(0x1647);
    choice = func_L39_00687800(buddyList, manager, names, screen->f2B8, 0);
    if (choice >= 0) {
        func_L39_006A6290(screen, screen->f2BC[choice], screen->fBBC[choice]);
    }
    screen->f2B1 = 1;
}
/* localdecomp:end func_L39_006A5FE0 */

/* localdecomp:start func_L39_006A6078 */
extern s32 func_00381FF0(s32);
extern void func_L39_00688340(s32, s32, s32);
extern s32 func_L39_00687800(s32, s32, void *, s32, s32);
extern void func_L39_006A6290(void *, s32, s32);
extern s32 D_L39_00247914[];

/* mp_invite_pick_recent: (screen) Offer recent opponents and invite the selected player if the
 * picker returns an index. */
void func_L39_006A6078(S_L39_006A6078 *screen) {
    s32 *names;
    s32 manager;
    s32 recentList;
    s32 index;

    func_L39_00688340(4, 0, 0);
    manager = D_L39_00247914[0];
    names = screen->f16FC;
    recentList = func_00381FF0(0xFD1);
    index = func_L39_00687800(manager, recentList, names, screen->f16CC, 0);
    if (index >= 0) {
        func_L39_006A6290(screen, screen->f16D0[index], screen->f16FC[index]);
    }
}
/* localdecomp:end func_L39_006A6078 */

/* localdecomp:start func_L39_006A6108 */
extern s32 D_L39_00247914[];


/* mp_invite_pick_member: (screen) Open the clan member list, invite the selected account and
 * request a refresh. */
void func_L39_006A6108(S_006A6108 *screen) {
    s32 manager;
    s32 members;
    s32 choice;

    func_L39_00688340(4, 0, 0);
    manager = D_L39_00247914[0];
    members = func_00381FF0(0x1648);
    choice = func_L39_00687800(manager, members, screen->f_15C8, screen->f_CC4, 0);
    if (choice >= 0) {
        func_L39_006A6290(screen, screen->f_CC8[choice], screen->f_15C8[choice]);
    }
    screen->f_CBC = 1;
}
/* localdecomp:end func_L39_006A6108 */
