#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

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

/* localdecomp:start func_L39_006A74B8 */
void mp_menu_close(s32);
void music_play_random_mp(s32, s32, s32);
s32 mp_menu_slot_pop();

/* from rac4-decomp's func_L00_007457B0, renamed */
/* mp_results_close: (screen) Pop the results page and reset the shared display effect. */
void mp_results_close(s32 screen) {
    mp_menu_slot_pop();
    mp_menu_close(screen);
    music_play_random_mp(0, 0, 0x400);
}
/* localdecomp:end func_L39_006A74B8 */
