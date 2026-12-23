#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/gameplay/challenge_message_update.h"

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

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern s32 challenge_current_round;
extern s32 challenge_message_text_id;
extern s32 challenge_message_amount;
extern s32 challenge_message_item;
extern s32 challenge_message_extra_phrase;
extern s32 challenge_message_frame;
extern s32 frame_counter[];

/* localdecomp:start func_L01_003B4718 */
extern s32 frame_counter_003B4718;
extern void challenge_message_draw(s32, s32, s32, s32);

/* Returns the current frame number. */
static __inline__ s32 Frame_003B4718(void) {
    return frame_counter[0];
}

/* Shows the challenge text for this frame: the round's intro message for its first 250 frames,
   then an optional reminder that repeats on a period, otherwise any freshly queued message.
   Always returns 1. */
s32 challenge_message_update(s32 unused) {
    u8 *vars;
    s32 elapsed;
    s32 intro_text; /* p->0x10, set once: its load keeps sched1's birthing boost */
    s32 reminder_text;
    s32 text_or_period; /* the call argument: p->0x10, the period at 0x1C, then p->0x14 */

    if (challenge_current_round == 0) {
        if (challenge_message_frame != 0) {
            if (challenge_message_frame + 1 < frame_counter_003B4718) {
                challenge_message_text_id = 0;
                challenge_message_amount = 0;
                challenge_message_item = 0;
                challenge_message_extra_phrase = 0;
                challenge_message_frame = 0;
            } else {
                challenge_message_draw(challenge_message_text_id, challenge_message_amount, challenge_message_item, challenge_message_extra_phrase);
            }
        }
        return 1;
    }
    vars = *(u8 **)(challenge_current_round + 0x68);
    elapsed = Frame_003B4718() - *(s32 *)(vars + 4);
    intro_text = *(s32 *)(vars + 0x10);
    if (intro_text != 0) {
        text_or_period = intro_text;
        if (elapsed < 0xFA) {
            goto show;
        }
    }
    reminder_text = *(s32 *)(vars + 0x14);
    if (reminder_text != 0 && *(s32 *)(vars + 0x18) < elapsed) {
        elapsed -= *(s32 *)(vars + 0x18);
        text_or_period = *(s32 *)(vars + 0x1C);
        if (elapsed % text_or_period < 0xFA) {
            text_or_period = reminder_text;
show:
            challenge_message_draw(text_or_period, 0, 0, 0);
            return 1;
        }
    }
    if (challenge_message_frame != 0) {
        if (challenge_message_frame + 1 < Frame_003B4718()) {
            challenge_message_text_id = 0;
            challenge_message_amount = 0;
            challenge_message_item = 0;
            challenge_message_extra_phrase = 0;
            challenge_message_frame = 0;
        } else {
            challenge_message_draw(challenge_message_text_id, challenge_message_amount, challenge_message_item, challenge_message_extra_phrase);
        }
    }
    return 1;
}
/* localdecomp:end func_L01_003B4718 */

/* localdecomp:start func_L01_003B4818 */
extern s32 level_current[];

/* Returns 1 on level 26 when the round's pvars set a time limit, else 0. */
s32 challenge_has_extra_hud(void *moby, u8 *vars) {
    if (level_current[0] != 26) {
        return 0;
    }
    return *(s32 *)(vars + 36) != 0;
}
/* localdecomp:end func_L01_003B4818 */
