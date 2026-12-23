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

extern void moby_set_state(s32, s32, s32);
extern u8 *moby_array;
extern void challenge_round_release_carriers(u8 *a0);
extern u8 *challenge_next_round(u8 *a0);
extern u8 *level_cuboids_l01[];
extern void hero_teleport(u8 *, u8 *, s32, s32);
extern void camera_fixed_reset(s32);
extern s32 challenge_round_enemy_total(u8 *);

/* localdecomp:start func_L01_003B5C80 */
/* Returns the spawner's progress toward its kill goal, 1.0 being complete, or -1 for an endless
   spawner with no measurable goal unless allow_endless is set. When done_out is non-null it also
   stores the current and required counts in done_out and total_out. */
f32 enemy_spawner_kill_progress(u8 *self, s32 a1, s32 allow_endless, f32 *done_out, f32 *total_out) {
    u8 *spawner = *(u8 **)(self + 0x68);
    f32 progress;
    f32 required_share;

    if (*(s32 *)(spawner + 0x3C) != 0) {
        if (done_out != 0) {
            *total_out = (f32)*(s32 *)(spawner + 0x3C);
            if (*(s32 *)(spawner + 0xC4) >= *(s32 *)(spawner + 0x3C)) {
                *done_out = (f32)*(s32 *)(spawner + 0x3C);
            } else {
                *done_out = (f32)*(s32 *)(spawner + 0xC4);
            }
        }
        progress = (f32)*(s32 *)(spawner + 0xC4) / (f32)*(s32 *)(spawner + 0x3C);
        if (progress > 1.0f) {
            progress = 1.0f;
        }
        return progress;
    }
    if (*(s32 *)(spawner + 0xBC) < 0) {
        if (*(s32 *)(spawner + 0x88) != 0) {
            if (*(s32 *)(spawner + 0x8C) < *(s32 *)(spawner + 0x88)) {
                if (done_out != 0) {
                    *done_out = (f32)*(s32 *)(spawner + 0x8C);
                    *total_out = (f32)*(s32 *)(spawner + 0x88);
                }
                return (f32)*(s32 *)(spawner + 0x8C) / (f32)*(s32 *)(spawner + 0x88);
            }
            if (done_out != 0) {
                *done_out = (f32)*(s32 *)(spawner + 0xC4);
                *total_out = (f32)*(s32 *)(spawner + 0xC0);
            }
            required_share = *(f32 *)(spawner + 0x38);
            progress = (f32)*(s32 *)(spawner + 0xC4) / (f32)*(s32 *)(spawner + 0xC0);
            if (required_share > 0.0f) {
                if (done_out != 0) {
                    *done_out = *done_out * required_share;
                    *total_out = *total_out * *(f32 *)(spawner + 0x38);
                    if (*total_out < *done_out) {
                        *done_out = *total_out;
                    }
                }
                return progress / *(f32 *)(spawner + 0x38);
            }
            return progress;
        }
        if (allow_endless == 0) {
            return -1.0f;
        }
    }
    if (allow_endless != 0) {
        if (done_out != 0) {
            *done_out = (f32)*(s32 *)(spawner + 0xC4);
            *total_out = (f32)*(s32 *)(spawner + 0xC0);
        }
        progress = (f32)*(s32 *)(spawner + 0xC4) / (f32)*(s32 *)(spawner + 0xC0);
    } else {
        if (done_out != 0) {
            *done_out = (f32)*(s32 *)(spawner + 0xC4);
            *total_out = (f32)*(s32 *)(spawner + 0xBC);
        }
        progress = (f32)*(s32 *)(spawner + 0xC4) / (f32)*(s32 *)(spawner + 0xBC);
    }
    {
    f32 share = *(f32 *)(spawner + 0x38);
    if (share > 0.0f) {
        if (done_out != 0) {
            *done_out = *done_out * share;
            *total_out = *total_out * *(f32 *)(spawner + 0x38);
            if (*total_out < *done_out) {
                *done_out = *total_out;
            }
        }
        return progress / *(f32 *)(spawner + 0x38);
    }
    }
    return progress;
}
/* localdecomp:end func_L01_003B5C80 */
