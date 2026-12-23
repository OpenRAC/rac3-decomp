#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/gameplay/challenge_terminal_reset.h"

typedef struct {
    u8 pad[0x34];
    u16 h34;
    u8 pad36[0x32];
    s32 *w68;
} MissionResultMoby;
typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x1C - 0x14];
    s32 w1C;
    u8 pad20[0x30 - 0x20];
    s32 w30;
} EnemySpawnerCounts;
typedef struct {
    u8 pad0[0x68];
    EnemySpawnerCounts *p68;
} EnemySpawnerMoby;
typedef int u128_3B5048 __attribute__((mode(TI)));
typedef struct { u8 p0[0x10]; s32 w10; u8 p14[0x30]; u16 h44; } PoolMobyClass;
typedef struct { u8 p0[0x81]; u8 b81; u16 h82; } PoolMobySourceVars;
typedef struct {
    u8 p0[0x10]; u128_3B5048 pos; u8 b20; u8 b21; u8 p22[2]; PoolMobyClass *w24; u8 p28[8];
    u8 b30; u8 b31; u16 h32; u16 h34; u8 p36[0x32]; PoolMobySourceVars *w68; u8 p6C[0x13]; u8 b7F; u8 p80[0x15]; u8 b95;
    u8 p96[2]; s32 w98; u8 p9C[0x24]; u8 vC0[0x30]; u128_3B5048 vF0;
} PoolMoby;
typedef struct { f32 f0; s16 h4; } PoolMobyHealth;
typedef struct { s16 h0; s16 h2; u8 b4; u8 b5; u8 b6; u8 p7[0x13]; u8 b1A; u8 p1B[0x1D]; s16 h38; } PoolMobyTint;
typedef struct { u8 p0[8]; void *w8; } E_3B5048;
typedef struct UpdatableMoby {
    u8 pad[0x24];
    s32 w24;
    u8 pad28[0x3C];
    void (*fn64)(struct UpdatableMoby *);
} UpdatableMoby;
typedef void (*Fn_003B52B0)(u8 *, s32);

/* declared by functions of L01_003B2688.c, which this file was cut from */
extern u8 *moby_array;
extern void moby_set_state(s32, s32, s32);

/* localdecomp:start func_L01_003B28D0 */
extern void moby_set_state(s32, s32, s32);
/* Puts the moby into state 10. */
void challenge_terminal_finish(s32 moby) {
    moby_set_state(moby, 10, -1);
}
/* localdecomp:end func_L01_003B28D0 */

/* localdecomp:start func_L01_003B28F0 */
/* Returns 1 if the moby is in state 10. */
s32 challenge_terminal_is_finished(u8 *moby) {
    return moby[32] == 10;
}
/* localdecomp:end func_L01_003B28F0 */

/* localdecomp:start func_L01_003B2900 */
extern void moby_set_state(s32, s32, s32);
/* Resets a terminal: clears its challenge start frame and enters state 1. */
void challenge_terminal_reset(u8 *moby) {
    *(s32 *)(*(u8 **)(moby + 104) + 96) = 0;
    ((void (*)(u8 *, s32, s32))moby_set_state)(moby, 1, -1);
}
/* localdecomp:end func_L01_003B2900 */

/* localdecomp:start func_L01_003B2928 */
extern u8 *moby_array;
extern void challenge_round_release_carriers(u8 *a0);
extern u8 *challenge_next_round(u8 *a0);

/* Walks the terminal's chain of rounds up to the class 0x19E4 end moby and runs
   `challenge_round_release_carriers` on each. */
void challenge_reset_rounds(u8 *terminal) {
    s32 first_round = *(s32 *)(*(u8 **)(terminal + 104) + 24);
    u8 *round;

    if (first_round != -1) {
        round = moby_array + first_round * 256;
        while (round != 0 && *(s16 *)(round + 170) != 6628) {
            challenge_round_release_carriers(round);
            round = challenge_next_round(round);
        }
    }
}
/* localdecomp:end func_L01_003B2928 */

/* localdecomp:start func_L01_003B29A8 */
extern u8 *level_cuboids_l01[];
extern void hero_teleport(u8 *, u8 *, s32, s32);
extern void camera_fixed_reset(s32);

/* Teleports the hero to the cuboid named in the terminal's pvars and, if a second number is set,
   passes it to `camera_fixed_reset`. */
void challenge_teleport_hero(u8 *terminal) {
    u8 *vars = *(u8 **)(terminal + 104);
    u8 *cuboid = level_cuboids_l01[0] + (*(s32 *)(vars + 16) << 7);
    hero_teleport(cuboid + 48, cuboid + 112, 0, 1);
    if (*(s32 *)(vars + 20) != -1) {
        camera_fixed_reset(*(s32 *)(vars + 20));
    }
}
/* localdecomp:end func_L01_003B29A8 */

/* localdecomp:start func_L01_003B2A08 */
extern u8 *moby_array_003B2A08;
__asm__(".extern D_L01_001E001C_003B2A08, 16");
extern s32 challenge_round_enemy_total(u8 *);

/* Sums `challenge_round_enemy_total` over every round in the terminal's chain, up to the class 0x19E4 end
   moby. */
s32 challenge_terminal_enemy_total(u8 *terminal) {
    s32 total = 0;
    u8 *round = moby_array_003B2A08 + (*(s32 *)(*(u8 **)(terminal + 104) + 24) << 8);
    while (round != 0 && *(s16 *)(round + 170) != 6628) {
        s32 *round_vars = *(s32 **)(round + 104);
        total += challenge_round_enemy_total(round);
        round = moby_array_003B2A08 + (*round_vars << 8);
    }
    return total;
}
/* localdecomp:end func_L01_003B2A08 */
