#ifndef PVARS_LEVELS_H
#define PVARS_LEVELS_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the levels code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by challenge_advance_round, challenge_fail and 6 more. */
struct Challenge2Vars {
    /* 0x00 */ s32 round_vars;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ s32 moby_group_index;
    /* 0x10 */ u8 unk_10[0x14];
    /* 0x24 */ s32 time_limit;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ s32 timer;
};

/* Used by challenge_round_succeeded. */
struct ChallengeRoundSucceededVars {
    /* 0x00 */ u8 unk_00[0x58];
    /* 0x58 */ struct Moby *member_moby;
};

/* Used by func_L03_0034AC40 and func_L03_0034B008. */
struct ClassL03_0034ac40Vars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ s32 unk_0C;
};

/* Used by func_L03_003AFF78, func_L03_003B19E0 and func_L03_003B1D38. */
struct ClassL03_003aff78Vars {
    /* 0x000 */ u8 unk_00[0x290];
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ u8 unk_294[4];
    /* 0x298 */ s32 timer;
};

/* Used by func_L03_003B0A90 and func_L03_003B2570. */
struct ClassL03_003b0a90Vars {
    /* 0x000 */ u8 unk_00[0x128];
    /* 0x128 */ s32 fidget_timer;
};

/* Used by func_L03_003B1E38 and func_L03_003B2518. */
struct ClassL03_003b1e38Vars {
    /* 0x000 */ u8 unk_00[0x114];
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ u8 unk_118[8];
    /* 0x120 */ s32 unk_120;
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ u8 unk_128[4];
    /* 0x12C */ s32 timer;
};

/* Used by func_L08_003B1F50 and func_L08_003B3E60. */
struct ClassL08_003b1f50Vars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
};

/* Used by func_L12_003CA478. */
struct ClassL12_003ca478Vars {
    /* 0x00 */ s32 unk_00;
};

/* Used by func_L12_003D90A8. */
struct ClassL12_003d90a8Vars {
    /* 0x000 */ u8 unk_00[0x174];
    /* 0x174 */ s32 unk_174;
};

/* Used by func_L40_004314B0. */
struct ClassL40_004314b0Vars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 pos[0x24];
    /* 0x44 */ s32 owner;
    /* 0x48 */ u8 unk_48[4];
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ u8 unk_50[8];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
};

/* Used by func_L40_00434168. */
struct ClassL40_00434168Vars {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
};

/* Used by func_U_L14_0035C9C0. */
struct ClassU_l14_0035c9c0Vars {
    /* 0x00 */ u8 unk_00[0x36];
    /* 0x36 */ u16 unk_36;
};

#endif
