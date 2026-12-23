#include "common.h"

typedef struct {
    u8 p00[0x34];
    u16 f34;
    u8 p36[0x49];
    u8 f7F;
    u8 p80[0x18];
    s32 f98;
    u8 p9C[0xC];
    u8 fA8;
} S_00334740;
typedef struct {
    f32 f0;
    s16 h4;
    u8 p6;
    u8 f7;
    u8 f8;
    u8 f9;
    u8 pA[0x2E];
    s16 f38;
} R_00334740;

/* localdecomp:start func_L07_003346D8 */
extern void *func_L07_00333918();
extern s32 D_L07_001DCE98[2];
/* Returns whether an enemy may attack now: always if its group has no limit or in token states 2
   and 3, else only if its place in the attack order is below the limit. */
s32 func_L07_003346D8(u8 *moby) {
    u8 *block = func_L07_00333918(moby);
    s32 limit = D_L07_001DCE98[block[0x1D]];
    s32 order;
    if (limit == -1) {
        return 1;
    }
    if ((u8)(block[0x1C] - 2) < 2) {
        return 1;
    }
    order = *(s16 *)(block + 0xC);
    if (order == -1) {
        return 0;
    }
    return order < limit;
}
/* localdecomp:end func_L07_003346D8 */

/* localdecomp:start func_L07_00334740 */
extern R_00334740 *func_00382348(S_00334740 *);
extern R_00334740 *func_L01_00448FF0(S_00334740 *);
extern void *func_L07_00333918(S_00334740 *);
extern void func_L01_004AA7E8(S_00334740 *, s32);
extern void func_L03_0032F600(S_00334740 *);
extern void func_L03_0032DA08(S_00334740 *);
extern void func_L07_003310E8(s32, S_00334740 *);

/* Takes a pooled arena enemy out of play ready for reuse: refills its health, clears its target
   data, collision and sounds, hides it and gives up its attack order place and token. */
void func_L07_00334740(S_00334740 *moby) {
    R_00334740 *damage;
    R_00334740 *target;
    void *block;

    moby->f7F = 0;
    damage = func_00382348(moby);
    damage->f0 = (f32)damage->h4;
    target = func_L01_00448FF0(moby);
    if (target != 0) {
        target->f38 = 0;
        target->f7 = 0;
        target->f9 = 0;
        target->f8 = 0;
    }
    block = func_L07_00333918(moby);
    moby->fA8 = 0xFF;
    moby->f98 = 0;
    moby->f34 = (moby->f34 | 0x41) & 0xEFFF;
    func_L01_004AA7E8(moby, 1);
    moby->f34 = moby->f34 | 6;
    func_L03_0032F600(moby);
    func_L03_0032DA08(moby);
    func_L07_003310E8(*(s32 *)block, moby);
}
/* localdecomp:end func_L07_00334740 */

/* localdecomp:start func_L07_00334800 */
#include "vu0.h"
extern R_00334740 *func_00382348(S_00334740 *);

/* Brings a pooled arena enemy into play: clears its hit flags, restores its class collision,
   clears the hiding mode flags and zeroes its angles. */
void func_L07_00334800(u8 *moby) {
    u8 *damage = (u8 *)func_00382348((S_00334740 *)moby);

    damage[0x2E] = 0;
    damage[0x30] = 0;
    damage[0x2F] = 0;
    if (damage[0xE] != 3) {
        damage[0xE] = 1;
    }
    *(u16 *)(moby + 0x34) &= 0xBFB8;
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    qzero(moby + 0xF0);
}
/* localdecomp:end func_L07_00334800 */

/* localdecomp:start func_L07_00334868 */
/* Returns the challenge result byte from the controller's pvars: 4 while running, 0 won,
   otherwise why it failed. */
u8 func_L07_00334868(void *controller) {
    return (*(u8 *)((u8 *)((*(void **)((u8 *)controller + 0x68))) + 0xA8));
}
/* localdecomp:end func_L07_00334868 */

/* localdecomp:start func_L07_00334878 */
typedef struct P_00334878 {
    u8 damage_allowed;
    u8 b1;
    u8 health_drain;
    u8 weapon_roulette;
    s32 time_limit;
    s32 weapon;
} P_00334878;

extern s32 func_L07_00333460(s32, s32);

/* Gives the three rule icons of a challenge (0 for an empty one); all three are 0xEC5B when the
   rules differ by round. */
void func_L07_00334878(s32 challenge, s32 *icon_a, s32 *icon_b, s32 *icon_c) {
    P_00334878 *objective = (P_00334878 *)func_L07_00333460(challenge, -1);

    if (objective != 0) {
        *icon_a = objective->b1 != 0 ? 0xEC54 : 0;
        *icon_b = objective->damage_allowed == 0 ? 0xEC56 : (objective->health_drain != 0 ? 0xEC57 : (objective->time_limit == -1 ? 0 : 0xEC5A));
        *icon_c = objective->weapon != -1 ? 0xEC58 : (objective->weapon_roulette != 0 ? 0xEC59 : 0);
    } else {
        *icon_a = *icon_b = *icon_c = 0xEC5B;
    }
}
/* localdecomp:end func_L07_00334878 */
