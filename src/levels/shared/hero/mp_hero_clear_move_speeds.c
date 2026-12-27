#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006384B0 */
typedef struct {
    char _p0[0xFB0];
    s32 unk_FB0;
    s32 unk_FB4;
} MpHeroStopSpeeds;

/* from rac4-decomp's func_00162968 */
void mp_hero_clear_move_speeds(MpHeroStopSpeeds *ratchet) {
    ratchet->unk_FB0 = 0;
    ratchet->unk_FB4 = 0;
}
/* localdecomp:end func_L39_006384B0 */
