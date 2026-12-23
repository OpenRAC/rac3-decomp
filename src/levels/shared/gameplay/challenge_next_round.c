#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/gameplay/challenge_next_round.h"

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

extern void moby_set_state(s32, s32, s32);
extern u8 *moby_array;
extern void challenge_round_release_carriers(u8 *a0);
extern u8 *challenge_next_round(u8 *a0);
extern u8 *level_cuboids_l01[];
extern void hero_teleport(u8 *, u8 *, s32, s32);
extern void camera_fixed_reset(s32);
extern s32 challenge_round_enemy_total(u8 *);

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern s32 challenge_current_round;
extern s32 challenge_tracked_moby_head;

/* localdecomp:start func_L01_003B3430 */
extern unsigned char *moby_array_003B3430[];

/* Returns the next moby in the round chain, whose index is the first word of the moby's pvars. */
unsigned char *challenge_next_round(unsigned char *moby) {
    int *vars = *(int **)(moby + 0x68);
    return moby_array_003B3430[0] + (*vars << 8);
}
/* localdecomp:end func_L01_003B3430 */

/* localdecomp:start func_L01_003B3450 */
extern s32 challenge_tracked_moby_head;

/* Pushes the moby onto the tracked member list, loading its rounds-remaining count from its
   pvars. */
void challenge_track_member(s32 moby) {
    u8 *vars = *(u8 **)(moby + 104);
    s32 head = challenge_tracked_moby_head;
    s32 rounds = *(s32 *)(vars + 80);
    *(s32 *)(vars + 88) = head;
    challenge_tracked_moby_head = moby;
    *(s32 *)(vars + 84) = rounds;
}
/* localdecomp:end func_L01_003B3450 */

/* localdecomp:start func_L01_003B3470 */
extern s32 challenge_current_round;
extern s32 challenge_tracked_moby_head;
extern s32 enemy_spawner_counts_for_win(u8 *);
extern s32 enemy_spawner_counts_for_loss(u8 *);

/* Returns whether the moby belongs to the running round, by group or through the tracked list,
   and passes the success-member test (fail_side 0) or the failure-member test (fail_side 1). */
s32 challenge_member_check(u8 *moby, s32 fail_side) {
    u8 *round = (u8 *)challenge_current_round;
    u8 *node;
    if (round == 0) {
        return 0;
    }
    if (moby[0x21] == *(s32 *)(*(u8 **)(round + 0x68) + 0xC)) {
        if (fail_side == 0) {
            if (enemy_spawner_counts_for_win(moby)) return 1;
        } else {
            if (enemy_spawner_counts_for_loss(moby)) return 1;
        }
        return 0;
    }
    for (node = (u8 *)challenge_tracked_moby_head; node != 0; ) {
        u8 *node_vars = *(u8 **)(node + 0x68);
        if (node == moby) {
            if (fail_side == 0) {
                if (enemy_spawner_counts_for_win(moby)) return 1;
            } else {
                if (enemy_spawner_counts_for_loss(moby)) return 1;
            }
            return 0;
        }
        node = *(u8 **)(node_vars + 0x58);
    }
    return 0;
}
/* localdecomp:end func_L01_003B3470 */

/* localdecomp:start func_L01_003B3508 */
extern u8 *level_cuboids_l01_003B3508;

/* Returns the position of the cuboid named by the current round, or 0 if there is no round or no
   cuboid. */
u8 *challenge_round_cuboid_position(void) {
    u8 *round = (u8 *)challenge_current_round;
    s32 cuboid;
    if (round == 0) return 0;
    cuboid = *(s32 *)(*(u8 **)(round + 0x68) + 0x20);
    if (cuboid == -1) return 0;
    return level_cuboids_l01_003B3508 + (cuboid << 7) + 0x30;
}
/* localdecomp:end func_L01_003B3508 */
