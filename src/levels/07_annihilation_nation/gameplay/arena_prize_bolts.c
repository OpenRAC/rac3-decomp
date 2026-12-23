#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

typedef struct { u8 pad0[0x68]; struct { u8 pad[4]; s32 idx; } *p68; } O_B;

/* declared by functions of L07_003C0710.c, which this file was cut from */
extern u8 story_flags[];
typedef struct { u8 pad0[4]; s16 h4; u8 pad6[0x1E]; } ArenaChallengeEntry;
extern ArenaChallengeEntry arena_challenge_menu_table[];
extern s32 arena_prize_bolts(s32);

/* localdecomp:start func_L07_003C1360 */
typedef struct {
    u8 pad0[8];
    s32 i8;
    u8 padC[0x18];
} ArenaChallengePrizeEntry;

extern u8 story_flags[];
extern s32 challenge_mode_active(void);

/* Returns the bolt prize for a challenge: the base prize, cut to 33% after one win and 10% after
   more, ten times that in challenge mode, rounded to the nearest 50. */
s32 arena_prize_bolts(s32 challenge) {
    f32 prize;
    s32 times_won;

    prize = (f32)((ArenaChallengePrizeEntry *)arena_challenge_menu_table)[challenge].i8;
    times_won = story_flags[challenge + 0x8E];
    if (times_won >= 2) {
        prize *= 0.1f;
    } else if (times_won == 1) {
        prize *= 0.33f;
    }
    if (challenge_mode_active()) {
        prize *= 10.0f;
    }
    return (s32)(prize * 0.02f + 0.5f) * 50;
}
/* localdecomp:end func_L07_003C1360 */
