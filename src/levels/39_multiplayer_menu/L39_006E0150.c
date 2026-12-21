#include "common.h"

/* localdecomp:start func_L39_006E0150 */
typedef struct {
    s32 ids[8];
    f32 a[8];
    f32 b[8];
    char pad[0x8C - 0x60];
    s32 count;
    char pad2[0xA4 - 0x90];
} S_006E0150_Ent;
typedef struct {
    char pad[0x100];
    s32 active[8];
    char pad2[0x2E8 - 0x120];
    S_006E0150_Ent ent[8];
} S_006E0150;
extern S_006E0150 D_001FD7E8;

/* mp_skill_count_players: (playerCount, teamCount, localSlot, memberIndex) Add the sizes of
 * nonempty teams and count them. Find the first active local slot and its position in a team. */
void func_L39_006E0150(s32 *playerCount, s32 *teamCount, s32 *localSlot, s32 *memberIndex) {
    s32 i;
    s32 j;

    for (i = 0; i < 8; i++) {
        if (D_001FD7E8.active[i] != 0 && *localSlot == -1) {
            *localSlot = i;
        }
        if (D_001FD7E8.ent[i].count > 0) {
            *playerCount += D_001FD7E8.ent[i].count;
            (*teamCount)++;
        }
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < D_001FD7E8.ent[i].count; j++) {
            if (D_001FD7E8.ent[i].ids[j] == *localSlot) {
                *memberIndex = j;
                break;
            }
        }
    }
}
/* localdecomp:end func_L39_006E0150 */

/* localdecomp:start func_L39_006E0220 */
extern u8 D_L39_001A5D8D[];
extern u8 D_L39_001A6950[];

/* mp_skill_eligible: (playerCount, teamCount, localPlayers) Return 1 if at least two players
 * and teams qualify and rating updates are enabled for this console, otherwise 0. */
s32 func_L39_006E0220(s32 playerCount, s32 teamCount, s32 localPlayers) {
    s32 eligible = 0;
    f32 *settings;

    if (D_L39_001A5D8D[0] != 0) {
        if (playerCount >= 2) {
            eligible = teamCount >= 2;
        }
    }
    teamCount = eligible;
    if (teamCount != 0) {
        settings = (f32 *)D_L39_001A6950;
        if (settings[0x110 / 4] <= 0.0f) {
            teamCount = 0;
        } else if (localPlayers >= 2) {
            if (settings[0x10C / 4] <= 0.0f) {
                teamCount = 0;
            }
        }
    }
    return teamCount;
}
/* localdecomp:end func_L39_006E0220 */
