#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006384B0 */
typedef struct {
    char _p0[0xFB0];
    s32 fFB0;
    s32 fFB4;
} MpHeroStopSpeeds;

/* from rac4-decomp's func_00162968 */
void mp_hero_clear_move_speeds(MpHeroStopSpeeds *arg0) {
    arg0->fFB0 = 0;
    arg0->fFB4 = 0;
}
/* localdecomp:end func_L39_006384B0 */
