#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/challenge_find_by_item.h"

typedef struct { int a[10]; } E28;

/* localdecomp:start func_L03_0032F660 */
/* Returns 1 while the moby's state is 4 to 11. */
s32 vr_course_is_running(void *moby) {
    return (u32) ((*(u8 *)((u8 *)moby + 0x20)) - 4) < 8U;
}
/* localdecomp:end func_L03_0032F660 */

/* localdecomp:start func_L03_0032F670 */
extern E28 challenge_table_0032F670[];

/* Returns the challenge-table row from 9 to 26 whose word at 0x18 equals item (probably an item
   id), or -1. */
int challenge_find_by_item(int item) {
    int i;
    for (i = 9; i < 27; i++) {
        if (challenge_table_0032F670[i].a[6] == item) return i;
    }
    return -1;
}
/* localdecomp:end func_L03_0032F670 */

/* localdecomp:start func_L03_0032F6A8 */
/* Returns the challenge record at pvars+0x250 of an enemy of class 0x197A, 0x197B or 0x197C, or
   0 for any other moby. */
void *challenge_enemy_record(void *moby) {
    switch (*(s16 *)((u8 *)moby + 0xAA)) {
    case 0x197A:
        return (u8 *)*(void **)((u8 *)moby + 0x68) + 0x250;
    case 0x197B:
        return (u8 *)*(void **)((u8 *)moby + 0x68) + 0x250;
    case 0x197C:
        return (u8 *)*(void **)((u8 *)moby + 0x68) + 0x250;
    }
    return 0;
}
/* localdecomp:end func_L03_0032F6A8 */

/* localdecomp:start func_L03_0032F6F8 */
/* Calls fn with a. */
void challenge_run_enemy_callback(void (*fn)(int), int a) {
    fn(a);
}
/* localdecomp:end func_L03_0032F6F8 */

/* localdecomp:start func_L03_0032F718 */
/* Picks the v-th value (from 0) that is not in the sorted list of n used values, inserts it into
   the list and returns it. */
int pick_unused_value(unsigned char *used, int value, int count) {
    int i = 0;
    unsigned char *q;
    if (value >= used[0]) {
        if (count > 0) {
            do {
                i++;
                value++;
                if (value < used[i]) break;
            } while (i < count);
        }
    }
    while (i < count) {
        q = used + count;
        *q = q[-1];
        count--;
    }
    used[i] = value;
    return value;
}
/* localdecomp:end func_L03_0032F718 */

/* localdecomp:start func_L03_0032F790 */
/* Treats the n bytes as bucket sizes and returns the bucket that unit number limit (from 0)
   falls in, or -1 if it is past them all. */
s32 bucket_index(unsigned char *sizes, int unit, int count) {
    int total = 0;
    int i;
    for (i = 0; i < count; i++) {
        total += sizes[i];
        if (unit < total) {
            return i;
        }
    }
    return -1;
}
/* localdecomp:end func_L03_0032F790 */

/* localdecomp:start func_L03_0032F7D0 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_0032F7D0;
extern float D_001DD13C_sda; __asm__(".extern D_001DD13C_sda, 4");
extern float D_001DD140_sda; __asm__(".extern D_001DD140_sda, 4");
extern int sphere_frustum_classify(V4_0032F7D0 *v, float f);
/* Returns nonzero if a sphere at the second object's x and y, at the first's height, is not
   rejected by the view frustum test, that is, probably on screen. */
int challenge_spawner_on_screen(float *console, char *spawner) {
    V4_0032F7D0 sphere;
    *(u128_t *)&sphere = *(u128_t *)(spawner + 0x10);
    sphere.z = console[6];
    sphere.w = D_001DD13C_sda;
    return sphere_frustum_classify(&sphere, D_001DD140_sda) != -1;
}
/* localdecomp:end func_L03_0032F7D0 */

/* localdecomp:start func_L03_0032F810 */
typedef struct { char pad[0x1C]; u8 mask; u8 id; char pad2[10]; } ChallengeUnlockRow;
extern ChallengeUnlockRow challenge_table_0032F810[];
extern unsigned char challenge_win_count(int i);
extern u8 challenge_unlock_condition_met(s32 a0);
/* Builds the challenge menu state: the mask of won challenges, the mask of unlocked but unwon
   ones and the number unlocked. A challenge unlocks once the challenges in its prerequisite mask
   are won and its unlock condition holds. */
void challenge_menu_masks(u16 *won_mask, u16 *open_mask, u8 *unlocked_count) {
    int i, j;
    ChallengeUnlockRow *challenge;
    *won_mask = 0;
    *unlocked_count = 0;
    *open_mask = 0;
    for (i = 0; i < 9; i++) {
        if (challenge_win_count(i)) {
            *won_mask |= 1 << i;
        }
    }
    challenge = challenge_table_0032F810;
    for (j = 0; j < 9; j++, challenge++) {
        int required = challenge->mask;
        if ((required & (s16)*won_mask) == required) {
            if (challenge->id == 0xFF || challenge_unlock_condition_met(challenge->id)) {
                *open_mask |= 1 << j;
                (*unlocked_count)++;
            }
        }
    }
    *open_mask &= ~*won_mask;
}
/* localdecomp:end func_L03_0032F810 */

/* localdecomp:start func_L03_0032F930 */
extern u8 tyhrranosis_boss_defeated_flag[];
/* For condition 0 returns the byte `tyhrranosis_boss_defeated_flag`; any other condition is always met. */
u8 challenge_unlock_condition_met(s32 condition) {
    if (condition == 0) {
        return tyhrranosis_boss_defeated_flag[0];
    }
    return 1;
}
/* localdecomp:end func_L03_0032F930 */

/* localdecomp:start func_L03_0032F948 */
typedef struct { char pad[0xC]; s32 v; char pad2[0x28 - 0x10]; } ChallengePrizeRow;
extern ChallengePrizeRow challenge_table_0032F948[];
extern unsigned char challenge_win_count(int i);
extern int challenge_mode_active(void);
/* Returns the bolt prize for a challenge, rounded to a multiple of 50: 0.33 of it after one win,
   0.1 after two or more, and 20 times that in challenge mode. */
int challenge_prize(int challenge) {
    ChallengePrizeRow *row = &challenge_table_0032F948[challenge]; float prize = row->v;
    int wins = challenge_win_count(challenge);
    if (wins >= 2) {
        prize *= 0.1f;
    } else if (wins == 1) {
        prize *= 0.33f;
    }
    if (challenge_mode_active()) {
        prize *= 20.0f;
    }
    return (int)(prize * 0.02f + 0.5f) * 50;
}
/* localdecomp:end func_L03_0032F948 */

/* localdecomp:start func_L03_0032FA18 */
extern unsigned char story_flags[];
/* Counts a win of one of the first nine challenges, stopping at 255. */
void challenge_count_win(int challenge) {
    if (challenge < 9) {
        int k = challenge + 0x85;
        unsigned char wins = story_flags[k];
        if (wins < 255) story_flags[k] = wins + 1;
    }
}
/* localdecomp:end func_L03_0032FA18 */

/* localdecomp:start func_L03_0032FA50 */
extern unsigned char story_flags[];
/* Returns how often one of the first nine challenges has been won, or 0 for others. */
unsigned char challenge_win_count(int challenge) {
    if (challenge < 9) {
        return story_flags[challenge + 0x85];
    }
    return 0;
}
/* localdecomp:end func_L03_0032FA50 */

/* localdecomp:start func_L03_0032FA78 */
extern u8 challenge_table[];

/* Gives the two rule icons of a challenge: 0xEC5A if it has a time limit (word 0x14 not -1) and
   0xEC58 if its word 0x18 (probably a required weapon) is not -1, else 0. */
void challenge_rule_icons(s32 challenge, s32 *time_icon, s32 *weapon_icon) {
    void *row;

    row = (challenge * 0x28) + challenge_table;
    *time_icon = (~(*(s32 *)((u8 *)row + 0x14)) == 0) ? 0 : 0xEC5A;
    *weapon_icon = (~(*(s32 *)((u8 *)row + 0x18)) == 0) ? 0 : 0xEC58;
}
/* localdecomp:end func_L03_0032FA78 */
