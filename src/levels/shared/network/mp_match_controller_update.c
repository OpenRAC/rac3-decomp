#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "pvars/shared_network.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_0052BCA8 */
extern struct MpNetworkState mp_network_state;
extern struct MpScoreTable mp_score_table;
extern struct MpMatchRules mp_match_rules __attribute__((section(".sdata")));
extern void mp_match_state_init(s32, void *, s32, void *);
extern void mp_l39_match_update(void);

/* On its first frame, takes the match time limit in milliseconds from the network settings (5
   minute steps) or the match rules (minutes), -1 for none, and passes it on with its pvars,
   probably to set up the match clock; on later frames it runs `mp_l39_match_update`. */
void mp_match_controller_update(struct Moby *moby) {
    s32 limit;
    s32 limit_arg;
    struct MpNetworkState *network = &mp_network_state;

    if (network->map_option != 0) {
        mp_score_table.unk_00 = -1;
    }
    if (moby->state == 0) {
        if (network->offline == 0) {
            limit = (network->room_options & 7) * 300000;
        } else {
            limit = mp_match_rules.unk_08 * 60000;
        }
        limit_arg = -1;
        if (limit != 0) {
            limit_arg = limit;
        }
        mp_match_state_init(limit_arg, moby->pvar, (s32)(moby->pvar + 0x1B0), moby->pvar + 0x200);
        moby->state = 1;
        moby->update_dist = 0xFF;
    } else {
        mp_l39_match_update();
    }
}
/* localdecomp:end func_L39_0052BCA8 */

/* localdecomp:start func_L39_0052BD50 */
typedef struct {
    char pad0[0x290];
    vu0_q position;
    vu0_q unk_2A0;
    char pad1[0x308 - 0x2B0];
    f32 unk_308;
    f32 unk_30C;
} VehicleHomePose;
extern void moby_set_state(void *, s32, s32);

/*
 * Resets the moby from the object its pvars point to: clears two pvar words, sets two values of
 * that object to 50, copies its position (lowered by 1) and rotation, and enters state 1.
 */
void vehicle_type2_reset(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    struct VehicleType2ResetVars *pvars = moby->pvar;
    VehicleHomePose *source;
    vu0_q position;

    source = pvars->source;
    pvars->unk_1E0 = 0;
    pvars->unk_1F0 = 0;
    position = source->position;
    source->unk_308 = 50.0f;
    source->unk_30C = 50.0f;
    *(vu0_q *)&moby->position = position;
    moby->position.z -= 1.0f;
    *(vu0_q *)&moby->rotation = source->unk_2A0;
    moby_set_state(moby_ptr, 1, -1);
}
/* localdecomp:end func_L39_0052BD50 */
