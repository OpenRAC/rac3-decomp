#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/gameplay/challenge_advance_round.h"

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
extern void challenge_advance_round(void *a0, s32 *a1);
extern void challenge_fail(u8 *, u8 *);
extern s32 challenge_message_text_id;
extern s32 challenge_message_amount;
extern s32 challenge_message_item;
extern s32 challenge_message_extra_phrase;
extern s32 challenge_message_frame;

/* localdecomp:start func_L01_003B41E0 */
extern u8 *moby_array_003B41E0[];
extern void challenge_round_end(void *a0, u8 *a1);
extern void challenge_round_start(u8 *m);
extern void mission_result_show(MissionResultMoby *m, s32 value);

/* Advances after a successful round: ends it, then starts the next round, or, if the next moby
   is the class 0x19E4 end moby, reports success to it. */
void challenge_advance_round(void *moby, s32 *vars) {
    u8 *next_round = moby_array_003B41E0[0] + (*vars << 8);
    challenge_round_end(moby, next_round);
    if (*(s16 *)(next_round + 0xAA) == 0x19E4) {
        mission_result_show((MissionResultMoby *)next_round, 1);
    } else {
        challenge_round_start(next_round);
    }
}
/* localdecomp:end func_L01_003B41E0 */

/* localdecomp:start func_L01_003B4240 */
extern u8 *moby_array_003B4240;
__asm__(".extern D_L01_001E001C_003B4240, 16");
extern void challenge_round_end(void *a0, u8 *a1);
extern void mission_result_show(MissionResultMoby *m, s32 value);

/* Fails the challenge: ends the current round, follows the chain to the class 0x19E4 end moby
   and reports failure to it. */
void challenge_fail(u8 *moby, u8 *vars) {
    u8 *link;
    challenge_round_end(moby, 0);
    link = moby_array_003B4240 + (*(s32 *)vars << 8);
    while (*(s16 *)(link + 170) != 6628) {
        link = moby_array_003B4240 + (**(s32 **)(link + 104) << 8);
    }
    mission_result_show((MissionResultMoby *)link, 0);
}
/* localdecomp:end func_L01_003B4240 */

LINKER_REMNANT("asm/levels", func_L01_003B42C0);

/* localdecomp:start func_L01_003B42C8 */
extern s32 frame_counter[];
extern s32 challenge_message_text_id;
extern s32 challenge_message_amount;
extern s32 challenge_message_item;
extern s32 challenge_message_extra_phrase;
extern s32 challenge_message_frame;
/* Queues a challenge message (text and three arguments) and stamps it with the current frame. */
void challenge_message_set(s32 text_id, s32 amount, s32 item, s32 extra_phrase) {
    challenge_message_text_id = text_id;
    challenge_message_amount = amount;
    challenge_message_item = item;
    challenge_message_extra_phrase = extra_phrase;
    challenge_message_frame = frame_counter[0];
}
/* localdecomp:end func_L01_003B42C8 */
