#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0052BCA8 */
typedef struct { u8 pad0[0x170]; s32 w170; u8 pad174[0x604 - 0x174]; s32 w604; u8 pad608[0x638 - 0x608]; s16 h638; } MatchClockNetState;
typedef struct { u8 pad0[0x20]; u8 b20; u8 pad21[0xF]; u8 b30; u8 pad31[0x37]; u8 *p68; } MatchControllerMoby;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; u8 pad10[0x10]; s32 f20; } MatchClockRules;
typedef struct { s32 f0; u8 pad4[0x214]; } MatchStateClock;
extern MatchClockNetState mp_network_state;
extern MatchStateClock mp_score_table;
extern MatchClockRules mp_match_rules __attribute__((section(".sdata")));
extern void mp_match_state_init(s32, void *, s32, void *);
extern void mp_l39_match_update(void);

/* On its first frame, takes the match time limit in milliseconds from the network settings (5
   minute steps) or the match rules (minutes), -1 for none, and passes it on with its pvars,
   probably to set up the match clock; on later frames it runs `mp_l39_match_update`. */
void mp_match_controller_update(MatchControllerMoby *moby) {
    s32 limit;
    s32 limit_arg;
    MatchClockNetState *network = &mp_network_state;

    if (network->h638 != 0) {
        mp_score_table.f0 = -1;
    }
    if (moby->b20 == 0) {
        if (network->w170 == 0) {
            limit = (network->w604 & 7) * 300000;
        } else {
            limit = mp_match_rules.f8 * 60000;
        }
        limit_arg = -1;
        if (limit != 0) {
            limit_arg = limit;
        }
        mp_match_state_init(limit_arg, moby->p68, (s32)(moby->p68 + 0x1B0), moby->p68 + 0x200);
        moby->b20 = 1;
        moby->b30 = 0xFF;
    } else {
        mp_l39_match_update();
    }
}
/* localdecomp:end func_L39_0052BCA8 */

/* localdecomp:start func_L39_0052BD50 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    char pad0[0x290];
    u128_t q290;
    u128_t q2A0;
    char pad1[0x308 - 0x2B0];
    f32 f308;
    f32 f30C;
} VehicleHomePose;
typedef struct {
    char pad0[0x1E0];
    s32 i1E0;
    char pad1[0x1F0 - 0x1E4];
    s32 i1F0;
    char pad2[4];
    VehicleHomePose *b;
    u128_t t;
} VehicleType2ResetPvars;
extern void moby_set_state(void *, s32, s32);

/* Resets the moby from the object its pvars point to at +0x1F8: clears two pvar words, sets two
   values of that object to 50, copies its position (lowered by 1) and rotation, and enters state
   1. */
void vehicle_type2_reset(void *moby_ptr) {
    char *moby = moby_ptr;
    VehicleType2ResetPvars *pvars = *(VehicleType2ResetPvars **)(moby + 0x68);
    VehicleHomePose *source;
    u128_t position;

    source = pvars->b;
    pvars->i1E0 = 0;
    pvars->i1F0 = 0;
    position = source->q290;
    source->f308 = 50.0f;
    source->f30C = 50.0f;
    *(u128_t *)(moby + 0x10) = position;
    *(f32 *)(moby + 0x18) -= 1.0f;
    *(u128_t *)(moby + 0xF0) = source->q2A0;
    moby_set_state(moby_ptr, 1, -1);
}
/* localdecomp:end func_L39_0052BD50 */
