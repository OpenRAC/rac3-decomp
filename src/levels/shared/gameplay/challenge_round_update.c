#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"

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

/* localdecomp:start func_L01_003B2F80 */
extern void challenge_round_init(u8 *a0);
extern void challenge_advance_round(void *a0, s32 *a1);
extern s32 timer_tick(u8 *);
extern s32 challenge_round_succeeded(u8 *, u8 *);
extern s32 challenge_round_failed(u8 *, u8 *);
extern void challenge_fail(u8 *, u8 *);
extern void challenge_hud_update(u8 *, u8 *);

/* Update of a challenge round: every 5 frames it tests the success conditions, then the failure
   conditions, and otherwise refreshes the on-screen counters. */
void challenge_round_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    if (moby[32] == 0) {
        ((void (*)(u8 *, u8 *))challenge_round_init)(moby, vars);
    }
    switch (moby[32]) {
    case 1:
        *(u16 *)(moby + 52) |= 2;
        break;
    case 2:
        if (timer_tick(vars + 44) != 0) {
            *(s32 *)(vars + 44) = 5;
            if (challenge_round_succeeded(moby, vars) != 0) {
                challenge_advance_round(moby, (s32 *)vars);
                return;
            }
            if (challenge_round_failed(moby, vars) != 0) {
                challenge_fail(moby, vars);
                return;
            }
        }
        challenge_hud_update(moby, vars);
        break;
    }
}
/* localdecomp:end func_L01_003B2F80 */

/* localdecomp:start func_L01_003B3050 */
extern void moby_set_state(s32, s32, s32);
extern s32 challenge_current_round;
extern s32 challenge_tracked_moby_head;
extern s32 challenge_message_text_id;
extern s32 challenge_message_amount;
extern s32 challenge_message_item;
extern s32 challenge_message_extra_phrase;
extern s32 challenge_message_frame;
/* Clears the current round, the tracked member list and the pending message, then puts the moby
   into state 1. */
void challenge_round_init(u8 *moby) {
    challenge_current_round = 0;
    challenge_tracked_moby_head = 0;
    challenge_message_text_id = 0;
    challenge_message_amount = 0;
    challenge_message_item = 0;
    challenge_message_extra_phrase = 0;
    challenge_message_frame = 0;
    moby[48] = 255;
    ((void (*)(u8 *, s32, s32))moby_set_state)(moby, 1, -1);
}
/* localdecomp:end func_L01_003B3050 */
