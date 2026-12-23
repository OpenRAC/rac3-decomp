#include "common.h"

/* declared by functions of L39_006DC228.c, which this file was cut from */
extern u8 D_001A5CD0[];
extern void *D_001E2050_sda;
extern s32 func_L39_006D6E50(s32, s32, s32, s32 *);
extern void func_L39_006D6E30(s32, s32, s32 *);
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

/* localdecomp:start func_L39_006E0730 */
typedef struct { s16 kills; s16 pad; } TeamKillRangeRecord;
extern TeamKillRangeRecord D_001FD928[];

/* mp_skill_team_kill_range: (minimum, maximum) Write the smallest and largest total kills among
 * nonempty teams. */
void func_L39_006E0730(s32 *minimum, s32 *maximum) {
    s32 i, j, teamKills;

    *maximum = 0;
    *minimum = 10000;
    for (i = 0; i < 8; i++) {
        if (D_001FD7E8.ent[i].count > 0) {
            teamKills = 0;
            for (j = 0; j < D_001FD7E8.ent[i].count; j++) {
                teamKills += (D_001FD928 + D_001FD7E8.ent[i].ids[j])->kills;
            }
            if (teamKills < *minimum) {
                *minimum = teamKills;
            }
            if (teamKills > *maximum) {
                *maximum = teamKills;
            }
        }
    }
}
/* localdecomp:end func_L39_006E0730 */

/* localdecomp:start func_L39_006E07E8 */
/* mp_skill_kill_range: (minimum, maximum) Find the lowest and highest individual kill counts
 * across all participating teams. */
void func_L39_006E07E8(s32 *minimum, s32 *maximum) {
    s32 i, j, kills;

    *maximum = 0;
    *minimum = 10000;
    for (i = 0; i < 8; i++) {
        if (D_001FD7E8.ent[i].count > 0) {
            for (j = 0; j < D_001FD7E8.ent[i].count; j++) {
                kills = (D_001FD928 + D_001FD7E8.ent[i].ids[j])->kills;
                if (kills < *minimum) {
                    *minimum = kills;
                }
                if (kills > *maximum) {
                    *maximum = kills;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006E07E8 */
