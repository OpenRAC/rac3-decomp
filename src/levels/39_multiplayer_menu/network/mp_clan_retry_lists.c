#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

typedef struct BuddyListFetch {
    u8 f0;
    u8 pad1[7];
    u8 f8;
    u8 pad9[3];
    s32 fC;
} BuddyListFetch;

/* declared by functions of L39_006CCE90.c, which this file was cut from */
extern long timer_ticks(void);
extern long func_00130760(long, long);
long timer_ticks(void);
long func_00130760(long, long);

/* localdecomp:start func_L39_006D05A0 */
typedef struct {
    s32 compare;
    s32 count;
    s32 entries;
} RetryListsPage;
typedef struct {
    u8 _p0[0x3B4];
    u8 membersActive;
    u8 _p3B5[3];
    s32 membersCurrent;
    u8 membersPending;
    u8 _p3BD[3];
    s32 membersStartedAt;
    u8 _p3C4[0x3CC - 0x3C4];
    RetryListsPage members[1];
    u8 _p3D8[0x3EC - 0x3D8];
    u8 messagesActive;
    u8 _p3ED[7];
    u8 messagesPending;
    u8 _p3F5[3];
    s32 messagesStartedAt;
    u8 _p3FC[0x424 - 0x3FC];
    u8 sentActive;
    u8 _p425[7];
    u8 sentPending;
    u8 _p42D[3];
    s32 sentStartedAt;
    u8 _p434[0x45C - 0x434];
    u8 invitesActive;
    u8 _p45D[7];
    u8 invitesPending;
    u8 _p465[3];
    s32 invitesStartedAt;
    u8 _p46C[0x494 - 0x46C];
    s32 statId;
    s32 ladderType;
    u8 ladderActive;
    u8 _p49D[7];
    u8 ladderPending;
    u8 _p4A5[3];
    s32 ladderStartedAt;
    u8 _p4AC[0x4D4 - 0x4AC];
    u8 challengeFilter;
    u8 _p4D5[3];
    s32 challengeStatus;
    u8 challengesActive;
    u8 _p4DD[7];
    u8 challengesPending;
    u8 _p4E5[3];
    s32 challengesStartedAt;
    u8 _p4EC[0x514 - 0x4EC];
    u8 historyFilter;
    u8 historyActive;
    u8 _p516[0x51C - 0x516];
    u8 historyPending;
    u8 _p51D[3];
    s32 historyStartedAt;
} RetryListsState;

long timer_ticks(void);
long func_00130760(long, long);
s32 mp_clan_request_members(u8 *);
s32 mp_clan_request_messages(u8 *);
s32 mp_clan_request_sent_invites(u8 *);
s32 mp_clan_request_invitations(u8 *);
s32 mp_clan_request_ranks();
void mp_clan_request_challenges(void *, s32, s32);
s32 mp_clan_request_history();
void mp_skill_update_clan(void);
extern u8 mp_clan_skill_update_gate;
extern s32 mp_menu_frame_depth __attribute__((section(".data")));
extern s32 mp_menu_frame_simple_depth __attribute__((section(".data")));

/* mp_clan_retry_lists: (clan) Retry clan lists pending for more than 15 seconds and service
 * deferred member notifications. Return 0 if any request expired, otherwise 1. */
s32 mp_clan_retry_lists(RetryListsState *clan) {
    s32 result = 1;
    RetryListsPage *members;

    if (clan->membersActive != 0 && clan->membersPending != 0
        && (s32)func_00130760(timer_ticks(), 0x24000) - clan->membersStartedAt >= 15001) {
        clan->membersPending = 0;
        result = 0;
        mp_clan_request_members((u8 *)clan);
    }
    if (clan->messagesActive != 0 && clan->messagesPending != 0
        && (s32)func_00130760(timer_ticks(), 0x24000) - clan->messagesStartedAt >= 15001) {
        clan->messagesPending = 0;
        result = 0;
        mp_clan_request_messages((u8 *)clan);
    }
    if (clan->sentActive != 0 && clan->sentPending != 0
        && (s32)func_00130760(timer_ticks(), 0x24000) - clan->sentStartedAt >= 15001) {
        clan->sentPending = 0;
        result = 0;
        mp_clan_request_sent_invites((u8 *)clan);
    }
    if (clan->invitesActive != 0 && clan->invitesPending != 0
        && (s32)func_00130760(timer_ticks(), 0x24000) - clan->invitesStartedAt >= 15001) {
        clan->invitesPending = 0;
        result = 0;
        mp_clan_request_invitations((u8 *)clan);
    }
    /* Retry the ladder from rank one with the saved stat and type. */
    if (clan->ladderActive != 0 && clan->ladderPending != 0
        && (s32)func_00130760(timer_ticks(), 0x24000) - clan->ladderStartedAt >= 15001) {
        clan->ladderPending = 0;
        result = 0;
        mp_clan_request_ranks(clan, clan->statId, clan->ladderType, 1);
    }
    if (clan->challengesActive != 0 && clan->challengesPending != 0
        && (s32)func_00130760(timer_ticks(), 0x24000) - clan->challengesStartedAt >= 15001) {
        clan->challengesPending = 0;
        result = 0;
        mp_clan_request_challenges(clan, clan->challengeFilter, clan->challengeStatus);
    }
    if (clan->historyActive != 0 && clan->historyPending != 0
        && (s32)func_00130760(timer_ticks(), 0x24000) - clan->historyStartedAt >= 15001) {
        clan->historyPending = 0;
        result = 0;
        mp_clan_request_history(clan, clan->historyFilter);
    }
    if (mp_clan_skill_update_gate != 0 && clan->membersPending == 0 && mp_menu_frame_depth == 0 && mp_menu_frame_simple_depth == 0) {
        members = 0;
        if (clan->membersActive != 0 && clan->membersCurrent >= 0) {
            members = &clan->members[clan->membersCurrent];
        }
        if (members != 0 && members->count > 0) {
            mp_skill_update_clan();
        }
    }
    return result;
}
/* localdecomp:end func_L39_006D05A0 */
