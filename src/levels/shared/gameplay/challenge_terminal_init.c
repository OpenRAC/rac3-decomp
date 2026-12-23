#include "common.h"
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
typedef struct { u8 p0[8]; void *w8; } PoolMobyOwnerLink;
typedef struct UpdatableMoby {
    u8 pad[0x24];
    s32 w24;
    u8 pad28[0x3C];
    void (*fn64)(struct UpdatableMoby *);
} UpdatableMoby;
typedef void (*Fn_003B52B0)(u8 *, s32);

/* localdecomp:start func_L01_003B2688 */
extern u8 *moby_array;
extern void moby_set_state(s32, s32, s32);

typedef struct {
    s32 w0;
    u8 pad4[4];
    void *w8;
} ChallengeRoundLinkVars;
typedef struct {
    u8 pad0[0x30];
    u8 b30;
    u8 pad31[0x68 - 0x31];
    ChallengeRoundLinkVars *w68;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} ChallengeChainMoby;
typedef struct {
    u8 pad0[0x18];
    s32 w18;
    u8 pad1C[0x2C - 0x1C];
    f32 f2C;
    s32 w30;
} ChallengeTerminalInitVars;

/* Initializes a terminal: links the chain of rounds that starts at its first-round moby back to
   the terminal, sets the update distance byte and enters state 1. */
void challenge_terminal_init(void *moby, void *vars) {
    ChallengeChainMoby *terminal = moby;
    ChallengeTerminalInitVars *terminal_vars = vars;
    s32 first_round;
    ChallengeChainMoby *link;
    ChallengeRoundLinkVars *link_vars;

    terminal->b30 = 0xFF;
    first_round = terminal_vars->w18;
    if (first_round != -1) {
        link = (ChallengeChainMoby *)(moby_array + (first_round << 8));
        for (;;) {
            if (link->hAA == 0x19E3) {
                link_vars = link->w68;
                link_vars->w8 = terminal;
                link = (ChallengeChainMoby *)(moby_array + (link_vars->w0 << 8));
                continue;
            }
            link->w68->w0 = (s32)terminal;
            break;
        }
    }
    if (terminal_vars->w30 == 0) {
        if (terminal_vars->f2C == -8.0f) {
            terminal_vars->f2C = 0.0f;
        }
    }
    moby_set_state((s32)terminal, 1, -1);
}
/* localdecomp:end func_L01_003B2688 */
